/*
 * Copyright (C) 2019-2025 Roger Clark, VK3KYY / G4KYF
 *                         Daniel Caujolle-Bert, F1RMB
 *
 *
 * Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer
 *    in the documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * 4. Use of this source code or binary releases for commercial purposes is strictly forbidden. This includes, without limitation,
 *    incorporation in a commercial product or incorporation into a product or project which allows commercial use.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE
 * USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 */
#include "dmr_codec/codec.h"
#include "functions/sound.h"
#include "functions/voicePrompts.h"
#include "functions/settings.h"
#include "user_interface/uiLocalisation.h"
#include "functions/rxPowerSaving.h"
#include "functions/blackout.h"
#include "hardware/radioHardwareInterface.h"
#include "functions/trx.h"
#include "functions/ticks.h"
#include "io/LEDs.h"
#include "user_interface/menuSystem.h"
#include <stdio.h>
#include <string.h>

const uint32_t VOICE_PROMPTS_DATA_MAGIC = 0x5056;//'VP'
const uint32_t VOICE_PROMPTS_DATA_VERSION =
#if defined(HAS_COLOURS)
											0x0009; // Version 9 TOC increased to 368 (10 slots free)
													// Version 7 TOC increased to 350.
#define VOICE_PROMPTS_TOC_SIZE 				368
#else
											0x0008; // Version 8 TOC increased to 331 (10 slots free)
													// Version 6 TOC increased to 320. Added PROMOT_VOX and PROMPT_UNUSED_1 to PROMPT_UNUSED_10
#define VOICE_PROMPTS_TOC_SIZE 				331
#endif
													// Version 5 TOC increased to 300
													// Version 4 does not have unused items
                                                    // Version 3 does not have the PROMPT_TBD items in it

typedef struct
{
	uint32_t magic;
	uint32_t version;
} VoicePromptsDataHeader_t;

const uint32_t VOICE_PROMPTS_FLASH_HEADER_ADDRESS     = 0x8F400 + FLASH_ADDRESS_OFFSET;
const uint32_t VOICE_PROMPTS_FLASH_OLD_HEADER_ADDRESS = 0xE0000 + FLASH_ADDRESS_OFFSET;
static uint32_t voicePromptsFlashDataAddress;// = VOICE_PROMPTS_FLASH_HEADER_ADDRESS + sizeof(VoicePromptsDataHeader_t) + sizeof(uint32_t)*VOICE_PROMPTS_TOC_SIZE ;
// 76 x 27 byte ambe frames
#define AMBE_DATA_BUFFER_SIZE  2052
bool voicePromptDataIsLoaded = false;
static volatile bool voicePromptIsActive = false; // used within ISR
static int promptDataPosition = -1;
static int currentPromptLength = -1;

#define PROMPT_TAIL  30
static volatile uint32_t promptTail = 0; // used within ISR

static __attribute__((section(".ccmram"))) uint8_t ambeData[AMBE_DATA_BUFFER_SIZE];

#define VOICE_PROMPTS_SEQUENCE_BUFFER_SIZE 256 // Fork: 128 -> 256, a spelled DMR SMS (140 chars) with its header fits

typedef struct
{
	uint16_t  Buffer[VOICE_PROMPTS_SEQUENCE_BUFFER_SIZE];
	uint32_t  Pos;
	uint32_t  Length;
} VoicePromptsSequence_t;

static VoicePromptsSequence_t voicePromptsCurrentSequence = // Fork: in the RAM, the CCM RAM is full
{
	.Pos = 0,
	.Length = 0
};

static __attribute__((section(".ccmram"))) uint32_t tableOfContents[VOICE_PROMPTS_TOC_SIZE];

static bool temporaryOverride = false;

