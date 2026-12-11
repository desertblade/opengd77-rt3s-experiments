#!/usr/bin/env python3
"""Render and validate the RT3S Radio Guide from firmware source."""

import argparse
import ast
import os
import re
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import render_screens as R

SOURCE = os.path.join(ROOT, "MDUV380_firmware", "application", "source",
                      "user_interface", "menuShortcutHelp.c")
QUICKKEYS_SOURCE = os.path.join(ROOT, "MDUV380_firmware", "application", "source",
                                "user_interface", "menuQuickkeys.c")
APPLICATION_MAIN = os.path.join(ROOT, "MDUV380_firmware", "application", "source",
                                "applicationMain.c")
MENU_SYSTEM = os.path.join(ROOT, "MDUV380_firmware", "application", "source",
                           "user_interface", "menuSystem.c")
ENGLISH = os.path.join(ROOT, "MDUV380_firmware", "application", "include",
                       "user_interface", "languages", "english.h")
LANGUAGES = os.path.join(ROOT, "MDUV380_firmware", "application", "include",
                         "user_interface", "languages")
ENGLISH_GUIDE = os.path.join(LANGUAGES, "radio_guide", "english.inc")
RADIO_GUIDE_DIR = os.path.dirname(ENGLISH_GUIDE)
LANGUAGE_HEADER = os.path.join(LANGUAGES, "uiLanguage.h")
NAVIGATION_HEADER = os.path.join(ROOT, "MDUV380_firmware", "application", "include",
                                 "user_interface", "radioGuideNavigation.h")
LANGUAGE_BUILDER = os.path.join(LANGUAGES, "src", "languages_builder.c")
DISPLAY_HEADER = os.path.join(ROOT, "MDUV380_firmware", "application", "include",
                              "hardware", "HX8353E.h")
GLOBALS_HEADER = os.path.join(ROOT, "MDUV380_firmware", "application", "include",
                              "user_interface", "uiGlobals.h")
README = os.path.join(ROOT, "README.md")

THEMES = {
    "day": (R.DARK, True),
    "night": (R.NIGHT, True),
    "mono": (R.MONO, True),
    "mono-night": (R.MONO_NIGHT, True),
    "contrast": (R.CONTRAST, True),
    "contrast-night": (R.CONTRAST_NIGHT, True),
    # Classic UI uses menuDisplayTitle's centered title and the active menu theme.
    "classic": (R.DARK, False),
}


def require_match(pattern, text, what, flags=0):
    match = re.search(pattern, text, flags)
    if not match:
        raise RuntimeError(f"cannot parse {what}")
    return match


def read_text(path, encoding="utf-8"):
    try:
        with open(path, "r", encoding=encoding) as source:
            return source.read()
    except OSError as error:
        raise RuntimeError(f"cannot read {path}: {error}") from error


def define_value(text, name, aliases=None):
    aliases = aliases or {}
    matches = re.findall(r"^\s*#define\s+" + re.escape(name) + r"\s+([^\n]+)",
                         text, re.M)
    values = []
    for raw_expression in matches:
        expression = raw_expression.split("//", 1)[0].strip()
        if expression.isdigit():
            values.append(int(expression))
        elif expression in aliases:
            values.append(aliases[expression])
        else:
            subtract = re.fullmatch(r"\(?\s*(\d+)\s*-\s*DISPLAY_Y_OFFSET\s*\)?", expression)
            if subtract:
                values.append(int(subtract.group(1)))
            else:
                try:
                    values.append(evaluate_integer_expression(expression, aliases))
                except (SyntaxError, ValueError):
                    pass
    if not values:
        raise RuntimeError(f"cannot parse integer #define {name}")
    if len(set(values)) != 1:
        raise RuntimeError(f"conflicting values for #define {name}: {values}")
    return values[-1]


def evaluate_integer_expression(expression, aliases):
    expression = re.sub(r"\b(\d+)[uUlL]+\b", r"\1", expression)
    tree = ast.parse(expression, mode="eval")

    def visit(node):
        if isinstance(node, ast.Constant) and isinstance(node.value, int):
            return node.value
        if isinstance(node, ast.Name) and node.id in aliases:
            return aliases[node.id]
        if isinstance(node, ast.BinOp):
            left = visit(node.left)
            right = visit(node.right)
            if isinstance(node.op, ast.Add):
                return left + right
            if isinstance(node.op, ast.Sub):
                return left - right
            if isinstance(node.op, ast.Mult):
                return left * right
            if isinstance(node.op, (ast.Div, ast.FloorDiv)):
                return left // right
        if isinstance(node, ast.UnaryOp):
            value = visit(node.operand)
            if isinstance(node.op, ast.UAdd):
                return value
            if isinstance(node.op, ast.USub):
                return -value
        raise ValueError(f"unsupported integer expression: {expression}")

    return visit(tree.body)


