#!/usr/bin/env python3
# Renders the EMCOM launcher menus (main menu, options) for the README, with the
# firmware icons (uiIcons.h) and fonts, following menuDisplayMenuList.c.
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import render_screens as R

src = open(os.path.join(HERE, '..', '..', 'MDUV380_firmware', 'application', 'include', 'user_interface', 'uiIcons.h')).read()
names = re.findall(r'UI_ICON_(\w+),', src)
vals = re.findall(r'\{ ((?:0x[0-9A-F]{4}, ){15}0x[0-9A-F]{4}) \}', src)
ICONS = {n: [int(v, 16) for v in vs.split(', ')] for n, vs in zip(names, vals)}


def icon(s, x, y, n, c):
    for r, row in enumerate(ICONS[n]):
        for b in range(16):
            if row & (1 << (15 - b)):
                s.fill(x + b, y + r, 1, 1, c)


def launcher(title, items, sel, P=R.DARK):
    s = R.Screen(P['bg'])
    s.fill(0, 0, 160, 14, P['bar']); s.fill(0, 0, 3, 13, P['rx']); s.fill(0, 13, 160, 1, P['line'])
    s.text(7, 3, title, 2, P['barFg'])
    s.text(157, 4, f'{sel + 1}/{len(items)}', 1, P['mut'], True)
    top = max(0, sel // 4 - 2)
    for k, (ic, _) in enumerate(items):
        r, c = k // 4 - top, k % 4
        if not 0 <= r <= 2:
            continue
        x, y = 2 + c * 39, 16 + r * 31
        on = k == sel
        s.fill(x, y, 38, 30, P['rx'] if on else P['bar'])
        icon(s, x + 11, y + 8, ic, P['bg'] if on else P['fg'])
        if k < 10:
            s.text(x + 2, y + 1, '0' if k == 9 else str(k + 1), 1, P['bg'] if on else P['mut'])
    s.fill(0, 110, 160, 18, P['bar'])
    s.text(4, 111, items[sel][1], 3, P['barFg'])
    return s


MAIN = [('ZONE', 'Zone'), ('CHANNEL', 'Radio Setup'), ('CONTACTS', 'Contacts'), ('CHANNEL', 'Channel details'), ('RSSI', 'RSSI'), ('OPTIONS', 'Options'),
        ('LASTHEARD', 'Last heard'), ('PACE', 'PACE plan'), ('POSITION', 'Position'), ('COVERAGE', 'Coverage'),
        ('RADIOCHECK', 'Radio check'), ('NET', 'Net control'), ('APRS', 'APRS RX'), ('GPS', 'GPS'), ('SSTV', 'SSTV'), ('LOG', 'Event log'),
        ('RADIOINFO', 'Radio infos'), ('SATELLITE', 'Satellite'), ('INFO', 'Firmware info')]
OPTS = [('GENERAL', 'General'), ('RADIO', 'Radio'), ('DISPLAY', 'Display'), ('SOUND', 'Sound'), ('LANGUAGE', 'Language'),
        ('CALIBRATION', 'Calibration'), ('THEME', 'Theme'), ('APRSCFG', 'APRS'), ('RESET', 'Reset config'), ('QUICKKEYS', 'Quickkeys'),
        ('INFO', 'Radio guide')]

def _main_extra():
    option_list('OPCJE EKRANU', DISPLAY_OPTS, 3).png(os.path.join(HERE, 'options_display.png'))
    lock_screen().png(os.path.join(HERE, 'lock.png'))
    tg_entry().png(os.path.join(HERE, 'tg_entry.png'))


def title_bar(s, P, title, pos=None):
    s.fill(0, 0, 160, 14, P['bar']); s.fill(0, 0, 3, 13, P['rx']); s.fill(0, 13, 160, 1, P['line'])
    s.text(7, 3, title, 2, P['barFg'])
    if pos:
        s.text(157, 4, pos, 1, P['mut'], True)


def option_list(title, rows, sel, P=R.DARK):
    s = R.Screen(P['bg'])
    title_bar(s, P, title, f'{sel + 1}/{len(rows)}')
    for i in range(-3, 4):
        k = sel + i
        if not 0 <= k < len(rows):
            continue
        y = 64 + i * 16
        label, value = rows[k]
        on = k == sel
        if on:
            s.fill(0, y, 160, 16, P['rx']); s.fill(0, y + 3, 2, 10, P['bg'])
        s.text(8, y, label, 3, P['bg'] if on else P['fg'])
        s.text(156, y, value, 3, P['bg'] if on else P['info'], True)
    return s


def menu_offset(count, selected, row):
    """Match the setup menu's top-anchored seven-row scroll window."""
    top = max(0, selected - 6)
    item = top + row + 3
    if item < 0:
        return -1
    if item >= count:
        return -2
    return item


def firmware_menu(title, rows, sel, P=R.DARK, positioned=True, option_color=False, visible_rows=7, footer=None):
    """Render a title and list as menuDisplayTitle/menuDisplayEntry do."""
    s = R.Screen(P['bg'])
    pos = f'{sel + 1}/{len(rows)}' if positioned and len(rows) > 1 else None
    title_bar(s, P, title, pos)
    for row in range(-3, -3 + visible_rows):
        item = menu_offset(len(rows), sel, row)
        if item == -1:
            continue
        if item == -2:
            break
        y = 64 + row * 16
        label, value = rows[item]
        focused = item == sel
        if focused:
            s.fill(0, y, 160, 16, P['rx'])
            s.fill(0, y + 3, 2, 10, P['bg'])
        fg = P['bg'] if focused else P['fg']
        value_fg = fg if focused else P['info']
        if value is None:
            color = value_fg if (option_color or label == '* SAVE *') else fg
            s.text(8, y, label, 3, color)
        else:
            s.text(8, y, label, 3, fg)
            s.text(156, y, value, 3, value_fg, True)
    if footer:
        s.fill(0, 112, 160, 16, P['bar'])
        s.text(4, 116, footer, 1, P['barFg'])
    return s


def radio_setup(P=R.DARK):
    return firmware_menu('RADIO SETUP', [
        ('New channel', None), ('New zone', None), ('Edit zones', None), ('Power-on PIN', 'OFF'),
        ('Callsign/DMRID', None)
    ], 0, P=P, option_color=True)


def new_fm_channel():
    return firmware_menu('NEW FM CHANNEL', [
        ('Name', 'RAYNET-1_'), ('RX', '145.50000'), ('TX', '145.50000'),
        ('RX tone', 'None'), ('TX tone', 'None'), ('BW', '25 kHz'), ('Zone', 'SP7TEAM'), ('* SAVE *', None)
    ], 0)


def callsign_dmrid():
    return firmware_menu('CALLSIGN / ID', [
        ('Callsign', 'SP7TQ'), ('DMR ID', '2601234'), ('* SAVE *', None)
    ], 0)


def zones():
    return firmware_menu('EDIT ZONES', [('Local repeaters', None), ('SP7TEAM', None), ('Simplex', None)], 1,
                         option_color=True)


def zone_name():
    s = R.Screen(R.DARK['bg'])
    title_bar(s, R.DARK, 'NEW ZONE')
    s.text(4, 26, 'Zone name', 3, R.DARK['fg'])
    s.text(4, 48, 'SP7TEAM_', 3, R.DARK['fg'])
    s.text(4, 80, 'GREEN save', 1, R.DARK['fg'])
    s.text(4, 96, 'RED erase / back', 1, R.DARK['fg'])
    return s


def zone_menu():
    return firmware_menu('SP7TEAM', [('Rename', None), ('Channels', None), ('Delete zone', None)], 1,
                         option_color=True)


def zone_channels():
    return firmware_menu('SP7TEAM', [
        ('*001 RAYNET-1', None), ('*002 SP7TEAM', None), (' 004 APRS', None),
        (' 005 SIMPLEX-1', None), ('*006 GB7ABC', None), (' 008 CALLING', None),
        ('*009 RAYNET-2', None), (' 012 TEST', None)
    ], 1, visible_rows=6, footer='GREEN:Add/Remove')


def power_on_pin():
    s = R.Screen(R.DARK['bg'])
    title_bar(s, R.DARK, 'POWER-ON PASSWORD')
    s.text((160 - len('New password') * 8) // 2, 32, 'New password', 3, R.DARK['fg'])
    s.text((160 - len('Leave empty to disable') * 6) // 2, 48, 'Leave empty to disable', 1, R.DARK['fg'])
    s.text((160 - len('****_') * 8) // 2, 64, '****_', 3, R.DARK['fg'])
    s.text(4, 96, 'GREEN accept   RED erase', 1, R.DARK['fg'])
    return s


def delete_channel():
    s = R.Screen(R.DARK['bg'])
    title_bar(s, R.DARK, 'DELETE CHANNEL')
    message = 'Delete RAYNET-1?'
    s.text((160 - len(message) * 8) // 2, 38, message, 3, R.DARK['fg'])
    choice = '>NO        YES'
    s.text((160 - len(choice) * 8) // 2, 68, choice, 3, R.DARK['fg'])
    s.text(4, 98, 'Arrows choose; GREEN acts', 1, R.DARK['fg'])
    s.text(4, 110, 'RED cancels', 1, R.DARK['fg'])
    return s


def lock_screen(P=R.DARK):
    s = R.Screen(P['bg'])
    title_bar(s, P, 'ZABLOKOWANA')
    for r, row in enumerate(ICONS['LOCK']):
        for b in range(16):
            if row & (1 << (15 - b)):
                s.fill(56 + b * 3, 22 + r * 3, 3, 3, P['scan'])
    t = 'Klawiatura & PTT'
    s.text((160 - len(t) * 8) // 2, 76, t, 3, P['fg'])
    s.fill(0, 110, 160, 18, P['bar'])
    for y, t in ((111, 'SK2 + *'), (119, 'aby odblokowa\x82')):
        s.text((160 - len(t) * 6) // 2, y, t, 1, P['barFg'])
    return s


def tg_entry(P=R.DARK):
    s = R.Screen(P['bg'])
    title_bar(s, P, 'WPISZ NUMER TG', '1/5')
    x = 2
    for t, on in (('TG', True), ('PC', False), ('CON', False), ('ID', False)):
        w = len(t) * 6 + 6
        s.fill(x, 18, w, 12, P['rx'] if on else P['bar'])
        s.text(x + 3, 20, t, '1b', P['bg'] if on else P['mut'])
        x += w + 3
    s.fill(2, 38, 156, 38, P['bar']); s.fill(2, 38, 3, 38, P['rx'])
    s.text(8, 38, '2601', 4, P['fg'])
    s.fill(8 + 4 * 16, 64, 14, 2, P['rx'])
    s.fill(0, 117, 160, 11, P['bar'])
    s.text(3, 119, '^v MODE  GRN OK  RED BACK', 1, P['barFg'])
    return s


DISPLAY_OPTS = [('Jasno\x8d\x82', '100%'), ('Mini jasno\x8d\x82', '5%'), ('Kontrast', '18'), ('Screen', 'EMCOM'),
                ('\x8cwiecenie', '30s'), ('Nite bright', '40%'), ('Kolejno\x8d\x82', 'CC/DB')]


if __name__ == '__main__':
    _main_extra()
    launcher('MENU', MAIN, 11).png(os.path.join(HERE, 'menu_main.png'))
    launcher('OPTIONS', OPTS, 2).png(os.path.join(HERE, 'menu_options.png'))
    launcher('MENU', MAIN, 1, R.NIGHT).png(os.path.join(HERE, 'menu_night.png'))
    for name, fn in (('radio_setup', radio_setup), ('new_fm_channel', new_fm_channel), ('callsign_dmrid', callsign_dmrid), ('edit_zones', zones),
                     ('new_zone', zone_name), ('zone_edit', zone_menu), ('zone_channels', zone_channels), ('power_on_pin', power_on_pin),
                     ('delete_channel', delete_channel)):
        fn().png(os.path.join(HERE, name + '.png'))
    radio_setup(R.NIGHT).png(os.path.join(HERE, 'radio_setup_night.png'))
    launcher('OPTIONS', OPTS, len(OPTS) - 1).png(os.path.join(HERE, 'menu_options_guide.png'))
    print('ok')
