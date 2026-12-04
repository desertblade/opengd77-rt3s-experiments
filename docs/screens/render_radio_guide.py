#!/usr/bin/env python3
# Render the RT3S radio-guide pages using the firmware font and EMCOM palette.
# The page text and order are read from menuShortcutHelp.c to keep screenshots
# aligned with the on-radio guide.
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import render_screens as R
import render_menus as M

SOURCE = os.path.join(HERE, '..', '..', 'MDUV380_firmware', 'application', 'source',
                      'user_interface', 'menuShortcutHelp.c')
OUT_NAMES = {
    'CHANNEL SHORTCUTS': 'radio_guide_channel.png',
    'VFO SHORTCUTS': 'radio_guide_vfo.png',
    'MODE SWITCHING': 'radio_guide_modes.png',
    'APRS BEACONS': 'radio_guide_aprs.png',
    'QUICKKEYS': 'radio_guide_quickkeys.png',
}


def read_pages():
    source = open(SOURCE, encoding='utf-8').read()
    block = re.search(r'static const guidePage_t guidePages\[\]\s*=\s*\{(.*?)\n\};', source, re.S)
    if not block:
        raise RuntimeError('could not find guidePages in menuShortcutHelp.c')

    pages = []
    entries = re.findall(r'\{\s*"([^"]+)"\s*,\s*(\w+)\s*,\s*ARRAY_COUNT', block.group(1))
    for title, array_name in entries:
        array = re.search(r'static const char \* const ' + re.escape(array_name) +
                          r'\[\]\s*=\s*\{(.*?)\n\};', source, re.S)
        if not array:
            raise RuntimeError(f'could not find {array_name} in menuShortcutHelp.c')
        rows = re.findall(r'"([^"]*)"', array.group(1))
        pages.append((title, rows))

    if len(pages) != len(OUT_NAMES):
        raise RuntimeError(f'expected {len(OUT_NAMES)} pages, found {len(pages)}')
    return pages


def render(title, rows, path):
    s = R.Screen(R.DARK['bg'])
    M.title_bar(s, R.DARK, title)

    for i, row in enumerate(rows):
        s.text(3, 15 + i * 8, row, 1, R.DARK['fg'])

    s.fill(0, 117, 160, 11, R.DARK['bar'])
    s.text(2, 118, 'UP/DN/GREEN next  RED back', 1, R.DARK['barFg'])
    s.png(os.path.join(HERE, path))


if __name__ == '__main__':
    for title, rows in read_pages():
        render(title, rows, OUT_NAMES[title])
    print('ok')