// Fork: background speech (APRS messages and stations, DMR SMS, selcalls, sked, net, SOS). A prompt
// mutes the received audio (FM and HR-C6000), pauses the APRS / DTMF / STQC capture and drops any
// beep, so the text waits here: until the beep that goes with it has ended, nothing is received or
// transmitted and the channel has been quiet for a while. A call or a transmission cuts it short:
// an important text is then said again from the start, the others are dropped.
#define BG_TEXT_SIZE              68U      // the longest notification: 4 lines of 16 characters
#define BG_QUIET_MS               2500U    // after the last reception or transmission (an APRS ack goes 2 s after its message)
#define BG_TIMEOUT_MS             30000U   // a station or a selcall: not said any later
#define BG_IMPORTANT_TIMEOUT_MS   120000U  // a message, an ack, an error, a reminder
#define BG_IMPORTANT_TRIES        3U

static struct
{
	char     text[BG_TEXT_SIZE];
	uint32_t queuedMs;
	uint32_t lastBusyMs;
	uint8_t  tries;
	bool     important;
	bool     waiting;  // text not said yet
	bool     speaking; // the prompt that plays is this text
} bg;

static void backgroundTick(void);

void voicePromptsCacheInit(void)
{
	VoicePromptsDataHeader_t header;

	SPI_Flash_read(VOICE_PROMPTS_FLASH_HEADER_ADDRESS, (uint8_t *)&header, sizeof(VoicePromptsDataHeader_t));

	if (voicePromptsCheckMagicAndVersion((uint32_t *)&header))
	{
		voicePromptDataIsLoaded = SPI_Flash_read(VOICE_PROMPTS_FLASH_HEADER_ADDRESS + sizeof(VoicePromptsDataHeader_t), (uint8_t *)&tableOfContents, sizeof(uint32_t) * VOICE_PROMPTS_TOC_SIZE);
		voicePromptsFlashDataAddress = VOICE_PROMPTS_FLASH_HEADER_ADDRESS + sizeof(VoicePromptsDataHeader_t) + (sizeof(uint32_t) * VOICE_PROMPTS_TOC_SIZE);
	}

	if (!voicePromptDataIsLoaded)
	{
		SPI_Flash_read(VOICE_PROMPTS_FLASH_OLD_HEADER_ADDRESS, (uint8_t *)&header, sizeof(VoicePromptsDataHeader_t));
		if (voicePromptsCheckMagicAndVersion((uint32_t *)&header))
		{
			voicePromptDataIsLoaded = SPI_Flash_read(VOICE_PROMPTS_FLASH_OLD_HEADER_ADDRESS + sizeof(VoicePromptsDataHeader_t), (uint8_t *)&tableOfContents, sizeof(uint32_t) * VOICE_PROMPTS_TOC_SIZE);
			voicePromptsFlashDataAddress = VOICE_PROMPTS_FLASH_OLD_HEADER_ADDRESS + sizeof(VoicePromptsDataHeader_t) + (sizeof(uint32_t) * VOICE_PROMPTS_TOC_SIZE);
		}
	}

	// DMR (digital) is disabled.
	if (uiDataGlobal.dmrDisabled)
	{
		voicePromptDataIsLoaded = false;
	}

	// is data is not loaded change prompt mode back to beep.
	if ((nonVolatileSettings.audioPromptMode >= AUDIO_PROMPT_MODE_VOICE_THRESHOLD) && (voicePromptDataIsLoaded == false))
	{
		settingsSet(nonVolatileSettings.audioPromptMode, AUDIO_PROMPT_MODE_BEEP);
	}
}

bool voicePromptsCheckMagicAndVersion(uint32_t *bufferAddress)
{
	VoicePromptsDataHeader_t *header = (VoicePromptsDataHeader_t *)bufferAddress;

	return ((header->magic == VOICE_PROMPTS_DATA_MAGIC) && (header->version == VOICE_PROMPTS_DATA_VERSION));
}

// Fork: a prompt number is playable when both its TOC entry and the next one exist
#define VOICE_PROMPT_IN_TOC(n) (((n) >= 0) && (((n) + 1) < VOICE_PROMPTS_TOC_SIZE))

// Fork: the voice pack has a recording for this prompt (n in the TOC), as tested by the playback
static bool voicePromptHasRecording(int n)
{
	return ((tableOfContents[n] != 0) && (tableOfContents[n + 1] > tableOfContents[n]));
}

