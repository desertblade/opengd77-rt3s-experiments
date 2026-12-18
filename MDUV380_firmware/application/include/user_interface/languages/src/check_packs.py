#!/usr/bin/env python3
"""Check the generated language packs against their Radio Guide catalogs."""

import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

SRC = Path(__file__).resolve().parent
GUIDE = SRC.parent / "radio_guide"
sys.dont_write_bytecode = True
sys.path.insert(0, str(GUIDE))
import generate


def main():
    header = generate.LANG_HEADER.read_text(encoding="ascii")
    versions = re.findall(r"^#define LANGUAGE_TAG_VERSION\s+\{([^}]+)\}", header, re.M)
    if len(versions) != 2:
        raise SystemExit("Expected guide and base language versions")
    guide_version, base_version = (
        bytes(int(value.strip(), 16) for value in version.split(",")) for version in versions
    )
    width = int(re.search(r"#define\s+LANGUAGE_TEXTS_LENGTH\s+(\d+)", header).group(1))
    ids, mapping = generate.guide_ids(), generate.latin_font_map()
    expected_names = set(generate.LANGUAGE_STEMS) - {"english", "japanese"}

    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        for directory, builder in (("guide", "languages_builder"), ("base", "languages_builder_base")):
            (root / directory).mkdir()
            subprocess.run([str(SRC / builder)], cwd=root / directory,
                           stdout=subprocess.DEVNULL, check=True)

        guide_packs = {path.stem.lower(): path for path in (root / "guide").glob("*.gla")}
        base_packs = {path.stem.lower(): path for path in (root / "base").glob("*.gla")}
        names = {"portuguesbrazil" if name == "portugues_brazil" else name
                 for name in expected_names}
        if set(guide_packs) != names or set(base_packs) != names:
            raise SystemExit("Generated language pack names do not match the catalogs")

        for name in sorted(names):
            stem = "portugues_brazil" if name == "portuguesbrazil" else name
            catalog = json.loads((GUIDE / "source" / (stem + ".json")).read_text(encoding="utf-8"))
            expected = b"".join(generate.encoded_bytes(stem, catalog[key], mapping).ljust(width, b"\0")
                                for key in ids)
            guide, base = guide_packs[name].read_bytes(), base_packs[name].read_bytes()
            if (guide[:12] != b"GD77LANG" + guide_version or
                    base[:12] != b"GD77LANG" + base_version or
                    guide[12:len(base)] != base[12:] or guide[len(base):] != expected):
                raise SystemExit(f"{name}: incorrect version, base table or guide data")

    print(f"Verified {len(names)} guide and base language packs.")


if __name__ == "__main__":
    main()
