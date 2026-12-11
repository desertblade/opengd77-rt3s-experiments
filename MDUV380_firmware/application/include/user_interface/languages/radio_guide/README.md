# Radio Guide translations

Edit the locale catalogs in `source/*.json`. The keys correspond to the
`RADIO_GUIDE_TEXT_*` entries in `../uiLanguage.h`; keep each catalog complete.
Do not edit the generated `.inc` fragments directly.

From this directory, regenerate the firmware fragments with:

```sh
python3 generate.py --write
```

The generator checks that each string fits the firmware's 16-byte text limit
and encodes it for the radio font. Japanese strings must use ASCII and
supported half-width katakana. Check the generated files with:

```sh
python3 generate.py --check
make -C ../src check
```

The language check compiles all locale tables. From the repository root, the
Radio Guide screenshot renderer also validates translated widths and font
bytes:

```sh
python3 docs/screens/render_radio_guide.py --check
```
