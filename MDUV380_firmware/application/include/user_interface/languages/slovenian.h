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
 * Translators:
 *
 *
 * Rev:
 */
#ifndef USER_INTERFACE_LANGUAGES_SLOVENIAN_H_
#define USER_INTERFACE_LANGUAGES_SLOVENIAN_H_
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
const stringsTable_t slovenianLanguage =
{
.magicNumber                            = { LANGUAGE_TAG_MAGIC_NUMBER, LANGUAGE_TAG_VERSION },
.LANGUAGE_NAME 			= "Slovenian", // MaxLen: 16
.menu					= "Meni", // MaxLen: 16
.credits				= "Zasluge", // MaxLen: 16
.zone					= "Cona", // MaxLen: 16
.rssi					= "RSSI", // MaxLen: 16
.battery				= "Baterija", // MaxLen: 16
.contacts				= "Kontakti", // MaxLen: 16
.last_heard				= "Zadnji slisan", // MaxLen: 16
.firmware_info			= "Firmware info", // MaxLen: 16
.options				= "Nastavitve", // MaxLen: 16
.display_options		= "Zaslonske nast.", // MaxLen: 16
.sound_options			= "Zvocne nast.", // MaxLen: 16
.channel_details		= "Podrob. kanala", // MaxLen: 16
.language				= "Jezik", // MaxLen: 16
.new_contact			= "Nov kontakt", // MaxLen: 16
.dmr_contacts				= "DMR contacts", // MaxLen: 16
.contact_details		= "Podro. kontakta", // MaxLen: 16
.hotspot_mode			= "Hotspot", // MaxLen: 16
.built					= "Zgrajeno", // MaxLen: 16
.zones					= "Cone", // MaxLen: 16
.keypad				    = "Stevil.", // MaxLen: 12 (with .ptt)
.ptt					= "PTT", // MaxLen: 12 (with .keypad)
.locked					= "Zaklenjeno", // MaxLen: 15
.press_sk2_plus_star	= "Pritisni SK2 + *", // MaxLen: 16
.to_unlock				= "za odklepanje", // MaxLen: 16
.unlocked				= "Odklenjeno", // MaxLen: 15
.power_off				= "Izkljuceno...", // MaxLen: 16
.error					= "NAPAKA", // MaxLen: 8
.rx_only				= "Samo Sprejem", // MaxLen: 14
.out_of_band			= "IZVEN PASU", // MaxLen: 14
.timeout				= "TIMEOUT", // MaxLen: 8
.tg_entry				= "TG vnos", // MaxLen: 15
.pc_entry				= "PC vnos", // MaxLen: 15
.user_dmr_id			= "DMR ID uporab.", // MaxLen: 15
.contact 				= "Kontakt", // MaxLen: 15
.accept_call			= "Vrni klic na", // MaxLen: 16
.private_call			= "Privatni klic", // MaxLen: 16
.squelch				= "Squelch", // MaxLen: 8
.quick_menu 			= "Hitri meni", // MaxLen: 16
.filter				    = "Filter", // MaxLen: 7 (with ':' + settings: .none, "CC", "CC,TS", "CC,TS,TG")
.all_channels			= "Vsi kanali", // MaxLen: 16
.gotoChannel			= "Pojdi na",  // MaxLen: 11 (" 1024")
.scan					= "Isci", // MaxLen: 16
.channelToVfo			= "Kanal --> VFO", // MaxLen: 16
.vfoToChannel			= "VFO --> Kanal", // MaxLen: 16
.vfoToNewChannel		= "VFO --> Nov Kan.", // MaxLen: 16
.group					= "Skupina", // MaxLen: 16 (with .type)
.private				= "Privat", // MaxLen: 16 (with .type)
.all					= "Vsi", // MaxLen: 16 (with .type)
.type					= "Tip", // MaxLen: 16 (with .type)
.timeSlot				= "Timeslot", // MaxLen: 16 (plus ':' and  .none, '1' or '2')
.none					= "Brez", // MaxLen: 16 (with .timeSlot, "Rx CTCSS:" and ""Tx CTCSS:", .filter/.mode/.dmr_beep)
.contact_saved			= "Kontakt shranjen", // MaxLen: 16
.duplicate				= "Podvojeno", // MaxLen: 16
.tg					    = "TG",  // MaxLen: 8
.pc					    = "PC", // MaxLen: 8
.ts					    = "TS", // MaxLen: 8
.mode					= "Nacin",  // MaxLen: 12
.colour_code			= "Barvna Koda", // MaxLen: 16 (with ':' * .n_a)
.n_a					= "N/A",// MaxLen: 16 (with ':' * .colour_code)
.bandwidth				= "Sirina", // MaxLen: 16 (with ':' + .n_a, "25kHz" or "12.5kHz")
.stepFreq				= "Korak", // MaxLen: 7 (with ':' + xx.xxkHz fitted)
.tot					= "TOT", // MaxLen: 16 (with ':' + .off or 15..3825)
.off					= "Izk", // MaxLen: 16 (with ':' + .timeout_beep, .band_limits)
.zone_skip				= "Preskoci cono", // MaxLen: 16 (with ':' + .yes or .no)
.all_skip				= "Preskoci vse", // MaxLen: 16 (with ':' + .yes or .no)
.yes					= "Da", // MaxLen: 16 (with ':' + .zone_skip, .all_skip)
.no					    = "Ne", // MaxLen: 16 (with ':' + .zone_skip, .all_skip)
.tg_list				= "TG Lst", // MaxLen: 16 (with ':' and codeplug group name)
.on					    = "Vkl", // MaxLen: 16 (with ':' + .band_limits)
.timeout_beep			= "Timeout pisk", // MaxLen: 16 (with ':' + .n_a or 5..20 + 's')
.list_full				= "List full",
.dmr_cc_scan			= "CC Skeni.", // MaxLen: 12 (with ':' + settings: .on or .off)
.band_limits			= "Omejitve pasu", // MaxLen: 16 (with ':' + .on or .off)
.beep_volume			= "Glas Piska", // MaxLen: 16 (with ':' + -24..6 + 'dB')
.dmr_mic_gain			= "DMR mic", // MaxLen: 16 (with ':' + -33..12 + 'dB')
.fm_mic_gain			= "FM mic", // MaxLen: 16 (with ':' + 0..31)
.key_long				= "Gumb dolg", // MaxLen: 11 (with ':' + x.xs fitted)
.key_repeat				= "Gumb pono", // MaxLen: 11 (with ':' + x.xs fitted)
.dmr_filter_timeout		= "Cas filtra", // MaxLen: 16 (with ':' + 1..90 + 's')
.brightness				= "Svetlost", // MaxLen: 16 (with ':' + 0..100 + '%')
.brightness_off			= "Min svetlos", // MaxLen: 16 (with ':' + 0..100 + '%')
.contrast				= "Kontrast", // MaxLen: 16 (with ':' + 12..30)
.screen_invert			= "Invertirano", // MaxLen: 16
.screen_normal			= "Normalno", // MaxLen: 16
.backlight_timeout		= "Timeout", // MaxLen: 16 (with ':' + .no to 30s)
.scan_delay				= "Premor iskan", // MaxLen: 16 (with ':' + 1..30 + 's')
.yes___in_uppercase		= "DA", // MaxLen: 8 (choice above green/red buttons)
.no___in_uppercase		= "NE", // MaxLen: 8 (choice above green/red buttons)
.DISMISS				= "PREKLICI", // MaxLen: 8 (choice above green/red buttons)
.scan_mode				= "Nacin iskan", // MaxLen: 16 (with ':' + .hold, .pause or .stop)
.hold					= "Drzi", // MaxLen: 16 (with ':' + .scan_mode)
.pause					= "Pavza", // MaxLen: 16 (with ':' + .scan_mode)
.list_empty				= "Prazen seznam", // MaxLen: 16
.delete_contact_qm		= "Izbrisi kontakt?", // MaxLen: 16
.contact_deleted		= "Kontakt izbrisan", // MaxLen: 16
.contact_used			= "Kontakt uporabl", // MaxLen: 16
.in_tg_list			= "na seznamu TG", // MaxLen: 16
.select_tx				= "Izberi TX", // MaxLen: 16
.edit_contact			= "Popravi kontakt", // MaxLen: 16
.delete_contact			= "Izbrisi kontakt", // MaxLen: 16
.group_call				= "Skupinski klic", // MaxLen: 16
.all_call				= "Vsi klic", // MaxLen: 16
.tone_scan				= "Isci ton", // MaxLen: 16
.low_battery			= "BATERIJA PRAZNA!", // MaxLen: 16
.Auto					= "Avto", // MaxLen 16 (with .mode + ':')
.manual					= "Rocno",  // MaxLen 16 (with .mode + ':')
.ptt_toggle				= "PTT drzi", // MaxLen 16 (with ':' + .on or .off)
.private_call_handling	= "Dovoli PC", // MaxLen 16 (with ':' + .on or .off)
.stop					= "Stop", // Maxlen 16 (with ':' + .scan_mode/.dmr_beep)
.one_line				= "1 vrsta", // MaxLen 16 (with ':' + .contact)
.two_lines				= "2 vrsti", // MaxLen 16 (with ':' + .contact)
.new_channel			= "Nov kanal", // MaxLen: 16, leave room for a space and four channel digits after
.priority_order			= "Zaporedje", // MaxLen 16 (with ':' + 'Cc/DB/TA')
.dmr_beep				= "DMR pisk", // MaxLen 16 (with ':' + .star/.stop/.both/.none)
.start					= "Start", // MaxLen 16 (with ':' + .dmr_beep)
.both					= "Oba", // MaxLen 16 (with ':' + .dmr_beep)
.vox_threshold          = "VOX meja", // MaxLen 16 (with ':' + .off or 1..30)
.vox_tail               = "VOX rep", // MaxLen 16 (with ':' + .n_a or '0.0s')
.audio_prompt			= "Poziv",// Maxlen 16 (with ':' + .silent, .beep or .voice_prompt_level_1)
.silent                 = "Tiho", // Maxlen 16 (with ':' + audio_prompt)
.rx_beep				= "RX beep", // MaxLen 16 (with ':' + .carrier/.talker/.both/.none)
.beep					= "Pisk", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_1	= "Glas", // Maxlen 16 (with ':' + audio_prompt, satellite "mode")
.transmitTalkerAliasTS1	= "TA Tx TS1", // Maxlen 16 (with ':' + .on or .off)
.squelch_VHF			= "VHF Skvelc",// Maxlen 16 (with ':' + XX%)
.squelch_220			= "220 Skvelc",// Maxlen 16 (with ':' + XX%)
.squelch_UHF			= "UHF Skvelc", // Maxlen 16 (with ':' + XX%)
.display_screen_invert = "Barva", // Maxlen 16 (with ':' + .screen_normal or .screen_invert)
.openGD77 				= "OpenGD77",// Do not translate
.talkaround 				= "Talkaround", // Maxlen 16 (with ':' + .on , .off or .n_a)
.APRS 					= "APRS", // Maxlen 16 (with ':' + .transmitTalkerAliasTS1 or transmitTalkerAliasTS2)
.no_keys 				= "No Keys", // Maxlen 16 (with ':' + audio_prompt)
.gitCommit				= "Git commit",
.voice_prompt_level_2	= "Glas L2", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_3	= "Glas L3", // Maxlen 16 (with ':' + audio_prompt)
.dmr_filter				= "DMR filter",// MaxLen: 12 (with ':' + settings: "TG" or "Ct" or "TGL")
.talker					= "Talker",
.dmr_ts_filter			= "TS filter", // MaxLen: 12 (with ':' + settings: .on or .off)
.dtmf_contact_list			= "FM DTMF contacts", // Maxlen: 16
.channel_power				= "Ch Power", //Displayed as "Ch Power:" + .from_master or "Ch Power:"+ power text e.g. "Power:500mW" . Max total length 16
.from_master				= "Master",// Displayed if per-channel power is not enabled  the .channel_power
.set_quickkey				= "Set Quickkey", // MaxLen: 16
.dual_watch				= "Dual Watch", // MaxLen: 16
.info					= "Info", // MaxLen: 16 (with ':' + .off or.ts or .pwr or .both)
.pwr					= "Pwr",
.user_power				= "User Power",
.temperature				= "Temperature", // MaxLen: 16 (with ':' + .celcius or .fahrenheit)
.celcius				= "°C",
.seconds				= "seconds",
.radio_info				= "Radio infos",
.temperature_calibration		= "Temp Cal",
.pin_code				= "Pin Code",
.please_confirm				= "Please confirm", // MaxLen: 15
.vfo_freq_bind_mode			= "Freq. Bind",
.overwrite_qm				= "Overwrite ?", //Maxlen: 14 chars
.eco_level				= "Eco Level",
.buttons				= "Buttons",
.leds					= "LEDs",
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
.transmitTalkerAliasTS2	= "TA Tx TS2", // Maxlen 16 (with ':' + .ta_text, 'APRS' , .both or .off)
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
.reset_configuration			= "Ponastavi konf.", // MaxLen: 16
.quickkeys				= "Hitre tipke", // MaxLen: 16 - Options menu entry listing the SK2+digit quickkey slots
.sstv					= "SSTV", // MaxLen: 16 - Main menu entry: SSTV picture receive
.aprs_rx				= "APRS RX", // MaxLen: 16 - Main menu entry: APRS receive (frames, stations, radar, messages)
.event_log				= "Event log", // MaxLen: 16 - Main menu entry: EMCOM event log
.pace					= "Plan PACE", // MaxLen: 16 - Main menu entry: PACE communication plan
.position				= "Position", // MaxLen: 16 - Main menu entry: MGRS / UTM position
.coverage				= "Coverage", // MaxLen: 16 - Main menu entry: coverage survey
.radio_check			= "Radio check", // MaxLen: 16 - Main menu entry: signal report
.aprs_comment			= "Comment", // MaxLen: 16 (with ':' + text) - APRS options: beacon comment
.aprs_replies			= "Replies", // MaxLen: 16 (with ':' + 2 digits) - APRS options: canned message texts
	.radio_guide = "Radijski vodic",
	.radio_guide_text = {
		[RADIO_GUIDE_TEXT_CHANNEL_TITLE] = "BLJ. KANALA",
		[RADIO_GUIDE_TEXT_VFO_TITLE] = "BLJ. VFO",
		[RADIO_GUIDE_TEXT_QUICKKEYS_TITLE] = "HITRE TIPKE",
		[RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL] = "Prej./nasl. kan",
		[RADIO_GUIDE_TEXT_CHANNEL_VFO] = "Kanal <-> VFO",
		[RADIO_GUIDE_TEXT_TO_VFO] = "V VFO",
		[RADIO_GUIDE_TEXT_APRS_ON_OFF] = "Beacon on/off",
		[RADIO_GUIDE_TEXT_SEND_BEACON] = "Poslji 1 beacon",
		[RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND] = "RX ozadje on/off",
		[RADIO_GUIDE_TEXT_BLACKOUT] = "Zaslon potemni",
		[RADIO_GUIDE_TEXT_SOS_TWICE] = "SOS: pritisni 2x",
		[RADIO_GUIDE_TEXT_DAY_NIGHT] = "Dan/noc tema",
		[RADIO_GUIDE_TEXT_BAND_SCOPE] = "Pasovni obseg",
		[RADIO_GUIDE_TEXT_REVERSE_REPEATER] = "REV: menja RX/TX",
		[RADIO_GUIDE_TEXT_TUNE_FREQUENCY] = "Nastavi freq.",
		[RADIO_GUIDE_TEXT_TO_CHANNEL] = "V kanal",
		[RADIO_GUIDE_TEXT_CHANNEL_NUMBER] = "Vnesi kanal #",
		[RADIO_GUIDE_TEXT_FREQUENCY] = "Vnesi frekv.",
		[RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL] = "Crte/slap",
		[RADIO_GUIDE_TEXT_SCOPE_PEAK] = "Nastavi vrh",
		[RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND] = "Naslednji pas",
		[RADIO_GUIDE_TEXT_SHORTCUT_HELP] = "Pomoc blj.",
		[RADIO_GUIDE_TEXT_PAGE_NAVIGATION] = "Teme",
		[RADIO_GUIDE_TEXT_EXIT] = "Izh.",
		[RADIO_GUIDE_TEXT_APRS_RX_TOGGLE] = "APRS RX vkl/izkl",
		[RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE] = "STRANSKE TIPKE",
		[RADIO_GUIDE_TEXT_GENERAL_MUTE] = "Zvok on/off",
		[RADIO_GUIDE_TEXT_GENERAL_FM_FMN] = "Menjaj FM/FMN",
		[RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE] = "Menjaj TS1/2",
		[RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR] = "Preklic TS",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD] = "Zakleni tipke",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT] = "Zakleni PTT",
		[RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS] = "Odkleni tipke",
		[RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE] = "NACINI & ZAKLEP",
		[RADIO_GUIDE_TEXT_ANNOUNCE_DETAILS] = "Povej podrob.",
		[RADIO_GUIDE_TEXT_DMR_MONITOR] = "Monitor DMR",
		[RADIO_GUIDE_TEXT_CHANNEL_DETAILS] = "Podrob. kanala",
		[RADIO_GUIDE_TEXT_QUICK_MENU] = "Hitri meni",
		[RADIO_GUIDE_TEXT_FM_SQUELCH] = "Nastavi FM SQL",
		[RADIO_GUIDE_TEXT_DMR_TG] = "Nasl. TG/kont.",
		[RADIO_GUIDE_TEXT_PREV_NEXT_ZONE] = "Cona prej/nas.",
		[RADIO_GUIDE_TEXT_CONFIRM_CHANNEL] = "Potrdi kanal",
		[RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY] = "Dopolni frekv.",
		[RADIO_GUIDE_TEXT_SWEEP_RESOLUTION] = "Korak iskanja",
		[RADIO_GUIDE_TEXT_SCOPE_GAIN] = "Nastavi ojac.",
		[RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE] = "SKEN KANALA",
		[RADIO_GUIDE_TEXT_VFO_SCAN_TITLE] = "VFO SKEN",
		[RADIO_GUIDE_TEXT_SCAN_START] = "Skeniraj cono",
		[RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP] = "Nastavi sken",
		[RADIO_GUIDE_TEXT_SCAN_START_RESUME] = "Zazeni / naprej",
		[RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED] = "Korak v premoru",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING] = "Obrni med skenom",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_PAUSED] = "Polna pavza",
		[RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY] = "Stop/Pavza/Hold",
		[RADIO_GUIDE_TEXT_SCAN_OTHER_STOP] = "Druga tipka stop",
		[RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE] = "Ustavi sken",
		[RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT] = "Samo osvetlitev",
		[RADIO_GUIDE_TEXT_SCAN_SK1_DETAILS] = "Info v premoru",
		[RADIO_GUIDE_TEXT_SCAN_SET_LIMITS] = "Meja spod/zgor",
		[RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT] = "Dopolni z 0",
		[RADIO_GUIDE_TEXT_SCAN_STEP_RESUME] = "Korak / nadaljuj",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE] = "Obrni smer",
		[RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP] = "Izhod po stop",
		[RADIO_GUIDE_TEXT_NET_CONTROL] = "Vodenje mreze",
		[RADIO_GUIDE_TEXT_WAYPOINTS] = "Tocke poti",
		[RADIO_GUIDE_TEXT_SKED] = "Urnik",
		[RADIO_GUIDE_TEXT_DECODERS] = "Dekoderji",
		[RADIO_GUIDE_TEXT_DMR_SMS] = "DMR SMS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE] = "DVOJNI NADZOR",
		[RADIO_GUIDE_TEXT_DMR_TITLE] = "DMR",
		[RADIO_GUIDE_TEXT_APRS_TITLE] = "APRS",
		[RADIO_GUIDE_TEXT_GUIDE_MOVE] = "POM.",
		[RADIO_GUIDE_TEXT_GUIDE_OPEN] = "ODPRI",
		[RADIO_GUIDE_TEXT_GUIDE_INDEX] = "KAZALO",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_SELECT] = "Izberi Dual W",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_START] = "Zazeni Dual W",
		[RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT] = "Skupina >1 TG",
		[RADIO_GUIDE_TEXT_APRS_RX_MENU] = "Odpri APRS RX",
		[RADIO_GUIDE_TEXT_DMR_GROUP_HEADER] = "RX SKUPINA",
		[RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER] = "TS / BARVNA KODA",
		[RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE] = "Pasovni obseg",
		[RADIO_GUIDE_TEXT_SELECT_RX_TX] = "UP=RX; DN=TX",
		[RADIO_GUIDE_TEXT_SCOPE_START] = "Zacni sweep",
		[RADIO_GUIDE_TEXT_VFO_AB] = "Izberi VFO A/B",
		[RADIO_GUIDE_TEXT_MODE_TOGGLE] = "Menjaj FM/DMR",
		[RADIO_GUIDE_TEXT_TX_POWER] = "TX moc",
		[RADIO_GUIDE_TEXT_FREQ_STEP_MENU] = "Podatki > korak",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_PTT] = "Stop; PTT znova",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE] = "Izmenjuje A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY] = "Frekv. A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG] = "Nastavi VFO A/B",
		[RADIO_GUIDE_TEXT_SCAN_FREQ_STEP] = "Korak VFO",
		[RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS] = "RX do RX+1MHz",
		[RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS] = "Cona/All Skip",
		[RADIO_GUIDE_TEXT_SCAN_DOWN_PAUSED] = "Ustavi sken",
		[RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT] = "Ponovi glas",
		[RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS] = "Prikazi podatke",
		[RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER] = "Uporabi ID klica",
		[RADIO_GUIDE_TEXT_SIDE_RUN_QUICKKEY] = "Zazeni QK",
		[RADIO_GUIDE_TEXT_APRS_RX_VIEW] = "Pogledi/sezn.",
		[RADIO_GUIDE_TEXT_APRS_MESSAGES] = "1=novo; GRN odg",
		[RADIO_GUIDE_TEXT_APRS_OPTIONS] = "Nacin/komentar",
		[RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG] = "Kanal APRS cfg",
		[RADIO_GUIDE_TEXT_APRS_POSITION] = "GPS/fiksna lok.",
		[RADIO_GUIDE_TEXT_APRS_REPLIES] = "Uredi odgovore",
		[RADIO_GUIDE_TEXT_APRS_QUICKKEY] = "Dodeli APRS RX",
		[RADIO_GUIDE_TEXT_SCOPE_CENTER] = "Sredina: VFO kor",
		[RADIO_GUIDE_TEXT_SCOPE_SPAN] = "Sweep razpon",
		[RADIO_GUIDE_TEXT_DMR_INPUTS] = "TG/PC/kontakt",
		[RADIO_GUIDE_TEXT_DMR_APPLY] = "Nastavi temp. ID",
		[RADIO_GUIDE_TEXT_DMR_RESTORE] = "Vrni prejsnji TG",
		[RADIO_GUIDE_TEXT_DMR_CC_PATH] = "Nastav. > DMR CC",
		[RADIO_GUIDE_TEXT_SCOPE_NOISE_FLOOR] = "RSSI prag",
		[RADIO_GUIDE_TEXT_THEME_LONG_RESET] = "Dolgo: reset",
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
#endif /* USER_INTERFACE_LANGUAGES_SLOVENIAN_H_ */