#if ! defined(LANGUAGE_BUILD_JAPANESE)
// Fork: accented letters of the font (HX8353E_charset.h, codes 127..255) have no prompt, they are
// spelled as their base letter (Ą -> A, ł -> L, ó -> O, ...). ' ': no letter, spelled as silence.
static const char accentedBaseLetter[] =
		"CCCCAAEE" "LLNSNSSZ" "ZZZZIISS" "GGRSREEZ" "YUUOOUUN" "N DD    " "        " "        "  // 127..190
		" AAAAAA " "CEEEEIII" "IDNOOOOO" " OUUUUY " "SAAAAAA " "CEEEEIII" "IDNOOOOO" " OUUUUY " "Y"; // 191..255
#endif

static void getAmbeData(int offset, int length)
{
	if ((length >= 0) && (length <= AMBE_DATA_BUFFER_SIZE))
	{
		SPI_Flash_read(voicePromptsFlashDataAddress + offset, (uint8_t *)&ambeData, length);
	}
}

static void voicePromptsTerminateOptionalTail(bool withTail)
{
	if (voicePromptIsActive)
	{
		audioAmpDisable(AUDIO_AMP_CHANNEL_PROMPT);

		voicePromptsCurrentSequence.Pos = 0;
		promptTail = (withTail ? PROMPT_TAIL : 0);

		taskENTER_CRITICAL();
		soundTerminateSound();
		codecInit(true);
		voicePromptIsActive = false;
		temporaryOverride = false;
		taskEXIT_CRITICAL();
	}
}

void voicePromptsTick(void)
{
	if (voicePromptIsActive)
	{
		if (promptDataPosition < currentPromptLength)
		{
			taskENTER_CRITICAL();
			if (wavbuffer_count <= WAV_BUFFER_AMBE_PREBUFFERING_COUNT)
			{
				codecDecode((uint8_t *)&ambeData[promptDataPosition], 3);
				promptDataPosition += AMBE_AUDIO_LENGTH;
			}

			soundTickRXBuffer();
			taskEXIT_CRITICAL();
		}
		else
		{
			if (voicePromptsCurrentSequence.Pos < (voicePromptsCurrentSequence.Length - 1))
			{
				voicePromptsCurrentSequence.Pos++;
				promptDataPosition = 0;

				int promptNumber = voicePromptsCurrentSequence.Buffer[voicePromptsCurrentSequence.Pos];

				if ((VOICE_PROMPT_IN_TOC(promptNumber) == false) || (tableOfContents[promptNumber + 1] == 0) || (tableOfContents[promptNumber] == 0))
				{
					promptNumber = PROMPT_SILENCE;
				}

				currentPromptLength = tableOfContents[promptNumber + 1] - tableOfContents[promptNumber];
				getAmbeData(tableOfContents[promptNumber], currentPromptLength);
			}
			else
			{
				// wait for wave buffer to empty when prompt has finished playing

				if (wavbuffer_count == 0)
				{
					bg.speaking = false; // Fork: said to the end
					voicePromptsTerminateOptionalTail(true);
				}
			}
		}
	}
	else
	{
		if (promptTail > 0)
		{
			promptTail--;

			if ((promptTail == 0) && trxCarrierDetected(RADIO_DEVICE_PRIMARY) && (trxGetMode() == RADIO_MODE_ANALOG))
			{
				radioSetAudioPath(true);					// Set the audio path to FM -> audio amp.
			}
		}
	}

	backgroundTick(); // Fork
}

void voicePromptsTerminate(void)
{
	voicePromptsTerminateOptionalTail(true);
}

void voicePromptsTerminateNoTail(void)
{
	voicePromptsTerminateOptionalTail(false);
}

void voicePromptsInit(void)
{
	bg.speaking = false; // Fork: another prompt (a key, a screen) replaces the background text

	if (blackoutActive()) // Fork: blackout, nothing plays; an empty sequence so nothing stale is kept
	{
		if (voicePromptIsActive == false)
		{
			voicePromptsCurrentSequence.Length = 0;
			voicePromptsCurrentSequence.Pos = 0;
		}
		return;
	}

	if ((nonVolatileSettings.audioPromptMode < AUDIO_PROMPT_MODE_VOICE_THRESHOLD) && !temporaryOverride)
	{
		return;
	}

	if (voicePromptIsActive)
	{
		voicePromptsTerminateOptionalTail(false);
	}

	voicePromptsCurrentSequence.Length = 0;
	voicePromptsCurrentSequence.Pos = 0;
}

