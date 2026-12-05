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
 * Translators: PU4RON
 *
 *
 * Rev: 2
 */
#ifndef USER_INTERFACE_LANGUAGES_PORTUGUESE_BRAZIL_H_
#define USER_INTERFACE_LANGUAGES_PORTUGUESE_BRAZIL_H_
/********************************************************************
 *
 * MUITO IMPORTANTE.
 * Este arquivo não deve ser salvo com a codificação UTF-8
 * Use o Notepad ++ no Windows com codificação ANSI
 * ou emacs no Linux com codificação windows-1252-unix
 *
 ********************************************************************/
#if defined(PLATFORM_GD77) || defined(PLATFORM_GD77S) || defined(PLATFORM_DM1801) || defined(PLATFORM_DM1801A) || defined(PLATFORM_RD5R)
__attribute__((section(".upper_text")))
#endif
const stringsTable_t portuguesBrazilLanguage =
{
.magicNumber                            = { LANGUAGE_TAG_MAGIC_NUMBER, LANGUAGE_TAG_VERSION },
.LANGUAGE_NAME 			= "Portugues BR",
.menu					= "Menu",
.credits				= "Créditos",
.zone					= "Zona",
.rssi					= "RSSI",
.battery				= "Bateria",
.contacts				= "Contatos",
.last_heard				= "Último escutado",
.firmware_info			= "Firmware",
.options				= "Opções",
.display_options		= "Opções display",
.sound_options			= "Opções de áudio",
.channel_details		= "Detalhes Canal",
.language				= "Idioma",
.new_contact			= "Novo contato",
.dmr_contacts			= "DMR Contatos", // MaxLen: 16
.contact_details		= "Detalhes contato",
.hotspot_mode			= "Hotspot",
.built					= "Built",
.zones					= "Zonas",
.keypad					= "Teclado",
.ptt 					= "PTT",
.locked 				= "Bloqueado",
.press_sk2_plus_star	= "Aperte SK2 + *",
.to_unlock				= "Desbloquear",
.unlocked				= "Desbloqueado",
.power_off				= "Desligando...",
.error					= "ERRO",
.rx_only				= "Apenas Rx",
.out_of_band			= "FORA DE BANDA",
.timeout				= "TIMEOUT",
.tg_entry				= "Inserir TG",
.pc_entry				= "Inserir CP",
.user_dmr_id			= "DMR ID usuário",
.contact 				= "Contato",
.accept_call			= "Aceitar chamada?",
.private_call			= "Chamada privada",
.squelch				= "Squelch",
.quick_menu 			= "Menu rápido",
.filter					= "Filtro",
.all_channels			= "Lista canais",
.gotoChannel			= "Ir para",
.scan					= "Escanear",
.channelToVfo			= "Canal -> VFO",
.vfoToChannel			= "VFO -> Canal",
.vfoToNewChannel		= "VFO -> NovoCanal",
.group					= "Grupo",
.private				= "Privado",
.all					= "Todos",
.type					= "Tipo",
.timeSlot				= "TimeSlot",
.none					= "Nenhum",
.contact_saved			= "Contato gravado",
.duplicate				= "Duplicado",
.tg						= "TG",
.pc						= "CP",
.ts						= "TS",
.mode					= "Modo",
.colour_code			= "Código cor",
.n_a					= "N/A",
.bandwidth				= "BW", // MaxLen: 16 (with ':' + .n_a, "25kHz" or "12.5kHz")
.stepFreq				= "Step",
.tot					= "TOT",
.off					= "Off",
.zone_skip				= "Saltar Zona",
.all_skip				= "Saltar Todos",
.yes					= "Sim",
.no						= "Não",
.tg_list				= "TG Lst",
.on						= "On",
.timeout_beep			= "TOT Sons",
.list_full				= "List full",
.dmr_cc_scan			= "CC Scan", // MaxLen: 12 (with ':' + settings: .on or .off)
.band_limits			= "Limite banda",
.beep_volume			= "Volume bip",
.dmr_mic_gain			= "Gan MIC DMR",
.fm_mic_gain			= "Gan MIC FM",
.key_long				= "Key long",
.key_repeat				= "Key rpt",
.dmr_filter_timeout		= "Filtro Tempo",
.brightness				= "Brilho",
.brightness_off			= "Min brilho",
.contrast				= "Contraste",
.screen_invert			= "Invertido",
.screen_normal			= "Normal",
.backlight_timeout		= "Timeout",
.scan_delay				= "Tempo Scan",
.yes___in_uppercase		= "SIM",
.no___in_uppercase		= "NÃO",
.DISMISS				= "RECUSAR",
.scan_mode				= "Modo Scan",
.hold					= "Reter",
.pause					= "Pausa",
.list_empty				= "Lista vazia",
.delete_contact_qm		= "Apagar contato?",
.contact_deleted		= "Contato apagado",
.contact_used			= "Contato usado",
.in_tg_list			= "na lista TG",
.select_tx				= "Selecione TX",
.edit_contact			= "Editar contato",
.delete_contact			= "Apagar contato",
.group_call				= "Chamada grupo",
.all_call				= "Todas chamadas",
.tone_scan				= "Tone scan",
.low_battery			= "BATERIA FRACA!",
.Auto					= "Auto",
.manual					= "Manual",
.ptt_toggle				= "PTT Fixo",
.private_call_handling	= "Filtro CP",
.stop					= "Parar",
.one_line				= "1 linha",
.two_lines				= "2 linhas",
.new_channel			= "Novo canal",
.priority_order			= "Ordem",
.dmr_beep				= "DMR beep",
.start					= "Inicio",
.both					= "Ambos",
.vox_threshold          = "VOX Gan.",
.vox_tail               = "VOX Ret.",
.audio_prompt			= "Prompt", // Maxlen 16 (with ':' + .silent, .beep or .voice_prompt_level_1)
.silent                 = "Silencioso", // Maxlen 16 (with ':' + audio_prompt)
.rx_beep				= "RX beep", // MaxLen 16 (with ':' + .carrier/.talker/.both/.none)
.beep					= "Beep", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_1	= "Voz", // Maxlen 16 (with ':' + audio_prompt, satellite "mode")
.transmitTalkerAliasTS1	= "TA Tx TS1", // Maxlen 16 (with ':' + .on or .off)
.squelch_VHF			= "VHF Squelch", // Maxlen 16 (with ':' + XX%)
.squelch_220			= "220 Squelch", // Maxlen 16 (with ':' + XX%)
.squelch_UHF			= "UHF Squelch", // Maxlen 16 (with ':' + XX%)
.display_screen_invert = "Cor display" , // Maxlen 16 (with ':' + .screen_normal or .screen_invert)
.openGD77 				= "OpenGD77", // Do not translate
.talkaround 				= "Talkaround", // Maxlen 16 (with ':' + .on , .off or .n_a)
.APRS 					= "APRS", // Maxlen 16 (with ':' + .transmitTalkerAliasTS1 or transmitTalkerAliasTS2)
.no_keys 				= "No Keys", // Maxlen 16 (with ':' + audio_prompt)
.gitCommit				= "Git commit",
.voice_prompt_level_2	= "Voz L2", // Maxlen 16 (with ':' + audio_prompt)
.voice_prompt_level_3	= "Voz L3", // Maxlen 16 (with ':' + audio_prompt)
.dmr_filter				= "Filtro DMR", // MaxLen: 12 (with ':' + settings: "TG" or "Ct" or "TGL")
.talker					= "Talker",
.dmr_ts_filter			= "Filtro TS", // MaxLen: 12 (with ':' + settings: .on or .off)
.dtmf_contact_list	    = "FM DTMF Contatos", // Maxlen: 16
.channel_power		    = "Pot. Canal", // Displayed as "Ch Power:" + .from_master or "Ch Power:"+ power text e.g. "Power:500mW" . Max total length 16
.from_master			= "Master", // Displayed if per-channel power is not enabled  the .channel_power
.set_quickkey			= "Tecla rápida", // MaxLen: 16
.dual_watch				= "Duplo canal", // MaxLen: 16
.info					= "Info", // MaxLen: 16 (with ':' + .off or.ts or .pwr or .both)
.pwr					= "Ligado",
.user_power				= "Potencia usuario",
.temperature			= "Temperatura", // MaxLen: 16 (with ':' + .celcius or .fahrenheit)
.celcius				= "°C",
.seconds				= "segundos",
.radio_info				= "Info Radio",
.temperature_calibration = "Cal Temperatura",
.pin_code				= "senha",
.please_confirm			= "Confirmar", // MaxLen: 15
.vfo_freq_bind_mode		= "Freq. Bind",
.overwrite_qm			= "Substituir", // Maxlen: 14 chars
.eco_level				= "Nivel Eco",
.buttons				= "Botões",
.leds					= "LEDs",
.scan_dwell_time		= "Scan dwell",
.battery_calibration	= "Calib Bateria",
.low					= "Baixa",
.high					= "Alta",
.dmr_id					= "DMR ID",
.scan_on_boot			= "Inicio scan",
.dtmf_entry				= "DTMF entry",
.name					= "Nome",
.carrier				= "Carrier",
.zone_empty 				= "Zona vazia", // Maxlen: 12 chars.
.time					= "Hora",
.uptime					= "Uptime",
.hours					= "Hora",
.minutes				= "Minutos",
.satellite				= "Satelite",
.alarm_time				= "Hora Alarm",
.location				= "Location",
.date					= "Data",
.timeZone				= "Timezone",
.suspend				= "Suspend",
.pass					= "Senha", // For satellite screen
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
.general_options		= "Opções Gerais",
.radio_options			= "Opções do Radio",
.auto_night				= "Auto noite", // MaxLen: 16 (with .on or .off)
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
.gps_acquiring			= "Recebendo",
.altitude				= "Alt",
.calibration            = "Calibração",
.freq_set_UHF                = "Freq UHF",
.cal_frequency          = "Freq",
.cal_pwr                = "Nivel Potencia",
.pwr_set                = "Ajuste Potencia",
.factory_reset          = "Reset Fabrica",
.rx_tune				= "Sintonia RX",
.transmitTalkerAliasTS2	= "TA Tx TS2", // Maxlen 16 (with ':' + .ta_text, 'APRS' , .both or .off)
.ta_text				= "Text",
.daytime_theme_day			= "Tema Dia", // MaxLen: 16
.daytime_theme_night			= "Tema Noite", // MaxLen: 16
.theme_chooser				= "Seletor Tema", // Maxlen: 16
.theme_options				= "Opções Tema",
.theme_fg_default			= "Texto Padrão", // MaxLen: 16 (+ colour rect)
.theme_bg				= "Fundo Tela", // MaxLen: 16 (+ colour rect)
.theme_fg_decoration			= "Decorativo", // MaxLen: 16 (+ colour rect)
.theme_fg_text_input			= "Texto entrada", // MaxLen: 16 (+ colour rect)
.theme_fg_splashscreen			= "Foregr. boot", // MaxLen: 16 (+ colour rect)
.theme_bg_splashscreen			= "Boot Fundo", // MaxLen: 16 (+ colour rect)
.theme_fg_notification			= "Text notif.", // MaxLen: 16 (+ colour rect)
.theme_fg_warning_notification		= "Aviso notif.", // MaxLen: 16 (+ colour rect)
.theme_fg_error_notification		= "Notif Erro", // MaxLen: 16 (+ colour rect)
.theme_bg_notification                  = "Notif.Fundo", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_name			= "Menu nome", // MaxLen: 16 (+ colour rect)
.theme_bg_menu_name			= "Menu Nome Fund", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_item			= "Menu item", // MaxLen: 16 (+ colour rect)
.theme_fg_menu_item_selected		= "Menu destaque", // MaxLen: 16 (+ colour rect)
.theme_fg_options_value			= "Opções valor", // MaxLen: 16 (+ colour rect)
.theme_fg_header_text			= "Text Cabeç", // MaxLen: 16 (+ colour rect)
.theme_bg_header_text			= "Text cabeç fund", // MaxLen: 16 (+ colour rect)
.theme_fg_rssi_bar			= "RSSI bar", // MaxLen: 16 (+ colour rect)
.theme_fg_rssi_bar_s9p			= "RSSI bar S9+", // MaxLen: 16 (+colour rect)
.theme_fg_channel_name			= "Nome Canal", // MaxLen: 16 (+ colour rect)
.theme_fg_channel_contact		= "Contato", // MaxLen: 16 (+ colour rect)
.theme_fg_channel_contact_info		= "Info Contato", // MaxLen: 16 (+ colour rect)
.theme_fg_zone_name			= "Nome Zona", // MaxLen: 16 (+ colour rect)
.theme_fg_rx_freq			= "Freq RX", // MaxLen: 16 (+ colour rect)
.theme_fg_tx_freq			= "Freq TX", // MaxLen: 16 (+ colour rect)
.theme_fg_css_sql_values		= "CSS/SQL valor", // MaxLen: 16 (+ colour rect)
.theme_fg_tx_counter			= "TX contador", // MaxLen: 16 (+ colour rect)
.theme_fg_polar_drawing			= "Polar", // MaxLen: 16 (+ colour rect)
.theme_fg_satellite_colour		= "Sat. spot", // MaxLen: 16 (+ colour rect)
.theme_fg_gps_number			= "GPS number", // MaxLen: 16 (+ colour rect)
.theme_fg_gps_colour			= "GPS spot", // MaxLen: 16 (+ colour rect)
.theme_fg_bd_colour			= "BeiDou spot", // MaxLen: 16 (+ colour rect)
.theme_colour_picker_red		= "Verm", // MaxLen 16 (with ':' + 3 digits value)
.theme_colour_picker_green		= "Verd", // MaxLen 16 (with ':' + 3 digits value)
.theme_colour_picker_blue		= "Azul", // MaxLen 16 (with ':' + 3 digits value)
.volume					= "Volume", // MaxLen: 8
.roaming				= "Roaming", // MaxLen 16 (with ':' + .on or .off)
.show_distance				= "Mostra dist", // MaxLen 16 (with ':' + .on or .off)
.aprs_options				= "APRS opções", // MaxLen 16
.aprs_smart				= "Smart", // MaxLen 16 (with ':' + .mode)
.aprs_channel				= "Canal", // MaxLen 16 (with ':' + .location)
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
.trackball                             = "Trackball", // MaxLen 16 (with ':' + .on or .off)
.dmr_force_dmo				= "Force DMO", // MaxLen 16 (with ':' + .n_a or .on or .off)
.tx_inhibit				= "TX Inhibit", // MaxLen 16 (with ':' + .on or .off)
.latitude_short				= "Lat", // MaxLen: 16 (with ':' + latitude value)
.longitude_short			= "Lon", // MaxLen: 16 (with ':' + longitude value)
.text_size				= "Text size",//MaxLen: 16 (with ':' + 1 digit)
.last_talker				= "Last talker", // MaxLen: 16 (with ':' + .off or 2 digits value + 's')
.mute					= "Mute", // MaxLen: 16 (with ':' + .on or .off)
.reset_configuration			= "Resetar config.", // MaxLen: 16
.quickkeys				= "Teclas rapidas", // MaxLen: 16 - Options menu entry listing the SK2+digit quickkey slots
.sstv					= "SSTV", // MaxLen: 16 - Main menu entry: SSTV picture receive
.aprs_rx				= "APRS RX", // MaxLen: 16 - Main menu entry: APRS receive (frames, stations, radar, messages)
.event_log				= "Event log", // MaxLen: 16 - Main menu entry: EMCOM event log
.pace					= "Plan PACE", // MaxLen: 16 - Main menu entry: PACE communication plan
.position				= "Position", // MaxLen: 16 - Main menu entry: MGRS / UTM position
.coverage				= "Coverage", // MaxLen: 16 - Main menu entry: coverage survey
.radio_check			= "Radio check", // MaxLen: 16 - Main menu entry: signal report
.aprs_comment			= "Comment", // MaxLen: 16 (with ':' + text) - APRS options: beacon comment
.aprs_replies			= "Replies", // MaxLen: 16 (with ':' + 2 digits) - APRS options: canned message texts
	.radio_guide = "Guia do radio",
	.radio_guide_text = {
		[RADIO_GUIDE_TEXT_CHANNEL_TITLE] = "ATALHOS CANAL",
		[RADIO_GUIDE_TEXT_VFO_TITLE] = "ATALHOS VFO",
		[RADIO_GUIDE_TEXT_QUICKKEYS_TITLE] = "TECLAS RAPIDAS",
		[RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL] = "Ant./prox. canal",
		[RADIO_GUIDE_TEXT_CHANNEL_VFO] = "Canal <-> VFO",
		[RADIO_GUIDE_TEXT_TO_VFO] = "Para VFO",
		[RADIO_GUIDE_TEXT_APRS_ON_OFF] = "Beacon on/off",
		[RADIO_GUIDE_TEXT_SEND_BEACON] = "Envie 1 beacon",
		[RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND] = "RX fundo on/off",
		[RADIO_GUIDE_TEXT_BLACKOUT] = "Tela apagada",
		[RADIO_GUIDE_TEXT_SOS_TWICE] = "SOS: aperte 2x",
		[RADIO_GUIDE_TEXT_DAY_NIGHT] = "Tema dia/noite",
		[RADIO_GUIDE_TEXT_BAND_SCOPE] = "Escopo de banda",
		[RADIO_GUIDE_TEXT_REVERSE_REPEATER] = "REV: troca RX/TX",
		[RADIO_GUIDE_TEXT_TUNE_FREQUENCY] = "Sintonizar freq",
		[RADIO_GUIDE_TEXT_TO_CHANNEL] = "Para canal",
		[RADIO_GUIDE_TEXT_CHANNEL_NUMBER] = "Digitar canal #",
		[RADIO_GUIDE_TEXT_FREQUENCY] = "Digitar freq.",
		[RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL] = "Barras/cascata",
		[RADIO_GUIDE_TEXT_SCOPE_PEAK] = "Sintonizar pico",
		[RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND] = "Proxima banda",
		[RADIO_GUIDE_TEXT_SHORTCUT_HELP] = "Ajuda atalhos",
		[RADIO_GUIDE_TEXT_PAGE_NAVIGATION] = "Topicos",
		[RADIO_GUIDE_TEXT_EXIT] = "Sair",
		[RADIO_GUIDE_TEXT_APRS_RX_TOGGLE] = "APRS RX lig/des",
		[RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE] = "TECLAS LATERAIS",
		[RADIO_GUIDE_TEXT_GENERAL_MUTE] = "Som on/off",
		[RADIO_GUIDE_TEXT_GENERAL_FM_FMN] = "Troca FM/FMN",
		[RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE] = "Troca TS1/2",
		[RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR] = "Limpar TS",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD] = "Travar teclado",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT] = "Bloquear PTT",
		[RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS] = "Desbloquear",
		[RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE] = "MODOS E TRAVAS",
		[RADIO_GUIDE_TEXT_ANNOUNCE_DETAILS] = "Falar detalhes",
		[RADIO_GUIDE_TEXT_DMR_MONITOR] = "Monitor DMR",
		[RADIO_GUIDE_TEXT_CHANNEL_DETAILS] = "Detalhes Canal",
		[RADIO_GUIDE_TEXT_QUICK_MENU] = "Menu rápido",
		[RADIO_GUIDE_TEXT_FM_SQUELCH] = "Ajustar SQL FM",
		[RADIO_GUIDE_TEXT_DMR_TG] = "Prox. TG/contato",
		[RADIO_GUIDE_TEXT_PREV_NEXT_ZONE] = "Zona ant./prox.",
		[RADIO_GUIDE_TEXT_CONFIRM_CHANNEL] = "Confirmar canal",
		[RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY] = "Completar freq.",
		[RADIO_GUIDE_TEXT_SWEEP_RESOLUTION] = "Passo varredura",
		[RADIO_GUIDE_TEXT_SCOPE_GAIN] = "Ajustar ganho",
		[RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE] = "SCAN CANAL",
		[RADIO_GUIDE_TEXT_VFO_SCAN_TITLE] = "SCAN VFO",
		[RADIO_GUIDE_TEXT_SCAN_START] = "Scan esta zona",
		[RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP] = "Ajustar scan",
		[RADIO_GUIDE_TEXT_SCAN_START_RESUME] = "Iniciar / seguir",
		[RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED] = "Passo na pausa",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING] = "Inverter scan",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_PAUSED] = "Pausa completa",
		[RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY] = "Stop/Pausa/Hold",
		[RADIO_GUIDE_TEXT_SCAN_OTHER_STOP] = "Outra tecla para",
		[RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE] = "Parar scan ativo",
		[RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT] = "So luz",
		[RADIO_GUIDE_TEXT_SCAN_SK1_DETAILS] = "Info na pausa",
		[RADIO_GUIDE_TEXT_SCAN_SET_LIMITS] = "Definir min/max",
		[RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT] = "Completar com 0",
		[RADIO_GUIDE_TEXT_SCAN_STEP_RESUME] = "Passo / retomar",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE] = "Inverter direcao",
		[RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP] = "Sair apos parar",
		[RADIO_GUIDE_TEXT_NET_CONTROL] = "Controle de rede",
		[RADIO_GUIDE_TEXT_WAYPOINTS] = "Pontos de rota",
		[RADIO_GUIDE_TEXT_SKED] = "Agenda",
		[RADIO_GUIDE_TEXT_DECODERS] = "Decodificadores",
		[RADIO_GUIDE_TEXT_DMR_SMS] = "DMR SMS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE] = "ESCUTA DUPLA",
		[RADIO_GUIDE_TEXT_DMR_TITLE] = "DMR",
		[RADIO_GUIDE_TEXT_APRS_TITLE] = "APRS",
		[RADIO_GUIDE_TEXT_GUIDE_MOVE] = "MOVER",
		[RADIO_GUIDE_TEXT_GUIDE_OPEN] = "ABRIR",
		[RADIO_GUIDE_TEXT_GUIDE_INDEX] = "INDICE",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_SELECT] = "Escolha Dual W",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_START] = "Iniciar Dual W",
		[RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT] = "Grupo >1 TG",
		[RADIO_GUIDE_TEXT_APRS_RX_MENU] = "Abra APRS RX",
		[RADIO_GUIDE_TEXT_DMR_GROUP_HEADER] = "GRUPO RX",
		[RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER] = "TS / CODIGO COR",
		[RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE] = "Escopo de banda",
		[RADIO_GUIDE_TEXT_SELECT_RX_TX] = "UP=RX; DN=TX",
		[RADIO_GUIDE_TEXT_SCOPE_START] = "Iniciar varred.",
		[RADIO_GUIDE_TEXT_VFO_AB] = "Trocar VFO A/B",
		[RADIO_GUIDE_TEXT_MODE_TOGGLE] = "Trocar FM/DMR",
		[RADIO_GUIDE_TEXT_TX_POWER] = "Ajuste pot. TX",
		[RADIO_GUIDE_TEXT_FREQ_STEP_MENU] = "Detalhes > passo",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_PTT] = "Pare; PTT 2x",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE] = "Alterna A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY] = "Freq. A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG] = "Ajuste VFO A/B",
		[RADIO_GUIDE_TEXT_SCAN_FREQ_STEP] = "Passo VFO",
		[RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS] = "RX ate RX+1MHz",
		[RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS] = "Zona/All Skip",
		[RADIO_GUIDE_TEXT_SCAN_DOWN_PAUSED] = "Parar scan",
		[RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT] = "Repetir aviso",
		[RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS] = "Ver detalhes",
		[RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER] = "Usar ID ouvido",
		[RADIO_GUIDE_TEXT_SIDE_RUN_QUICKKEY] = "Executar QK",
		[RADIO_GUIDE_TEXT_APRS_RX_VIEW] = "Visoes/listas",
		[RADIO_GUIDE_TEXT_APRS_MESSAGES] = "1=nova; GRN resp",
		[RADIO_GUIDE_TEXT_APRS_OPTIONS] = "Modo/comentario",
		[RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG] = "Canal APRS cfg",
		[RADIO_GUIDE_TEXT_APRS_POSITION] = "GPS/pos. fixa",
		[RADIO_GUIDE_TEXT_APRS_REPLIES] = "Editar respostas",
		[RADIO_GUIDE_TEXT_APRS_QUICKKEY] = "Atribuir APRS RX",
		[RADIO_GUIDE_TEXT_SCOPE_CENTER] = "Centro VFO passo",
		[RADIO_GUIDE_TEXT_SCOPE_SPAN] = "Largura sweep",
		[RADIO_GUIDE_TEXT_DMR_INPUTS] = "TG/PC ou contato",
		[RADIO_GUIDE_TEXT_DMR_APPLY] = "Usar ID temp.",
		[RADIO_GUIDE_TEXT_DMR_RESTORE] = "Voltar TG prev.",
		[RADIO_GUIDE_TEXT_DMR_CC_PATH] = "Detalh. > DMR CC",
		[RADIO_GUIDE_TEXT_SCOPE_NOISE_FLOOR] = "Piso ruido RSSI",
		[RADIO_GUIDE_TEXT_THEME_LONG_RESET] = "Longo: repor",
	},
};
/*********************************************************************
 *
 * MUITO IMPORTANTE.
 * Este arquivo não deve ser salvo com a codificação UTF-8
 * Use o Notepad ++ no Windows com codificação ANSI
 * ou emacs no Linux com codificação windows-1252-unix
 *
 ********************************************************************/
#endif /* USER_INTERFACE_LANGUAGES_PORTUGUESE_H_ */
