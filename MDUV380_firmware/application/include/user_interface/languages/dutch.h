/* -*- coding: windows-1252-unix; -*- */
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
 * Translator: ON7LDS
 *
 *
 * Rev: 1
 */
#ifndef USER_INTERFACE_LANGUAGES_DUTCH_H_
#define USER_INTERFACE_LANGUAGES_DUTCH_H_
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
const stringsTable_t dutchLanguage =
{
.magicNumber                            = { LANGUAGE_TAG_MAGIC_NUMBER, LANGUAGE_TAG_VERSION },
.LANGUAGE_NAME 				= "Nederlands", // MaxLen: 16
.menu						= "Menu", // MaxLen: 16
.credits					= "Vermeldingen", // MaxLen: 16
.zone						= "Zone", // MaxLen: 16
.rssi						= "Veldsterkte", // MaxLen: 16
.battery					= "Batterij", // MaxLen: 16
.contacts					= "Contacten", // MaxLen: 16
.last_heard					= "Laatst Gehoord", // MaxLen: 16
.firmware_info				= "Firmware Info", // MaxLen: 16
.options					= "Instellingen", // MaxLen: 16
.display_options			= "Scherm Instellen", // MaxLen: 16
.sound_options				= "Geluid Instellen", // MaxLen: 16
.channel_details			= "Kanaal Details", // MaxLen: 16
.language					= "Taal", // MaxLen: 16
.new_contact				= "Nieuw Contact", // MaxLen: 16
.dmr_contacts				= "DMR contacten", // MaxLen: 16
.contact_details			= "Contact Details", // MaxLen: 16
.hotspot_mode				= "Hotspot", // MaxLen: 16
.built						= "Gemaakt", // MaxLen: 16
.zones						= "Zones", // MaxLen: 16
.keypad						= "Toetsenbord", // MaxLen: 12 (with .ptt)
.ptt						= "PTT", // MaxLen: 12 (with .keypad)
.locked						= "Vergrendeld", // MaxLen: 15
.press_sk2_plus_star		= "Druk SK2 + *", // MaxLen: 16
.to_unlock					= "opendoen", // MaxLen: 16
.unlocked					= "Ontgrendeld", // MaxLen: 15
.power_off					= "Uitschakelen ...", // MaxLen: 16
.error						= "FOUT", // MaxLen: 8
.rx_only					= "Alleen Rx", // MaxLen: 14
.out_of_band				= "BUITEN BAND", // MaxLen: 14
.timeout					= "TIME-OUT", // MaxLen: 8
.tg_entry					= "TG Invoeren", // MaxLen: 15
.pc_entry					= "PO Invoeren", // MaxLen: 15
.user_dmr_id				= "DMRID Gebruiker", // MaxLen: 15
.contact 					= "Contact", // MaxLen: 15
.accept_call				= "Oproep Aannemen?", // MaxLen: 16
.private_call				= "Private Oproep", // MaxLen: 16
.squelch					= "Squelch", // MaxLen: 8
.quick_menu 				= "Snelmenu", // MaxLen: 16
.filter						= "Filter", // MaxLen: 7 (with ':' + settings: .none, "CC", "CC,TS", "CC,TS,TG")
.all_channels				= "Alle Kanalen", // MaxLen: 16
.gotoChannel				= "Ga Naar",  // MaxLen: 11 (" 1024")
.scan						= "Scan", // MaxLen: 16
.channelToVfo				= "Kanaal --> VFO", // MaxLen: 16
.vfoToChannel				= "VFO --> Kanaal", // MaxLen: 16
.vfoToNewChannel			= "VFO-->Nieuw Kan.", // MaxLen: 16
.group						= "Groep", // MaxLen: 16 (with .type)
.private					= "Privaat", // MaxLen: 16 (with .type)
.all						= "Alle", // MaxLen: 16 (with .type)
.type						= "Type", // MaxLen: 16 (with .type)
.timeSlot					= "Tijdslot", // MaxLen: 16 (plus ':' and  .none, '1' or '2')
.none						= "Geen", // MaxLen: 16 (with .timeSlot, "Rx CTCSS:" and ""Tx CTCSS:", .filter/.mode/.dmr_beep)
.contact_saved				= "Contact Bewaard", // MaxLen: 16
.duplicate					= "Dubbel", // MaxLen: 16
.tg							= "TG",  // MaxLen: 8
.pc							= "PO", // MaxLen: 8
.ts							= "TS", // MaxLen: 8
.mode						= "Modus",  // MaxLen: 12
.colour_code				= "Kleur Code", // MaxLen: 16 (with ':' * .n_a)
.n_a						= "nvt",// MaxLen: 16 (with ':' * .colour_code or .timeout_beep)
.bandwidth				= "BW", // MaxLen: 16 (with ':' + .n_a, "25kHz" or "12.5kHz")
.stepFreq					= "Stap", // MaxLen: 7 (with ':' + xx.xxkHz fitted)
.tot						= "TOT", // MaxLen: 16 (with ':' + .off or 15..3825)
.off						= "Uit", // MaxLen: 16 (with ':' + .timeout_beep, .band_limits)
.zone_skip					= "Zone Oversl", // MaxLen: 16 (with ':' + .yes or .no)
.all_skip					= "Alles Overs", // MaxLen: 16 (with ':' + .yes or .no)
.yes						= "Ja", // MaxLen: 16 (with ':' + .zone_skip, .all_skip)
.no							= "Neen", // MaxLen: 16 (with ':' + .zone_skip, .all_skip)
.tg_list					= "TG Lst", // MaxLen: 16 (with ':' and codeplug group name)
.on							= "Aan", // MaxLen: 16 (with ':' + .band_limits)
.timeout_beep				= "Timeout Piep", // MaxLen: 16 (with ':' + .n_a or 5..20 + 's')
.list_full				= "List full",
.dmr_cc_scan				= "CC Scan", // MaxLen: 12 (with ':' + settings: .on or .off)
.band_limits				= "Band Lim.", // MaxLen: 16 (with ':' + .on or .off)
.beep_volume				= "Piepvolume", // MaxLen: 16 (with ':' + -24..6 + 'dB')
.dmr_mic_gain				= "DMR Mic", // MaxLen: 16 (with ':' + -33..12 + 'dB')
.fm_mic_gain				= "FM Mic", // MaxLen: 16 (with ':' + 0..31)
.key_long					= "Toets Lang", // MaxLen: 11 (with ':' + x.xs fitted)
.key_repeat					= "Toets Herh", // MaxLen: 11 (with ':' + x.xs fitted)
.dmr_filter_timeout			= "Filter Tijd", // MaxLen: 16 (with ':' + 1..90 + 's')
.brightness					= "Helderheid", // MaxLen: 16 (with ':' + 0..100 + '%')
.brightness_off				= "Min Helderh", // MaxLen: 16 (with ':' + 0..100 + '%')
.contrast					= "Contrast", // MaxLen: 16 (with ':' + 12..30)
.screen_invert				= "Omkeren", // MaxLen: 16
.screen_normal				= "Normaal", // MaxLen: 16
.backlight_timeout			= "Timeout", // MaxLen: 16 (with ':' + .no to 30s)
.scan_delay					= "Scan Vertr.", // MaxLen: 16 (with ':' + 1..30 + 's')
.yes___in_uppercase			= "JA", // MaxLen: 8 (choice above green/red buttons)
.no___in_uppercase			= "NEEN", // MaxLen: 8 (choice above green/red buttons)
.DISMISS					= "AFWIJZEN", // MaxLen: 8 (choice above green/red buttons)
.scan_mode					= "ScanModus", // MaxLen: 16 (with ':' + .hold, .pause or .stop)
.hold						= "Houden", // MaxLen: 16 (with ':' + .scan_mode)
.pause						= "Pauze", // MaxLen: 16 (with ':' + .scan_mode)
.list_empty					= "Lijst Leegmaken", // MaxLen: 16
.delete_contact_qm			= "Wis Contact?", // MaxLen: 16
.contact_deleted			= "Contact Gewist", // MaxLen: 16
.contact_used				= "Contact Gebruikt", // MaxLen: 16
.in_tg_list				= "in TG-lijst", // MaxLen: 16
.select_tx					= "Zet als Tx", // MaxLen: 16
.edit_contact				= "Bewerk Contact", // MaxLen: 16
.delete_contact				= "Wis Contact", // MaxLen: 16
.group_call					= "Groepsoproep", // MaxLen: 16
.all_call					= "Iedereen Roepen", // MaxLen: 16
.tone_scan					= "Toon Scan", // MaxLen: 16
.low_battery				= "BATTERY LEEG!!!", // MaxLen: 16
.Auto						= "Auto", // MaxLen 16 (with .mode + ':')
.manual						= "Manueel",  // MaxLen 16 (with .mode + ':')
.ptt_toggle					= "PTT latch", // MaxLen 16 (with ':' + .on or .off)
.private_call_handling		= "Sta PO toe", // MaxLen 16 (with ':' + .on or .off)
.stop						= "Stop", // Maxlen 16 (with ':' + .scan_mode/.dmr_beep)
.one_line					= "1 lijn", // MaxLen 16 (with ':' + .contact)
.two_lines					= "2 lijnen", // MaxLen 16 (with ':' + .contact)
.new_channel				= "Nw Kanaal", // MaxLen: 16, leave room for a space and four channel digits after
.priority_order				= "Volgord", // MaxLen 16 (with ':' + 'Cc/DB/TA')
.dmr_beep					= "DMR Piep", // MaxLen 16 (with ':' + .star/.stop/.both/.none)
.start						= "Start", // MaxLen 16 (with ':' + .dmr_beep)
.both						= "Beide", // MaxLen 16 (with ':' + .dmr_beep)
.vox_threshold				= "VOX Drempel", // MaxLen 16 (with ':' + .off or 1..30)
.vox_tail 					= "VOX Duur", // MaxLen 16 (with ':' + .n_a or '0.0s')
.audio_prompt				= "Melding ",// Maxlen 16 (with ':' + .silent, .beep or .voice_prompt_level_1)
.silent						= "Stil", // Maxlen 16 (with ':' + audio_prompt)
.rx_beep				= "RX beep", // MaxLen 16 (with ':' + .carrier/.talker/.both/.none)
.beep						= "Piep", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_1		= "Stem", // Maxlen 16 (with ':' + audio_prompt, satellite "mode")
.transmitTalkerAliasTS1		= "TA Zenden 1", // Maxlen 16 (with ':' + .off .text APRS .both)
.squelch_VHF				= "VHF Squelch",// Maxlen 16 (with ':' + XX%)
.squelch_220				= "220 Squelch",// Maxlen 16 (with ':' + XX%)
.squelch_UHF				= "UHF Squelch", // Maxlen 16 (with ':' + XX%)
.display_screen_invert	= "Scherm ", // Maxlen 16 (with ':' + .screen_normal or .screen_invert)
.openGD77 					= "OpenGD77",// Do not translate
.talkaround 				= "Talkaround", // Maxlen 16 (with ':' + .on , .off or .n_a)
.APRS 					= "APRS", // Maxlen 16 (with ':' + .transmitTalkerAliasTS1 or transmitTalkerAliasTS2)
.no_keys 				= "No Keys", // Maxlen 16 (with ':' + audio_prompt)
.gitCommit					= "Git commit",
.voice_prompt_level_2		= "Stem L2", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_3		= "Stem L3", // Maxlen 16 (with ':' + audio_prompt)
.dmr_filter					= "DMR Filter",// MaxLen: 12 (with ':' + settings: "TG" or "Ct" or "TGL")
.talker					= "Talker",
.dmr_ts_filter				= "TS Filter", // MaxLen: 12 (with ':' + settings: .on or .off)
.dtmf_contact_list			= "FM DTMFcontacten", // Maxlen: 16
.channel_power				= "K.Vermogen", //Displayed as "Ch Power:" + .from_master or "Ch Power:"+ power text e.g. "Power:500mW" . Max total length 16
.from_master				= "Master",// Displayed if per-channel power is not enabled  the .channel_power
.set_quickkey				= "Zet Sneltoets", // MaxLen: 16
.dual_watch				= "Dual Watch", // MaxLen: 16
.info					= "Info", // MaxLen: 16 (with ':' + .off or.ts or .pwr or .both)
.pwr					= "Pwr",
.user_power				= "Gebr. Vermogen",
.temperature				= "Temperatuur", // MaxLen: 16 (with ':' + .celcius or .fahrenheit)
.celcius				= "°C",
.seconds				= "seconden",
.radio_info				= "Radio Info",
.temperature_calibration		= "Temp Kal",
.pin_code				= "Pincode",
.please_confirm				= "Bevestig aub", // MaxLen: 15
.vfo_freq_bind_mode			= "Freq. Bind",
.overwrite_qm				= "Overschrijven?", //Maxlen: 14 chars
.eco_level				= "Eco Niveau",
.buttons				= "Knoppen",
.leds					= "leds",
.scan_dwell_time			= "Scan dwell",
.battery_calibration			= "Batt. Cal",
.low					= "Low",
.high					= "High",
.dmr_id					= "DMR ID",
.scan_on_boot				= "Scan On Boot",
.dtmf_entry				= "DTMF entry",
.name					= "Name",
.carrier				= "Carrier",
.zone_empty 				= "Zone empty", // Maxlen: 12 chars.
.time					= "Time",
.uptime					= "Uptime",
.hours					= "Hours",
.minutes				= "Minutes",
.satellite				= "Satellite",
.alarm_time				= "Alarm time",
.location				= "Location",
.date					= "Date",
.timeZone				= "Timezone",
.suspend				= "Suspend",
.pass					= "Pass", // For satellite screen
.elevation				= "El",
.azimuth				= "Az",
.inHHMMSS				= "in",
.predicting				= "Predicting",
.maximum				= "Max",
.satellite_short		= "Sat",
.use_location_short			= "Location", // MaxLen: 16 (with ':' + .yes or .no)
.UTC					= "UTC",
.symbols				= "NSEW", // symbols: N,S,E,W
.not_set				= "NOT SET",
.general_options		= "General options",
.radio_options			= "Radio options",
.auto_night				= "Auto night", // MaxLen: 16 (with .on or .off)
.dmr_rx_agc				= "DMR Rx AGC",
.speaker_click_suppress			= "Click Suppr.",
.gps					= "GPS",
.end_only				= "End only",
.dmr_crc				= "DMR crc",
.eco					= "Eco",
.safe_power_on				= "Safe Pwr-On", // MaxLen: 16 (with ':' + .on or .off)
.auto_power_off				= "APO", // MaxLen: 16 (with ':' + __._h or .no)
.apo_with_rf				= "APO with RF", // MaxLen: 16 (with ':' + .yes or .no or .n_a)
.brightness_night				= "Nite bright", // MaxLen: 16 (with ':' + 0..100 + %)
.freq_set_VHF			= "Freq VHF",
.gps_acquiring			= "Acquiring",
.altitude				= "Alt",
.calibration            = "Calibration",
.freq_set_UHF                = "Freq UHF",
.cal_frequency          = "Freq",
.cal_pwr                = "Power level",
.pwr_set                = "Power Adjust",
.factory_reset          = "Factory Reset",
.rx_tune				= "Rx Tuning",
.transmitTalkerAliasTS2	= "TA Zenden 2", // Maxlen 16 (with ':' + .ta_text, 'APRS' , .both or .off)
.ta_text				= "Text",
.daytime_theme_day			= "Day theme", // MaxLen: 16
.daytime_theme_night			= "Night theme", // MaxLen: 16
.theme_chooser				= "Theme chooser", // Maxlen: 16
.theme_options				= "Theme options",
.theme_fg_default			= "Text Default", // MaxLen: 16 (+ colour rect)
.theme_bg				= "Background", // MaxLen: 16 (+ colour rect)
.theme_fg_decoration			= "Decoration", // MaxLen: 16 (+ colour rect)
.theme_fg_text_input			= "Text input", // MaxLen: 16 (+ colour rect)
.theme_fg_splashscreen			= "Foregr. boot", // MaxLen: 16 (+ colour rect)
.theme_bg_splashscreen			= "Backgr. boot", // MaxLen: 16 (+ colour rect)
.theme_fg_notification			= "Text notif.", // MaxLen: 16 (+ colour rect)
.theme_fg_warning_notification		= "Warning notif.", // MaxLen: 16 (+ colour rect)
.theme_fg_error_notification		= "Error notif", // MaxLen: 16 (+ colour rect)
.theme_bg_notification                  = "Backgr. notif", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_name			= "Menu name", // MaxLen: 16 (+ colour rect)
.theme_bg_menu_name			= "Menu name bkg", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_item			= "Menu item", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_item_selected		= "Menu highlight", // MaxLen: 16 (+ colour rect)
.theme_fg_options_value			= "Option value", // MaxLen: 16 (+ colour rect)
.theme_fg_header_text			= "Header text", // MaxLen: 16 (+ colour rect)
.theme_bg_header_text			= "Header text bkg", // MaxLen: 16 (+ colour rect)
.theme_fg_rssi_bar			= "RSSI bar", // MaxLen: 16 (+ colour rect)
.theme_fg_rssi_bar_s9p			= "RSSI bar S9+", // Maxlen: 16 (+colour rect)
.theme_fg_channel_name			= "Channel name", // MaxLen: 16 (+ colour rect)
.theme_fg_channel_contact		= "Contact", // MaxLen: 16 (+ colour rect)
.theme_fg_channel_contact_info		= "Contact info", // MaxLen: 16 (+ colour rect)
.theme_fg_zone_name			= "Zone name", // MaxLen: 16 (+ colour rect)
.theme_fg_rx_freq			= "RX freq", // MaxLen: 16 (+ colour rect)
.theme_fg_tx_freq			= "TX freq", // MaxLen: 16 (+ colour rect)
.theme_fg_css_sql_values		= "CSS/SQL values", // MaxLen: 16 (+ colour rect)
.theme_fg_tx_counter			= "TX counter", // MaxLen: 16 (+ colour rect)
.theme_fg_polar_drawing			= "Polar", // MaxLen: 16 (+ colour rect)
.theme_fg_satellite_colour		= "Sat. spot", // MaxLen: 16 (+ colour rect)
.theme_fg_gps_number			= "GPS number", // MaxLen: 16 (+ colour rect)
.theme_fg_gps_colour			= "GPS spot", // MaxLen: 16 (+ colour rect)
.theme_fg_bd_colour			= "BeiDou spot", // MaxLen: 16 (+ colour rect)
.theme_colour_picker_red		= "Red", // MaxLen 16 (with ':' + 3 digits value)
.theme_colour_picker_green		= "Green", // MaxLen 16 (with ':' + 3 digits value)
.theme_colour_picker_blue		= "Blue", // MaxLen 16 (with ':' + 3 digits value)
.volume					= "Volume", // MaxLen: 8
.roaming				= "Roaming", // MaxLen 16 (with ':' + .on or .off)
.show_distance				= "Show dist", // MaxLen 16 (with ':' + .on or .off)
.aprs_options				= "APRS options", // MaxLen 16
.aprs_smart				= "Smart", // MaxLen 16 (with ':' + .mode)
.aprs_channel				= "Channel", // MaxLen 16 (with ':' + .location)
.aprs_decay				= "Decay", // MaxLen 16 (with ':' + .on or .off)
.aprs_compress				= "Compress", // MaxLen 16 (with ':' + .on or .off)
.aprs_interval				= "Interval", // MaxLen 16 (with ':' + 0.2..60 + 'min')
.aprs_message_interval			= "Msg Interval", // MaxLen 16 (with ':' + 3..30)
.aprs_slow_rate				= "Slow Rate", // MaxLen 16 (with ':' + 1..100 + 'min')
.aprs_fast_rate				= "Fast Rate", // MaxLen 16 (with ':' + 10..180 + 's')
.aprs_low_speed				= "Low Speed", // MaxLen 16 (with ':' + 2..30 + 'km/h')
.aprs_high_speed			= "Hi Speed", // MaxLen 16 (with ':' + 2..90 + 'km/h')
.aprs_turn_angle			= "T. Angle", // MaxLen 16 (with ':' + 5..90 + '°')
.aprs_turn_slope			= "T. Slope", // MaxLen 16 (with ':' + 1..255 + '°/v')
.aprs_turn_time				= "T. Time", // MaxLen 16 (with ':' + 5..180 + 's')
.auto_lock				= "Auto lock", // MaxLen 16 (with ':' + .off or 0.5..15 (.5 step) + 'min')
.trackball				= "Trackball", // MaxLen 16 (with ':' + .on or .off)
.dmr_force_dmo				= "Force DMO", // MaxLen 16 (with ':' + .n_a or .on or .off)
.tx_inhibit				= "TX Inhibit", // MaxLen 16 (with ':' + .on or .off)
.latitude_short				= "Lat", // MaxLen: 16 (with ':' + latitude value)
.longitude_short			= "Lon", // MaxLen: 16 (with ':' + longitude value)
.text_size				= "Text size",//MaxLen: 16 (with ':' + 1 digit)
.last_talker				= "Last talker", // MaxLen: 16 (with ':' + .off or 2 digits value + 's')
.mute					= "Mute", // MaxLen: 16 (with ':' + .on or .off)
.reset_configuration			= "Reset config.", // MaxLen: 16
.quickkeys				= "Sneltoetsen", // MaxLen: 16 - Options menu entry listing the SK2+digit quickkey slots
.sstv					= "SSTV", // MaxLen: 16 - Main menu entry: SSTV picture receive
.aprs_rx				= "APRS RX", // MaxLen: 16 - Main menu entry: APRS receive (frames, stations, radar, messages)
.event_log				= "Event log", // MaxLen: 16 - Main menu entry: EMCOM event log
.pace					= "Plan PACE", // MaxLen: 16 - Main menu entry: PACE communication plan
.position				= "Position", // MaxLen: 16 - Main menu entry: MGRS / UTM position
.coverage				= "Coverage", // MaxLen: 16 - Main menu entry: coverage survey
.radio_check			= "Radio check", // MaxLen: 16 - Main menu entry: signal report
.aprs_comment			= "Comment", // MaxLen: 16 (with ':' + text) - APRS options: beacon comment
.aprs_replies			= "Replies", // MaxLen: 16 (with ':' + 2 digits) - APRS options: canned message texts
	.radio_guide = "Radiohulp",
	.radio_guide_text = {
		[RADIO_GUIDE_TEXT_CHANNEL_TITLE] = "KANAAL-SNELTST",
		[RADIO_GUIDE_TEXT_VFO_TITLE] = "VFO-SNELTOETS",
		[RADIO_GUIDE_TEXT_QUICKKEYS_TITLE] = "SNELTOETSEN",
		[RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL] = "Vorige/volg. kan",
		[RADIO_GUIDE_TEXT_CHANNEL_VFO] = "Kanaal <-> VFO",
		[RADIO_GUIDE_TEXT_TO_VFO] = "Naar VFO",
		[RADIO_GUIDE_TEXT_APRS_ON_OFF] = "Beacon aan/uit",
		[RADIO_GUIDE_TEXT_SEND_BEACON] = "Stuur 1 beacon",
		[RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND] = "BG RX aan/uit",
		[RADIO_GUIDE_TEXT_BLACKOUT] = "Scherm zwart",
		[RADIO_GUIDE_TEXT_SOS_TWICE] = "SOS: druk 2x",
		[RADIO_GUIDE_TEXT_DAY_NIGHT] = "Dag/nacht thema",
		[RADIO_GUIDE_TEXT_BAND_SCOPE] = "Bandscope",
		[RADIO_GUIDE_TEXT_REVERSE_REPEATER] = "REV: RX/TX ruil",
		[RADIO_GUIDE_TEXT_TUNE_FREQUENCY] = "Frequentie afst.",
		[RADIO_GUIDE_TEXT_TO_CHANNEL] = "Naar kanaal",
		[RADIO_GUIDE_TEXT_CHANNEL_NUMBER] = "Voer kanaal #",
		[RADIO_GUIDE_TEXT_FREQUENCY] = "Voer frequentie",
		[RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL] = "Balken/waterval",
		[RADIO_GUIDE_TEXT_SCOPE_PEAK] = "Piek zoeken",
		[RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND] = "Volgende band",
		[RADIO_GUIDE_TEXT_SHORTCUT_HELP] = "Sneltoets hulp",
		[RADIO_GUIDE_TEXT_PAGE_NAVIGATION] = "Onderwerpen",
		[RADIO_GUIDE_TEXT_EXIT] = "Uit",
		[RADIO_GUIDE_TEXT_APRS_RX_TOGGLE] = "APRS RX aan/uit",
		[RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE] = "ZIJTOETSEN",
		[RADIO_GUIDE_TEXT_GENERAL_MUTE] = "Audio aan/uit",
		[RADIO_GUIDE_TEXT_GENERAL_FM_FMN] = "Wissel FM/FMN",
		[RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE] = "Wissel TS1/2",
		[RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR] = "Wis TS override",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD] = "Toetsen vergr.",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT] = "PTT aan/uit",
		[RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS] = "Toetsen vrij",
		[RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE] = "MODI & SLOTEN",
		[RADIO_GUIDE_TEXT_ANNOUNCE_DETAILS] = "Spreek details",
		[RADIO_GUIDE_TEXT_DMR_MONITOR] = "DMR monitor",
		[RADIO_GUIDE_TEXT_CHANNEL_DETAILS] = "Kanaal Details",
		[RADIO_GUIDE_TEXT_QUICK_MENU] = "Snelmenu",
		[RADIO_GUIDE_TEXT_FM_SQUELCH] = "Instel FM SQL",
		[RADIO_GUIDE_TEXT_DMR_TG] = "Volg. TG/cont.",
		[RADIO_GUIDE_TEXT_PREV_NEXT_ZONE] = "Vor./volg. zone",
		[RADIO_GUIDE_TEXT_CONFIRM_CHANNEL] = "Kanaal bevest.",
		[RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY] = "Vul freq. aan",
		[RADIO_GUIDE_TEXT_SWEEP_RESOLUTION] = "Sweep resolutie",
		[RADIO_GUIDE_TEXT_SCOPE_GAIN] = "Gain instellen",
		[RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE] = "KANAALSCAN",
		[RADIO_GUIDE_TEXT_VFO_SCAN_TITLE] = "VFO SCAN",
		[RADIO_GUIDE_TEXT_SCAN_START] = "Scan deze zone",
		[RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP] = "Open scan setup",
		[RADIO_GUIDE_TEXT_SCAN_START_RESUME] = "Start / hervat",
		[RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED] = "Stap bij pauze",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING] = "Keer bij scan",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_PAUSED] = "Volle pauze",
		[RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY] = "Stop/Pauze/Hold",
		[RADIO_GUIDE_TEXT_SCAN_OTHER_STOP] = "Ander stopt scan",
		[RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE] = "Stop scan actief",
		[RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT] = "Alleen licht",
		[RADIO_GUIDE_TEXT_SCAN_SK1_DETAILS] = "Info bij pauze",
		[RADIO_GUIDE_TEXT_SCAN_SET_LIMITS] = "Stel laag/hoog",
		[RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT] = "Vul nul bij",
		[RADIO_GUIDE_TEXT_SCAN_STEP_RESUME] = "Stap / hervat",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE] = "Richting omk.",
		[RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP] = "Uit na stop",
		[RADIO_GUIDE_TEXT_NET_CONTROL] = "Netcontrole",
		[RADIO_GUIDE_TEXT_WAYPOINTS] = "Routepunten",
		[RADIO_GUIDE_TEXT_SKED] = "Planning",
		[RADIO_GUIDE_TEXT_DECODERS] = "Decoders",
		[RADIO_GUIDE_TEXT_DMR_SMS] = "DMR SMS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE] = "DUAL WATCH",
		[RADIO_GUIDE_TEXT_DMR_TITLE] = "DMR",
		[RADIO_GUIDE_TEXT_APRS_TITLE] = "APRS",
		[RADIO_GUIDE_TEXT_GUIDE_MOVE] = "VERPL.",
		[RADIO_GUIDE_TEXT_GUIDE_OPEN] = "OPEN",
		[RADIO_GUIDE_TEXT_GUIDE_INDEX] = "INDEX",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_SELECT] = "Kies Dual Watch",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_START] = "Start Dual W",
		[RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT] = "Groep >1 TG",
		[RADIO_GUIDE_TEXT_APRS_RX_MENU] = "Open APRS RX",
		[RADIO_GUIDE_TEXT_DMR_GROUP_HEADER] = "RX-GROEP",
		[RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER] = "TS / KLEURCODE",
		[RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE] = "Bandscope",
		[RADIO_GUIDE_TEXT_SELECT_RX_TX] = "UP=RX; DN=TX",
		[RADIO_GUIDE_TEXT_SCOPE_START] = "Start sweep",
		[RADIO_GUIDE_TEXT_VFO_AB] = "Kies VFO A/B",
		[RADIO_GUIDE_TEXT_MODE_TOGGLE] = "Wissel FM/DMR",
		[RADIO_GUIDE_TEXT_TX_POWER] = "TX-vermogen",
		[RADIO_GUIDE_TEXT_FREQ_STEP_MENU] = "Details > stap",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_PTT] = "Stop; PTT weer",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE] = "Wisselt A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY] = "A/B frequenties",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG] = "Stel VFO A/B in",
		[RADIO_GUIDE_TEXT_SCAN_FREQ_STEP] = "VFO stap",
		[RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS] = "RX tot RX+1MHz",
		[RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS] = "Zone/All Skip",
		[RADIO_GUIDE_TEXT_SCAN_DOWN_PAUSED] = "Stop scan",
		[RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT] = "Herhaal prompt",
		[RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS] = "Toon details",
		[RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER] = "Neem beller ID",
		[RADIO_GUIDE_TEXT_SIDE_RUN_QUICKKEY] = "Start QK",
		[RADIO_GUIDE_TEXT_APRS_RX_VIEW] = "Beeld/lijst",
		[RADIO_GUIDE_TEXT_APRS_MESSAGES] = "1=nieuw; GRN rep",
		[RADIO_GUIDE_TEXT_APRS_OPTIONS] = "Modus/comment",
		[RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG] = "Kanaal APRS cfg",
		[RADIO_GUIDE_TEXT_APRS_POSITION] = "GPS/vast pos.",
		[RADIO_GUIDE_TEXT_APRS_REPLIES] = "Bewerk antwoord",
		[RADIO_GUIDE_TEXT_APRS_QUICKKEY] = "Koppel APRS RX",
		[RADIO_GUIDE_TEXT_SCOPE_CENTER] = "Midden: VFO stap",
		[RADIO_GUIDE_TEXT_SCOPE_SPAN] = "Sweep breedte",
		[RADIO_GUIDE_TEXT_DMR_INPUTS] = "TG/PC of contact",
		[RADIO_GUIDE_TEXT_DMR_APPLY] = "Pas temp. ID toe",
		[RADIO_GUIDE_TEXT_DMR_RESTORE] = "Herstel oud TG",
		[RADIO_GUIDE_TEXT_DMR_CC_PATH] = "Details > DMR CC",
		[RADIO_GUIDE_TEXT_SCOPE_NOISE_FLOOR] = "RSSI drempel",
		[RADIO_GUIDE_TEXT_THEME_LONG_RESET] = "Lang: herstel",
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
#endif /* USER_INTERFACE_LANGUAGES_DUTCH_H_ */