void voicePromptsInitWithOverride(void)
{
	temporaryOverride = voicePromptDataIsLoaded;// only allow override if prompts are actually loaded
	voicePromptsInit();
}

void voicePromptsAppendPrompt(voicePrompt_t prompt)
{
	if (((nonVolatileSettings.audioPromptMode < AUDIO_PROMPT_MODE_VOICE_THRESHOLD) && !temporaryOverride) || blackoutActive()) // Fork: blackout
	{
		return;
	}

	if (voicePromptIsActive)
	{
		voicePromptsInit();
	}

	if (voicePromptsCurrentSequence.Length < VOICE_PROMPTS_SEQUENCE_BUFFER_SIZE)
	{
		voicePromptsCurrentSequence.Buffer[voicePromptsCurrentSequence.Length] = prompt;
		voicePromptsCurrentSequence.Length++;
	}
}

void voicePromptsAppendString(const char *promptString)
{
	if (((nonVolatileSettings.audioPromptMode < AUDIO_PROMPT_MODE_VOICE_THRESHOLD) && !temporaryOverride) || blackoutActive()) // Fork: blackout
	{
		return;
	}

	if (voicePromptIsActive)
	{
		voicePromptsInit();
	}

	while (*promptString != 0)
	{
		uint8_t c = (uint8_t)*promptString;

#if ! defined(LANGUAGE_BUILD_JAPANESE)
		if ((c >= 127) && (c != 176))
		{
			c = (uint8_t)accentedBaseLetter[c - 127];
		}
#endif

		if ((c >= '0') && (c <= '9'))
		{
			voicePromptsAppendPrompt(c - '0' + PROMPT_0);
		}
		else if ((c >= 'A') && (c <= 'Z'))
		{
			voicePromptsAppendPrompt(c - 'A' + PROMPT_A);
		}
		else if ((c >= 'a') && (c <= 'z'))
		{
			voicePromptsAppendPrompt(c - 'a' + PROMPT_A);
		}
		else if (c == '.')
		{
			voicePromptsAppendPrompt(PROMPT_POINT);
		}
		else if (c == '+')
		{
			voicePromptsAppendPrompt(PROMPT_PLUS);
		}
		else if (c == '-')
		{
			voicePromptsAppendPrompt(PROMPT_MINUS);
		}
		else if (c == '%')
		{
			voicePromptsAppendPrompt(PROMPT_PERCENT);
		}
		else if (c == '*')
		{
			voicePromptsAppendPrompt(PROMPT_STAR);
		}
		else if (c == '#')
		{
			voicePromptsAppendPrompt(PROMPT_HASH);
		}
		else if (c == 176)
		{
			voicePromptsAppendPrompt(PROMPT_DEGREES);
		}
		else
		{
			// otherwise just add silence
			voicePromptsAppendPrompt(PROMPT_SILENCE);
		}

		promptString++;
	}
}

void voicePromptsAppendInteger(int32_t value)
{
	char buf[12] = {0}; // min: -2147483648, max: 2147483647
	itoa(value, buf, 10);
	voicePromptsAppendString(buf);
}

// Fork: helpers for the fork screens, which spell what has no recording
void voicePromptsSayString(const char *text)
{
	voicePromptsInit();
	voicePromptsAppendString(text);
	voicePromptsPlay();
}

