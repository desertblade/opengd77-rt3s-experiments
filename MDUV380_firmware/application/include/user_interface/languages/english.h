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
#ifndef USER_INTERFACE_LANGUAGES_ENGLISH_H_
#define USER_INTERFACE_LANGUAGES_ENGLISH_H_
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
const stringsTable_t englishLanguage =
{
.magicNumber                            = { LANGUAGE_TAG_MAGIC_NUMBER, LANGUAGE_TAG_VERSION },
.LANGUAGE_NAME 				= "English", // MaxLen: 16
.menu					= "Menu", // MaxLen: 16
.credits				= "Credits", // MaxLen: 16
.zone					= "Zone", // MaxLen: 16
.rssi					= "RSSI", // MaxLen: 16
.battery				= "Battery", // MaxLen: 16
.contacts				= "Contacts", // MaxLen: 16
.last_heard				= "Last heard", // MaxLen: 16
.firmware_info				= "Firmware info", // MaxLen: 16
.options				= "Options", // MaxLen: 16
.display_options			= "Display options", // MaxLen: 16
.sound_options				= "Sound options", // MaxLen: 16
.channel_details			= "Channel details", // MaxLen: 16
.language				= "Language", // MaxLen: 16
.new_contact				= "New contact", // MaxLen: 16
.dmr_contacts				= "DMR contacts", // MaxLen: 16
.contact_details			= "Contact Details", // MaxLen: 16
.hotspot_mode				= "Hotspot", // MaxLen: 16
.built					= "Built", // MaxLen: 16
.zones					= "Zones", // MaxLen: 16
.keypad					= "Keypad", // MaxLen: 12 (with .ptt)
.ptt					= "PTT", // MaxLen: 12 (with .keypad, .mode)
.locked					= "Locked", // MaxLen: 15
.press_sk2_plus_star			= "Press SK2 + *", // MaxLen: 16
.to_unlock				= "to unlock", // MaxLen: 16
.unlocked				= "Unlocked", // MaxLen: 15
.power_off				= "Power Off...", // MaxLen: 16
.error					= "ERROR", // MaxLen: 8
.rx_only				= "Rx Only", // MaxLen: 14
.out_of_band				= "OUT OF BAND", // MaxLen: 14
.timeout				= "TIMEOUT", // MaxLen: 8
.tg_entry				= "TG entry", // MaxLen: 15
.pc_entry				= "PC entry", // MaxLen: 15
.user_dmr_id				= "User DMR ID", // MaxLen: 15
.contact 				= "Contact", // MaxLen: 15
.accept_call				= "Return call to", // MaxLen: 16
.private_call				= "Private Call", // MaxLen: 16
.squelch				= "Squelch", // MaxLen: 8
.quick_menu 				= "Quick Menu", // MaxLen: 16
.filter					= "Filter", // MaxLen: 7 (with ':' + settings: .none, "CC", "CC,TS", "CC,TS,TG")
.all_channels				= "All Channels", // MaxLen: 16
.gotoChannel				= "Goto",  // MaxLen: 11 (" 1024")
.scan					= "Scan", // MaxLen: 16
.channelToVfo				= "Channel --> VFO", // MaxLen: 16
.vfoToChannel				= "VFO --> Channel", // MaxLen: 16
.vfoToNewChannel			= "VFO --> New Chan", // MaxLen: 16
.group					= "Group", // MaxLen: 16 (with .type)
.private				= "Private", // MaxLen: 16 (with .type)
.all					= "All", // MaxLen: 16 (with .type)
.type					= "Type", // MaxLen: 16 (with .type)
.timeSlot				= "Timeslot", // MaxLen: 16 (plus ':' and  .none, '1' or '2')
.none					= "None", // MaxLen: 16 (with .timeSlot, "Rx CTCSS:" and ""Tx CTCSS:", .filter/.mode/.dmr_beep)
.contact_saved				= "Contact saved", // MaxLen: 16
.duplicate				= "Duplicate", // MaxLen: 16
.tg					= "TG",  // MaxLen: 8
.pc					= "PC", // MaxLen: 8
.ts					= "TS", // MaxLen: 8
.mode					= "Mode",  // MaxLen: 12
.colour_code				= "Color Code", // MaxLen: 16 (with ':' * .n_a)
.n_a					= "N/A",// MaxLen: 16 (with ':' * .colour_code)
.bandwidth				= "BW", // MaxLen: 16 (with ':' + .n_a, "25kHz" or "12.5kHz")
.stepFreq				= "Step", // MaxLen: 7 (with ':' + xx.xxkHz fitted)
.tot					= "TOT", // MaxLen: 16 (with ':' + .off or 15..3825)
.off					= "Off", // MaxLen: 16 (with ':' + .timeout_beep, .band_limits, aprs_decay)
.zone_skip				= "Zone Skip", // MaxLen: 16 (with ':' + .yes or .no)
.all_skip				= "All Skip", // MaxLen: 16 (with ':' + .yes or .no)
.yes					= "Yes", // MaxLen: 16 (with ':' + .zone_skip, .all_skip)
.no					= "No", // MaxLen: 16 (with ':' + .zone_skip, .all_skip, .aprs_decay)
.tg_list				= "TG Lst", // MaxLen: 16 (with ':' and codeplug group name)
.on					= "On", // MaxLen: 16 (with ':' + .band_limits)
.timeout_beep				= "Timeout beep", // MaxLen: 16 (with ':' + .n_a or 5..20 + 's')
.list_full				= "List full",
.dmr_cc_scan				= "CC Scan", // MaxLen: 12 (with ':' + settings: .on or .off).
.band_limits				= "Band Limits", // MaxLen: 16 (with ':' + .on or .off)
.beep_volume				= "Beep vol", // MaxLen: 16 (with ':' + -24..6 + 'dB')
.dmr_mic_gain				= "DMR mic", // MaxLen: 16 (with ':' + -33..12 + 'dB')
.fm_mic_gain				= "FM mic", // MaxLen: 16 (with ':' + 0..31)
.key_long				= "Key long", // MaxLen: 11 (with ':' + x.xs fitted)
.key_repeat				= "Key rpt", // MaxLen: 11 (with ':' + x.xs fitted)
.dmr_filter_timeout			= "Filter time", // MaxLen: 16 (with ':' + 1..90 + 's')
.brightness				= "Brightness", // MaxLen: 16 (with ':' + 0..100 + '%')
.brightness_off				= "Min bright", // MaxLen: 16 (with ':' + 0..100 + '%')
.contrast				= "Contrast", // MaxLen: 16 (with ':' + 12..30)
.screen_invert				= "Inverted", // MaxLen: 16
.screen_normal				= "Normal", // MaxLen: 16
.backlight_timeout			= "Timeout", // MaxLen: 16 (with ':' + .no to 30s)
.scan_delay				= "Scan delay", // MaxLen: 16 (with ':' + 1..30 + 's')
.yes___in_uppercase			= "YES", // MaxLen: 8 (choice above green/red buttons)
.no___in_uppercase			= "NO", // MaxLen: 8 (choice above green/red buttons)
.DISMISS				= "DISMISS", // MaxLen: 8 (choice above green/red buttons)
.scan_mode				= "Scan mode", // MaxLen: 16 (with ':' + .hold, .pause or .stop)
.hold					= "Hold", // MaxLen: 16 (with ':' + .scan_mode)
.pause					= "Pause", // MaxLen: 16 (with ':' + .scan_mode)
.list_empty				= "List empty", // MaxLen: 16
.delete_contact_qm			= "Delete contact?", // MaxLen: 16
.contact_deleted			= "Contact deleted", // MaxLen: 16
.contact_used				= "Contact used", // MaxLen: 16
.in_tg_list				= "in TG list", // MaxLen: 16
.select_tx				= "Select TX", // MaxLen: 16
.edit_contact				= "Edit Contact", // MaxLen: 16
.delete_contact				= "Delete Contact", // MaxLen: 16
.group_call				= "Group Call", // MaxLen: 16
.all_call				= "All Call", // MaxLen: 16
.tone_scan				= "Tone scan", // MaxLen: 16
.low_battery				= "LOW BATTERY !!!", // MaxLen: 16
.Auto					= "Auto", // MaxLen 16 (with .mode + ':', .mode)
.manual					= "Manual",  // MaxLen 16 (with .mode + ':', .mode)
.ptt_toggle				= "PTT latch", // MaxLen 16 (with ':' + .on or .off)
.private_call_handling			= "Allow PC", // MaxLen 16 (with ':' + .on or .off)
.stop					= "Stop", // Maxlen 16 (with ':' + .scan_mode/.dmr_beep)
.one_line				= "1 line", // MaxLen 16 (with ':' + .contact)
.two_lines				= "2 lines", // MaxLen 16 (with ':' + .contact)
.new_channel				= "New channel", // MaxLen: 16, leave room for a space and four channel digits after
.priority_order				= "Order", // MaxLen 16 (with ':' + 'Cc/DB/TA')
.dmr_beep				= "DMR beep", // MaxLen 16 (with ':' + .star/.stop/.both/.none)
.start					= "Start", // MaxLen 16 (with ':' + .dmr_beep)
.both					= "Both", // MaxLen 16 (with ':' + .dmr_beep)
.vox_threshold                          = "VOX Thres.", // MaxLen 16 (with ':' + .off or 1..30)
.vox_tail                               = "VOX Tail", // MaxLen 16 (with ':' + .n_a or '0.0s')
.audio_prompt				= "Prompt",// Maxlen 16 (with ':' + .silent, .beep or .voice_prompt_level_1)
.silent                                 = "Silent", // Maxlen 16 (with ':' + audio_prompt)
.rx_beep				= "RX beep", // MaxLen 16 (with ':' + .carrier/.talker/.both/.none)
.beep					= "Beep", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_1			= "Voice", // Maxlen 16 (with ':' + audio_prompt, satellite "mode")
.transmitTalkerAliasTS1			= "TA Tx TS1", // Maxlen 16 (with ':' + .on or .off)
.squelch_VHF				= "VHF Squelch",// Maxlen 16 (with ':' + XX%)
.squelch_220				= "220 Squelch",// Maxlen 16 (with ':' + XX%)
.squelch_UHF				= "UHF Squelch", // Maxlen 16 (with ':' + XX%)
.display_screen_invert 			= "Screen", // Maxlen 16 (with ':' + .screen_normal or .screen_invert)
.openGD77 				= "OpenGD77",// Do not translate
.talkaround 				= "Talkaround", // Maxlen 16 (with ':' + .on , .off or .n_a)
.APRS 					= "APRS", // Maxlen 16 (with ':' + .transmitTalkerAliasTS1 or transmitTalkerAliasTS2)
.no_keys 				= "No Keys", // Maxlen 16 (with ':' + audio_prompt)
.gitCommit				= "Git commit",
.voice_prompt_level_2			= "Voice L2", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_3			= "Voice L3", // Maxlen 16 (with ':' + audio_prompt)
.dmr_filter				= "DMR Filter",// MaxLen: 12 (with ':' + settings: "TG" or "Ct" or "TGL")
.talker					= "Talker",
.dmr_ts_filter				= "TS Filter", // MaxLen: 12 (with ':' + settings: .on or .off)
.dtmf_contact_list			= "FM DTMF contacts", // Maxlen: 16
.channel_power				= "Ch Power", //Displayed as "Ch Power:" + .from_master or "Ch Power:"+ power text e.g. "Power:500mW" . Max total length 16
.from_master				= "Master",// Displayed if per-channel power is not enabled  the .channel_power, and also with .location in APRS settings.
.set_quickkey				= "Set Quickkey", // MaxLen: 16
.dual_watch				= "Dual Watch", // MaxLen: 16
.info					= "Info", // MaxLen: 16 (with ':' + .off or .ts or .pwr or .both)
.pwr					= "Pwr",
.user_power				= "User Power",
.temperature				= "Temperature", // MaxLen: 16 (with ':' + .celcius or .fahrenheit)
.celcius				= "°C",
.seconds				= "seconds",
.radio_info				= "Radio info",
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
.freq_set_UHF           = "Freq UHF",
.cal_frequency          = "Freq",
.cal_pwr                = "Power level",
.pwr_set                = "Adjust",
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
.reset_configuration			= "Reset config", // MaxLen: 16 - Options menu entry for formatting the OpenGD77 custom-data flash region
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
	.radio_guide = "Radio guide",
	.radio_guide_text = {
		[RADIO_GUIDE_TEXT_CHANNEL_TITLE] = "CHANNEL KEYS",
		[RADIO_GUIDE_TEXT_VFO_TITLE] = "VFO SHORTCUTS",
		[RADIO_GUIDE_TEXT_QUICKKEYS_TITLE] = "QUICKKEYS",
		[RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL] = "Prev/next ch.",
		[RADIO_GUIDE_TEXT_CHANNEL_VFO] = "Channel <-> VFO",
		[RADIO_GUIDE_TEXT_TO_VFO] = "To VFO",
		[RADIO_GUIDE_TEXT_APRS_ON_OFF] = "Beaconing on/off",
		[RADIO_GUIDE_TEXT_SEND_BEACON] = "Send one beacon",
		[RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND] = "BG RX on/off",
		[RADIO_GUIDE_TEXT_BLACKOUT] = "Blackout",
		[RADIO_GUIDE_TEXT_SOS_TWICE] = "SOS: press twice",
		[RADIO_GUIDE_TEXT_DAY_NIGHT] = "Day/night",
		[RADIO_GUIDE_TEXT_BAND_SCOPE] = "Band scope",
		[RADIO_GUIDE_TEXT_REVERSE_REPEATER] = "REV: swap RX/TX",
		[RADIO_GUIDE_TEXT_TUNE_FREQUENCY] = "Tune freq.",
		[RADIO_GUIDE_TEXT_TO_CHANNEL] = "To channel",
		[RADIO_GUIDE_TEXT_CHANNEL_NUMBER] = "Enter channel #",
		[RADIO_GUIDE_TEXT_FREQUENCY] = "Enter frequency",
		[RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL] = "Bars/waterfall",
		[RADIO_GUIDE_TEXT_SCOPE_PEAK] = "Tune to peak",
		[RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND] = "Next band",
		[RADIO_GUIDE_TEXT_SHORTCUT_HELP] = "Shortcut help",
		[RADIO_GUIDE_TEXT_PAGE_NAVIGATION] = "Topics",
		[RADIO_GUIDE_TEXT_EXIT] = "Exit",
		[RADIO_GUIDE_TEXT_APRS_RX_TOGGLE] = "APRS RX on/off",
		[RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE] = "SIDE KEYS",
		[RADIO_GUIDE_TEXT_GENERAL_MUTE] = "Mute/unmute",
		[RADIO_GUIDE_TEXT_GENERAL_FM_FMN] = "Toggle FM/FMN",
		[RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE] = "Toggle TS1/2",
		[RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR] = "Clear TS ovrd.",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD] = "Lock keypad",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT] = "Toggle PTT lock",
		[RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS] = "Unlock keys",
		[RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE] = "MODES & LOCKS",
		[RADIO_GUIDE_TEXT_ANNOUNCE_DETAILS] = "Speak details",
		[RADIO_GUIDE_TEXT_DMR_MONITOR] = "DMR monitor",
		[RADIO_GUIDE_TEXT_CHANNEL_DETAILS] = "Channel details",
		[RADIO_GUIDE_TEXT_QUICK_MENU] = "Quick Menu",
		[RADIO_GUIDE_TEXT_FM_SQUELCH] = "Adjust FM SQL",
		[RADIO_GUIDE_TEXT_DMR_TG] = "Step TG/contact",
		[RADIO_GUIDE_TEXT_PREV_NEXT_ZONE] = "Prev/next zone",
		[RADIO_GUIDE_TEXT_CONFIRM_CHANNEL] = "Confirm channel",
		[RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY] = "Complete freq.",
		[RADIO_GUIDE_TEXT_SWEEP_RESOLUTION] = "Sweep resolution",
		[RADIO_GUIDE_TEXT_SCOPE_GAIN] = "Adjust gain",
		[RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE] = "CHANNEL SCAN",
		[RADIO_GUIDE_TEXT_VFO_SCAN_TITLE] = "VFO SCAN",
		[RADIO_GUIDE_TEXT_SCAN_START] = "Scan this zone",
		[RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP] = "Enter setup mode",
		[RADIO_GUIDE_TEXT_SCAN_START_RESUME] = "Start / resume",
		[RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED] = "Step if paused",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING] = "Reverse moving",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_PAUSED] = "Full pause only",
		[RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY] = "Stop/Pause/Hold",
		[RADIO_GUIDE_TEXT_SCAN_OTHER_STOP] = "Other key stops",
		[RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE] = "Stop active scan",
		[RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT] = "Backlight only",
		[RADIO_GUIDE_TEXT_SCAN_SK1_DETAILS] = "Details on pause",
		[RADIO_GUIDE_TEXT_SCAN_SET_LIMITS] = "Set low/high",
		[RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT] = "Pad limit zeros",
		[RADIO_GUIDE_TEXT_SCAN_STEP_RESUME] = "Step / resume",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE] = "Reverse dir.",
		[RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP] = "Exit after stop",
		[RADIO_GUIDE_TEXT_NET_CONTROL] = "Net control",
		[RADIO_GUIDE_TEXT_WAYPOINTS] = "Waypoints",
		[RADIO_GUIDE_TEXT_SKED] = "Sked",
		[RADIO_GUIDE_TEXT_DECODERS] = "Decoders",
		[RADIO_GUIDE_TEXT_DMR_SMS] = "DMR SMS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE] = "DUAL WATCH",
		[RADIO_GUIDE_TEXT_DMR_TITLE] = "DMR",
		[RADIO_GUIDE_TEXT_APRS_TITLE] = "APRS",
		[RADIO_GUIDE_TEXT_GUIDE_MOVE] = "MOVE",
		[RADIO_GUIDE_TEXT_GUIDE_OPEN] = "OPEN",
		[RADIO_GUIDE_TEXT_GUIDE_INDEX] = "INDEX",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_SELECT] = "Select Dual W.",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_START] = "Start Dual Watch",
		[RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT] = "Only if group >1",
		[RADIO_GUIDE_TEXT_APRS_RX_MENU] = "Open APRS RX",
		[RADIO_GUIDE_TEXT_DMR_GROUP_HEADER] = "RX GROUP",
		[RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER] = "TS / COLOR CODE",
		[RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE] = "Band scope",
		[RADIO_GUIDE_TEXT_SELECT_RX_TX] = "UP=RX; DN=TX",
		[RADIO_GUIDE_TEXT_SCOPE_START] = "Start sweep",
		[RADIO_GUIDE_TEXT_VFO_AB] = "Switch VFO A/B",
		[RADIO_GUIDE_TEXT_MODE_TOGGLE] = "Switch FM/DMR",
		[RADIO_GUIDE_TEXT_TX_POWER] = "Adjust TX power",
		[RADIO_GUIDE_TEXT_FREQ_STEP_MENU] = "Details > Step",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_PTT] = "Stops; PTT again",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE] = "Alternates A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY] = "A/B frequencies",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG] = "Tune VFO A & B",
		[RADIO_GUIDE_TEXT_SCAN_FREQ_STEP] = "VFO Step Freq",
		[RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS] = "RX to RX+1MHz",
		[RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS] = "Zone/All Skip",
		[RADIO_GUIDE_TEXT_SCAN_DOWN_PAUSED] = "Stop scan",
		[RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT] = "Repeat prompt",
		[RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS] = "Show details",
		[RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER] = "Use caller ID",
		[RADIO_GUIDE_TEXT_SIDE_RUN_QUICKKEY] = "Run assigned QK",
		[RADIO_GUIDE_TEXT_APRS_RX_VIEW] = "Views / entries",
		[RADIO_GUIDE_TEXT_APRS_MESSAGES] = "1=new; GRN reply",
		[RADIO_GUIDE_TEXT_APRS_OPTIONS] = "Mode/comment",
		[RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG] = "Channel APRS cfg",
		[RADIO_GUIDE_TEXT_APRS_POSITION] = "GPS/fixed pos.",
		[RADIO_GUIDE_TEXT_APRS_REPLIES] = "Edit canned text",
		[RADIO_GUIDE_TEXT_APRS_QUICKKEY] = "Assign APRS RX",
		[RADIO_GUIDE_TEXT_SCOPE_CENTER] = "Center: VFO step",
		[RADIO_GUIDE_TEXT_SCOPE_SPAN] = "Sweep span",
		[RADIO_GUIDE_TEXT_DMR_INPUTS] = "TG/PC or contact",
		[RADIO_GUIDE_TEXT_DMR_APPLY] = "Apply temp ID",
		[RADIO_GUIDE_TEXT_DMR_RESTORE] = "Restore prior TG",
		[RADIO_GUIDE_TEXT_DMR_CC_PATH] = "Details > DMR CC",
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
#endif /* USER_INTERFACE_LANGUAGES_ENGLISH_H_ */
