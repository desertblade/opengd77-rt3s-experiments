/* -*- coding: binary; -*- */
/*
 * Copyright (C) 2019-2025 Roger Clark, VK3KYY / G4KYF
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
/*
 * Translators: JE4SMQ
 *
 *
 * Rev:
 */
#ifndef USER_INTERFACE_LANGUAGES_JAPANESE_H_
#define USER_INTERFACE_LANGUAGES_JAPANESE_H_
/********************************************************************
 *
 * VERY IMPORTANT.
 * This file should not be saved with UTF-8 encoding
 * Use Notepad++ on Windows with ANSI encoding
 * or emacs on Linux with windows-1252-unix encoding
 *
 ********************************************************************/
#if defined(PLATFORM_GD77) || defined(PLATFORM_GD77S) || defined(PLATFORM_DM1801) || defined(PLATFORM_DM1801A) || defined(PLATFORM_RD5R)
__attribute__((section(".upper_text")))
#endif
const stringsTable_t japaneseLanguage =
{
.magicNumber                            = { LANGUAGE_TAG_MAGIC_NUMBER, LANGUAGE_TAG_VERSION },
.LANGUAGE_NAME 				= "ﾆﾎﾝｺﾞ", // MaxLen: 16
.menu					= "ﾒﾆｭ-", // MaxLen: 16
.credits				= "ｶｲﾊﾂｼｬ", // MaxLen: 16
.zone					= "ｿﾞ-ﾝ", // MaxLen: 16
.rssi					= "RSSI", // MaxLen: 16
.battery				= "ﾃﾞﾝﾁ", // MaxLen: 16
.contacts				= "ｺﾝﾀｸﾄ", // MaxLen: 16
.last_heard				= "ｼﾞｭｼﾝﾛｸﾞ", // MaxLen: 16
.firmware_info				= "ﾌｧ-ﾑｳｪｱｼﾞｮｳﾎｳ", // MaxLen: 16
.options				= "ｵﾌﾟｼｮﾝ", // MaxLen: 16
.display_options			= "ﾋｮｳｼﾞ ｵﾌﾟｼｮﾝ", // MaxLen: 16
.sound_options				= "ｵﾝｾｲ  ｵﾌﾟｼｮﾝ", // MaxLen: 16
.channel_details			= "ﾁｬﾝﾈﾙ ﾅｲﾖｳ", // MaxLen: 16
.language				= "Language", // MaxLen: 16
.new_contact				= "New ｺﾝﾀｸﾄ", // MaxLen: 16
.dmr_contacts				= "DMR ｺﾝﾀｸﾄ", // MaxLen: 16
.contact_details			= "ｺﾝﾀｸﾄﾅｲﾖｳ", // MaxLen: 16
.hotspot_mode				= "ﾎｯﾄｽﾎﾟｯﾄ", // MaxLen: 16
.built					= "Built", // MaxLen: 16
.zones					= "ｿﾞ-ﾝ", // MaxLen: 16
.keypad					= "ｷ-ﾊﾟｯﾄﾞ", // MaxLen: 12 (with .ptt)
.ptt					= "PTT", // MaxLen: 12 (with .keypad)
.locked					= "ﾛｯｸ", // MaxLen: 15
.press_sk2_plus_star			= "SK2 + *", // MaxLen: 16
.to_unlock				= "ﾛｯｸｶｲｼﾞｮ", // MaxLen: 16
.unlocked				= "ﾛｯｸｶｲｼﾞｮｽﾞﾐ", // MaxLen: 15
.power_off				= "ﾃﾞﾝｹﾞﾝ Off...", // MaxLen: 16
.error					= "ｴﾗ-", // MaxLen: 8
.rx_only				= "ｿｳｼﾝｷﾝｼ", // MaxLen: 14
.out_of_band				= "ｵﾌﾊﾞﾝﾄﾞ", // MaxLen: 14
.timeout				= "ﾀｲﾑｱｳﾄ", // MaxLen: 8
.tg_entry				= "TG ﾆｭｳﾘｮｸ", // MaxLen: 15
.pc_entry				= "PC ﾆｭｳﾘｮｸ", // MaxLen: 15
.user_dmr_id				= "ﾕ-ｻﾞ- DMR ID", // MaxLen: 15
.contact 				= "ｺﾝﾀｸﾄ", // MaxLen: 15
.accept_call				= "Return call to", // MaxLen: 16
.private_call				= "ﾌﾟﾗｲﾍﾞ-ﾄｺ-ﾙ", // MaxLen: 16
.squelch				= "ｽｹﾙﾁ", // MaxLen: 8
.quick_menu 				= "ｸｲｯｸﾒﾆｭ-", // MaxLen: 16
.filter					= "ﾌｨﾙﾀ-", // MaxLen: 7 (with ':' + settings: .none, "CC", "CC,TS", "CC,TS,TG")
.all_channels				= "ｾﾞﾝﾁｬﾝﾈﾙ", // MaxLen: 16
.gotoChannel				= "ﾁｬﾝﾈﾙｲﾄﾞｳ",  // MaxLen: 11 (" 1024")
.scan					= "ｽｷｬﾝ", // MaxLen: 16
.channelToVfo				= "ﾁｬﾝﾈﾙ --> VFO", // MaxLen: 16
.vfoToChannel				= "VFO --> ﾁｬﾝﾈﾙ", // MaxLen: 16
.vfoToNewChannel			= "VFO --> Newﾁｬﾝﾈﾙ", // MaxLen: 16
.group					= "ｸﾞﾙ-ﾌﾟ", // MaxLen: 16 (with .type)
.private				= "ﾌﾟﾗｲﾍﾞ-ﾄ", // MaxLen: 16 (with .type)
.all					= "ｵ-ﾙ", // MaxLen: 16 (with .type)
.type					= "ﾀｲﾌﾟ", // MaxLen: 16 (with .type)
.timeSlot				= "ﾀｲﾑｽﾛｯﾄ", // MaxLen: 16 (plus ':' and  .none, '1' or '2')
.none					= "ﾅｼ", // MaxLen: 16 (with .timeSlot, "Rx CTCSS:" and ""Tx CTCSS:", .filter/.mode/.dmr_beep)
.contact_saved				= "ｺﾝﾀｸﾄ ﾎｿﾞﾝｽﾐ", // MaxLen: 16
.duplicate				= "ｼﾞｭｳﾌｸ", // MaxLen: 16
.tg					= "TG",  // MaxLen: 8
.pc					= "PC", // MaxLen: 8
.ts					= "TS", // MaxLen: 8
.mode					= "ﾓ-ﾄﾞ",  // MaxLen: 12
.colour_code				= "ｶﾗ-ｺ-ﾄﾞ", // MaxLen: 16 (with ':' * .n_a)
.n_a					= "N/A",// MaxLen: 16 (with ':' * .colour_code)
.bandwidth				= "ﾊﾞﾝﾄﾞﾊﾊﾞ", // MaxLen: 16 (with ':' + .n_a, "25kHz" or "12.5kHz")
.stepFreq				= "ｽﾃｯﾌﾟ", // MaxLen: 7 (with ':' + xx.xxkHz fitted)
.tot					= "TOT", // MaxLen: 16 (with ':' + .off or 15..3825)
.off					= "ｵﾌ", // MaxLen: 16 (with ':' + .timeout_beep, .band_limits)
.zone_skip				= "ｿﾞ-ﾝ ｽｷｯﾌﾟ", // MaxLen: 16 (with ':' + .yes or .no)
.all_skip				= "ｵ-ﾙ ｽｷｯﾌﾟ", // MaxLen: 16 (with ':' + .yes or .no)
.yes					= "ﾊｲ", // MaxLen: 16 (with ':' + .zone_skip, .all_skip or .factory_reset)
.no					= "ｲｲｴ", // MaxLen: 16 (with ':' + .zone_skip, .all_skip or .factory_reset)
.tg_list				= "TG Lst", // MaxLen: 16 (with ':' and codeplug group name)
.on					= "ｵﾝ", // MaxLen: 16 (with ':' + .band_limits)
.timeout_beep				= "ﾀｲﾑｱｳﾄﾋﾞ-ﾌﾟ", // MaxLen: 16 (with ':' + .n_a or 5..20 + 's')
.list_full				= "List full",
.dmr_cc_scan				= "CCｽｷｬﾝ", // MaxLen: 12 (with ':' + settings: .on or .off)
.band_limits				= "ﾊﾞﾝﾄﾞｾｲｹﾞﾝ", // MaxLen: 16 (with ':' + .on or .off)
.beep_volume				= "ﾋﾞ-ﾌﾟｵﾝﾘｮｳ", // MaxLen: 16 (with ':' + -24..6 + 'dB')
.dmr_mic_gain				= "DMR ﾏｲｸｹﾞｲﾝ", // MaxLen: 16 (with ':' + -33..12 + 'dB')
.fm_mic_gain				= "FM ﾏｲｸｹﾞｲﾝ", // MaxLen: 16 (with ':' + 0..31)
.key_long				= "ｷ-ﾛﾝｸﾞ", // MaxLen: 11 (with ':' + x.xs fitted)
.key_repeat				= "ｷ-ﾘﾋﾟ-ﾄ", // MaxLen: 11 (with ':' + x.xs fitted)
.dmr_filter_timeout			= "ﾌｨﾙﾀ-TO", // MaxLen: 16 (with ':' + 1..90 + 's')
.brightness				= "ｱｶﾙｻ", // MaxLen: 16 (with ':' + 0..100 + '%')
.brightness_off				= "ﾃﾞｨﾏ-", // MaxLen: 16 (with ':' + 0..100 + '%')
.contrast				= "ｺﾝﾄﾗｽﾄ", // MaxLen: 16 (with ':' + 12..30)
.screen_invert				= "ﾊﾝﾃﾝ", // MaxLen: 16
.screen_normal				= "ﾂｳｼﾞｮｳ", // MaxLen: 16
.backlight_timeout			= "ﾀｲﾑｱｳﾄ", // MaxLen: 16 (with ':' + .no to 30s)
.scan_delay				= "ｽｷｬﾝﾃﾞｨﾚｲ", // MaxLen: 16 (with ':' + 1..30 + 's')
.yes___in_uppercase			= "ﾊｲ", // MaxLen: 8 (choice above green/red buttons)
.no___in_uppercase			= "ｲｲｴ", // MaxLen: 8 (choice above green/red buttons)
.DISMISS				= "ｼｯﾊﾟｲ", // MaxLen: 8 (choice above green/red buttons)
.scan_mode				= "ｽｷｬﾝﾓ-ﾄﾞ", // MaxLen: 16 (with ':' + .hold, .pause or .stop)
.hold					= "ﾎ-ﾙﾄﾞ", // MaxLen: 16 (with ':' + .scan_mode)
.pause					= "ﾎﾟ-ｽﾞ", // MaxLen: 16 (with ':' + .scan_mode)
.list_empty				= "ﾘｽﾄﾅｼ", // MaxLen: 16
.delete_contact_qm			= "ｺﾝﾀｸﾄﾉｻｸｼﾞｮ?", // MaxLen: 16
.contact_deleted			= "ｺﾝﾀｸﾄｻｸｼﾞｮｽﾐ", // MaxLen: 16
.contact_used				= "ｺﾝﾀｸﾄﾊｽﾃﾞﾆｱﾙ", // MaxLen: 16
.in_tg_list				= "in TG list", // MaxLen: 16
.select_tx				= "ｿｳｼﾝｾﾝﾀｸ", // MaxLen: 16
.edit_contact				= "ｺﾝﾀｸﾄ ｼｭｳｾｲ", // MaxLen: 16
.delete_contact				= "ｺﾝﾀｸﾄ ｻｸｼﾞｮ", // MaxLen: 16
.group_call				= "ｸﾞﾙ-ﾌﾟｺ-ﾙ", // MaxLen: 16
.all_call				= "ｵ-ﾙｺ-ﾙ", // MaxLen: 16
.tone_scan				= "ﾄ-ﾝｽｷｬﾝ", // MaxLen: 16
.low_battery				= "ﾃﾞﾝﾁ-ｷﾞﾚ !!!", // MaxLen: 16
.Auto					= "ｵ-ﾄ", // MaxLen 16 (with .mode + ':')
.manual					= "ﾏﾆｭｱﾙ",  // MaxLen 16 (with .mode + ':')
.ptt_toggle				= "PTT ﾄｸﾞﾙ", // MaxLen 16 (with ':' + .on or .off)
.private_call_handling			= "PCｳｹﾂｹ", // MaxLen 16 (with ':' + .on or .off)
.stop					= "ｽﾄｯﾌﾟ", // Maxlen 16 (with ':' + .scan_mode/.dmr_beep)
.one_line				= "1 ｷﾞｮｳ", // MaxLen 16 (with ':' + .contact)
.two_lines				= "2 ｷﾞｮｳ", // MaxLen 16 (with ':' + .contact)
.new_channel				= "New ﾁｬﾝﾈﾙ", // MaxLen: 16, leave room for a space and four channel digits after
.priority_order				= "DBｼﾞｭﾝ", // MaxLen 16 (with ':' + 'Cc/DB/TA')
.dmr_beep				= "DMR ﾋﾞ-ﾌﾟ", // MaxLen 16 (with ':' + .star/.stop/.both/.none)
.start					= "ｽﾀ-ﾄ", // MaxLen 16 (with ':' + .dmr_beep)
.both					= "ﾘｮｳﾎｳ", // MaxLen 16 (with ':' + .dmr_beep)
.vox_threshold                          = "VOX ｽﾚｯｼｮﾙﾄﾞ", // MaxLen 16 (with ':' + .off or 1..30)
.vox_tail                               = "VOX ﾃ-ﾙ", // MaxLen 16 (with ':' + .n_a or '0.0s')
.audio_prompt				= "ｵﾝｾｲｱﾝﾅｲ",// Maxlen 16 (with ':' + .silent, .beep or .voice_prompt_level_1)
.silent                                 = "ﾅｼ", // Maxlen 16 (with ':' + audio_prompt)
.rx_beep				= "RX beep", // MaxLen 16 (with ':' + .carrier/.talker/.both/.none)
.beep					= "ﾋﾞ-ﾌﾟ", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_1			= "ｵﾝｾｲ", // Maxlen 16 (with ':' + audio_prompt, satellite "mode")
.transmitTalkerAliasTS1			= "TAｿｳｼﾝ TS1", // Maxlen 16 (with ':' + .on or .off)
.squelch_VHF				= "VHF ｽｹﾙﾁ",// Maxlen 16 (with ':' + XX%)
.squelch_220				= "220 ｽｹﾙﾁ",// Maxlen 16 (with ':' + XX%)
.squelch_UHF				= "UHF ｽｹﾙﾁ", // Maxlen 16 (with ':' + XX%)
.display_screen_invert 		= "ﾊﾞｯｸｶﾗ-", // Maxlen 16 (with ':' + .screen_normal or .screen_invert)
.openGD77 				= "OpenGD77",// Do not translate
.talkaround 				= "Talkaround", // Maxlen 16 (with ':' + .on , .off or .n_a)
.APRS 					= "APRS", // Maxlen 16 (with ':' + .transmitTalkerAliasTS1 or transmitTalkerAliasTS2)
.no_keys 				= "No Keys", // Maxlen 16 (with ':' + audio_prompt)
.gitCommit				= "Git commit",
.voice_prompt_level_2			= "ｵﾝｾｲ L2", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_3			= "ｵﾝｾｲ L3", // Maxlen 16 (with ':' + audio_prompt)
.dmr_filter				= "DMR ﾌｨﾙﾀ-",// MaxLen: 12 (with ':' + settings: "TG" or "Ct" or "TGL")
.talker					= "Talker",
.dmr_ts_filter				= "TS ﾌｨﾙﾀ-", // MaxLen: 12 (with ':' + settings: .on or .off)
.dtmf_contact_list			= "DTMF ｺﾝﾀｸﾄﾘｽﾄ", // Maxlen: 16
.channel_power				= "Ch Pwr", //Displayed as "Ch Power:" + .from_master or "Ch Power:"+ power text e.g. "Power:500mW" . Max total length 16
.from_master				= "ﾏｽﾀ-",// Displayed if per-channel power is not enabled  the .channel_power
.set_quickkey				= "ｸｲｯｸｷ- ｾｯﾄ", // MaxLen: 16
.dual_watch				= "ﾃﾞｭｱﾙﾜｯﾁ", // MaxLen: 16
.info					= "ｼﾞｮｳﾎｳ", // MaxLen: 16 (with ':' + .off or .ts or .pwr or .both)
.pwr					= "Pwr",
.user_power				= "ﾕ-ｻﾞ-Pwr",
.temperature				= "ｵﾝﾄﾞ", // MaxLen: 16 (with ':' + .celcius or .fahrenheit)
.celcius				= "ｰC",
.seconds				= "ﾋﾞｮｳ",
.radio_info				= "ﾑｾﾝｷ ｼﾞｮｳﾎｳ",
.temperature_calibration		= "ｵﾝﾄﾞﾁｮｳｾｲ",
.pin_code				= "ｱﾝｼｮｳﾊﾞﾝｺﾞｳ",
.please_confirm				= "ｶｸﾆﾝｼﾃｸﾀﾞｻｲ", // MaxLen: 15
.vfo_freq_bind_mode			= "TRFﾚﾝﾄﾞｳ",
.overwrite_qm				= "ｶｷｶｴOK?", //Maxlen: 14 chars
.eco_level				= "ｴｺﾚﾍﾞﾙ",
.buttons				= "ﾎﾞﾀﾝ",
.leds					= "LEDs",
.scan_dwell_time			= "ｽｷｬﾝﾃｲｼｼﾞｶﾝ",
.battery_calibration			= "ﾃﾞﾝｱﾂﾁｮｳｾｲ",
.low					= "ｵｿｲ",
.high					= "ﾊﾔｲ",
.dmr_id					= "DMR ID",
.scan_on_boot				= "ｷﾄﾞｳｼﾞｽｷｬﾝ",
.dtmf_entry				= "DTMF ｴﾝﾄﾘｰ",
.name					= "ﾅﾏｴ",
.carrier				= "Carrier",
.zone_empty 				= "Zone empty", // Maxlen: 12 chars.
.time					= "ｼﾞｶﾝ",
.uptime					= "Uptime",
.hours					= "ｼﾞｶﾝ",
.minutes				= "ﾌﾝ",
.satellite				= "ｴｲｾｲ",
.alarm_time				= "ｱﾗｰﾑｼﾞｶﾝ",
.location				= "ﾛｹｰｼｮﾝ",
.date					= "ﾋｽﾞｹ",
.timeZone				= "ﾀｲﾑｿﾞｰﾝ",
.suspend				= "ｻｽﾍﾟﾝﾄﾞ",
.pass					= "ﾊﾟｽ", // For satellite screen
.elevation				= "El",
.azimuth				= "Az",
.inHHMMSS				= "in",
.predicting				= "ﾖｿｳ",
.maximum				= "Max",
.satellite_short		= "Sat",
.use_location_short			= "Location", // MaxLen: 16 (with ':' + .yes or .no)
.UTC					= "UTC",
.symbols				= "NSEW", // symbols: N,S,E,W
.not_set				= "ｾｯﾄｼﾅｲ",
.general_options		= "ｾﾞﾝﾀｲｵﾌﾟｼｮﾝ",
.radio_options			= "ﾑｾﾝｵﾌﾟｼｮﾝ",
.auto_night				= "ｼﾞﾄﾞｳﾔｶﾝﾋｮｳｼﾞ", // MaxLen: 16 (with .on or .off)
.dmr_rx_agc				= "DMR ｼﾞｭｼﾝAGC",
.speaker_click_suppress			= "ｸﾘｯｸｵﾝｻｸｹﾞﾝ.",
.gps					= "GPS",
.end_only				= "End only",
.dmr_crc				= "DMR crc",
.eco					= "Eco",
.safe_power_on				= "ｱﾝｾﾞﾝﾃﾞﾝｹﾞﾝOn", // MaxLen: 16 (with ':' + .on or .off)
.auto_power_off				= "APO", // MaxLen: 16 (with ':' + __._h or .no)
.apo_with_rf				= "APO with RF", // MaxLen: 16 (with ':' + .yes or .no or .n_a)
.brightness_night				= "ﾖﾙｼｮｳﾒｲ", // MaxLen: 16 (with ':' + 0..100 + %)
.freq_set_VHF			= "VHFｼｭｳﾊｽｳ",
.gps_acquiring			= "Acquiring",
.altitude				= "ｺｳﾄﾞ",
.calibration            = "ｷｬﾘﾌﾞﾚｰｼｮﾝ",
.freq_set_UHF                = "UHFｼｭｳﾊｽｳ",
.cal_frequency          = "ｼｭｳﾊｽｳ",
.cal_pwr                = "ｼｭﾂﾘｮｸﾚﾍﾞﾙ",
.pwr_set                = "ｼｭﾂﾘｮｸｾｯﾄ",
.factory_reset          = "ｵｰﾙﾘｾｯﾄ",
.rx_tune				= "ｼﾞｭｼﾝﾁｮｳｾｲ",
.transmitTalkerAliasTS2	= "TA Tx TS2", // Maxlen 16 (with ':' + .ta_text, 'APRS' , .both or .off)
.ta_text				= "ﾃｷｽﾄ",
.daytime_theme_day			= "ﾋ ﾃｰﾏ", // MaxLen: 16
.daytime_theme_night			= "ﾖﾙ ﾃｰﾏ", // MaxLen: 16
.theme_chooser				= "ﾃｰﾏ ｾﾝﾀｸ", // Maxlen: 16
.theme_options				= "ﾃｰﾏ ｵﾌﾟｼｮﾝ",
.theme_fg_default			= "ﾃｷｽﾄ ｼｮｷﾁ", // MaxLen: 16 (+ colour rect)
.theme_bg				= "ﾊﾞｯｸｸﾞﾗｳﾝﾄﾞ", // MaxLen: 16 (+ colour rect)
.theme_fg_decoration			= "ﾃﾞｺﾚｰｼｮﾝ", // MaxLen: 16 (+ colour rect)
.theme_fg_text_input			= "ﾃｷｽﾄ ﾆｭｳﾘｮｸ", // MaxLen: 16 (+ colour rect)
.theme_fg_splashscreen			= "ｾﾞﾝｹｲ. ｷﾄﾞｳ", // MaxLen: 16 (+ colour rect)
.theme_bg_splashscreen			= "ｳｼﾛ. ｷﾄﾞｳ", // MaxLen: 16 (+ colour rect)
.theme_fg_notification			= "ﾃｷｽﾄ ﾁｭｳｲ.", // MaxLen: 16 (+ colour rect)
.theme_fg_warning_notification		= "ｹｲｺｸ ﾁｭｳｲ.", // MaxLen: 16 (+ colour rect)
.theme_fg_error_notification		= "ｴﾗｰ  ﾁｭｳｲ", // MaxLen: 16 (+ colour rect)
.theme_bg_notification                  = "ﾊﾞｯｸ. ﾁｭｳｲ", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_name			= "ﾒﾆｭｰﾒｲ", // MaxLen: 16 (+ colour rect)
.theme_bg_menu_name			= "ﾒﾆｭｰﾒｲ ﾊﾞｯｸ", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_item			= "ﾒﾆｭｰ ｺｳﾓｸ", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_item_selected		= "ﾒﾆｭｰ ﾊｲﾗｲﾄ", // MaxLen: 16 (+ colour rect)
.theme_fg_options_value			= "ｵﾌﾟｼｮﾝ ﾁ", // MaxLen: 16 (+ colour rect)
.theme_fg_header_text			= "ﾍｯﾀﾞｰ ﾃｷｽﾄ", // MaxLen: 16 (+ colour rect)
.theme_bg_header_text			= "ﾍｯﾀﾞｰ ﾃｷｽﾄ ﾊﾞｯｸ", // MaxLen: 16 (+ colour rect)
.theme_fg_rssi_bar			= "RSSI ﾊﾞｰ", // MaxLen: 16 (+ colour rect)
.theme_fg_rssi_bar_s9p			= "RSSI ﾊﾞｰ S9+", // Maxlen: 16 (+colour rect)
.theme_fg_channel_name			= "ﾁｬﾝﾈﾙ ﾒｲ", // MaxLen: 16 (+ colour rect)
.theme_fg_channel_contact		= "ｺﾝﾀｸﾄ", // MaxLen: 16 (+ colour rect)
.theme_fg_channel_contact_info		= "ｺﾝﾀｸﾄ ｼﾞｮｳﾎｳ", // MaxLen: 16 (+ colour rect)
.theme_fg_zone_name			= "ｿﾞｰﾝ ﾒｲ", // MaxLen: 16 (+ colour rect)
.theme_fg_rx_freq			= "ｼﾞｭｼﾝｼｭｳﾊｽｳ", // MaxLen: 16 (+ colour rect)
.theme_fg_tx_freq			= "ｿｳｼﾝｼｭｳﾊｽｳ", // MaxLen: 16 (+ colour rect)
.theme_fg_css_sql_values		= "CSS/SQL ｱﾀｲ", // MaxLen: 16 (+ colour rect)
.theme_fg_tx_counter			= "ｿｳｼﾝ ｶｳﾝﾀｰ", // MaxLen: 16 (+ colour rect)
.theme_fg_polar_drawing			= "Polar", // MaxLen: 16 (+ colour rect)
.theme_fg_satellite_colour		= "Sat. spot", // MaxLen: 16 (+ colour rect)
.theme_fg_gps_number			= "GPS number", // MaxLen: 16 (+ colour rect)
.theme_fg_gps_colour			= "GPS spot", // MaxLen: 16 (+ colour rect)
.theme_fg_bd_colour			= "BeiDou spot", // MaxLen: 16 (+ colour rect)
.theme_colour_picker_red		= "ｱｶ", // MaxLen 16 (with ':' + 3 digits value)
.theme_colour_picker_green		= "ﾐﾄﾞﾘ", // MaxLen 16 (with ':' + 3 digits value)
.theme_colour_picker_blue		= "ｱｵ", // MaxLen 16 (with ':' + 3 digits value)
.volume					= "ﾎﾞﾘｭｰﾑ", // MaxLen: 8
.roaming				= "Roaming", // MaxLen 16 (with ':' + .on or .off)
.show_distance				= "ｷｮﾘﾋｮｳｼﾞ", // MaxLen 16 (with ':' + .on or .off)
.aprs_options				= "APRS ｵﾌﾟｼｮﾝ", // MaxLen 16
.aprs_smart				= "ｽﾏｰﾄ", // MaxLen 16 (with ':' + .mode)
.aprs_channel				= "ﾁｬﾝﾈﾙ", // MaxLen 16 (with ':' + .location)
.aprs_decay				= "Decay", // MaxLen 16 (with ':' + .on or .off)
.aprs_compress				= "Compress", // MaxLen 16 (with ':' + .on or .off)
.aprs_interval				= "ｿｳｼﾝｶﾝｶｸ", // MaxLen 16 (with ':' + 0.2..60 + 'min')
.aprs_message_interval			= "Msgｶﾝｶｸ", // MaxLen 16 (with ':' + 3..30)
.aprs_slow_rate				= "Slow Rate", // MaxLen 16 (with ':' + 1..100 + 'min')
.aprs_fast_rate				= "Fast Rate", // MaxLen 16 (with ':' + 10..180 + 's')
.aprs_low_speed				= "Low Speed", // MaxLen 16 (with ':' + 2..30 + 'km/h')
.aprs_high_speed			= "Hi Speed", // MaxLen 16 (with ':' + 2..90 + 'km/h')
.aprs_turn_angle			= "T. Angle", // MaxLen 16 (with ':' + 5..90 + '<degree>')
.aprs_turn_slope			= "T. Slope", // MaxLen 16 (with ':' + 1..255 + '<degree>/v')
.aprs_turn_time				= "T. Time", // MaxLen 16 (with ':' + 5..180 + 's')
.auto_lock				= "ｼﾞﾄﾞｳﾛｯｸ", // MaxLen 16 (with ':' + .off or 0.5..15 (.5 step) + 'min')
.trackball				= "Trackball", // MaxLen 16 (with ':' + .on or .off)
.dmr_force_dmo				= "Force DMO", // MaxLen 16 (with ':' + .n_a or .on or .off)
.tx_inhibit				= "TX Inhibit", // MaxLen 16 (with ':' + .on or .off)
.latitude_short				= "Lat", // MaxLen: 16 (with ':' + latitude value)
.longitude_short			= "Lon", // MaxLen: 16 (with ':' + longitude value)
.text_size				= "Text size",//MaxLen: 16 (with ':' + 1 digit)
.last_talker				= "Last talker", // MaxLen: 16 (with ':' + .off or 2 digits value + 's')
.mute					= "Mute", // MaxLen: 16 (with ':' + .on or .off)
.reset_configuration			= "Reset config.", // MaxLen: 16
.quickkeys				= "Quickkeys", // MaxLen: 16 - Options menu entry listing the SK2+digit quickkey slots
.sstv					= "SSTV", // MaxLen: 16 - Main menu entry: SSTV picture receive
.aprs_rx				= "APRS RX", // MaxLen: 16 - Main menu entry: APRS receive (frames, stations, radar, messages)
.event_log				= "Event log", // MaxLen: 16 - Main menu entry: EMCOM event log
.pace					= "Plan PACE", // MaxLen: 16 - Main menu entry: PACE communication plan
.position				= "Position", // MaxLen: 16 - Main menu entry: MGRS / UTM position
.coverage				= "Coverage", // MaxLen: 16 - Main menu entry: coverage survey
.radio_check			= "Radio check", // MaxLen: 16 - Main menu entry: signal report
.aprs_comment			= "Comment", // MaxLen: 16 (with ':' + text) - APRS options: beacon comment
.aprs_replies			= "Replies", // MaxLen: 16 (with ':' + 2 digits) - APRS options: canned message texts
	.radio_guide = "ﾗｼﾞｵ ｶﾞｲﾄﾞ",
	.radio_guide_text = {
		[RADIO_GUIDE_TEXT_CHANNEL_TITLE] = "CH ｼｮｰﾄｶｯﾄ",
		[RADIO_GUIDE_TEXT_VFO_TITLE] = "VFO ｼｮｰﾄｶｯﾄ",
		[RADIO_GUIDE_TEXT_QUICKKEYS_TITLE] = "ｸｲｯｸｷｰ",
		[RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL] = "ﾏｴ/ﾂｷﾞ CH",
		[RADIO_GUIDE_TEXT_CHANNEL_VFO] = "Ch <-> VFO",
		[RADIO_GUIDE_TEXT_TO_VFO] = "VFO ﾍ",
		[RADIO_GUIDE_TEXT_APRS_ON_OFF] = "BEACON ON/OFF",
		[RADIO_GUIDE_TEXT_SEND_BEACON] = "BEACON 1ﾂｳｼﾝ",
		[RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND] = "BG RX ON/OFF",
		[RADIO_GUIDE_TEXT_BLACKOUT] = "ﾌﾞﾗｯｸｱｳﾄ",
		[RADIO_GUIDE_TEXT_SOS_TWICE] = "SOS 2ｶｲ",
		[RADIO_GUIDE_TEXT_DAY_NIGHT] = "ﾋﾙ/ﾖﾙ ﾃｰﾏ",
		[RADIO_GUIDE_TEXT_BAND_SCOPE] = "ﾊﾞﾝﾄﾞｽｺｰﾌﾟ",
		[RADIO_GUIDE_TEXT_REVERSE_REPEATER] = "REV: RX/TX 反転",
		[RADIO_GUIDE_TEXT_TUNE_FREQUENCY] = "ﾁｭｰﾆﾝｸﾞ",
		[RADIO_GUIDE_TEXT_TO_CHANNEL] = "CH ﾍ",
		[RADIO_GUIDE_TEXT_CHANNEL_NUMBER] = "Enter CH #",
		[RADIO_GUIDE_TEXT_FREQUENCY] = "Enter FREQ",
		[RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL] = "ﾊﾞｰ/ｳｫｰﾀｰ",
		[RADIO_GUIDE_TEXT_SCOPE_PEAK] = "ピークへ",
		[RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND] = "次のバンド",
		[RADIO_GUIDE_TEXT_SHORTCUT_HELP] = "ｼｮｰﾄｶｯﾄ ﾍﾙﾌﾟ",
		[RADIO_GUIDE_TEXT_PAGE_NAVIGATION] = "TOPICS",
		[RADIO_GUIDE_TEXT_EXIT] = "終了",
		[RADIO_GUIDE_TEXT_APRS_RX_TOGGLE] = "APRS RX入/切",
		[RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE] = "サイドキー",
		[RADIO_GUIDE_TEXT_GENERAL_MUTE] = "ミュート切替",
		[RADIO_GUIDE_TEXT_GENERAL_FM_FMN] = "FM/FMN切替",
		[RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE] = "TS1/2切替",
		[RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR] = "TS設定解除",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD] = "キーをロック",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT] = "PTTロック",
		[RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS] = "キー解除",
		[RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE] = "モード/ロック",
		[RADIO_GUIDE_TEXT_ANNOUNCE_DETAILS] = "詳細を音声案内",
		[RADIO_GUIDE_TEXT_DMR_MONITOR] = "DMRモニター",
		[RADIO_GUIDE_TEXT_CHANNEL_DETAILS] = "ﾁｬﾝﾈﾙ ﾅｲﾖｳ",
		[RADIO_GUIDE_TEXT_QUICK_MENU] = "ｸｲｯｸﾒﾆｭ-",
		[RADIO_GUIDE_TEXT_FM_SQUELCH] = "FM SQL ｾｯﾃｲ",
		[RADIO_GUIDE_TEXT_DMR_TG] = "Next TG/contact",
		[RADIO_GUIDE_TEXT_PREV_NEXT_ZONE] = "ﾏｴ/ﾂｷﾞ ｿﾞｰﾝ",
		[RADIO_GUIDE_TEXT_CONFIRM_CHANNEL] = "CH ｶｸﾆﾝ",
		[RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY] = "Complete freq.",
		[RADIO_GUIDE_TEXT_SWEEP_RESOLUTION] = "ｽｲｰﾌﾟ ｶｲｿﾞｳﾄﾞ",
		[RADIO_GUIDE_TEXT_SCOPE_GAIN] = "Gain chousei",
		[RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE] = "チャンネル走査",
		[RADIO_GUIDE_TEXT_VFO_SCAN_TITLE] = "VFOスキャン",
		[RADIO_GUIDE_TEXT_SCAN_START] = "Scan zone",
		[RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP] = "設定へ進む",
		[RADIO_GUIDE_TEXT_SCAN_START_RESUME] = "開始・再開",
		[RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED] = "停止中に進む",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING] = "走査中に反転",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_PAUSED] = "Full pause only",
		[RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY] = "Stop/Pause/Hold",
		[RADIO_GUIDE_TEXT_SCAN_OTHER_STOP] = "他キーで停止",
		[RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE] = "走査停止",
		[RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT] = "照明のみ",
		[RADIO_GUIDE_TEXT_SCAN_SK1_DETAILS] = "停止中詳細",
		[RADIO_GUIDE_TEXT_SCAN_SET_LIMITS] = "上下限を入力",
		[RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT] = "残りを0補完",
		[RADIO_GUIDE_TEXT_SCAN_STEP_RESUME] = "進めて再開",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE] = "方向を反転",
		[RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP] = "停止後に終了",
		[RADIO_GUIDE_TEXT_NET_CONTROL] = "ﾈｯﾄ ｺﾝﾄﾛｰﾙ",
		[RADIO_GUIDE_TEXT_WAYPOINTS] = "ｳｪｲﾎﾟｲﾝﾄ",
		[RADIO_GUIDE_TEXT_SKED] = "ｽｹｼﾞｭｰﾙ",
		[RADIO_GUIDE_TEXT_DECODERS] = "ﾃﾞｺｰﾀﾞｰ",
		[RADIO_GUIDE_TEXT_DMR_SMS] = "DMR SMS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE] = "DUAL WATCH",
		[RADIO_GUIDE_TEXT_DMR_TITLE] = "DMR",
		[RADIO_GUIDE_TEXT_APRS_TITLE] = "APRS",
		[RADIO_GUIDE_TEXT_GUIDE_MOVE] = "IDOU",
		[RADIO_GUIDE_TEXT_GUIDE_OPEN] = "HIRAKU",
		[RADIO_GUIDE_TEXT_GUIDE_INDEX] = "MOKUJI",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_SELECT] = "SELECT DUAL W",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_START] = "START DUAL W",
		[RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT] = "GROUP >1 TG",
		[RADIO_GUIDE_TEXT_APRS_RX_MENU] = "APRS RX ﾒﾆｭｰ",
		[RADIO_GUIDE_TEXT_DMR_GROUP_HEADER] = "RX GROUP",
		[RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER] = "TS / COLOR CODE",
		[RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE] = "ﾊﾞﾝﾄﾞｽｺｰﾌﾟ",
		[RADIO_GUIDE_TEXT_SELECT_RX_TX] = "UP=RX; DN=TX",
		[RADIO_GUIDE_TEXT_SCOPE_START] = "Sweep start",
		[RADIO_GUIDE_TEXT_VFO_AB] = "Switch VFO A/B",
		[RADIO_GUIDE_TEXT_MODE_TOGGLE] = "FM/DMR mode",
		[RADIO_GUIDE_TEXT_TX_POWER] = "TX power",
		[RADIO_GUIDE_TEXT_FREQ_STEP_MENU] = "Details > step",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_PTT] = "Stop; PTT mata",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE] = "Alternates A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY] = "A/B frequencies",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG] = "Tune VFO A/B",
		[RADIO_GUIDE_TEXT_SCAN_FREQ_STEP] = "VFO Step Freq",
		[RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS] = "RX to RX+1MHz",
		[RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS] = "Zone/All Skip",
		[RADIO_GUIDE_TEXT_SCAN_DOWN_PAUSED] = "Stop scan",
		[RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT] = "ﾎﾞｲｽ ﾘﾋﾟｰﾄ",
		[RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS] = "ﾅｲﾖｳ ﾋｮｳｼﾞ",
		[RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER] = "Use caller ID",
		[RADIO_GUIDE_TEXT_SIDE_RUN_QUICKKEY] = "QK ｼﾞｯｺｳ",
		[RADIO_GUIDE_TEXT_APRS_RX_VIEW] = "ﾋﾞｭｰ/ﾘｽﾄ",
		[RADIO_GUIDE_TEXT_APRS_MESSAGES] = "1=ｼﾝｷ GRN=ﾍﾝｼﾝ",
		[RADIO_GUIDE_TEXT_APRS_OPTIONS] = "ﾓｰﾄﾞ/ｺﾒﾝﾄ",
		[RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG] = "CH APRS CFG",
		[RADIO_GUIDE_TEXT_APRS_POSITION] = "GPS/ｺﾃｲ",
		[RADIO_GUIDE_TEXT_APRS_REPLIES] = "ﾃﾝﾌﾞﾝ ﾍﾝｼｭｳ",
		[RADIO_GUIDE_TEXT_APRS_QUICKKEY] = "APRS RX QK",
		[RADIO_GUIDE_TEXT_SCOPE_CENTER] = "Chuo: VFO step",
		[RADIO_GUIDE_TEXT_SCOPE_SPAN] = "Sweep haba",
		[RADIO_GUIDE_TEXT_DMR_INPUTS] = "TG/PC ID/contact",
		[RADIO_GUIDE_TEXT_DMR_APPLY] = "ID/contact apply",
		[RADIO_GUIDE_TEXT_DMR_RESTORE] = "Moto no TG ni",
		[RADIO_GUIDE_TEXT_DMR_CC_PATH] = "Menu > DMR CC",
		[RADIO_GUIDE_TEXT_SCOPE_NOISE_FLOOR] = "RSSI floor",
		[RADIO_GUIDE_TEXT_THEME_LONG_RESET] = "Long: reset",
	},
};
/********************************************************************
 *
 * VERY IMPORTANT.
 * This file should not be saved with UTF-8 encoding
 * Use Notepad++ on Windows with ANSI encoding
 * or emacs on Linux with windows-1252-unix encoding
 *
 ********************************************************************/
#endif /* USER_INTERFACE_LANGUAGES_JAPANESE_H_ */