// A background event (APRS message, decoded DTMF, ...): said by backgroundTick() when its turn
// comes. Only one text waits: a newer one replaces it (an important one is added to an important
// one, while it fits), and a station or a selcall never replaces an important one.
void voicePromptsSayStringLater(const char *text, bool important)
{
	if ((nonVolatileSettings.audioPromptMode < AUDIO_PROMPT_MODE_VOICE_THRESHOLD) || blackoutActive())
	{
		return;
	}

	if (bg.important && (bg.waiting || bg.speaking))
	{
		if (important == false)
		{
			return;
		}

		size_t len = strlen(bg.text);

		if (bg.waiting && ((len + 1U + strlen(text)) < sizeof(bg.text)))
		{
			snprintf(&bg.text[len], (sizeof(bg.text) - len), " %s", text); // a space is a pause
			return;
		}
	}

	snprintf(bg.text, sizeof(bg.text), "%s", text);
	bg.important = important;
	bg.tries = 0U;
	bg.queuedMs = ticksGetMillis();
	bg.waiting = true;
}

// Something is received (FM: the squelch is open, whatever the CTCSS; DMR: a call is heard)
// or transmitted. Cheap, it runs on every main loop pass.
bool voicePromptsChannelBusy(void)
{
	return (trxTransmissionEnabled || (menuSystemGetCurrentMenuNumber() == UI_TX_SCREEN) ||
			((audioAmpGetStatus() & AUDIO_AMP_CHANNEL_RF) != 0) ||
			((trxGetMode() == RADIO_MODE_ANALOG) && (LedRead(LED_GREEN) != 0)));
}

static void backgroundTick(void)
{
	uint32_t now = ticksGetMillis();
	bool busy = voicePromptsChannelBusy();

	if (busy)
	{
		bg.lastBusyMs = now;
	}

	if (bg.speaking)
	{
		if (busy && voicePromptIsActive)
		{
			voicePromptsTerminateNoTail(); // a call or a transmission comes first; the FM audio is back at once
		}

		if (voicePromptIsActive == false)
		{
			// Cut short. By a reception or a transmission (PTT, an APRS ack): an important text is
			// said again later, from the start. By a key or a beep: dropped.
			bg.speaking = false;
			if (busy && bg.important && (bg.waiting == false) && (bg.tries < BG_IMPORTANT_TRIES))
			{
				bg.waiting = true;
			}
		}
	}

	if (bg.waiting == false)
	{
		return;
	}

	if ((nonVolatileSettings.audioPromptMode < AUDIO_PROMPT_MODE_VOICE_THRESHOLD) || blackoutActive() ||
			((now - bg.queuedMs) >= (bg.important ? BG_IMPORTANT_TIMEOUT_MS : BG_TIMEOUT_MS)))
	{
		bg.waiting = false; // stale
		return;
	}

	// after the beep, after any other prompt, and once the channel has been quiet for a while
	if (busy || ((now - bg.lastBusyMs) < BG_QUIET_MS) || voicePromptsIsPlaying() || soundMelodyIsPlaying())
	{
		return;
	}

	// Last, a fresh noise reading: a carrier under the squelch hysteresis. Then the quiet time again.
	if ((trxGetMode() == RADIO_MODE_ANALOG) && trxCarrierDetected(RADIO_DEVICE_PRIMARY))
	{
		bg.lastBusyMs = now;
		return;
	}

	bg.waiting = false;
	bg.tries++;
	voicePromptsSayString(bg.text);
	bg.speaking = voicePromptIsActive;
}

// "0.85", "12.3", "123" + kilometres
void voicePromptsAppendDistanceKm(double km)
{
	char buf[16];
	uint32_t t = (uint32_t)((km * ((km < 1.0) ? 100.0 : 10.0)) + 0.5);

	if ((km < 1.0) && (t < 100U))
	{
		snprintf(buf, sizeof(buf), "0.%02u", (unsigned)t);
	}
	else if (km < 1.0)
	{
		snprintf(buf, sizeof(buf), "1.0"); // 0.995 .. 0.999
	}
	else if (km < 100.0)
	{
		snprintf(buf, sizeof(buf), "%u.%u", (unsigned)(t / 10U), (unsigned)(t % 10U));
	}
	else
	{
		snprintf(buf, sizeof(buf), "%u", (unsigned)(km + 0.5));
	}
	voicePromptsAppendString(buf);
	voicePromptsAppendPrompt(PROMPT_KILOMETERS);
}

