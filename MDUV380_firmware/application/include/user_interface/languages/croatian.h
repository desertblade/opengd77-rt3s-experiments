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
 * Translators: 9A3HVZ
 *
 *
 * Rev: 08 Jan 2022
 */
#ifndef USER_INTERFACE_LANGUAGES_CROATIAN_H_
#define USER_INTERFACE_LANGUAGES_CROATIAN_H_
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
const stringsTable_t croatianLanguage =
{
.magicNumber                            = { LANGUAGE_TAG_MAGIC_NUMBER, LANGUAGE_TAG_VERSION },
.LANGUAGE_NAME 				= "Hrvatski", // MaxLen: 16
.menu					= "Meni", // MaxLen: 16
.credits				= "Zasluge", // MaxLen: 16
.zone					= "Grupe", // MaxLen: 16
.rssi					= "Razina signala", // MaxLen: 16
.battery				= "Baterija", // MaxLen: 16
.contacts				= "Kontakti", // MaxLen: 16
.last_heard				= "Zadnje cujni", // MaxLen: 16
.firmware_info				= "Firmware verzija", // MaxLen: 16
.options				= "Opcije", // MaxLen	: 16
.display_options			= "Opcije zaslona", // MaxLen: 16
.sound_options				= "Opcije zvuka", // MaxLen: 16
.channel_details			= "Detalji kanala", // MaxLen: 16
.language				= "Jezik", // MaxLen: 16
.new_contact				= "Novi kontakt", // MaxLen: 16
.dmr_contacts				= "DMR kontakti", // MaxLen: 16
.contact_details			= "Detalji kontakta", // MaxLen: 16
.hotspot_mode				= "Hotspot", // MaxLen: 16
.built					= "Stvoreno", // MaxLen: 16
.zones					= "Grupe", // MaxLen: 16
.keypad					= "Tipkovnica", // MaxLen: 12 (with .ptt)
.ptt					= "PTT", // MaxLen: 12 (with .keypad)
.locked					= "Zakljucano", // MaxLen: 15
.press_sk2_plus_star			= "Pritisni SK2 + *", // MaxLen: 16
.to_unlock				= "Za otkljucati", // MaxLen: 16
.unlocked				= "Otkljucano", // MaxLen: 15
.power_off				= "Iskljuceno", // MaxLen: 16
.error					= "Greska", // MaxLen: 8
.rx_only				= "Samo Rx", // MaxLen: 14
.out_of_band				= "IZVAN BANDA", // MaxLen: 14
.timeout				= "Zauzeto", // MaxLen: 8
.tg_entry				= "TG unos", // MaxLen: 15
.pc_entry				= "PC unos", // MaxLen: 15
.user_dmr_id				= "DMR ID stanice", // MaxLen: 15
.contact 				= "Kontakt", // MaxLen: 15
.accept_call				= "Prihvati poziv", // MaxLen: 16
.private_call				= "Privatni poziv", // MaxLen: 16
.squelch				= "Sum", // MaxLen: 8
.quick_menu 				= "Brzi Meni", // MaxLen: 16
.filter					= "Filteri", // MaxLen: 7 (with ':' + settings: .none, "CC", "CC,TS", "CC,TS,TG")
.all_channels				= "Svi kanali", // MaxLen: 16
.gotoChannel				= "Idi na",  // MaxLen: 11 (" 1024")
.scan					= "Trazi", // MaxLen: 16
.channelToVfo				= "Kanal --> VFO", // MaxLen: 16
.vfoToChannel				= "VFO --> Kanal", // MaxLen: 16
.vfoToNewChannel			= "VFO --> N.kanal", // MaxLen: 16
.group					= "Grupa", // MaxLen: 16 (with .type)
.private				= "Privat", // MaxLen: 16 (with .type)
.all					= "Svi", // MaxLen: 16 (with .type)
.type					= "Tip", // MaxLen: 16 (with .type)
.timeSlot				= "Time slot", // MaxLen: 16 (plus ':' and  .none, '1' or '2')
.none					= "Nista", // MaxLen: 16 (with .timeSlot, "Rx CTCSS:" and ""Tx CTCSS:", .filter/.mode/.dmr_beep)
.contact_saved				= "Kontakt spremi", // MaxLen: 16
.duplicate				= "Duplikat", // MaxLen: 16
.tg					= "TG",  // MaxLen: 8
.pc					= "PC", // MaxLen: 8
.ts					= "TS", // MaxLen: 8
.mode					= "Vrsta",  // MaxLen: 12
.colour_code				= "Color code", // MaxLen: 16 (with ':' * .n_a)
.n_a					= "N/A",// MaxLen: 16 (with ':' * .colour_code)
.bandwidth				= "Sirina", // MaxLen: 16 (with ':' + .n_a, "25kHz" or "12.5kHz")
.stepFreq				= "Korak", // MaxLen: 7 (with ':' + xx.xxkHz fitted)
.tot					= "TOT", // MaxLen: 16 (with ':' + .off or 15..3825)
.off					= "Isk", // MaxLen: 16 (with ':' + .timeout_beep, .band_limits)
.zone_skip				= "Preskoci zonu", // MaxLen: 16 (with ':' + .yes or .no)
.all_skip				= "Preskoci sve", // MaxLen: 16 (with ':' + .yes or .no)
.yes					= "Da", // MaxLen: 16 (with ':' + .zone_skip, .all_skip)
.no					= "Ne", // MaxLen: 16 (with ':' + .zone_skip, .all_skip)
.tg_list				= "TG lista", // MaxLen: 16 (with ':' and codeplug group name)
.on					= "Ukl", // MaxLen: 16 (with ':' + .band_limits)
.timeout_beep				= "Istek zvuka", // MaxLen: 16 (with ':' + .n_a or 5..20 + 's')
.list_full				= "Sva lista",
.dmr_cc_scan				= "CC sken", // MaxLen: 12 (with ':' + settings: .on or .off)
.band_limits				= "Limit band", // MaxLen: 16 (with ':' + .on or .off)
.beep_volume				= "Glasnoca", // MaxLen: 16 (with ':' + -24..6 + 'dB')
.dmr_mic_gain				= "DMR mic", // MaxLen: 16 (with ':' + -33..12 + 'dB')
.fm_mic_gain				= "FM mic", // MaxLen: 16 (with ':' + 0..31)
.key_long				= "Dugo drzi", // MaxLen: 11 (with ':' + x.xs fitted)
.key_repeat				= "Opet drzi", // MaxLen: 11 (with ':' + x.xs fitted)
.dmr_filter_timeout			= "Filter time", // MaxLen: 16 (with ':' + 1..90 + 's')
.brightness				= "Svjetlost", // MaxLen: 16 (with ':' + 0..100 + '%')
.brightness_off				= "Min svjetlo", // MaxLen: 16 (with ':' + 0..100 + '%')
.contrast				= "Kontrast", // MaxLen: 16 (with ':' + 12..30)
.screen_invert				= "Tamni zaslon", // MaxLen: 16
.screen_normal				= "Svijetli zaslon", // MaxLen: 16
.backlight_timeout			= "Trajanje", // MaxLen: 16 (with ':' + .no to 30s)
.scan_delay				= "Odgodi sken", // MaxLen: 16 (with ':' + 1..30 + 's')
.yes___in_uppercase			= "Da", // MaxLen: 8 (choice above green/red buttons)
.no___in_uppercase			= "Ne", // MaxLen: 8 (choice above green/red buttons)
.DISMISS				= "ODBACI", // MaxLen: 8 (choice above green/red buttons)
.scan_mode				= "Za sken", // MaxLen: 16 (with ':' + .hold, .pause or .stop)
.hold					= "Drzi", // MaxLen: 16 (with ':' + .scan_mode)
.pause					= "Pauza", // MaxLen: 16 (with ':' + .scan_mode)
.list_empty				= "Prazna lista", // MaxLen: 16
.delete_contact_qm			= "Obrisi kontakt?", // MaxLen: 16
.contact_deleted			= "Kontakt obrisan", // MaxLen: 16
.contact_used				= "Trazeni kontakt", // MaxLen: 16
.in_tg_list				= "u TG listi", // MaxLen: 16
.select_tx				= "Odaberi TX", // MaxLen: 16
.edit_contact				= "Uredi kontakt", // MaxLen: 16
.delete_contact				= "Obrisi kontakt", // MaxLen: 16
.group_call				= "Grupni poziv", // MaxLen: 16
.all_call				= "Svi pozivi", // MaxLen: 16
.tone_scan				= "Trazi ton", // MaxLen: 16
.low_battery				= "PRAZNA BATERIJA!", // MaxLen: 16
.Auto					= "Automatsko", // MaxLen 16 (with .mode + ':')
.manual					= "Rucno",  // MaxLen 16 (with .mode + ':')
.ptt_toggle				= "Drzi PTT", // MaxLen 16 (with ':' + .on or .off)
.private_call_handling			= "Dozvoli PC", // MaxLen 16 (with ':' + .on or .off)
.stop					= "Stop", // Maxlen 16 (with ':' + .scan_mode/.dmr_beep)
.one_line				= "1 red", // MaxLen 16 (with ':' + .contact)
.two_lines				= "2 red", // MaxLen 16 (with ':' + .contact)
.new_channel				= "Novi kanal", // MaxLen: 16, leave room for a space and four channel digits after
.priority_order				= "Zaporedje", // MaxLen 16 (with ':' + 'Cc/DB/TA')
.dmr_beep				= "DMR zvuk", // MaxLen 16 (with ':' + .star/.stop/.both/.none)
.start					= "Start", // MaxLen 16 (with ':' + .dmr_beep)
.both					= "Oba", // MaxLen 16 (with ':' + .dmr_beep)
.vox_threshold                          = "VOX prag", // MaxLen 16 (with ':' + .off or 1..30)
.vox_tail                               = "VOX rep", // MaxLen 16 (with ':' + .n_a or '0.0s')
.audio_prompt				= "Zvuk",// Maxlen 16 (with ':' + .silent, .beep or .voice_prompt_level_1)
.silent                                 = "Tiho", // Maxlen 16 (with ':' + audio_prompt)
.rx_beep				= "RX beep", // MaxLen 16 (with ':' + .carrier/.talker/.both/.none)
.beep					= "Bip", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_1			= "Glas", // Maxlen 16 (with ':' + audio_prompt, satellite "mode")
.transmitTalkerAliasTS1			= "TA Tx 1", // Maxlen 16 (with ':' + .off .text APRS .both)
.squelch_VHF				= "VHF Sum",// Maxlen 16 (with ':' + XX%)
.squelch_220				= "220 Sum",// Maxlen 16 (with ':' + XX%)
.squelch_UHF				= "UHF Sum", // Maxlen 16 (with ':' + XX%)
.display_screen_invert 		= "Boja", // Maxlen 16 (with ':' + .screen_normal or .screen_invert)
.openGD77 				= "OpenGD77",// Do not translate
.talkaround 				= "Talkaround", // Maxlen 16 (with ':' + .on , .off or .n_a)
.APRS 					= "APRS", // Maxlen 16 (with ':' + .transmitTalkerAliasTS1 or transmitTalkerAliasTS2)
.no_keys 				= "No Keys", // Maxlen 16 (with ':' + audio_prompt)
.gitCommit				= "Git commit",
.voice_prompt_level_2			= "Glas L2", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_3			= "Glas L3", // Maxlen 16 (with ':' + audio_prompt)
.dmr_filter				= "DMR Filter",// MaxLen: 12 (with ':' + settings: "TG" or "Ct" or "TGL")
.talker					= "Talker",
.dmr_ts_filter				= "TS Filter", // MaxLen: 12 (with ':' + settings: .on or .off)
.dtmf_contact_list			= "FM DTMF contacts", // Maxlen: 16
.channel_power				= "Ch Snaga", //Displayed as "Ch Power:" + .from_master or "Ch Power:"+ power text e.g. "Power:500mW" . Max total length 16
.from_master				= "Master",// Displayed if per-channel power is not enabled  the .channel_power
.set_quickkey				= "Brzo postavi", // MaxLen: 16
.dual_watch				= "Dvostruki pogled", // MaxLen: 16
.info					= "Info", // MaxLen: 16 (with ':' + .off or .ts or .pwr or .both)
.pwr					= "Pwr",
.user_power				= "Moja snaga",
.temperature				= "Temperatura", // MaxLen: 16 (with ':' + .celcius or .fahrenheit)
.celcius				= "°C",
.seconds				= "sekunde",
.radio_info				= "O Radiju",
.temperature_calibration		= "Temp Cal",
.pin_code				= "Pin kod",
.please_confirm				= "Molim potvru", // MaxLen: 15
.vfo_freq_bind_mode			= "Frek. veze",
.overwrite_qm				= "Prenjeti ?", //Maxlen: 14 chars
.eco_level				= "Eko Razina",
.buttons				= "Tipke",
.leds					= "LED",
.scan_dwell_time			= "Rok skena",
.battery_calibration			= "Bat. kali",
.low					= "Slabo",
.high					= "Jako",
.dmr_id					= "DMR ID",
.scan_on_boot				= "Sken Pri Pokr",
.dtmf_entry				= "DTMF unos",
.name					= "Ime",
.carrier				= "Carrier",
.zone_empty 				= "Zone empty", // Maxlen: 12 chars.
.time					= "Vrijeme",
.uptime					= "U radu",
.hours					= "Sati",
.minutes				= "Minute",
.satellite				= "Sateliti",
.alarm_time				= "Alarm time",
.location				= "Lokacija",
.date					= "Datum",
.timeZone				= "UTC zona",
.suspend				= "Obustava",
.pass					= "Prosao", // For satellite screen
.elevation				= "El",
.azimuth				= "Az",
.inHHMMSS				= "u",
.predicting				= "Predviden",
.maximum				= "Max",
.satellite_short			= "Sats",
.use_location_short			= "Location", // MaxLen: 16 (with ':' + .yes or .no)
.UTC					= "UTC",
.symbols				= "NSEW", // symbols: N,S,E,W
.not_set				= "NE JOS",
.general_options			= "Sve opcije",
.radio_options				= "Radio opcije",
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
.freq_set_UHF           = "Freq UHF",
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
.reset_configuration			= "Reset postavki", // MaxLen: 16
.quickkeys				= "Brze tipke", // MaxLen: 16 - Options menu entry listing the SK2+digit quickkey slots
.sstv					= "SSTV", // MaxLen: 16 - Main menu entry: SSTV picture receive
.aprs_rx				= "APRS RX", // MaxLen: 16 - Main menu entry: APRS receive (frames, stations, radar, messages)
.event_log				= "Event log", // MaxLen: 16 - Main menu entry: EMCOM event log
.pace					= "Plan PACE", // MaxLen: 16 - Main menu entry: PACE communication plan
.position				= "Position", // MaxLen: 16 - Main menu entry: MGRS / UTM position
.coverage				= "Coverage", // MaxLen: 16 - Main menu entry: coverage survey
.radio_check			= "Radio check", // MaxLen: 16 - Main menu entry: signal report
.aprs_comment			= "Comment", // MaxLen: 16 (with ':' + text) - APRS options: beacon comment
.aprs_replies			= "Replies", // MaxLen: 16 (with ':' + 2 digits) - APRS options: canned message texts
	.radio_guide = "Radio vodic",
	.radio_guide_text = {
		[RADIO_GUIDE_TEXT_CHANNEL_TITLE] = "PRECACI KANAL",
		[RADIO_GUIDE_TEXT_VFO_TITLE] = "PRECACI VFO",
		[RADIO_GUIDE_TEXT_QUICKKEYS_TITLE] = "BRZE TIPKE",
		[RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL] = "Preth./sljed.",
		[RADIO_GUIDE_TEXT_CHANNEL_VFO] = "Kanal <-> VFO",
		[RADIO_GUIDE_TEXT_TO_VFO] = "Na VFO",
		[RADIO_GUIDE_TEXT_APRS_ON_OFF] = "Beacon on/off",
		[RADIO_GUIDE_TEXT_SEND_BEACON] = "Posalji beacon",
		[RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND] = "Pozad. RX on/off",
		[RADIO_GUIDE_TEXT_BLACKOUT] = "Zatamnjenje",
		[RADIO_GUIDE_TEXT_SOS_TWICE] = "SOS: pritisni 2x",
		[RADIO_GUIDE_TEXT_DAY_NIGHT] = "Dan/noc tema",
		[RADIO_GUIDE_TEXT_BAND_SCOPE] = "Band scope",
		[RADIO_GUIDE_TEXT_REVERSE_REPEATER] = "REV: obrni RX/TX",
		[RADIO_GUIDE_TEXT_TUNE_FREQUENCY] = "Podesi frekv.",
		[RADIO_GUIDE_TEXT_TO_CHANNEL] = "Na kanal",
		[RADIO_GUIDE_TEXT_CHANNEL_NUMBER] = "Unos kanala #",
		[RADIO_GUIDE_TEXT_FREQUENCY] = "Unos frekv.",
		[RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL] = "Trake/vodopad",
		[RADIO_GUIDE_TEXT_SCOPE_PEAK] = "Podesi vrh",
		[RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND] = "Sljed. pojas",
		[RADIO_GUIDE_TEXT_SHORTCUT_HELP] = "Pomoc precaca",
		[RADIO_GUIDE_TEXT_PAGE_NAVIGATION] = "Teme",
		[RADIO_GUIDE_TEXT_EXIT] = "Izl.",
		[RADIO_GUIDE_TEXT_APRS_RX_TOGGLE] = "APRS RX uklj/isk",
		[RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE] = "BOCNE TIPKE",
		[RADIO_GUIDE_TEXT_GENERAL_MUTE] = "Zvuk on/off",
		[RADIO_GUIDE_TEXT_GENERAL_FM_FMN] = "FM/FMN promjena",
		[RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE] = "Mijenjaj TS1/2",
		[RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR] = "Otkazi TS",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD] = "Zaklj. tipke",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT] = "PTT blokada",
		[RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS] = "Otklj. tipke",
		[RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE] = "MODI I ZAKLJ.",
		[RADIO_GUIDE_TEXT_ANNOUNCE_DETAILS] = "Govori detalje",
		[RADIO_GUIDE_TEXT_DMR_MONITOR] = "Nadzor DMR",
		[RADIO_GUIDE_TEXT_CHANNEL_DETAILS] = "Detalji kanala",
		[RADIO_GUIDE_TEXT_QUICK_MENU] = "Brzi Meni",
		[RADIO_GUIDE_TEXT_FM_SQUELCH] = "Podesi FM SQL",
		[RADIO_GUIDE_TEXT_DMR_TG] = "TG/kont. slijedi",
		[RADIO_GUIDE_TEXT_PREV_NEXT_ZONE] = "Zona prije/slij.",
		[RADIO_GUIDE_TEXT_CONFIRM_CHANNEL] = "Potvrdi kanal",
		[RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY] = "Potvrdi frekv.",
		[RADIO_GUIDE_TEXT_SWEEP_RESOLUTION] = "Korak sweepa",
		[RADIO_GUIDE_TEXT_SCOPE_GAIN] = "Podesi poj.",
		[RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE] = "SKEN KANALA",
		[RADIO_GUIDE_TEXT_VFO_SCAN_TITLE] = "VFO SKEN",
		[RADIO_GUIDE_TEXT_SCAN_START] = "Skeniraj zonu",
		[RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP] = "Otvori postavke",
		[RADIO_GUIDE_TEXT_SCAN_START_RESUME] = "Start / nastavi",
		[RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED] = "Korak u pauzi",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING] = "Obrni u radu",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_PAUSED] = "Puna pauza",
		[RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY] = "Stop/Pauza/Hold",
		[RADIO_GUIDE_TEXT_SCAN_OTHER_STOP] = "Druga tipka stop",
		[RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE] = "Zaustavi sken",
		[RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT] = "Samo svjetlo",
		[RADIO_GUIDE_TEXT_SCAN_SK1_DETAILS] = "Info u pauzi",
		[RADIO_GUIDE_TEXT_SCAN_SET_LIMITS] = "Postavi min/max",
		[RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT] = "Popuni nulama",
		[RADIO_GUIDE_TEXT_SCAN_STEP_RESUME] = "Korak / nastavi",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE] = "Obrni smjer",
		[RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP] = "Izadji po stop",
		[RADIO_GUIDE_TEXT_NET_CONTROL] = "Mrezna kontrola",
		[RADIO_GUIDE_TEXT_WAYPOINTS] = "Tocke rute",
		[RADIO_GUIDE_TEXT_SKED] = "Raspored",
		[RADIO_GUIDE_TEXT_DECODERS] = "Dekoderi",
		[RADIO_GUIDE_TEXT_DMR_SMS] = "DMR SMS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE] = "DUAL NADZOR",
		[RADIO_GUIDE_TEXT_DMR_TITLE] = "DMR",
		[RADIO_GUIDE_TEXT_APRS_TITLE] = "APRS",
		[RADIO_GUIDE_TEXT_GUIDE_MOVE] = "POMAK",
		[RADIO_GUIDE_TEXT_GUIDE_OPEN] = "OTV.",
		[RADIO_GUIDE_TEXT_GUIDE_INDEX] = "INDEKS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_SELECT] = "Odaberi Dual W",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_START] = "Pokreni Dual W",
		[RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT] = "Grupa s 2+ TG",
		[RADIO_GUIDE_TEXT_APRS_RX_MENU] = "Otvori APRS RX",
		[RADIO_GUIDE_TEXT_DMR_GROUP_HEADER] = "RX GRUPA",
		[RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER] = "TS / KOD BOJE",
		[RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE] = "Band scope",
		[RADIO_GUIDE_TEXT_SELECT_RX_TX] = "UP=RX; DN=TX",
		[RADIO_GUIDE_TEXT_SCOPE_START] = "Pokreni sweep",
		[RADIO_GUIDE_TEXT_VFO_AB] = "Odaberi VFO A/B",
		[RADIO_GUIDE_TEXT_MODE_TOGGLE] = "FM/DMR nacin",
		[RADIO_GUIDE_TEXT_TX_POWER] = "TX snaga +/-",
		[RADIO_GUIDE_TEXT_FREQ_STEP_MENU] = "Detalji > korak",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_PTT] = "Stop; PTT opet",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE] = "Izmjena A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY] = "Frekv. A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG] = "Podesi VFO A/B",
		[RADIO_GUIDE_TEXT_SCAN_FREQ_STEP] = "VFO korak",
		[RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS] = "RX do RX+1MHz",
		[RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS] = "Zona/All Skip",
		[RADIO_GUIDE_TEXT_SCAN_DOWN_PAUSED] = "Stop scan",
		[RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT] = "Ponovi glas",
		[RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS] = "Prikazi detalje",
		[RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER] = "Preuzmi ID",
		[RADIO_GUIDE_TEXT_SIDE_RUN_QUICKKEY] = "Pokreni QK",
		[RADIO_GUIDE_TEXT_APRS_RX_VIEW] = "Pregled/popisi",
		[RADIO_GUIDE_TEXT_APRS_MESSAGES] = "1=nova; GRN odg",
		[RADIO_GUIDE_TEXT_APRS_OPTIONS] = "Nacin/komentar",
		[RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG] = "Kanal APRS cfg",
		[RADIO_GUIDE_TEXT_APRS_POSITION] = "GPS/fiksno",
		[RADIO_GUIDE_TEXT_APRS_REPLIES] = "Uredi predlozak",
		[RADIO_GUIDE_TEXT_APRS_QUICKKEY] = "Dodijeli APRS RX",
		[RADIO_GUIDE_TEXT_SCOPE_CENTER] = "Sredina: VFO kor",
		[RADIO_GUIDE_TEXT_SCOPE_SPAN] = "Sweep raspon",
		[RADIO_GUIDE_TEXT_DMR_INPUTS] = "TG/PC / kontakt",
		[RADIO_GUIDE_TEXT_DMR_APPLY] = "Privr. ID post.",
		[RADIO_GUIDE_TEXT_DMR_RESTORE] = "Vrati stari TG",
		[RADIO_GUIDE_TEXT_DMR_CC_PATH] = "Detalji > DMR CC",
		[RADIO_GUIDE_TEXT_SCOPE_NOISE_FLOOR] = "RSSI prag",
		[RADIO_GUIDE_TEXT_THEME_LONG_RESET] = "Dugo: reset",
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
#endif /* USER_INTERFACE_LANGUAGES_CROATIAN_H_ */
