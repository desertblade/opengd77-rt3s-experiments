#!/usr/bin/env python3
# Render the RT3S radio-guide pages using the English language table, firmware
# font and EMCOM palette so README screenshots match the on-radio layout.
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import render_screens as R
import render_menus as M

ROOT = os.path.join(HERE, '..', '..')
SOURCE = os.path.join(ROOT, 'MDUV380_firmware', 'application', 'source',
                      'user_interface', 'menuShortcutHelp.c')
ENGLISH = os.path.join(ROOT, 'MDUV380_firmware', 'application', 'include',
                       'user_interface', 'languages', 'english.h')
OUT_NAMES = {
    'CHANNEL_TITLE': 'radio_guide_channel.png',
    'VFO_TITLE': 'radio_guide_vfo.png',
    'BAND_SCOPE': 'radio_guide_scope.png',
    'GENERAL_TITLE': 'radio_guide_modes.png',
    'APRS_TITLE': 'radio_guide_aprs.png',
    'QUICKKEYS_TITLE': 'radio_guide_quickkeys.png',
    'QUICKKEY_ASSIGNMENTS': 'radio_guide_assignments.png',
}
SAMPLE_QUICKKEYS = [
    ('SK2+0', 'None'),
    ('SK2+1', 'Send beacon'),
    ('SK2+2', 'APRS on/off'),
    ('SK2+3', 'Day/night'),
    ('SK2+4', 'Band scope'),
    ('SK2+5', 'Peak/band preset'),
    ('SK2+6', 'APRS RX bgnd'),
    ('SK2+7', 'SOS x2'),
    ('SK2+8', 'Blackout'),
    ('SK2+9', 'Radio check'),
]
FIXED_KEYS = {
    'UP_DOWN': 'UP/DN',
    'GREEN': 'GREEN',
    'RED': 'RED',
    'SK2_DIGIT': 'SK2+N',
    'SK1_1': 'SK1+1',
    'SK1_2': 'SK1+2',
    'SK1_4': 'SK1+4',
    'SK1_5': 'SK1+5',
    'SK1_9': 'SK1+9',
    'SK1_RED': 'SK1+RED',
    'LONG_HASH': 'LONG #',
    'FRONT_UP_DOWN': 'FRONT U/D',
    'LONG_0': 'LONG 0',
    'STAR_FM': '* FM',
    'STAR_DMR': '* DMR',
    'LONG_STAR': 'LONG *',
    'MENU_STAR': 'MENU *',
    'MENU_HASH': 'MENU #',
    'SK2_STAR': 'SK2+*',
    'LONG_FRONT_UP': 'LONG UP',
    'WHEEL_ARROWS': 'WHEEL/AR',
    'SCOPE_STAR': '*',
    'SCOPE_SK1_0': 'SK1+0',
    'SCOPE_SK1_3': 'SK1+3',
    'OPTIONS': 'OPT',
    'HOLD_GREEN': 'HOLD G',
    'CHANNEL': 'CH',
    'MODE': 'MODE',
    'MENU': 'MENU',
    'KNOB': 'KNOB',
}


def language_values():
    source = open(ENGLISH, encoding='latin-1').read()
    values = dict(re.findall(r'^\.(\w+)\s*=\s*"([^"]*)"', source, re.M))
    array = re.search(r'\.radio_guide_text\s*=\s*\{(.*?)\n\s*\}', source, re.S)
    if not array:
        raise RuntimeError('could not find radio_guide_text in english.h')
    guide = dict(re.findall(r'\[RADIO_GUIDE_TEXT_(\w+)\]\s*=\s*"([^"]*)"', array.group(1)))
    return values, guide


def read_pages():
    source = open(SOURCE, encoding='utf-8').read()
    _, guide = language_values()
    key_labels = dict(FIXED_KEYS)
    block = re.search(r'static const guidePage_t guidePages\[\]\s*=\s*\{(.*?)\n\};', source, re.S)
    if not block:
        raise RuntimeError('could not find guidePages in menuShortcutHelp.c')

    pages = []
    entries = re.findall(
        r'\{\s*RADIO_GUIDE_TEXT_(\w+)\s*,\s*(NULL|\w+)\s*,\s*'
        r'(?:ARRAY_COUNT\(\w+\)|(\d+))\s*,\s*(true|false)\s*\}',
        block.group(1))
    for title_id, array_name, row_count, dynamic in entries:
        if dynamic == 'true':
            pages.append((guide[title_id], SAMPLE_QUICKKEYS, title_id))
            continue
        array = re.search(r'static const guideLine_t ' + re.escape(array_name) +
                          r'\[\]\s*=\s*\{(.*?)\n\};', source, re.S)
        if not array:
            raise RuntimeError(f'could not find {array_name} in menuShortcutHelp.c')
        rows = []
        for key_id, text_id in re.findall(
                r'\{\s*GUIDE_KEY_(\w+)\s*,\s*RADIO_GUIDE_TEXT_(\w+)\s*\}', array.group(1)):
            rows.append((key_labels[key_id], guide[text_id]))
        pages.append((guide[title_id], rows, title_id))

    if len(pages) != len(OUT_NAMES):
        raise RuntimeError(f'expected {len(OUT_NAMES)} pages, found {len(pages)}')
    return pages, guide


def render(title, rows, footer, path):
    s = R.Screen(R.DARK['bg'])
    M.title_bar(s, R.DARK, title)

    for i, (key, description) in enumerate(rows):
        y = 15 + i * 8
        s.text(3, y, key, 1, R.DARK['fg'])
        s.text(64, y, description, 1, R.DARK['fg'])

    s.fill(0, 111, 160, 17, R.DARK['bar'])
    s.text(2, 116, f"UP/DN:{footer['PAGE_NAVIGATION']} RED:{footer['EXIT']}", 1, R.DARK['barFg'])
    s.png(os.path.join(HERE, path))


if __name__ == '__main__':
    pages, guide = read_pages()
    for title, rows, title_id in pages:
        render(title, rows, guide, OUT_NAMES[title_id])
    print('ok')