// How long ago: seconds, minutes or hours
void voicePromptsAppendAge(uint32_t s)
{

	if (s < 60U)
	{
		voicePromptsAppendInteger((int32_t)s);
		voicePromptsAppendPrompt(PROMPT_SECONDS);
	}
	else if (s < 3600U)
	{
		voicePromptsAppendInteger((int32_t)(s / 60U));
		voicePromptsAppendPrompt(PROMPT_MINUTES);
	}
	else
	{
		voicePromptsAppendInteger((int32_t)(s / 3600U));
		voicePromptsAppendLanguageString(currentLanguage->hours);
	}
}

void voicePromptsAppendLanguageString(const char *languageStringAdd)
{
	if (((nonVolatileSettings.audioPromptMode < AUDIO_PROMPT_MODE_VOICE_THRESHOLD) && !temporaryOverride) || (languageStringAdd == NULL) || blackoutActive()) // Fork: blackout
	{
		return;
	}

	int prompt = (NUM_VOICE_PROMPTS +
			((languageStringAdd - currentLanguage->LANGUAGE_NAME)
#if ! defined(HAS_COLOURS)
					- ((languageStringAdd >= currentLanguage->theme_chooser) ?
							((currentLanguage->theme_colour_picker_blue - currentLanguage->theme_chooser) + LANGUAGE_TEXTS_LENGTH) : 0)
#endif
			) / LANGUAGE_TEXTS_LENGTH);

	// Fork: strings added after the end of the voice pack table of contents (SSTV, APRS RX,
	// Event log, PACE, ...) have no recorded prompt: spell them instead of reading past
	// tableOfContents[], which played garbage lengths and froze the radio (issue #21).
	// Strings with an empty TOC entry (not recorded in this voice pack) are spelled too.
	if ((VOICE_PROMPT_IN_TOC(prompt) == false) || (voicePromptHasRecording(prompt) == false))
	{
		voicePromptsAppendString(languageStringAdd);
		return;
	}

	voicePromptsAppendPrompt((voicePrompt_t)prompt);
}

void voicePromptsPlay(void)
{
	if (((nonVolatileSettings.audioPromptMode < AUDIO_PROMPT_MODE_VOICE_THRESHOLD) && !temporaryOverride) || blackoutActive()) // Fork: blackout
	{
		return;
	}

	if ((voicePromptIsActive == false) && (voicePromptsCurrentSequence.Length > 0))
	{
		rxPowerSavingSetState(ECOPHASE_POWERSAVE_INACTIVE);


		taskENTER_CRITICAL();

		// Early state change to lock out HR-C6000.
		voicePromptIsActive = true;// Start the playback
		if (melody_play && (melody_play != MELODY_ERROR_BEEP) && (melody_play != MELODY_ACK_BEEP))
		{
			soundStopMelody();
		}

		int promptNumber = voicePromptsCurrentSequence.Buffer[0];

		voicePromptsCurrentSequence.Pos = 0;

		if ((VOICE_PROMPT_IN_TOC(promptNumber) == false) || (tableOfContents[promptNumber + 1] == 0) || (tableOfContents[promptNumber] == 0))
		{
			promptNumber = PROMPT_SILENCE;
		}

		currentPromptLength = tableOfContents[promptNumber + 1] - tableOfContents[promptNumber];
		getAmbeData(tableOfContents[promptNumber], currentPromptLength);

		radioSetAudioPath(false);			// set the audio path to HR-C6000 -> audio amp (Actually this is always on, this call just disables the FM audio)
		audioAmpEnable(AUDIO_AMP_CHANNEL_PROMPT);

		codecInit(true);
		promptDataPosition = 0;
		promptTail = 0;

		taskEXIT_CRITICAL();
	}
}

inline bool voicePromptsIsPlaying(void)
{
	return (voicePromptIsActive || (promptTail > 0));
}

bool voicePromptsHasDataToPlay(void)
{
	return (voicePromptsCurrentSequence.Length > 0);
}

bool voicePromptsDoesItContainPrompt(voicePrompt_t prompt)
{
	if (voicePromptsCurrentSequence.Length > 0)
	{
		return (memchr(&voicePromptsCurrentSequence.Buffer[0], (int)prompt, voicePromptsCurrentSequence.Length) != NULL);
	}
	return false;
}
