#!/usr/bin/env python3
"""Encode readable Radio Guide translations as radio-font C initializers."""

import argparse
import json
import re
import sys
import unicodedata
from pathlib import Path


GUIDE_DIR = Path(__file__).resolve().parent
LANG_DIR = GUIDE_DIR.parent
REPO_ROOT = GUIDE_DIR.parents[5]
LANG_HEADER = LANG_DIR / "uiLanguage.h"
FONT_HEADER = REPO_ROOT / "MDUV380_firmware/application/include/hardware/HX8353E_charset.h"
SOURCE_DIR = GUIDE_DIR / "source"

LANGUAGE_STEMS = (
    "english", "japanese", "catalan", "croatian", "czech", "danish", "dutch",
    "finnish", "french", "german", "hungarian", "italian", "polish",
    "portugues_brazil", "portuguese", "romanian", "slovenian", "spanish",
    "swedish", "turkish",
)
TRANSLITERATIONS = {
    "Æ": "AE", "æ": "ae", "Œ": "OE", "œ": "oe", "ß": "ss",
    "Đ": "D", "đ": "d", "Ð": "D", "ð": "d", "Þ": "TH", "þ": "th",
    "’": "'", "‘": "'", "–": "-", "—": "-", "…": "...", "→": "->",
}


def guide_ids():
    source = LANG_HEADER.read_text(encoding="ascii")
    block = re.search(
        r"typedef enum\s*\{(.*?)\}\s*radioGuideTextIndex_t\s*;", source, re.S)
    if not block:
        raise ValueError(f"cannot find radioGuideTextIndex_t in {LANG_HEADER}")
    return re.findall(r"RADIO_GUIDE_TEXT_(\w+)", block.group(1))[:-1]


def latin_font_map():
    mapping = {}
    for line in FONT_HEADER.read_text(encoding="utf-8").splitlines():
        match = re.match(
            r"\s*#define\s+FONT_CHAR_\w+\s+(\d+)\s+//\s+(\S+)", line)
        if match:
            char = match.group(2)
            if len(char) == 1 and ord(char) > 0x7F:
                mapping[char] = int(match.group(1))
    return mapping


def latin_bytes(text, mapping):
    output = bytearray()
    for char in text:
        if ord(char) < 0x80:
            output.append(ord(char))
        elif char in mapping:
            output.append(mapping[char])
        elif 0xA0 <= ord(char) <= 0xFF:
            output.append(ord(char))
        elif char in TRANSLITERATIONS:
            output.extend(TRANSLITERATIONS[char].encode("ascii"))
        else:
            decomposed = unicodedata.normalize("NFKD", char)
            base = "".join(c for c in decomposed if not unicodedata.combining(c))
            if base and all(ord(c) < 0x80 for c in base):
                output.extend(base.encode("ascii"))
            else:
                raise ValueError(f"unsupported radio-font character U+{ord(char):04X} ({char!r})")
    return bytes(output)


def encoded_bytes(stem, text, mapping):
    if stem == "japanese":
        raw = text.encode("shift_jis")
        if any(byte >= 0x80 and not 0xA1 <= byte <= 0xDF for byte in raw):
            raise ValueError("Japanese translations must use supported half-width kana")
        return raw
    return latin_bytes(text, mapping)


def c_string(raw):
    parts = []
    for byte in raw:
        if 0x20 <= byte <= 0x7E and byte not in (ord('"'), ord("\\")):
            parts.append(chr(byte))
        elif byte == ord('"'):
            parts.append('\\"')
        elif byte == ord("\\"):
            parts.append("\\\\")
        else:
            parts.append(f"\\{byte:03o}")
    return '"' + "".join(parts) + '"'


def output_for(stem, ids, mapping, max_bytes):
    path = SOURCE_DIR / f"{stem}.json"
    table = json.loads(path.read_text(encoding="utf-8"))
    english = json.loads((SOURCE_DIR / "english.json").read_text(encoding="utf-8"))
    missing = set(ids) - set(table)
    extra = set(table) - set(ids)
    if missing or extra:
        raise ValueError(f"{path}: missing={sorted(missing)}, unknown={sorted(extra)}")
    if stem != "english":
        identical = sum(table[key] == english[key] for key in ids)
        if identical > len(ids) // 2:
            raise ValueError(f"{path}: {identical}/{len(ids)} strings still match English")

    lines = [f"/* Generated from source/{stem}.json; edit the JSON and run generate.py --write. */"]
    for key in ids:
        text = table[key]
        if not isinstance(text, str) or not text:
            raise ValueError(f"{path}: {key} must be a non-empty string")
        raw = encoded_bytes(stem, text, mapping)
        if len(raw) > max_bytes:
            raise ValueError(f"{path}: {key} encodes to {len(raw)} bytes; maximum is {max_bytes}")
        lines.append(f"[RADIO_GUIDE_TEXT_{key}] = {c_string(raw)},")
    return ("\n".join(lines) + "\n").encode("ascii")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument("--write", action="store_true", help="regenerate C initializer fragments")
    action.add_argument("--check", action="store_true", help="check source completeness and generated fragments")
    args = parser.parse_args()

    header = LANG_HEADER.read_text(encoding="ascii")
    max_bytes = int(re.search(r"#define\s+LANGUAGE_TEXTS_LENGTH\s+(\d+)", header).group(1)) - 1
    ids = guide_ids()
    mapping = latin_font_map()
    errors = []
    for stem in LANGUAGE_STEMS:
        target = GUIDE_DIR / f"{stem}.inc"
        try:
            expected = output_for(stem, ids, mapping, max_bytes)
            if args.write:
                target.write_bytes(expected)
            elif not target.exists() or target.read_bytes() != expected:
                errors.append(f"{stem}: generated fragment is missing or stale")
        except (OSError, UnicodeError, ValueError) as error:
            errors.append(f"{stem}: {error}")

    if errors:
        print("Radio Guide translation check failed:")
        for error in errors:
            print(f" - {error}")
        return 1
    print(f"Radio Guide translations: {len(ids)} strings in {len(LANGUAGE_STEMS)} languages.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