def read_layout(source):
    display = read_text(DISPLAY_HEADER)
    globals_header = read_text(GLOBALS_HEADER)
    language_header = read_text(LANGUAGE_HEADER)

    font_width = R.FONTS[1][1]
    font_height = R.FONTS[1][2]
    row_height = define_value(source, "HELP_ROW_HEIGHT",
                              {"FONT_SIZE_1_HEIGHT": define_value(display, "FONT_SIZE_1_HEIGHT")})
    if row_height != font_height:
        raise RuntimeError(f"guide row pitch {row_height} differs from font height {font_height}")
    if define_value(source, "HELP_FONT_1_WIDTH") != font_width:
        raise RuntimeError("HELP_FONT_1_WIDTH differs from the firmware 6x8 font")

    layout = {
        "width": define_value(display, "DISPLAY_SIZE_X"),
        "height": define_value(display, "DISPLAY_SIZE_Y"),
        "header_height": define_value(globals_header, "MENU_HEADER_HEIGHT"),
        "row_height": row_height,
        "font_width": font_width,
        "font_height": font_height,
        "title_width": R.FONTS[2][1],
        "glyph_first": R.FONTS[1][0],
        "glyph_count": len(R.FONTS[1][4]) // R.FONTS[1][3],
        "footer_height": define_value(source, "HELP_FOOTER_H"),
        "key_x": define_value(source, "HELP_KEY_X"),
        "text_x": define_value(source, "HELP_TEXT_X"),
        "index_cursor_x": define_value(source, "HELP_INDEX_CURSOR_X"),
        "index_number_x": define_value(source, "HELP_INDEX_NUMBER_X"),
        "index_title_x": define_value(source, "HELP_INDEX_TITLE_X"),
        "quickkey_text_x": define_value(source, "HELP_QUICKKEY_TEXT_X"),
        "quickkey_buffer_size": define_value(source, "HELP_QUICKKEY_DESCRIPTION_BUFFER_SIZE"),
        "language_text_size": define_value(language_header, "LANGUAGE_TEXTS_LENGTH"),
    }
    layout["index_title_buffer_size"] = define_value(
        source, "HELP_INDEX_TITLE_BUFFER_SIZE",
        {"DISPLAY_SIZE_X": layout["width"],
         "HELP_INDEX_TITLE_X": layout["index_title_x"],
         "HELP_FONT_1_WIDTH": define_value(source, "HELP_FONT_1_WIDTH")})
    expected_index_title_buffer_size = (
        (layout["width"] - layout["index_title_x"]) // layout["font_width"] + 1)
    if layout["index_title_buffer_size"] != expected_index_title_buffer_size:
        raise RuntimeError("topic-title buffer does not match the available index-column width")
    layout["body_y"] = layout["header_height"] + 1
    layout["footer_y"] = layout["height"] - layout["footer_height"]
    layout["max_rows"] = (layout["footer_y"] - layout["body_y"]) // layout["row_height"]
    layout["static_chars"] = (layout["width"] - layout["text_x"]) // font_width
    layout["quickkey_chars"] = (layout["width"] - layout["quickkey_text_x"]) // font_width

    if (layout["width"], layout["height"]) != (160, 128):
        raise RuntimeError(
            f"Radio Guide source targets {layout['width']}x{layout['height']}, expected 160x128")
    if not (layout["key_x"] < layout["quickkey_text_x"] < layout["text_x"] < layout["width"]):
        raise RuntimeError("guide key and description columns are not ordered within the display")
    if not (layout["index_cursor_x"] < layout["index_number_x"] < layout["index_title_x"] < layout["width"]):
        raise RuntimeError("topic-index columns are not ordered within the display")
    if layout["quickkey_chars"] < 3 or layout["quickkey_buffer_size"] <= layout["quickkey_chars"]:
        raise RuntimeError("QuickKeys truncation geometry or description buffer is unsafe")

    # Fail if the firmware changes the draw formulas without updating this renderer.
    require_match(r"MENU_HEADER_HEIGHT\s*\+\s*1\s*\+\s*\(row\s*\*\s*HELP_ROW_HEIGHT\)",
                  source, "body row origin")
    require_match(r"DISPLAY_SIZE_Y\s*-\s*HELP_FOOTER_H", source, "footer origin")
    footer_first = require_match(
        r"displayPrintCore\(\s*(\d+)\s*,\s*footerY\s*\+\s*(\d+)\s*,\s*footerFirstLine",
        source, "first footer line position")
    footer_second = require_match(
        r"displayPrintCore\(\s*(\d+)\s*,\s*footerY\s*\+\s*(\d+)\s*,\s*footerSecondLine",
        source, "second footer line position")
    if footer_first.group(1) != footer_second.group(1):
        raise RuntimeError("guide footer lines do not share a left margin")
    layout["footer_x"] = int(footer_first.group(1))
    layout["footer_first_offset"] = int(footer_first.group(2))
    layout["footer_second_offset"] = int(footer_second.group(2))
    if layout["footer_first_offset"] + layout["font_height"] > layout["footer_second_offset"]:
        raise RuntimeError("guide footer lines overlap")
    title = require_match(r"displayPrintCore\(\s*(\d+)\s*,\s*(\d+)\s*,\s*titleBuffer",
                          source, "night title position")
    layout["emcom_title_x"] = int(title.group(1))
    layout["title_y"] = int(title.group(2))
    accent = require_match(
        r"displayFillRect\(\s*0\s*,\s*0\s*,\s*(\d+)\s*,\s*\(MENU_HEADER_HEIGHT\s*-\s*1\)",
        source, "title accent geometry")
    layout["title_accent_width"] = int(accent.group(1))
    classic_title = require_match(
        r"displayPrintCore\(\s*0\s*,\s*(\d+)\s*,\s*title\s*,\s*FONT_SIZE_2\s*,\s*TEXT_ALIGN_CENTER",
        read_text(MENU_SYSTEM), "classic menu title position")
    layout["classic_title_y"] = int(classic_title.group(1))
    return layout


def c_string_bytes(raw, source_name, entry_name):
    try:
        literal = ast.literal_eval('"' + raw.decode("latin-1") + '"')
        value = literal.encode("latin-1")
    except (SyntaxError, UnicodeEncodeError, ValueError) as error:
        raise RuntimeError(f"invalid C string {entry_name} in {source_name}: {error}") from error
    if b"\0" in value:
        raise RuntimeError(f"embedded NUL in {entry_name} in {source_name}")
    return value


def parse_english_guide_strings(path):
    raw = open(path, "rb").read()
    values = {}
    entries = re.findall(
        rb"\[RADIO_GUIDE_TEXT_(\w+)\]\s*=\s*\"((?:\\.|[^\"\\])*)\"",
        raw)
    if not entries:
        raise RuntimeError(f"cannot find Radio Guide strings in {path}")
    for raw_name, raw_value in entries:
        name = raw_name.decode("ascii")
        if name in values:
            raise RuntimeError(f"duplicate RADIO_GUIDE_TEXT_{name} in {path}")
        values[name] = c_string_bytes(raw_value, path, name)
    return values


def parse_language_member(path, member):
    raw = open(path, "rb").read()
    pattern = (rb"^\s*\." + re.escape(member.encode("ascii")) +
               rb"\s*=\s*\"((?:\\.|[^\"\\])*)\"")
    match = require_match(pattern, raw, f"language member {member}", re.M)
    return c_string_bytes(match.group(1), path, member).decode("latin-1")


def build_sample_quickkeys(guide):
    # Sample values model real quickkeyDescribe() output while keeping the
    # screenshot independent of a user's personal codeplug.
    return [
        parse_language_member(ENGLISH, "none"),
        "N0CALL-123456789",               # 16-character contact name
        "North America 01",               # 16-character zone name
        parse_language_member(ENGLISH, "contacts") + " 2",  # menu entry ID
        guide["SEND_BEACON"].decode("latin-1"),
        guide["BAND_SCOPE_TITLE"].decode("latin-1"),
        guide["SCOPE_PEAK"].decode("latin-1"),
        guide["SOS_TWICE"].decode("latin-1"),
        parse_language_member(ENGLISH, "display_options") + " 2 >",  # entry + FUNC_RIGHT
        "DMR SMS",
    ]


def parse_radio_guide_title(path):
    raw = open(path, "rb").read()
    match = require_match(rb"\.radio_guide\s*=\s*\"((?:\\.|[^\"\\])*)\"", raw,
                          f"Radio Guide title in {path}")
    return c_string_bytes(match.group(1), path, "radio_guide")


def firmware_upper(value):
    """Match the firmware's byte-preserving ASCII uppercase conversion."""
    return "".join(chr(ord(char) - 32) if "a" <= char <= "z" else char
                    for char in value)


def parse_enum_names(source, start, end, prefix):
    block = require_match(start + r"\s*\{(.*?)\}\s*" + end, source,
                          f"{end} enum", re.S).group(1)
    return re.findall(r"\b" + re.escape(prefix) + r"(\w+)\b", block)


def parse_key_labels(source):
    function = require_match(
        r"static const char\s*\*guideKeyLabel\(guideKey_t key\)\s*\{(.*?)\n\}",
        source, "guideKeyLabel()", re.S).group(1)
    labels = {}
    for name, label in re.findall(r'case\s+GUIDE_KEY_(\w+)\s*:\s*return\s+"([^"]*)"\s*;', function):
        if name in labels:
            raise RuntimeError(f"duplicate guideKeyLabel() case for GUIDE_KEY_{name}")
        labels[name] = label
    return labels


def parse_rows(source, array_name, guide, key_labels):
    array = require_match(
        r"static const guideLine_t\s+" + re.escape(array_name) +
        r"\s*\[\]\s*=\s*\{(.*?)\n\};", source,
        f"row array {array_name}", re.S).group(1)
    rows = []
    for name, text_id in re.findall(
            r"\{\s*GUIDE_KEY_(\w+)\s*,\s*RADIO_GUIDE_TEXT_(\w+)\s*\}", array):
        if text_id not in guide:
            raise RuntimeError(f"{array_name} references missing English string {text_id}")
        if name == "SECTION_HEADER":
            rows.append((name, guide[text_id].decode("latin-1"), text_id))
        elif name == "FOOTER_HINT":
            suffix = guide["DUAL_WATCH_START_SUFFIX"].decode("latin-1")
            rows.append((name, guide[text_id].decode("latin-1") + suffix, text_id))
        elif name not in key_labels:
            raise RuntimeError(f"{array_name} references missing key label GUIDE_KEY_{name}")
        else:
            rows.append((key_labels[name], guide[text_id].decode("latin-1"), text_id))
    initializer_count = len(re.findall(r"^\s*\{", array, re.M))
    if len(rows) != initializer_count:
        raise RuntimeError(
            f"could not parse every row in {array_name}: parsed {len(rows)} of {initializer_count}")
    return rows


def output_name(title_id):
    if title_id == "TOPIC_INDEX":
        return "radio_guide_index.png"
    stem = title_id[:-6].lower()
    if stem == "side_keys":
        stem = "sidekeys"
    return "radio_guide_" + stem + ".png"


def read_pages(source):
    page_enum = parse_enum_names(read_text(NAVIGATION_HEADER), r"typedef enum",
                                 "radioGuidePage_t;", "RADIO_GUIDE_PAGE_")
    expected_order = ["CHANNEL", "VFO", "DMR", "MODES_LOCKS", "SIDE_KEYS", "QUICKKEYS",
                      "CHANNEL_SCAN", "VFO_SCAN", "DUAL_WATCH", "BAND_SCOPE", "APRS"]
    if page_enum != expected_order:
        raise RuntimeError(f"Radio Guide page order mismatch: found {page_enum}")
    key_enum = parse_enum_names(source, r"typedef enum", r"guideKey_t;", "GUIDE_KEY_")
    key_labels = parse_key_labels(source)
    missing_labels = set(key_enum) - set(key_labels) - {"SECTION_HEADER"}
    extra_labels = set(key_labels) - set(key_enum)
    if missing_labels or extra_labels:
        raise RuntimeError(
            f"guide key label mismatch; missing={sorted(missing_labels)}, extra={sorted(extra_labels)}")

    text_enum = parse_enum_names(
        read_text(LANGUAGE_HEADER), r"typedef enum", r"radioGuideTextIndex_t;", "RADIO_GUIDE_TEXT_")
    if "COUNT" not in text_enum:
        raise RuntimeError("RADIO_GUIDE_TEXT_COUNT is missing")
    text_ids = set(text_enum) - {"COUNT"}
    guide = parse_english_guide_strings(ENGLISH_GUIDE)
    sample_quickkeys = build_sample_quickkeys(guide)
    if set(guide) != text_ids:
        raise RuntimeError(
            f"English guide string mismatch; missing={sorted(text_ids - set(guide))}, "
            f"extra={sorted(set(guide) - text_ids)}")
    required_text_ids = {"PAGE_NAVIGATION", "EXIT", "GUIDE_MOVE", "GUIDE_OPEN", "GUIDE_INDEX"}
    if not required_text_ids <= set(guide):
        raise RuntimeError(f"missing required footer strings: {sorted(required_text_ids - set(guide))}")
    quickkey_source = read_text(os.path.join(ROOT, "MDUV380_firmware", "application", "source",
                                             "user_interface", "menuQuickkeys.c"))
    referenced_text_ids = set(re.findall(r"RADIO_GUIDE_TEXT_(\w+)", source))
    referenced_text_ids.update(re.findall(r"RADIO_GUIDE_TEXT_(\w+)", quickkey_source))
    # COUNT is the radioGuideText[] array bound, not a text-table entry.
    referenced_text_ids.discard("COUNT")
    # Keep this reserved English text ID available for a future guide row.
    reserved_text_ids = {"DUAL_WATCH_SELECT"}
    missing_text_ids = text_ids - referenced_text_ids - reserved_text_ids
    unknown_text_ids = referenced_text_ids - text_ids
    if missing_text_ids or unknown_text_ids:
        raise RuntimeError(
            f"Radio Guide text reference mismatch; unused={sorted(missing_text_ids)}, "
            f"unknown={sorted(unknown_text_ids)}")

    block = require_match(r"static const guidePage_t\s+guidePages\[\]\s*=\s*\{(.*?)\n\};",
                         source, "guidePages[]", re.S).group(1)
    pattern = (r"\{\s*RADIO_GUIDE_TEXT_(\w+)\s*,\s*(NULL|\w+)\s*,\s*"
               r"(?:ARRAY_COUNT\((\w+)\)|(\d+))\s*,\s*(true|false)\s*\}")
    definitions = re.findall(pattern, block)
    initializer_count = len(re.findall(r"^\s*\{", block, re.M))
    if len(definitions) != initializer_count:
        raise RuntimeError(
            "could not parse every guidePages[] entry: "
            f"parsed {len(definitions)} of {initializer_count}")
    if len(definitions) != len(page_enum):
        raise RuntimeError(
            f"page enum has {len(page_enum)} entries but guidePages[] has {len(definitions)}")

    pages = []
    used_keys = set()
    for index, (title_id, rows_name, counted_array, fixed_count, dynamic) in enumerate(definitions):
        counted_array = counted_array or None
        fixed_count = fixed_count or None
        enum_title = page_enum[index] + "_TITLE"
        if title_id != enum_title:
            raise RuntimeError(
                f"page {index + 1} is {title_id}, expected {enum_title} from page enum order")
        if title_id not in guide:
            raise RuntimeError(
                f"page {index + 1} title RADIO_GUIDE_TEXT_{title_id} is missing from English")
        if dynamic == "true":
            if (rows_name != "NULL" or fixed_count is None or
                    int(fixed_count) != (len(sample_quickkeys) + 2)):
                raise RuntimeError(f"dynamic QuickKeys page definition is inconsistent at {title_id}")
            rows = [(f"SK2+{slot}", description, None)
                    for slot, description in enumerate(sample_quickkeys)]
            rows.append(("SPACER", "", None))
            setup_text = (guide["QUICKKEYS_SETUP_PREFIX"] +
                          guide["QUICKKEYS_SETUP_SUFFIX"]).decode("latin-1")
            rows.append(("SETUP", setup_text, "QUICKKEYS_SETUP"))
            pages.append({"title_id": title_id, "title": guide[title_id].decode("latin-1"),
                          "rows": rows, "quickkeys": True})
            continue

        if rows_name == "NULL" or counted_array != rows_name or fixed_count is not None:
            raise RuntimeError(f"static page {title_id} has malformed row-array count")
        rows = parse_rows(source, rows_name, guide, key_labels)
        array = require_match(
            r"static const guideLine_t\s+" + re.escape(rows_name) +
            r"\s*\[\]\s*=\s*\{(.*?)\n\};", source, rows_name, re.S).group(1)
        used_keys.update(re.findall(r"\{\s*GUIDE_KEY_(\w+)\s*,", array))
        pages.append({"title_id": title_id, "title": guide[title_id].decode("latin-1"),
                      "rows": rows, "quickkeys": False})

    expected_used_keys = set(key_enum) - {"SECTION_HEADER"}
    if used_keys != expected_used_keys:
        raise RuntimeError(f"guide key usage mismatch; unused={sorted(expected_used_keys - used_keys)}, "
                           f"unknown={sorted(used_keys - set(key_enum))}")
    return pages, guide


def build_topic_index(pages, layout):
    default = "MODES_LOCKS"
    page_names = parse_enum_names(read_text(NAVIGATION_HEADER), r"typedef enum",
                                  "radioGuidePage_t;", "RADIO_GUIDE_PAGE_")
    if default not in page_names or len(pages) != len(page_names):
        raise RuntimeError("topic index selection does not map to the page definitions")
    rows = []
    for index, page in enumerate(pages):
        full_title = page["title"] + (
            " (LONG 1)" if page["title_id"] == "APRS_TITLE" else "")
        title_bytes = full_title.encode("latin-1")
        firmware_title = title_bytes[:layout["index_title_buffer_size"] - 1]
        if firmware_title != title_bytes:
            raise RuntimeError(
                f"firmware topic-title buffer truncates {page['title_id']}")
        rows.append((str(index + 1), firmware_title.decode("latin-1"), page["title_id"]))
    return {
        "title_id": "TOPIC_INDEX",
        "title": parse_radio_guide_title(ENGLISH).decode("latin-1"),
        "rows": rows,
        "quickkeys": False,
        "is_index": True,
        "selected_row": page_names.index(default),
    }


def parse_languages(layout, guide, pages):
    builder = read_text(LANGUAGE_BUILDER)
    supported = set(re.findall(r'^#include\s+"([\w]+)\.h"', builder, re.M))
    supported.discard("uiLanguage")
    if not supported:
        raise RuntimeError("cannot parse supported language headers from languages_builder.c")

    found = {os.path.splitext(name)[0] for name in os.listdir(LANGUAGES)
             if name.endswith(".h") and name != "uiLanguage.h"}
    if found != supported:
        raise RuntimeError(f"language header inventory mismatch; missing={sorted(supported - found)}, "
                           f"unexpected={sorted(found - supported)}")
    headers = [os.path.join(LANGUAGES, name + ".h") for name in sorted(supported)]

    footer_capacity = (layout["width"] - layout["footer_x"]) // layout["font_width"]
    for name in sorted(supported):
        fragment = os.path.join(RADIO_GUIDE_DIR, name + ".inc")
        localized = parse_english_guide_strings(fragment)
        if set(localized) != set(guide):
            raise RuntimeError(
                f"{name} Radio Guide string mismatch; missing={sorted(set(guide) - set(localized))}, "
                f"extra={sorted(set(localized) - set(guide))}")
        for text_id, value in localized.items():
            if not value:
                raise RuntimeError(f"{name} Radio Guide text {text_id} is empty")
            if len(value) >= layout["language_text_size"]:
                raise RuntimeError(f"{name} Radio Guide text {text_id} exceeds the encoded byte limit")
            unsupported = sorted({byte for byte in value
                                  if byte != 0x20 and not (layout["glyph_first"] <= byte <
                                                         layout["glyph_first"] + layout["glyph_count"])})
            if unsupported:
                raise RuntimeError(
                    f"{name} Radio Guide text {text_id} uses unsupported font bytes: {unsupported}")
            if text_id.endswith("_TITLE") and len(value) > (
                    layout["width"] // layout["title_width"]):
                raise RuntimeError(f"{name} Radio Guide title {text_id} is too wide")

        for page in pages:
            if page.get("is_index"):
                for number, _, text_id in page["rows"]:
                    title = localized[text_id]
                    if text_id == "APRS_TITLE":
                        title += b" (LONG 1)"
                    if len(title) >= layout["index_title_buffer_size"]:
                        raise RuntimeError(f"{name} topic title {text_id} exceeds the firmware buffer")
                    if (layout["index_title_x"] + len(title) * layout["font_width"] >
                            layout["width"]):
                        raise RuntimeError(f"{name} topic title {text_id} exceeds the index column")
                continue
            for key, _, text_id in page["rows"]:
                if page["quickkeys"]:
                    if key == "SETUP":
                        setup = (localized["QUICKKEYS_SETUP_PREFIX"] +
                                 localized["QUICKKEYS_SETUP_SUFFIX"])
                        if len(setup) * layout["font_width"] > layout["width"]:
                            raise RuntimeError(f"{name} Quickkeys setup instruction exceeds display width")
                    continue
                if key == "FOOTER_HINT":
                    hint = localized[text_id] + localized["DUAL_WATCH_START_SUFFIX"]
                    if len(hint) * layout["font_width"] > layout["width"]:
                        raise RuntimeError(f"{name} Dual Watch footer hint exceeds display width")
                elif key == "SECTION_HEADER":
                    if len(localized[text_id]) * layout["font_width"] > layout["width"]:
                        raise RuntimeError(f"{name} section title {text_id} exceeds display width")
                elif len(localized[text_id]) > layout["static_chars"]:
                    raise RuntimeError(f"{name} guide text {text_id} exceeds the description column")

        footer_lines = (
            b"UP/DN/KNOB:" + localized["GUIDE_MOVE"] + b" 1-0:" + localized["GUIDE_OPEN"],
            b"UP/DN/KNOB:" + localized["PAGE_NAVIGATION"],
            b"GRN:" + localized["GUIDE_OPEN"] + b" RED:" + localized["EXIT"],
            b"GRN:" + localized["GUIDE_INDEX"] + b" RED:" + localized["EXIT"],
        )
        if any((len(line) > footer_capacity) or (len(line) >= 40) for line in footer_lines):
            raise RuntimeError(f"{name} Radio Guide navigation footer is too wide")

    for name, value in guide.items():
        if not value:
            raise RuntimeError(f"English guide text {name} is empty")
        if len(value) >= layout["language_text_size"]:
            raise RuntimeError(f"English guide text {name} exceeds the encoded byte limit")
        unsupported = sorted({byte for byte in value
                              if byte != 0x20 and not (layout["glyph_first"] <= byte <
                                                     layout["glyph_first"] + layout["glyph_count"])})
        if unsupported:
            raise RuntimeError(f"English guide text {name} uses unsupported font bytes: {unsupported}")
        if name.endswith("_TITLE") and len(value) > (layout["width"] // layout["title_width"]):
            raise RuntimeError(f"English guide title {name} is too wide")

    for path in headers:
        index_title = parse_radio_guide_title(path)
        if not index_title:
            raise RuntimeError(f"{os.path.basename(path)} has an empty Radio Guide title")
        if len(index_title) > ((layout["width"] - 8) // layout["title_width"]):
            raise RuntimeError(f"{os.path.basename(path)} Radio Guide title is too wide")
        title_glyphs = sorted({byte for byte in index_title
                               if byte != 0x20 and not (layout["glyph_first"] <= byte <
                                                      layout["glyph_first"] + layout["glyph_count"])})
        if title_glyphs:
            raise RuntimeError(f"{os.path.basename(path)} Radio Guide title uses unsupported font bytes: "
                               f"{title_glyphs}")
    for page in pages:
        for key, description, text_id in page["rows"]:
            if page["quickkeys"]:
                continue
            if page.get("is_index"):
                if len(description.encode("latin-1")) >= layout["index_title_buffer_size"]:
                    raise RuntimeError(f"topic-index title {text_id} exceeds the firmware buffer")
                if layout["index_title_x"] + len(description) * layout["font_width"] > layout["width"]:
                    raise RuntimeError(f"English topic title {text_id} exceeds the index column")
                continue
            if key == "FOOTER_HINT":
                if len(description) * layout["font_width"] > layout["width"]:
                    raise RuntimeError(f"English footer hint {text_id} exceeds display width")
                continue
            value = guide[text_id]
            if key == "SECTION_HEADER":
                if len(value) * layout["font_width"] > layout["width"]:
                    raise RuntimeError(f"English section title {text_id} exceeds display width")
            elif len(value) > layout["static_chars"]:
                raise RuntimeError(f"English guide text {text_id} exceeds the description column")
    footer_lines = (
        b"UP/DN/KNOB:" + guide["GUIDE_MOVE"] + b" 1-0:" + guide["GUIDE_OPEN"],
        b"UP/DN/KNOB:" + guide["PAGE_NAVIGATION"],
        b"GRN:" + guide["GUIDE_OPEN"] + b" RED:" + guide["EXIT"],
        b"GRN:" + guide["GUIDE_INDEX"] + b" RED:" + guide["EXIT"],
    )
    if any((len(line) > footer_capacity) or (len(line) >= 40) for line in footer_lines):
        raise RuntimeError("English navigation footer is too wide")
    return headers


def clip_quickkey_description(description, maximum):
    if len(description) <= maximum:
        return description
    description_length = len(description)
    digit_end = description_length
    if description.endswith(("<", ">")):
        digit_end -= 1
        if digit_end > 0 and description[digit_end - 1] == " ":
            digit_end -= 1
    suffix_start = digit_end
    while suffix_start > 0 and description[suffix_start - 1].isdigit():
        suffix_start -= 1
    if (suffix_start < digit_end and suffix_start > 0
            and description[suffix_start - 1] == "F"
            and suffix_start > 1 and description[suffix_start - 2] == " "):
        suffix_start -= 2
        entry_end = suffix_start
        while entry_end > 0 and description[entry_end - 1].isdigit():
            entry_end -= 1
        if entry_end < suffix_start and entry_end > 0 and description[entry_end - 1] == " ":
            suffix_start = entry_end - 1
    elif suffix_start < digit_end and suffix_start > 0 and description[suffix_start - 1] == " ":
        suffix_start -= 1
    else:
        suffix_start = description_length
    suffix = description[suffix_start:]
    if suffix and len(suffix) + 3 <= maximum:
        prefix_length = maximum - len(suffix) - 3
        return description[:prefix_length] + "..." + suffix
    return description[:maximum - 3] + "..."


def validate_quickkey_integration(source):
    draw_function = require_match(
        r"static void\s+radioGuideDraw\(void\)\s*\{(.*?)\n\}",
        source, "radioGuideDraw()", re.S).group(1)
    if not re.search(r"quickkeyGetSlotDescription\(row,\s*description,\s*sizeof\(description\)\)",
                     draw_function):
        raise RuntimeError("QuickKeys guide no longer uses the shared slot description")
    if re.search(r"quickkeyActionExecute|codeplugSetQuickkeyFunctionID|saveQuickkeyMenuIndex|saveQuickkeyContactIndex",
                 source):
        raise RuntimeError("QuickKeys guide must remain read-only")

    quickkeys = read_text(QUICKKEYS_SOURCE)
    slot_description = require_match(
        r"void\s+quickkeyGetSlotDescription\(uint8_t\s+slot,\s*char\s*\*buffer,\s*uint8_t\s+bufferLength\)\s*\{(.*?)\n\}",
        quickkeys, "quickkeyGetSlotDescription()", re.S).group(1)
    if not re.search(r"quickkeyDescribe\(codeplugGetQuickkeyFunctionID\('0'\s*\+\s*slot\)",
                     slot_description):
        raise RuntimeError("QuickKeys guide description no longer reads the saved codeplug slot")

    slot_logic = quickkeys.split("// Slot description", 1)[-1].split("// Choice cycling", 1)[0]
    for required in ("QUICKKEY_IS_ACTION", "codeplugContactGetDataForIndex",
                     "codeplugZoneGetDataForNumber", "QUICKKEY_ENTRYID",
                     "QUICKKEY_FUNCTIONID", "quickkeyMenuTitle", "currentLanguage->none"):
        if required not in slot_logic:
            raise RuntimeError(f"QuickKeys descriptions are missing {required}")

    application_main = read_text(APPLICATION_MAIN)
    if not re.search(
            r"KEYCHECK_SHORTUP_NUMBER\(keys\).*?BUTTON_SK2.*?"
            r"radioGuideQuickkeyExecutionAllowed\(currentMenu,\s*UI_CHANNEL_MODE,\s*UI_VFO_MODE\)",
            application_main, re.S):
        raise RuntimeError("QuickKey execution is no longer limited to Channel and VFO screens")


def validate_layout(layout, pages, languages):
    if not pages:
        raise RuntimeError("guidePages[] is empty")
    if layout["quickkey_chars"] >= layout["quickkey_buffer_size"]:
        raise RuntimeError("QuickKeys description buffer does not include a terminator")

    for page in pages:
        rows = page["rows"]
        if not rows:
            raise RuntimeError(f"{page['title_id']} has no rows")
        if len(rows) > layout["max_rows"]:
            raise RuntimeError(
                f"{page['title_id']} has {len(rows)} rows; display capacity is {layout['max_rows']}")
        first_y = layout["body_y"]
        normal_rows = len(rows) - int(any(key == "FOOTER_HINT" for key, _, _ in rows))
        last_y = first_y + max(0, normal_rows - 1) * layout["row_height"]
        if last_y + layout["font_height"] > layout["footer_y"]:
            raise RuntimeError(f"{page['title_id']} last row overlaps the footer")
        if first_y < layout["header_height"]:
            raise RuntimeError(f"{page['title_id']} first row overlaps the header")
        title_width = len(page["title"]) * layout["title_width"]
        if title_width > layout["width"]:
            raise RuntimeError(f"{page['title_id']} title is wider than the display")

        for row_index, (key, description, text_id) in enumerate(rows):
            y = first_y + row_index * layout["row_height"]
            if key == "FOOTER_HINT":
                hint_y = layout["footer_y"] - layout["row_height"]
                if row_index != len(rows) - 1:
                    raise RuntimeError(f"{page['title_id']} footer hint must be the final guide row")
                if hint_y < last_y + layout["font_height"]:
                    raise RuntimeError(f"{page['title_id']} footer hint overlaps the guide rows")
                if hint_y + layout["font_height"] > layout["footer_y"]:
                    raise RuntimeError(f"{page['title_id']} footer hint overlaps the footer")
                if len(description) * layout["font_width"] > layout["width"]:
                    raise RuntimeError(f"{page['title_id']} footer hint exceeds display width")
                continue
            if y + layout["font_height"] > layout["footer_y"]:
                raise RuntimeError(f"{page['title_id']} row {row_index + 1} overlaps the footer")
            if page.get("is_index"):
                number_right = layout["index_number_x"] + len(key) * layout["font_width"]
                title_right = layout["index_title_x"] + len(description) * layout["font_width"]
                cursor_right = layout["index_cursor_x"] + layout["font_width"]
                if cursor_right > layout["index_number_x"] or number_right > layout["index_title_x"]:
                    raise RuntimeError(f"topic-index row {row_index + 1} columns overlap")
                if title_right > layout["width"]:
                    raise RuntimeError(f"topic-index row {row_index + 1} extends beyond the display")
                continue
            if page["quickkeys"]:
                if key == "SPACER":
                    continue
                if key == "SETUP":
                    if len(description) * layout["font_width"] > layout["width"]:
                        raise RuntimeError("QuickKeys setup instruction exceeds display width")
                    continue
                clipped = clip_quickkey_description(description, layout["quickkey_chars"])
                if len(clipped) > layout["quickkey_chars"]:
                    raise RuntimeError(f"QuickKeys sample row {row_index} exceeds its column")
                key_right = layout["key_x"] + len(key) * layout["font_width"]
                if key_right > layout["quickkey_text_x"]:
                    raise RuntimeError(f"QuickKeys sample key {key!r} overlaps its description")
                if len(description.encode("latin-1")) >= layout["quickkey_buffer_size"]:
                    raise RuntimeError(f"QuickKeys sample row {row_index} exceeds its source buffer")
                continue
            if key == "SECTION_HEADER":
                if len(description) * layout["font_width"] > layout["width"]:
                    raise RuntimeError(f"{page['title_id']} section heading is too wide")
                if row_index + 1 < len(rows):
                    divider_y = y + layout["row_height"] - 1
                    next_y = y + layout["row_height"]
                    if divider_y >= next_y:
                        raise RuntimeError(f"{page['title_id']} section divider overlaps the next row")
            else:
                key_right = layout["key_x"] + len(key) * layout["font_width"]
                description_right = layout["text_x"] + len(description) * layout["font_width"]
                if key_right > layout["text_x"]:
                    raise RuntimeError(f"{page['title_id']} key label {key!r} overlaps its description")
                if description_right > layout["width"]:
                    raise RuntimeError(
                        f"{page['title_id']} description {text_id} extends beyond the display")

    # Exercise the firmware's ellipsis and menu-entry-number preservation rules.
    quickkey_limit = layout["quickkey_chars"]
    for example in ("Long Contact Name From Codeplug", "North American Emergency Zone",
                    "International Contacts 12", "A Very Long Action Description"):
        clipped = clip_quickkey_description(example, quickkey_limit)
        if len(clipped) > quickkey_limit:
            raise RuntimeError("QuickKeys clipping check exceeded its description column")
    if not clip_quickkey_description("International Contacts 12", quickkey_limit).endswith("12"):
        raise RuntimeError("QuickKeys clipping no longer preserves menu-entry numbers")
    if not clip_quickkey_description("Long localized menu 12 >", quickkey_limit).endswith("12 >"):
        raise RuntimeError("QuickKeys clipping no longer preserves menu entry and direction")
    if not clip_quickkey_description("Long localized menu 12 F17", quickkey_limit).endswith("12 F17"):
        raise RuntimeError("QuickKeys clipping no longer preserves menu entry and function IDs")

    readme = read_text(README)
    linked_images = set(re.findall(r"docs/screens/(radio_guide_[a-z_]+\.png)", readme))
    generated_images = {output_name(page["title_id"]) for page in pages}
    theme_images = {"radio_guide_index_night.png"}
    if linked_images != (generated_images | theme_images):
        raise RuntimeError(f"README Radio Guide screenshot inventory mismatch; "
                           f"missing links={sorted((generated_images | theme_images) - linked_images)}, "
                           f"unexpected links={sorted(linked_images - (generated_images | theme_images))}")
    if not languages:
        raise RuntimeError("language completeness validation did not inspect any tables")


def draw_title(screen, title, palette, emcom_style, layout):
    width = layout["width"]
    height = layout["header_height"]
    screen.fill(0, 0, width, height, palette["bar"])
    if emcom_style:
        screen.fill(0, 0, layout["title_accent_width"], height - 1, palette["rx"])
        title = firmware_upper(title)
        title_x = layout["emcom_title_x"]
    else:
        title_x = max(0, (width - len(title) * layout["title_width"]) // 2)
    screen.fill(0, height - 1, width, 1, palette["mut"])
    screen.text(title_x, layout["title_y" if emcom_style else "classic_title_y"],
                title, 2, palette["barFg"])


def render_page(page, guide, layout, theme_name):
    palette, emcom_style = THEMES[theme_name]
    screen = R.Screen(palette["bg"])
    draw_title(screen, page["title"], palette, emcom_style, layout)
    for row_index, (key, description, _) in enumerate(page["rows"]):
        y = layout["body_y"] + row_index * layout["row_height"]
        if page.get("is_index"):
            if row_index == page["selected_row"]:
                screen.text(layout["index_cursor_x"], y, ">", 1, palette["mut"])
            screen.text(layout["index_number_x"], y, key, 1, palette["fg"])
            screen.text(layout["index_title_x"], y, firmware_upper(description), 1, palette["fg"])
        elif page["quickkeys"]:
            if key == "SPACER":
                continue
            elif key == "SETUP":
                x = (layout["width"] - len(description) * layout["font_width"]) // 2
                screen.text(x, y, description, 1, palette["fg"])
            else:
                screen.text(layout["key_x"], y, key, 1, palette["fg"])
                screen.text(layout["quickkey_text_x"], y,
                            clip_quickkey_description(description, layout["quickkey_chars"]),
                            1, palette["fg"])
        elif key == "FOOTER_HINT":
            y = layout["footer_y"] - layout["row_height"]
            x = (layout["width"] - len(description) * layout["font_width"]) // 2
            screen.text(x, y, firmware_upper(description), 1, palette["fg"])
        elif key == "SECTION_HEADER":
            x = (layout["width"] - len(description) * layout["font_width"]) // 2
            screen.text(x, y, firmware_upper(description), "1b", palette["fg"])
            screen.line(layout["key_x"], y + layout["row_height"] - 1,
                        layout["width"] - layout["key_x"], y + layout["row_height"] - 1,
                        palette["mut"])
        else:
            screen.text(layout["key_x"], y, key, 1, palette["fg"])
            screen.text(layout["text_x"], y, description, 1, palette["fg"])

    footer_y = layout["footer_y"]
    screen.fill(0, footer_y, layout["width"], layout["footer_height"], palette["bar"])
    if page.get("is_index"):
        footer_first = ("UP/DN/KNOB:" + guide["GUIDE_MOVE"].decode("latin-1") +
                        " 1-0:" + guide["GUIDE_OPEN"].decode("latin-1"))
    else:
        footer_first = "UP/DN/KNOB:" + guide["PAGE_NAVIGATION"].decode("latin-1")
    green_action = "GUIDE_OPEN" if page.get("is_index") else "GUIDE_INDEX"
    footer_second = ("GRN:" + guide[green_action].decode("latin-1") +
                     " RED:" + guide["EXIT"].decode("latin-1"))
    screen.text(layout["footer_x"], footer_y + layout["footer_first_offset"],
                footer_first, 1, palette["barFg"])
    screen.text(layout["footer_x"], footer_y + layout["footer_second_offset"],
                footer_second, 1, palette["barFg"])
    return screen


def pixel_bytes(screen, scale):
    raw = bytearray()
    for row in screen.px:
        scanline = bytearray(b"\x00")
        for pixel in row:
            scanline.extend(bytes(pixel) * scale)
        for _ in range(scale):
            raw.extend(scanline)
    return bytes(raw)


def read_png_pixels(path):
    data = open(path, "rb").read()
    if not data.startswith(b"\x89PNG\r\n\x1a\n"):
        raise RuntimeError(f"{path} is not a PNG")
    offset = 8
    image_header = None
    compressed = bytearray()
    while offset + 12 <= len(data):
        length = struct.unpack(">I", data[offset:offset + 4])[0]
        kind = data[offset + 4:offset + 8]
        chunk = data[offset + 8:offset + 8 + length]
        if len(chunk) != length:
            raise RuntimeError(f"truncated PNG chunk in {path}")
        if kind == b"IHDR":
            image_header = chunk
        elif kind == b"IDAT":
            compressed.extend(chunk)
        elif kind == b"IEND":
            break
        offset += 12 + length
    if image_header is None or len(image_header) != 13:
        raise RuntimeError(f"missing PNG header in {path}")
    width, height, depth, colour, compression, filtering, interlace = struct.unpack(
        ">IIBBBBB", image_header)
    if (depth, colour, compression, filtering, interlace) != (8, 2, 0, 0, 0):
        raise RuntimeError(f"unsupported PNG format in {path}")
    pixels = zlib.decompress(bytes(compressed))
    row_size = (width * 3) + 1
    if len(pixels) != height * row_size:
        raise RuntimeError(f"unexpected pixel data length in {path}")
    if any(pixels[row * row_size] != 0 for row in range(height)):
        raise RuntimeError(f"unsupported PNG row filter in {path}")
    return width, height, pixels


def png_name(title_id):
    return os.path.join(HERE, output_name(title_id))


def run(check_only=False, theme="day", output_dir=HERE):
    source = read_text(SOURCE)
    layout = read_layout(source)
    pages, guide = read_pages(source)
    topic_count = len(pages)
    pages.insert(0, build_topic_index(pages, layout))
    languages = parse_languages(layout, guide, pages)
    validate_quickkey_integration(source)
    validate_layout(layout, pages, languages)

    # Exercise all firmware theme paths with every page, including the classic
    # shared menu-title path and the EMCOM night-title override.
    theme_previews = {(page["title_id"], name): render_page(page, guide, layout, name)
                      for page in pages for name in THEMES}
    if check_only:
        for page in pages:
            path = png_name(page["title_id"])
            width, height, pixels = read_png_pixels(path)
            expected_width = layout["width"] * R.SCALE
            expected_height = layout["height"] * R.SCALE
            expected = pixel_bytes(theme_previews[(page["title_id"], "day")], R.SCALE)
            if (width, height) != (expected_width, expected_height) or pixels != expected:
                raise RuntimeError(
                    f"stale screenshot {os.path.basename(path)}; rerun render_radio_guide.py")
        night_path = os.path.join(HERE, "radio_guide_index_night.png")
        width, height, pixels = read_png_pixels(night_path)
        expected_width = layout["width"] * R.SCALE
        expected_height = layout["height"] * R.SCALE
        expected = pixel_bytes(theme_previews[("TOPIC_INDEX", "night")], R.SCALE)
        if (width, height) != (expected_width, expected_height) or pixels != expected:
            raise RuntimeError(
                "stale screenshot radio_guide_index_night.png; rerun render_radio_guide.py")
        print(f"validated the index and {topic_count} topic pages, English guide text and "
              f"localized menu labels in {len(languages)} languages, "
              f"{len(THEMES)} theme layouts, day/night samples, and all README screenshots")
        return

    os.makedirs(output_dir, exist_ok=True)
    for page in pages:
        screen = theme_previews[(page["title_id"], theme)]
        screen.png(os.path.join(output_dir, output_name(page["title_id"])))
    if os.path.abspath(output_dir) == os.path.abspath(HERE):
        theme_previews[("TOPIC_INDEX", "night")].png(
            os.path.join(output_dir, "radio_guide_index_night.png"))
    print(f"rendered the index and {topic_count} topic pages with {theme} theme")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true",
                        help="validate definitions, translations, layout, and screenshot pixels")
    parser.add_argument("--theme", choices=sorted(THEMES), default="day",
                        help="preview theme; day is used for README screenshots")
    parser.add_argument("--output-dir", default=HERE,
                        help="directory for rendered PNGs (defaults to docs/screens)")
    arguments = parser.parse_args()
    try:
        run(arguments.check, arguments.theme, arguments.output_dir)
    except (RuntimeError, OSError, struct.error, ValueError) as error:
        print(f"Radio Guide renderer: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
