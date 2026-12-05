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
 * Translators: FEBE
 *2021.10.03
 *
 *
 */
#ifndef USER_INTERFACE_LANGUAGES_HUNGARIAN_H_
#define USER_INTERFACE_LANGUAGES_HUNGARIAN_H_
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
const stringsTable_t hungarianLanguage=
{
.magicNumber                            = { LANGUAGE_TAG_MAGIC_NUMBER, LANGUAGE_TAG_VERSION },
.LANGUAGE_NAME				= "Magyar",
.menu					= "Menü",
.credits				= "Fejlesztõk",
.zone					= "Zóna választás",
.rssi					= "RF jelszint",
.battery				= "Akkumlátor",
.contacts				= "Kapcsolatok",
.last_heard				= "Utolsó hallott",
.firmware_info				= "Firmware-rõl",
.options				= "Beállítások",
.display_options			= "Kijelzõ beáll.",
.sound_options				= "Hangok beáll.",
.channel_details			= "Csatorna beáll.",
.language				= "Nyelvezet",
.new_contact				= "Új kapcsolat",
.dmr_contacts				= "DMR kapcsolatok",
.contact_details			= "Kapcsolat",
.hotspot_mode				= "Hotspot",
.built					= "Összeállítva",
.zones					= "Zónák lista",
.keypad					= "Billenytû",
.ptt					= "PTT",
.locked					= "lezárva",
.press_sk2_plus_star			= "SK2 alsó gomb+*",
.to_unlock				= "feloldás",
.unlocked				= "Feloldva",
.power_off				= "KIKAPCSOLÁS",
.error					= "HIBA !",
.rx_only				= "Csak vétel!",
.out_of_band				= "SÁVON KÍVÜL",
.timeout				= "TX VÉGE",
.tg_entry				= "Belépés TG",
.pc_entry				= "Belépés ID",
.user_dmr_id				= "Saját DMR ID",
.contact				= "Kapcsolat",
.accept_call				= "Fogadja hívást?",
.private_call				= "Privát hívás",
.squelch				= "Zajzár",
.quick_menu				= "Gyorsmenü",
.filter					= "Szûrõ",
.all_channels				= "Összes csat.",
.gotoChannel				= "Ugrás csatorna",
.scan					= "Jel keresés",
.channelToVfo				= "Csatorna -> VFO",
.vfoToChannel				= "VFO -> Csatorna",
.vfoToNewChannel			= "VFO -> Új csat.",
.group					= "csoport",
.private				= "Magán",
.all					= "Mind",
.type					= "Típus",
.timeSlot				= "TS idõrés",
.none					= "Nincs",
.contact_saved				= "Kapcsolat mentve",
.duplicate				= "Van már",
.tg					= "TG",
.pc					= "ID",
.ts					= "TS",
.mode					= "Mód",
.colour_code				= "CC színk.",
.n_a					= "Nincs",
.bandwidth				= "Sávszél.",
.stepFreq				= "Lépés",
.tot					= "TOT adásidõ",
.off					= "Ki",
.zone_skip				= "Zón.kihagy",
.all_skip				= "Mindig kihagy",
.yes					= "Igen",
.no					= "Nem",
.tg_list				= "TG Lst",
.on					= "Be",
.timeout_beep				= "TOT jelzés",
.list_full				= "Teljes lista",
.dmr_cc_scan				= "CC keresés",
.band_limits				= "Sáv limit",
.beep_volume				= "Bip szint",
.dmr_mic_gain				= "DMR mikr.",
.fm_mic_gain				= "FM mikr.",
.key_long				= "Hossz.bill.",
.key_repeat				= "Bill. ism.",
.dmr_filter_timeout			= "Szûrõ késl.",
.brightness				= "Fényerõ",
.brightness_off				= "Min.fényerõ",
.contrast				= "Kontraszt",
.screen_invert				= "Inverz",
.screen_normal				= "Normál",
.backlight_timeout			= "Kijelzõ idõ",
.scan_delay				= "Keres.késl.",
.yes___in_uppercase			= "IGEN",
.no___in_uppercase			= "NEM",
.DISMISS				= "ELUTASÍT",
.scan_mode				= "Keres.mód",
.hold					= "Tart",
.pause					= "Szünet",
.list_empty				= "Üres lista",
.delete_contact_qm			= "Törli kapcs.ot?",
.contact_deleted			= "Kapcs. törölve",
.contact_used				= "Használt kapcs.",
.in_tg_list				= "TG listában",
.select_tx				= "Választ TX",
.edit_contact				= "Kapcsolat szerk.",
.delete_contact				= "Kapcs. törlés",
.group_call				= "Csoport hívás",
.all_call				= "Összes hívás",
.tone_scan				= "TONE ker.",
.low_battery				= "AKKU LEMERÜLT",
.Auto					= "Auto",
.manual					= "Kézi",
.ptt_toggle				= "Maradó PTT",
.private_call_handling			= "PC lehet.",
.stop					= "Stop",
.one_line				= "1 sor",
.two_lines				= "2 sor",
.new_channel				= "Új csatorna",
.priority_order				= "Prior.",
.dmr_beep				= "DMR adás",
.start					= "Start",
.both					= "Mind",
.vox_threshold				= "VOX küszöb",
.vox_tail				= "VOX tartás",
.audio_prompt				= "Segéd",
.silent					= "Nincs",
.rx_beep				= "RX beep", // MaxLen 16 (with ':' + .carrier/.talker/.both/.none)
.beep					= "Bip",
.voice_prompt_level_1			= "Hang",
.transmitTalkerAliasTS1			= "TA továbbít 1",
.squelch_VHF				= "Zajzár VHF",
.squelch_220				= "Zajzár 220",
.squelch_UHF				= "Zajzár UHF",
.display_screen_invert 		= "Pixelek" ,
.openGD77 				= "OpenGD77",
.talkaround 				= "Talkaround", // Maxlen 16 (with ':' + .on , .off or .n_a)
.APRS 					= "APRS", // Maxlen 16 (with ':' + .transmitTalkerAliasTS1 or transmitTalkerAliasTS2)
.no_keys 				= "No Keys", // Maxlen 16 (with ':' + audio_prompt)
.gitCommit				= "Git commit",
.voice_prompt_level_2			= "Hang 2",
.voice_prompt_level_3			= "Hang 3",
.dmr_filter				= "DMR szûrõ",
.talker					= "Talker",
.dmr_ts_filter				= "TS szûrõ",
.dtmf_contact_list			= "DTMF kapcsolatok",
.channel_power				= "Csat.telj",
.from_master				= "Master",
.set_quickkey				= "Gyorsgomb beáll.",
.dual_watch				= "Dual Watch",
.info					= "Inform.",
.pwr					= "Telj.",
.user_power				= "+W- telj.",
.temperature				= "Hõmérséklet",
.celcius				= "°C",
.seconds				= "mp-ek",
.radio_info				= "Rádió infó",
.temperature_calibration		= "Hõm.kal.",
.pin_code				= "PinKód",
.please_confirm				= "Megerõsítés",
.vfo_freq_bind_mode			= "Frekv.másolás",
.overwrite_qm				= "Felülírja?",
.eco_level				= "Takarékosság",
.buttons				= "Gombok",
.leds					= "LED",
.scan_dwell_time			= "Ker.vár.idõ",
.battery_calibration			= "Akku kal.",
.low					= "Alacsony",
.high					= "Magas",
.dmr_id					= "ID DMR",
.scan_on_boot				= "Ker.ind.kor",
.dtmf_entry				= "DTMF küldés",
.name					= "Név",
.carrier				= "Carrier",
.zone_empty 				= "Zone empty", // Maxlen: 12 chars.
.time					= "Id£, mód",
.uptime					= "Üzemidõ",
.hours					= "Órák",
.minutes				= "Percek",
.satellite				= "Mûhold",
.alarm_time				= "Riasztás idõ",
.location				= "Elhelyezkedés",
.date					= "Dátum",
.timeZone				= "Idõzóna",
.suspend				= "Felfüggeszt",
.pass					= "Pass",
.elevation				= "El",
.azimuth				= "Az",
.inHHMMSS				= "in",
.predicting				= "Elõrejelzés",
.maximum				= "Max",
.satellite_short			= "Köv. SAT",
.use_location_short			= "Location", // MaxLen: 16 (with ':' + .yes or .no)
.UTC					= "UTC",
.symbols				= "ÉDKN", 		// symbols: N,S,E,W
.not_set				= "NINCS BEÁLLÍTVA",
.general_options			= "Általános",
.radio_options				= "Rádió beáll.",
.auto_night				= "Auto night", // MaxLen: 16 (with .on or .off)
.dmr_rx_agc				= "DMR Rx AGC",
.speaker_click_suppress			= "Katt.elnyom",
.gps					= "GPS",
.end_only				= "Végén",
.dmr_crc				= "DMR crc",
.eco					= "Takarékos",
.safe_power_on				= "Bizt.BEkapcs.", // MaxLen: 16 (with ':' + .on or .off)
.auto_power_off				= "APO", // MaxLen: 16 (with ':' + __._h or .no)
.apo_with_rf				= "AULE RF-el", // MaxLen: 16 (with ':' + .yes or .no or .n_a)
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
.aprs_turn_angle			= "T. Angle", // MaxLen 16 (with ':' + 5..90 + '<degree>')
.aprs_turn_slope			= "T. Slope", // MaxLen 16 (with ':' + 1..255 + '<degree>/v')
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
.reset_configuration			= "Konfig. reset", // MaxLen: 16
.quickkeys				= "Gyorsgombok", // MaxLen: 16 - Options menu entry listing the SK2+digit quickkey slots
.sstv					= "SSTV", // MaxLen: 16 - Main menu entry: SSTV picture receive
.aprs_rx				= "APRS RX", // MaxLen: 16 - Main menu entry: APRS receive (frames, stations, radar, messages)
.event_log				= "Event log", // MaxLen: 16 - Main menu entry: EMCOM event log
.pace					= "Plan PACE", // MaxLen: 16 - Main menu entry: PACE communication plan
.position				= "Position", // MaxLen: 16 - Main menu entry: MGRS / UTM position
.coverage				= "Coverage", // MaxLen: 16 - Main menu entry: coverage survey
.radio_check			= "Radio check", // MaxLen: 16 - Main menu entry: signal report
.aprs_comment			= "Comment", // MaxLen: 16 (with ':' + text) - APRS options: beacon comment
.aprs_replies			= "Replies", // MaxLen: 16 (with ':' + 2 digits) - APRS options: canned message texts
	.radio_guide = "Radio utmutato",
	.radio_guide_text = {
		[RADIO_GUIDE_TEXT_CHANNEL_TITLE] = "CSATORNA GYORS",
		[RADIO_GUIDE_TEXT_VFO_TITLE] = "VFO GYORS",
		[RADIO_GUIDE_TEXT_QUICKKEYS_TITLE] = "GYORSBILLENTYUK",
		[RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL] = "Elozo/kov. csat",
		[RADIO_GUIDE_TEXT_CHANNEL_VFO] = "Csatorna <-> VFO",
		[RADIO_GUIDE_TEXT_TO_VFO] = "VFO mod",
		[RADIO_GUIDE_TEXT_APRS_ON_OFF] = "Jelado be/ki",
		[RADIO_GUIDE_TEXT_SEND_BEACON] = "Kuldj 1 jelzest",
		[RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND] = "Hatso RX be/ki",
		[RADIO_GUIDE_TEXT_BLACKOUT] = "Kijelzo sotet",
		[RADIO_GUIDE_TEXT_SOS_TWICE] = "SOS: nyomd 2x",
		[RADIO_GUIDE_TEXT_DAY_NIGHT] = "Nappal/ejszaka",
		[RADIO_GUIDE_TEXT_BAND_SCOPE] = "Savterjedelem",
		[RADIO_GUIDE_TEXT_REVERSE_REPEATER] = "REV: RX/TX csere",
		[RADIO_GUIDE_TEXT_TUNE_FREQUENCY] = "Frekv. hangol",
		[RADIO_GUIDE_TEXT_TO_CHANNEL] = "Csatorna mod",
		[RADIO_GUIDE_TEXT_CHANNEL_NUMBER] = "Csat. bevitel",
		[RADIO_GUIDE_TEXT_FREQUENCY] = "Frekv. bevitel",
		[RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL] = "Savok/vizeses",
		[RADIO_GUIDE_TEXT_SCOPE_PEAK] = "Hangolj csucsra",
		[RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND] = "Kovetkezo sav",
		[RADIO_GUIDE_TEXT_SHORTCUT_HELP] = "Gyorsgomb help",
		[RADIO_GUIDE_TEXT_PAGE_NAVIGATION] = "Temak",
		[RADIO_GUIDE_TEXT_EXIT] = "Ki",
		[RADIO_GUIDE_TEXT_APRS_RX_TOGGLE] = "APRS RX be/ki",
		[RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE] = "OLDALGOMBOK",
		[RADIO_GUIDE_TEXT_GENERAL_MUTE] = "Nema on/off",
		[RADIO_GUIDE_TEXT_GENERAL_FM_FMN] = "FM/FMN valtas",
		[RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE] = "TS1/2 valtas",
		[RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR] = "TS visszaallit",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD] = "Billentyu zar",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT] = "PTT zar",
		[RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS] = "Gombok nyitva",
		[RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE] = "MODOK & ZARAK",
		[RADIO_GUIDE_TEXT_ANNOUNCE_DETAILS] = "Adatok bemond.",
		[RADIO_GUIDE_TEXT_DMR_MONITOR] = "DMR figyeles",
		[RADIO_GUIDE_TEXT_CHANNEL_DETAILS] = "Csatorna beáll.",
		[RADIO_GUIDE_TEXT_QUICK_MENU] = "Gyorsmenü",
		[RADIO_GUIDE_TEXT_FM_SQUELCH] = "FM SQL allitas",
		[RADIO_GUIDE_TEXT_DMR_TG] = "Kovetkezo TG",
		[RADIO_GUIDE_TEXT_PREV_NEXT_ZONE] = "Zona elozo/kov.",
		[RADIO_GUIDE_TEXT_CONFIRM_CHANNEL] = "Csatorna OK",
		[RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY] = "Freq. kiegeszit",
		[RADIO_GUIDE_TEXT_SWEEP_RESOLUTION] = "Sweep lepes",
		[RADIO_GUIDE_TEXT_SCOPE_GAIN] = "Erosites allit",
		[RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE] = "CSATORNA SCAN",
		[RADIO_GUIDE_TEXT_VFO_SCAN_TITLE] = "VFO SCAN",
		[RADIO_GUIDE_TEXT_SCAN_START] = "Zona szken.",
		[RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP] = "Scan beallitas",
		[RADIO_GUIDE_TEXT_SCAN_START_RESUME] = "Indit / folytat",
		[RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED] = "Lepes szunetkor",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING] = "Irany vissza",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_PAUSED] = "Teljes szunet",
		[RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY] = "Stop/Pause/Hold",
		[RADIO_GUIDE_TEXT_SCAN_OTHER_STOP] = "Mas gomb leallit",
		[RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE] = "Aktiv scan stop",
		[RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT] = "Csak hatterfeny",
		[RADIO_GUIDE_TEXT_SCAN_SK1_DETAILS] = "Info szunetkor",
		[RADIO_GUIDE_TEXT_SCAN_SET_LIMITS] = "Also/felso hatar",
		[RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT] = "Nulla kiegeszit",
		[RADIO_GUIDE_TEXT_SCAN_STEP_RESUME] = "Lepes / folytat",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE] = "Irany valtas",
		[RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP] = "Kilep stop utan",
		[RADIO_GUIDE_TEXT_NET_CONTROL] = "Halozat vezerles",
		[RADIO_GUIDE_TEXT_WAYPOINTS] = "Utvonalpontok",
		[RADIO_GUIDE_TEXT_SKED] = "Menetrend",
		[RADIO_GUIDE_TEXT_DECODERS] = "Dekoderek",
		[RADIO_GUIDE_TEXT_DMR_SMS] = "DMR SMS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE] = "KETTES FIGYELES",
		[RADIO_GUIDE_TEXT_DMR_TITLE] = "DMR",
		[RADIO_GUIDE_TEXT_APRS_TITLE] = "APRS",
		[RADIO_GUIDE_TEXT_GUIDE_MOVE] = "MOZGAT",
		[RADIO_GUIDE_TEXT_GUIDE_OPEN] = "NYIT",
		[RADIO_GUIDE_TEXT_GUIDE_INDEX] = "TARGY",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_SELECT] = "Valassz Dual W",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_START] = "Indit Dual W",
		[RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT] = "Csoport >1 TG",
		[RADIO_GUIDE_TEXT_APRS_RX_MENU] = "APRS RX megnyit",
		[RADIO_GUIDE_TEXT_DMR_GROUP_HEADER] = "RX CSOPORT",
		[RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER] = "TS / SZINKOD",
		[RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE] = "Savterjedelem",
		[RADIO_GUIDE_TEXT_SELECT_RX_TX] = "UP=RX; DN=TX",
		[RADIO_GUIDE_TEXT_SCOPE_START] = "Indits sweepet",
		[RADIO_GUIDE_TEXT_VFO_AB] = "VFO A/B valaszt",
		[RADIO_GUIDE_TEXT_MODE_TOGGLE] = "FM/DMR mod",
		[RADIO_GUIDE_TEXT_TX_POWER] = "TX teljesitmeny",
		[RADIO_GUIDE_TEXT_FREQ_STEP_MENU] = "Reszletek > lep",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_PTT] = "Stop; PTT ujra",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE] = "A/B valtakozik",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY] = "A/B frekvencia",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG] = "VFO A/B beallit",
		[RADIO_GUIDE_TEXT_SCAN_FREQ_STEP] = "VFO lepes",
		[RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS] = "RX +1MHz-ig",
		[RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS] = "Zona/All Skip",
		[RADIO_GUIDE_TEXT_SCAN_DOWN_PAUSED] = "Stop scan",
		[RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT] = "Hang ismetles",
		[RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS] = "Reszlet mutat",
		[RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER] = "Vevo ID atvesz",
		[RADIO_GUIDE_TEXT_SIDE_RUN_QUICKKEY] = "Kiosztott QK",
		[RADIO_GUIDE_TEXT_APRS_RX_VIEW] = "Nezet/lista",
		[RADIO_GUIDE_TEXT_APRS_MESSAGES] = "1=uj; GRN valasz",
		[RADIO_GUIDE_TEXT_APRS_OPTIONS] = "Mod/komment",
		[RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG] = "Csatorna APRS",
		[RADIO_GUIDE_TEXT_APRS_POSITION] = "GPS/rogzitett",
		[RADIO_GUIDE_TEXT_APRS_REPLIES] = "Valaszsablon",
		[RADIO_GUIDE_TEXT_APRS_QUICKKEY] = "APRS RX kioszt",
		[RADIO_GUIDE_TEXT_SCOPE_CENTER] = "Kozep: VFO lepes",
		[RADIO_GUIDE_TEXT_SCOPE_SPAN] = "Sweep tartom.",
		[RADIO_GUIDE_TEXT_DMR_INPUTS] = "TG/PC / kontakt",
		[RADIO_GUIDE_TEXT_DMR_APPLY] = "Ideigl. ID",
		[RADIO_GUIDE_TEXT_DMR_RESTORE] = "Elozo TG vissza",
		[RADIO_GUIDE_TEXT_DMR_CC_PATH] = "Menu > DMR CC",
		[RADIO_GUIDE_TEXT_SCOPE_NOISE_FLOOR] = "RSSI kuszob",
		[RADIO_GUIDE_TEXT_THEME_LONG_RESET] = "Hosszu: vissza",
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
#endif /* USER_INTERFACE_LANGUAGES_HUNGARIAN_H_ */
