# SP7TEAM EMCOM firmware for the Retevis RT3S (OpenGD77 fork)

[![Release](https://img.shields.io/github/v/release/sptq/opengd77-rt3s-experiments?include_prereleases&label=release)](https://github.com/sptq/opengd77-rt3s-experiments/releases)
![Radio](https://img.shields.io/badge/radio-Retevis%20RT3S%20%2F%20MD--UV380-2b6b3f)
![License](https://img.shields.io/badge/license-non--commercial-b2441f)

**Open firmware that turns an inexpensive Retevis RT3S into a field radio for
emergency communications (EMCOM):** a main screen modelled on professional
and military radios, APRS receive, messaging and SOS beacons, SSTV, DTMF and
CW decoders, fox and radiosonde hunting, GPS navigation. FM and DMR, built
on [OpenGD77](https://www.opengd77.com/).

![RT3S EMCOM screens: standby, receive, transmit, night mode](docs/screens/hero.png)

## Highlights

| | |
|---|---|
| ![Standby](docs/screens/emcom_standby.png) | **EMCOM main screen.** Channel number first, fixed positions, state by colour *and* word (RX green, TX red, SCAN amber, SOS flashing), UTC clock, locator and GPS position, APRS stations and unread messages always in view. Red-only night mode. |
| ![DMR call](docs/screens/emcom_dmr.png) | **DMR and FM.** Caller callsign, talker alias, talkgroup and Last Heard age on DMR; live RX level in dBm and S units plus a stable repeater-distance row on FM; TX timer with the TOT. |
| ![SOS](docs/screens/emcom_sos.png) | **SOS.** `SK1+9` twice: APRS position beacons with the emergency symbol, every minute then every two minutes, flashing banner. Same again to stop. |
| ![Main menu](docs/screens/menu_main.png) | **Launcher menus.** Main menu, Options and Contacts are icon tiles with their key number: `1`…`9`, `0` open a tile at once, ▲▼ move, the full name is in the bottom bar. Option lists show the setting on the left and its value right aligned. |
| ![Boot screen](docs/screens/boot_sp7team.png) | **One look across the whole radio.** Menus, lists, option boxes, notifications, soft key bars (GREEN / RED fields), APRS and SSTV screens and the SP7TEAM boot screen share the EMCOM style and colours; *Options → Display → Screen* switches everything back to classic. |
| ![SSTV](docs/screens/sstv_pd120.png) | **SSTV receive** (Robot, Martin, Scottie, PD — the ISS uses PD 120), picture drawn line by line. |

And more, all decoded by the radio itself from the FM audio:

* **APRS RX** — AFSK 1200 decoder, frames, raw TNC2/hex, stations with distance and
  bearing, radar, background RX; **APRS messages** with automatic ACK and replies.
* **DTMF and CW decoders** (CW: repeater IDs, speed and tone shown).
* **Band scope / waterfall**, fox hunting with GPS max-hold, radiosonde hunting
  (401–405 MHz presets, keypad waypoint), GPS waypoint page and trip computer.
* **EMCOM event log** — every TX, FM reception, DMR call, new APRS station, APRS
  message, DTMF sequence, SOS and SSTV picture with its UTC time, kept in flash
  across power cycles (2048 entries), on the radio and exported as CSV.
* **GPS track log to GPX**, **screenshots** over USB, quickkeys, Polish translation
  and a Polish how-to ([`PLANS/rt3s_instrukcja_pl.md`](PLANS/rt3s_instrukcja_pl.md)).

Screen pictures above are rendered with the firmware fonts and layouts by the
scripts in `docs/screens/` using example data; `tools/opengd77_screenshot.py`
takes real ones from a radio.

## Screens

All screens share one look: title bar with an accent and the position,
status strips with coloured fields, full-width selection, key bars at the
bottom, red-only palette at night. Pictures rendered from the firmware
layout, fonts and icons (`docs/screens/`, example data).

| | | |
|---|---|---|
| ![Boot](docs/screens/boot_sp7team.png)<br>Boot screen | ![Main menu](docs/screens/menu_main.png)<br>Main menu (keys 1–0 open a tile) | ![Options](docs/screens/menu_options.png)<br>Options |
| ![Option list](docs/screens/options_display.png)<br>Option list, values right aligned | ![Channel](docs/screens/emcom_standby.png)<br>Channel, standby | ![RX](docs/screens/emcom_rx.png)<br>FM receive |
| ![TX](docs/screens/emcom_tx.png)<br>Transmit | ![DMR](docs/screens/emcom_dmr.png)<br>DMR call | ![VFO](docs/screens/emcom_vfo.png)<br>VFO |
| ![Scan](docs/screens/emcom_scan.png)<br>Scan | ![SOS](docs/screens/emcom_sos.png)<br>SOS | ![Night](docs/screens/emcom_night.png)<br>Night palette |
| ![RSSI](docs/screens/rssi.png)<br>RSSI / fox hunt | ![Last heard](docs/screens/lastheard.png)<br>Last heard | ![Event log](docs/screens/eventlog.png)<br>Event log |
| ![APRS frames](docs/screens/aprs_frames.png)<br>APRS frames | ![APRS radar](docs/screens/aprs_radar.png)<br>APRS radar | ![APRS messages](docs/screens/aprs_messages.png)<br>APRS messages |
| ![TG entry](docs/screens/tg_entry.png)<br>TG / PC entry | ![Lock](docs/screens/lock.png)<br>Keypad lock | ![SSTV](docs/screens/sstv_pd120.png)<br>SSTV (PD 120) |
| ![Power off](docs/screens/poweroff.png)<br>Power off | ![Satellites](docs/screens/sat_list.png)<br>Satellite passes, observer position | ![Satellite](docs/screens/sat_selected.png)<br>Selected satellite, Doppler |
| ![GPS status](docs/screens/gps_status.png)<br>GPS status | ![GPS signal](docs/screens/gps_signal.png)<br>GPS signal per satellite | ![GPS sky](docs/screens/gps_sky.png)<br>GPS sky plot |

## Quick start

1. Download `OpenGD77_MDUV380_RT3S.bin` (or the 10 W / RT-84 variant) and
   `OpenGD77_Languages.zip` from the
   [latest release](https://github.com/sptq/opengd77-rt3s-experiments/releases).
2. Back up your codeplug. Put the radio in firmware-update mode: switched
   off, hold **PTT + the top side button** and switch it on.
3. Flash with the OpenGD77 loader. DMR needs the original Retevis / TYT
   firmware as the "donor" of the AMBE codec, as with any OpenGD77:
   ```sh
   python3 MDUV380_firmware/tools/opengd77_stm32_firmware_loader.py \
       -m MD-UV380 -f OpenGD77_MDUV380_RT3S.bin -L Polish.gla
   ```
4. Read the [fork features](#fork-features-rt3s--mduv380) below, or the Polish
   [how-to](PLANS/rt3s_instrukcja_pl.md).

Language packs must match the firmware's table version. This firmware uses
version `0x19`; install the `.gla` files from the matching
`OpenGD77_Languages.zip` after updating the radio. Older incompatible packs are
rejected safely and the radio selects English. After installing the matching
pack, select it again under **Options → Language**.

**Experimental firmware — flash at your own risk.** Testers welcome: open an
issue with what works and what doesn't.

## About this fork

Maintainer: **Marcin SP7TQ**. This repository started as a fork of
[mangelajo/opengd77-rt3s-experiments](https://github.com/mangelajo/opengd77-rt3s-experiments)
by EA4IPW (OpenGD77 R20260131 source mirror, command-line build, VFO band
scope / waterfall, release tooling). From R20260131-EA4IPW.3 on it is
**developed independently**: new features land here first and are not
guaranteed to be merged back into that repository or into upstream
OpenGD77. It is **not affiliated with the OpenGD77 project**. History:
[`CHANGELOG.md`](CHANGELOG.md).

## What's here

| Path | Contents | Origin |
|---|---|---|
| `MDUV380_firmware/` | OpenGD77 R20260131 source release, verbatim | upstream |
| `MDUV380_firmware/Makefile` | Reconstructed from `.cproject` for command-line builds outside STM32CubeIDE | local addition |

The build wrapper scripts (Containerfile, `build.sh`) that drive a
[podman](https://podman.io/)-based Ubuntu container build live **outside this
repository** in the maintainer's working directory.

## License — **non-commercial only**

The OpenGD77 source code is distributed under a **modified BSD-3-Clause
license with an explicit non-commercial restriction** (see
[`license.txt`](license.txt) and
[`MDUV380_firmware/tools/license.txt`](MDUV380_firmware/tools/license.txt)).
Relevant clause:

> 4. Use of this source code or binary releases for commercial purposes is
> strictly forbidden. This includes, without limitation, incorporation in a
> commercial product or incorporation into a product or project which allows
> commercial use.

This restriction inherits to any fork or derivative work, including this one.

Bundled third-party components retain their own licenses:

- **CMSIS** — Apache-2.0
- **STM32F4xx HAL Driver** — BSD-3-Clause
- **ST USB Device Library** — ST SLA0044
- **FreeRTOS** — MIT (Amazon)
- **SEGGER RTT** — SEGGER custom BSD-like

See the `LICENSE`/`LICENSE.txt` files inside each subdirectory.

## Upstream and credits

- Upstream release zips: <https://www.opengd77.com/downloads/releases/>
- Community-maintained user guide:
  <https://github.com/LibreDMR/OpenGD77_UserGuide>
- Original authors and contributors are listed in
  the upstream README ([`UPSTREAM_README.md`](UPSTREAM_README.md))
  (Kai DG4KLU, Roger VK3KYY, Daniel F1RMB, Alex DL4LEX, Colin G4EML and
  many others).
- Fork maintainer: **Marcin SP7TQ** (RT3S features: APRS RX, GPS pages,
  VFO sweep improvements, fox and radiosonde hunting, quickkeys, Polish docs).
- Original fork and build tooling: EA4IPW, on which this
  repository is based.

If you are looking for the canonical firmware: **use
[opengd77.com](https://www.opengd77.com/)**, not this repo.

## Building

The firmware was historically built with STM32CubeIDE on Linux/Windows.
The added `Makefile` lets you build with a stock `arm-none-eabi-gcc` outside
the IDE.

```sh
# inside an Ubuntu / Debian environment with the ARM toolchain installed
cd MDUV380_firmware
make            # produces build/OpenGD77_MDUV380.bin
```

Other variants:

```sh
make build PLATFORM=MDUV380 VARIANT=UV380_PLUS_10W   # 10W mod
make build PLATFORM=RT84_DM1701 VARIANT=DM1701        # Retevis RT-84 / Baofeng DM-1701
make build-all                                        # all three; bins land in dist/
```

The build runs natively on macOS as well — `codec_cleaner` is now a portable
Python script (`MDUV380_firmware/tools/codec_cleaner.py`), so no podman
container is needed for this step.

> ⚠️ The build relies on the AMBE codec being patched in at **flash time**
> from a separate "donor" firmware. This repository contains zero AMBE
> code or data. See the OpenGD77 docs for the codec/flashing workflow.

## Cutting a release

Releases are tagged `R<upstream-date>-SP7TQ.<n>`, which anchors each binary
to the upstream OpenGD77 snapshot it was built from.

**Tag format:** `R<YYYYMMDD>-SP7TQ.<N>`
- `<YYYYMMDD>` — the date of the upstream OpenGD77 release the fork is based
  on (matches the upstream `R<date>` directories on opengd77.eu).
- `<N>` — incrementing build number against that upstream base, starting
  at `1`.

Older tags from before the fork went independent keep their
`R20260131-EA4IPW.<N>` names (the last one is `R20260131-EA4IPW.3`).

GitHub Actions do not run on this fork yet, so releases are built locally
with `make build-all CONTAINER_ENGINE=docker` (bins and `SHA256SUMS` in
`MDUV380_firmware/dist/`) and uploaded with `gh release create`. The CI
workflow accepts both tag schemes if Actions get enabled.

**How to cut a release:**

```sh
# on the commit you want to ship
git switch main
git pull sptq main

# tag, annotated, with a short note
git tag -a R20260131-SP7TQ.1 -m "Short release note"
git push sptq R20260131-SP7TQ.1
```

CI then:

1. Runs the full build matrix (MDUV380, MDUV380 +10W, RT84/DM-1701).
2. Downloads all `.bin` artifacts and generates a `SHA256SUMS` file.
3. Creates a public GitHub Release at the tag, with auto-generated
   release notes (commit list since the previous tag) and the bins
   attached.

To remove a bad release: delete the tag both locally and on the
remote (`git tag -d <tag>; git push origin :refs/tags/<tag>`) and
delete the corresponding Release in the GitHub UI.

## Fork features (RT3S / MDUV380)

The RT3S has PTT, SK1, SK2, the channel knob and the keypad. There is no
top/orange button. Firmware "ORANGE" events are emulated with **SK1 + GREEN**.

### On-radio channel and zone setup — *main menu → Radio Setup*

Create FM channels with RX/TX frequencies, CTCSS/DCS tones, bandwidth and
zone assignment. Create and rename zones, change their channel membership,
and delete channels or zones from the radio. Set, change or disable the
power-on PIN on the radio; when it is enabled, channel and zone deletion ask
for the PIN and show a confirmation that defaults to **No**. The menu also
lets you update the radio callsign and DMR ID.

| | | |
|---|---|---|
| ![Radio Setup menu](docs/screens/radio_setup.png)<br>Radio Setup | ![New FM channel](docs/screens/new_fm_channel.png)<br>New FM channel | ![Zone list](docs/screens/edit_zones.png)<br>Select a zone to edit |
| ![New zone](docs/screens/new_zone.png)<br>Name a new zone | ![Zone actions](docs/screens/zone_edit.png)<br>Rename, edit channels or delete | ![Zone channel membership](docs/screens/zone_channels.png)<br>`*` marks channels in the zone |
| ![Power-on PIN](docs/screens/power_on_pin.png)<br>Set or disable the PIN | ![Delete channel confirmation](docs/screens/delete_channel.png)<br>Deletion starts with **No** selected | ![Callsign and DMR ID](docs/screens/callsign_dmrid.png)<br>Update radio identity |
| ![Radio Setup in night mode](docs/screens/radio_setup_night.png)<br>Radio Setup in night mode | | |

These are rendered examples using the fork's firmware fonts and menu styling,
not captures from a physical radio.

### EMCOM main screen — *default; Options → Display → Screen: Classic / EMCOM / EMCOM mono / EMCOM contr*

The channel and VFO screens use a layout modelled on professional and
military radios (`uiEmcom.c`). Everything has a fixed place and is left
aligned:

| Area | Content |
|---|---|
| Status bar | mode / TX / SCAN field, power, CTCSS/DCS or time slot, APRS beacon, GPS fix, volume, battery; RX is shown in the footer |
| S-meter | 32 segments, S9 and above in amber; mic level while transmitting |
| Channel | zone and `CH n/m`, channel number (16x32), name, frequency (`TX`, `REV`, `TA` marks); VFO: the frequency in 16x32 |
| Panel | FM: offset, RX/TX tone, squelch, bandwidth, TOT; DMR: TG/PC, CC, TS, contact. Receiving FM: level in dBm and S units plus a stable reserved repeater-distance row. Channel scan uses the parameter panel and the same distance row. DMR call: callsign, TG and two-line caller ID. Transmitting: elapsed time in 16x32 and the power level |
| EMCOM rows | APRS stations heard, unread APRS messages, Maidenhead locator, position (GPS, else the fixed location), last heard (DMR station, or the last APRS station with distance) |
| EMCOM rows (TX) | time-out timer bar with the remaining time (the last 10 s hatched, the countdown in an inverse chip), TX tone / bandwidth or TG / CC / TS and contact, the keys usable while transmitting |
| Footer | UTC time and date, `RX` / `TX` / `SCAN`, key / PTT lock, SOS, `TX OFF` when TX inhibit is on |

The EMCOM status bar always shows the battery (the clock is in the footer), so
*Options → Display →* **Time in header** only applies to the classic screen.
**Battery** selects percentage or voltage. **Visual volume** controls the
volume notification. When **UTC** is
set to **No**, the footer shows local time first and Zulu time second using
the trailing `Z` marker on the Zulu time; with **UTC = Yes**, it shows Zulu
time only.

The **Show dist** setting in *Options → Display* controls whether the repeater
distance is calculated on channel-mode standby, during FM channel reception,
and on the channel-scan parameter screen.
The `DIST` row remains reserved in those layouts and is blank when the setting
is off. With distance enabled, it shows `DIST --` when either location is
unavailable or invalid. It is not shown during FM VFO reception or DMR
reception; DMR reception keeps the extra middle row for the second line of
caller information. The operator position is taken from a valid GPS fix first,
with the configured location used as the fallback.

The same style covers the whole UI: menu title bars (accent, capitals,
list position), full-width selection, square boxes without shadows, soft
key bars with a green (GREEN key) and a red (RED key) field, the APRS RX,
SSTV and event log screens, message boxes and notifications (a card with
the kind as a word and a glyph shape: info disc, warning triangle, error
square, question diamond), and the SP7TEAM boot screen (when no custom
boot image is set).

By day the screen is dark; at night (the existing day/night switch and
auto-night) it uses a red-only palette that keeps night vision. VFO sweep,
dual watch and frequency-entry special modes keep the classic screen; channel
details remains in the EMCOM layout with its compact two-row detail panel.

Menus automatically use the selected screen style's palette. Saved custom themes
load in Classic mode; EMCOM, mono, and contrast use their built-in palettes
throughout the UI when selected. The Theme editor can apply a custom palette
for the current session. In *Options → Theme*, `*` loads the EMCOM palette into
a custom theme, `GREEN` applies it, and `SK2+GREEN` saves it for Classic mode.

#### Accessibility styles: EMCOM mono and EMCOM contr *(untested)*

Two more values of *Options → Display → Screen* (`◄` / `►` step through
Classic, EMCOM, EMCOM mono, EMCOM contr). Both are the EMCOM layout on every
screen (main, menus, APRS, SSTV, GPS, satellites, field tools) with another
palette, and both follow the day / night switch.

* **EMCOM mono**, for colour-blind users: white and grey shades on black
  (night: the red shades of the night palette). No state is shown by hue
  alone: idle is an outlined mode chip, `SCAN` is a solid chip, `RX` is shown
  in the green footer, and `TX` turns the whole status bar to inverse video (black text) with a black `TX`
  chip; S-meter segments above S9 are hollow (main and RSSI screens); a low
  battery shows `!` and the percentage in an inverse chip; no GPS fix draws
  `GPS` thin and grey; `SOS`, `TX OFF` and `TX` in the footer are inverse
  chips. Menus: grey preset, the selected row a white block. The band scope
  waterfall uses a brightness ramp.
* **EMCOM contr**, for low vision: white and yellow on black (night: amber and
  red-orange), all small text in the bold font, the channel frequency in 8x16
  under the name, a thicker S-meter, the selected row a solid yellow block,
  and the same shape cues as mono.

Saved custom themes load in Classic mode. The EMCOM variants use their
built-in style palettes across the theme-driven screens. Contrast ratios
(WCAG, text on its background): mono day 7.5–21, contrast day 19.6–21,
contrast night 6.0–10.3, mono night as the EMCOM night palette (1.9–6.3, kept
dim for night vision); `python3 docs/screens/palette_check.py` prints all of
them, also with a protanopia / deuteranopia simulation.

![EMCOM mono](docs/screens/emcom_mono.png)

![EMCOM contr](docs/screens/emcom_contrast.png)

**SOS:** `SK1+9` twice within 3 s (or the *SOS* quickkey action) starts APRS
position beacons with the emergency symbol and `EMERGENCY SOS` (3 at one
minute, then every two minutes) through the channel APRS configuration
(its QSY frequency when set), and a flashing banner; the same again stops it.
The beacons also go out while the Position, PACE, Coverage, Radio check,
Net control, Waypoints, Sked, GPS, APRS RX, Event log, Last heard or lock screen is open. On the TX,
satellite and SSTV screens, in menus and while editing they wait
(`SOS PAUSED` shows once) and go out as soon as you are back.

**Blackout / silent mode:** `SK1+5` on the channel / VFO screen (or the
*Blackout* quickkey action) for night or covert work, `BLACKOUT ON` / `OFF`
card. The backlight stays off until a key is pressed and then lights at 5 % for
the normal timeout; no key beeps, alert or RX / TX beeps, no voice prompts, RX /
TX LEDs off. TX (1750 Hz and DTMF included), receive audio, SOS beacons and the
on-screen alerts are unchanged (sked cards too, without the beep). Voice prompts
are not queued meanwhile, so nothing stale plays afterwards. The EMCOM footer shows a solid `BLK` chip. Not
kept over a power cycle: the radio always boots with your own backlight settings.

**Battery time left:** an estimate such as `~3h20` from the voltage trend of the
last 30 minutes (transmissions left out), on the right of the EMCOM footer when
nothing else is shown there and under the voltage on *Radio infos → Battery*.
`--` for the first 15 minutes, while charging and just after the charger is
plugged in or removed. Not on the classic main screen (no room in the header).

![Blackout](docs/screens/field_blackout.png)

![Battery time left](docs/screens/field_battery.png)

### Event log — *main menu → Event log*

The radio keeps a station log by itself: own transmissions (frequency,
duration), FM receptions of 2 s or more (frequency, duration, peak dBm),
DMR calls (callsign, TG), new APRS stations (with distance), APRS messages
in and out (and ACKs), DTMF sequences, SOS on / off and beacons, SSTV
pictures, and power-on. Each entry has its UTC time (GPS or CPS clock). The
log is a 64 KB ring in the SPI flash (2048 entries, the GPS NMEA log now
starts 64 KB later) and survives a power cycle.

On the radio: newest first, type field in colour, the selected entry in
full with its date in the footer; `0` then `GREEN` clears it (any other key
cancels). `#` pauses / resumes recording (the title shows `OFF`; the
switch itself is logged as `log off` / `log on`, so the gap is visible). On a computer:
`MDUV380_firmware/tools/opengd77_event_log.py --csv log.csv`.

Flash wear: an entry is one page program; a 4 KB sector is erased once per
2048 entries (once per pass of the ring). At the W25Q128's 100 000 erase
cycles that is about 200 million entries.

### Field tools — *main menu → PACE / Position / Coverage / Radio check / Net control*

Five screens for working in the field, also available as quickkeys, plus the
saved waypoints and the comms schedule (sked). The PACE, sked, waypoint,
Coverage and Radio check data lives in the last 64 KB of the SPI flash and
survives a power cycle.

| ![PACE plan](docs/screens/field_pace.png) | ![Position](docs/screens/field_position.png) |
|---|---|
| ![Coverage survey](docs/screens/field_coverage.png) | ![Radio check](docs/screens/field_radio_check.png) |

* **PACE plan**: Primary / Alternate / Contingency / Emergency channels.
  `1`–`4` (or `GREEN` on the selected slot) switch the radio to that
  channel, `*` stores the current channel in the selected slot (channel
  mode only), `0` then `GREEN` clears the slot, `#` opens the sked list.
  With a sked set, the strip (classic: the key bar) counts down to the next one.
* **Sked (comms schedule)** *(untested)*: up to 4 skeds — *PACE → `#`* or the
  *Sked* quickkey action. Each: every 15 / 20 / 30 min, 1–12 h or daily, from
  a UTC time (e.g. `HOURLY :00`, `EVERY 30M :15`, `DAILY 18:00`), 1–60 min long,
  optionally with a PACE slot or the current channel. List: `GREEN` edits
  (`▲` / `▼` field, `◄` / `►` value, `GREEN` save, `RED` cancel), `0` then
  `GREEN` deletes; rows show `ON` / `OFF` / `NOW` and the count-down. One
  minute before a sked: a `SKED in 1 min` card and a beep; at the start: a
  `SKED n NOW` card with the channel, a beep and `SYS SKED n` in the event log.
  On the channel / VFO screen `GREEN` on that card tunes to the sked channel;
  the radio never changes channel by itself. Needs the UTC clock (GPS / CPS);
  no beeps in a blackout.
* **Position**: own position in MGRS (large) and UTM, decimal degrees,
  locator, altitude, GPS fix / satellites / HDOP, sunrise and sunset, and
  distance and bearing to the waypoint; `*` marks the current position as
  the waypoint.
* **Coverage survey**: records the signal level with the GPS position every
  1–30 s (`#` changes the interval, `GREEN` starts / stops), up to 3840
  points, with a live graph and the session min / max. `0` then `GREEN`
  clears the memory. On a computer:
  `MDUV380_firmware/tools/opengd77_coverage.py` makes a coloured KML map,
  GPX or CSV.
* **Radio check**: every received over is measured (length, average and
  peak level) and rated readability / strength ("5 by 9"), with the last
  reports below. `0` then `GREEN` clears the reports.
* **Net control** *(untested)*: runs an EMCOM net. `GREEN` starts it
  (logged `NET START <channel>`); from then on every station heard on DMR
  (last heard list: callsign, else the DMR ID) or APRS checks in by itself
  (`NET IN <station>`). Each row: station, check-in time (UTC), time since
  last heard and `IN` (solid chip) or `QUIET` (outlined chip: not heard for
  the quiet limit, which also logs `NET QUIET <station>` once, beeps and
  shows a warning card, re-armed when the station is heard again). FM
  speakers cannot be identified: `*` adds `FM#1`, `FM#2`... at the current
  time, `GREEN` on an `FM#` row marks it heard now. `GREEN` on another row
  logs a QSO with report 59 (`QSO <station> 59`). `#` steps the quiet limit
  10 / 15 / 30 / 5 min (RAM, back to 10 after power off), `0` then `GREEN`
  ends the net (`NET END <n>`), `RED` leaves with the net still running.
  The roster holds 18 stations (RAM, not kept after power off); the event log
  keeps the whole history.

![Net control](docs/screens/field_net.png)

| ![Saved waypoints](docs/screens/field_waypoints.png) | ![Sked](docs/screens/field_sked.png) |
|---|---|

![Sked cards](docs/screens/field_sked_cards.png)

In **Last heard**, `*` logs a QSO with the selected station (report 59) and
shows *QSO logged*. QSOs and net events are event log entries of type `QSO`
and `NET` (`opengd77_event_log.py` exports them).

Every clear asks first: the key bar shows the question, `GREEN` confirms
and any other key cancels (you stay on the screen). The same goes for the
Event log (`0`) and Last heard (long `#`).

### Screenshots over USB

`MDUV380_firmware/tools/opengd77_screenshot.py -o screen.png` saves the radio
screen as a PNG (radio on, USB connected; `--count` / `--interval` for a
series, `--bgr` if red and blue are swapped).

### Radio guide — *Options → Radio guide*

The RT3S Radio Guide follows the selected radio language. Its topic index opens
11 operating reference pages: Channel, VFO, Modes & Locks, Channel Scan, VFO
Scan, Dual Watch, Band Scope, DMR, Side Keys, APRS, and QuickKeys. The QuickKeys
page lists the current SK2+digit assignments.

**Options → Radio guide** opens the topic index with Modes & Locks selected.
UP/DN or the rotary knob moves the selection; GREEN opens it; RED returns to
Options. Keys **1–9** open topics 1–9 and **0** opens topic 10. QuickKeys is
topic 11 and is reached with index navigation. On a topic page, UP/DN or the
rotary knob moves between topics, GREEN returns to the index with the selected
topic preserved, and RED returns to the original parent menu.

From an idle Channel screen, or from VFO with no frequency entry active, hold
GREEN to open the matching topic directly. Numeric channel and frequency entry
are not interrupted. Context entry is unavailable during Channel/VFO scanning,
Dual Watch, or a band-scope sweep: those existing operating-state handlers
consume GREEN and may stop the active operation. Stop the operation first and
open the guide through Options when needed.

| Options entry | Topic index |
|---|---|
| ![Radio guide in Options](docs/screens/menu_options_guide.png) | ![Radio Guide topic index](docs/screens/radio_guide_index.png) |

Night-theme index example: ![Radio Guide index in the night theme](docs/screens/radio_guide_index_night.png)

| Channel | VFO |
|---|---|
| ![Channel guide page](docs/screens/radio_guide_channel.png) | ![VFO guide page](docs/screens/radio_guide_vfo.png) |

| Modes & Locks | Channel Scan |
|---|---|
| ![Modes and locks guide page](docs/screens/radio_guide_modes_locks.png) | ![Channel scan guide page](docs/screens/radio_guide_channel_scan.png) |

| VFO Scan | Dual Watch |
|---|---|
| ![VFO scan guide page](docs/screens/radio_guide_vfo_scan.png) | ![Dual Watch guide page](docs/screens/radio_guide_dual_watch.png) |

| Band Scope | DMR |
|---|---|
| ![Band Scope guide page](docs/screens/radio_guide_band_scope.png) | ![DMR guide page](docs/screens/radio_guide_dmr.png) |

| Side Keys | APRS |
|---|---|
| ![Side Keys guide page](docs/screens/radio_guide_sidekeys.png) | ![APRS guide page](docs/screens/radio_guide_aprs.png) |

| QuickKeys |
|---|
| ![QuickKeys guide page](docs/screens/radio_guide_quickkeys.png) |

The topic index and 11 guide-page screenshots are generated by
`docs/screens/render_radio_guide.py` from firmware page definitions, localized
strings, and the 6×8 font. They show the native 160×128 layout scaled 3×. The
QuickKeys image uses representative examples: an empty slot, contact and zone
names, a menu entry, a menu entry with a direction function, built-in actions,
and a multi-press SOS action. The contact and zone examples use all 16 available
name characters. These sample values are illustrative; the radio page displays
the saved assignments in the current codeplug.

**Channel screen**

| Key | Action |
|---|---|
| KNOB | previous / next channel |
| UP/DN FM | Squelch |
| UP/DN DMR | TG/Contact |
| SK2+KNOB | previous / next zone |
| NUMBERS | enter a channel number in the current zone |
| GREEN | confirm the entered channel number |
| SK2+GREEN | open channel details |
| LONG # | toggle repeater reverse; swaps RX/TX frequencies |
| RED | switch to VFO |
| SK1+GREEN | open the Channel Quick Menu |
| SK2+UP/DN | TX Power |

The rotary knob, not UP/DN, changes channels. UP/DN in DMR advances the
selected RX Group contact only when the group has multiple contacts and no
manual talkgroup override is active. If an override or private call is active,
the first UP/DN press clears it without advancing the group index. With no
usable RX Group, UP/DN cannot choose a contact, but still clears an active
Channel-mode override. During a scan, the arrows follow the scan controls on
the Channel Scan or VFO Scan page. In normal operation, holding SK2 while
pressing UP/DN adjusts transmit power; holding SK2 and LONG UP selects the
highest available power setting. SK1+digit and SK2+digit shortcuts take
precedence over channel-number entry. GREEN confirms an entered number;
without one, GREEN opens the main menu and SK2+GREEN opens channel details.
SK1+GREEN opens Quick Menu (unless SK2 is also held). RED cancels a pending
channel number; SK1+RED changes the theme, and SK2+RED can restore the previous
talkgroup after a private call. LONG # disables talkaround and toggles reverse
repeater, swapping RX and TX frequencies. On DMR, reverse forces DMO; a channel
flagged Force DMO also uses DMO when reverse is off.

**VFO screen**

| Key | Action |
|---|---|
| KNOB | tune the selected RX or TX frequency by the configured step |
| SK2+KNOB | select RX (turn up) or TX (turn down) frequency to edit |
| NUMBERS | enter an eight-digit frequency; valid entry applies on digit eight |
| GREEN | complete a partial frequency entry with zeroes and confirm |
| UP/DN FM | Squelch |
| UP/DN DMR | TG/Contact |
| SK2+UP/DN | TX Power |
| RED | switch to Channel; cancel a partial frequency entry |
| LONG RED | switch between VFO A and VFO B |
| SK1+GREEN | open the VFO Quick Menu |
| SK2+GREEN | open Channel Details to edit the frequency step |

A valid eight-digit frequency applies as soon as the last digit is entered.
GREEN completes a shorter entry with trailing zeroes and confirms it; an
out-of-band frequency is rejected. For lower and upper scan limits, see the
VFO Scan section below. RED cancels a pending frequency entry; with no entry,
it switches to Channel. SK1+RED changes the theme, SK2+RED can restore the
previous talkgroup after a private call, and LONG RED switches between VFO A
and VFO B when the VFO is idle. With no frequency entry, GREEN opens the main
menu. SK1+GREEN opens the VFO Quick Menu; SK2+GREEN opens Channel Details.

To change the VFO frequency step, open Channel Details with SK2+GREEN, select
**Step Freq**, turn the knob to change the step, then press GREEN to save. This
is a menu setting rather than a direct key shortcut. The VFO Quick Menu also
contains a **VFO A/B** selector. In normal VFO operation, UP/DN adjusts FM
squelch or cycles DMR RX Group contacts. Cycling requires a configured group
with multiple contacts; an active talkgroup override is cleared without
advancing the group. With no RX Group, VFO UP/DN does not cycle contacts or
clear `overrideTG`, but it does clear private-call state. During a scan,
UP/DN follows the scan page's state-dependent controls. Band-scope controls are
described on their own page. SK2+KNOB switches the selected RX/TX input only in
normal VFO operation; scanning, Dual Watch, and Band Scope suppress that
selection shortcut.

**Modes & locks**

| Key | Action |
|---|---|
| SK2+* | switch between FM and DMR in normal Channel or VFO operation |
| * FM | switch between FM and FMN bandwidth |
| * DMR | toggle timeslot 1 / 2 and set a manual override |
| LONG * | clear the manual timeslot override |
| LONG 0 | mute / unmute audio |
| SK2+UP/DN | TX Power |
| MENU * | lock the keypad from the main menu |
| MENU # | toggle PTT lock from the main menu |
| SK2+* on the lock screen | unlock the keypad and PTT locks |
| RED | switch between Channel and VFO when idle |
| LONG GREEN | open the guide from idle Channel or VFO |

SK2+* has two state-dependent actions: it switches FM/DMR on an unlocked,
normal Channel or VFO screen, and it unlocks the keypad and PTT locks
from the lock screen. MENU * and MENU # take their lock actions while the main
menu is open. LONG SK2+UP jumps directly to the highest available transmit
power setting. RED switches between Channel and VFO only when frequency or
channel-number entry is not active; RED cancels those entries instead. In
normal operation, `*` in DMR changes the timeslot and sets a manual override;
LONG `*` clears that override. Scanning takes priority over the normal star and
arrow actions.

**Channel Scan**

| Key | Action |
|---|---|
| LONG UP (SK2 released) | Start scanning the current zone |
| UP or clockwise KNOB | While paused, advance one channel in the scan direction and resume |
| DN while moving | Reverse scan direction |
| DN while paused | Stop scanning; it does not reverse |
| * while fully paused | Add the active channel to the temporary nuisance list and resume |
| Any key | Stop scanning; the first press is consumed |
| SK2+UP/DN | Stop instead of running the arrow-key scan action |
| SK2 alone | Keep scanning and allow the backlight |
| SK1 while fully paused | Show channel settings while held |

LONG UP starts scanning the currently selected zone if it has at least two
eligible channels. In a regular zone, channels marked **Zone Skip** are
omitted. Selecting the **All Channels** virtual zone scans all codeplug
channels except those marked **All Skip**. If nuisance deletion leaves fewer
than two channels to scan, scanning ends. A new scan clears the temporary
nuisance list and starts in the forward direction.

UP and clockwise KNOB manually move only when scanning is in its short
signal-check pause or full signal pause. While the scanner is moving, they do
not make a manual step and automatic scanning continues. DN reverses direction
only in the moving state; during either pause state, DN stops the scan. The `*`
nuisance shortcut requires a fully confirmed signal pause (`SCAN_STATE_PAUSED`)
and SK2 released. It does not work during the short signal-check pause or while
the scan is moving. SK2+UP/DN stops the scan, while SK2 alone permits the
backlight. SK1 shows channel settings only during a full pause and only while
held. PTT also stops an active scan; that event does not start TX. Release and
press PTT again after scanning stops to transmit on the selected channel, if it
has a TX frequency. Holding PTT through scan shutdown lets TX begin once the
scan is inactive.

**Options → Radio Options → Scan Mode** selects **Stop**, **Pause**, or
**Hold**; **Scan Delay** sets the delay used by Pause and Hold. Stop exits on a
confirmed signal. Pause resumes after the configured delay, even if the signal
is still present. Hold stays on the signal until it clears, then waits the
configured delay before resuming. The factory defaults are Hold and 5 seconds.

In DMR, scanning loads each channel's configured RX Group and uses the current
channel-mode contact index when valid; an out-of-range index resets to zero,
and a channel without a usable RX Group uses its configured contact. The
scanner does not cycle every contact in each group. A manual talkgroup override
remains active while scanning and can limit which DMR traffic is accepted when
destination filtering is enabled; **None** accepts any destination.

**VFO Scan**

| Key | Action |
|---|---|
| First LONG UP from normal VFO | Enter scan setup; scanning is not active yet |
| Second LONG UP in setup | Start the frequency scan |
| NUMBERS in setup | Enter six digits for the lower limit, then six for the upper |
| GREEN during a partial limit | Fill the remaining digits of that limit with zeros |
| UP or clockwise KNOB | Step one frequency in the scan direction and continue/resume |
| DN | Reverse direction, including while paused |
| * while fully paused | Add the active frequency to the temporary nuisance list and resume |
| Any key | Stop the active scan; the first press is consumed |
| LONG DN when stopped | Exit setup and return to normal VFO mode |
| LONG RED when stopped | Switch VFO A/B and leave the scan screen |

Scan limits are stored separately for VFO A and VFO B. If either limit is
unset, setup defaults to the current RX frequency through 1 MHz above it. If
that upper endpoint is outside a supported band, firmware substitutes the
minimum of the next band, wrapping to the first band after the last. This can
make a wide interval near a band edge. The six-digit format is MHz with three
decimal digits (`145000` means 145.000 MHz). Enter six lower-limit digits,
followed by six upper-limit digits. GREEN pads a partial endpoint with trailing
zeroes; after the twelfth digit, firmware validates and saves both endpoints.
Reversed endpoints are sorted, a range narrower than one tuning step is
widened, and unsupported endpoints are rejected. Starting a scan moves to the
lower limit only if the current frequency is outside the saved range. With no
limits set, the guide displays the default RX-to-RX+1 MHz range.

The scan frequency increment is the VFO's **Step Freq** setting. Set it from
VFO mode with **SK2+GREEN → Channel Details → Step Freq** before scanning. The
separate **Radio Options → Scan dwell** setting controls how long the scanner
stays at each frequency; it does not change the frequency increment.

UP and clockwise KNOB advance by the configured step and continue scanning.
DN reverses direction even while paused; with SK2 held, UP/DN stop the scan
instead of performing their scan action. The `*` nuisance shortcut requires a
fully confirmed signal pause and SK2 released. It is available only in normal
VFO frequency-scan mode, not Dual Watch or Band Scope, and the temporary list
clears when a new scan starts. SK2 alone allows the backlight. Any other key
stops the scan and is consumed. While active, LONG DN is also a direction
change; stop scanning first, then LONG DN exits setup. LONG RED also stops an
active scan and is consumed; press it again to switch VFO A/B and leave the scan
screen. SK1+GREEN stops the scan and opens Quick Menu on release. If LONG #
stopped the scan, press LONG # again to open Band Scope. Holding SK1+SK2
temporarily swaps the VFO's RX/TX frequencies while held; it does not reverse
scan direction. PTT stops an active
scan without starting TX on that same event. Release and press PTT again after
it stops to transmit on the selected VFO's TX frequency; holding PTT through
scan shutdown lets TX begin once the scan is inactive.

In DMR VFO scan, frequency steps keep the VFO's configured contact and RX
Group selection; scanning does not cycle the group's contacts. A manual
talkgroup override also remains set. The DMR destination-filter setting
controls whether that selection limits received calls; **None** accepts any
destination.

**Dual Watch**

| Key | Action |
|---|---|
| LONG RED while idle | Switch between VFO A and B while configuring them |
| SK1+GREEN | Open the VFO Quick Menu |
| Quick Menu | Select Dual Watch with UP/DN, then press GREEN to start |
| Any keypad key or rotary input while active | Stop it; the input is consumed |
| PTT while active | Stop Dual Watch without starting TX |
| PTT after it stops | Transmit on the selected VFO's TX frequency |

Before starting, configure the RX and TX frequencies and mode for both VFO A
and VFO B. In normal VFO mode, use LONG RED to switch between A and B, tune
each one, then return to the VFO you want selected when Dual Watch stops. The
Quick Menu also has a VFO A/B selector.

Dual Watch alternates the single receiver between the two VFOs; it is not
simultaneous dual reception. While alternating, the screen shows both RX
frequencies labeled A and B. The current VFO being checked is not highlighted
between scan intervals. When a signal pauses the scan, the screen shows that
current VFO with its A/B label.

Dual Watch uses the shared **Scan Mode** and **Scan Delay** settings described
above. Stop exits on a confirmed signal; Pause resumes alternating after the
delay even if the signal remains; Hold waits for the signal to clear, then
waits the delay before alternating again. There is no separate pause or resume
key. Any key or rotary input stops Dual Watch and is consumed; press the key
again after it stops to tune, switch VFOs, or change frequency, power, squelch,
or mode. Pressing PTT ends Dual Watch first and does not start transmission on
that same event. The VFO selected when the watch stops is retained; release and
press PTT again to transmit on that VFO's configured TX frequency. Holding PTT
through scan shutdown lets TX begin once Dual Watch is inactive.

Dual Watch is a VFO operation mode and cannot run together with frequency
scanning or Band Scope. Stop the active VFO operation before starting Dual
Watch. Each VFO keeps its own FM or DMR configuration.

**Band Scope**

| Key or state | Action |
|---|---|
| LONG # in VFO | Open Band Scope; an active VFO scan or Dual Watch is stopped and replaced by the sweep |
| * while in Band Scope | Toggle full-height bars and waterfall |
| KNOB | Tune the sweep center frequency by the configured VFO Step Freq |
| SK1+KNOB | Change sweep resolution (measurement width per displayed bar) |
| SK2+KNOB | Change sweep span (the total range around the center) |
| UP/DN | Adjust sweep gain |
| SK2+UP/DN | Adjust the RSSI noise floor |
| SK1+0 | Tune the VFO to the strongest detected peak, when one is available |
| SK1+3 | Select the next valid band preset |
| Any other unhandled keypad key | Stop Band Scope; the stopping key is consumed |

The three tuning controls do different things. The unmodified rotary knob moves
the center frequency using the VFO's configured step. **SK1+KNOB** changes how
many pixels share each RSSI measurement, so it changes display resolution but
not the sweep range. **SK2+KNOB** changes the total sweep span around the
center; it does not change the VFO tuning step. The resolution starts at 8
pixels per measurement each time Band Scope opens. To change the center tuning
step, stop the sweep, then use **SK2+GREEN → Channel Details → Step Freq**.

UP/DN are the MDUV380 front up/down keys in Band Scope. SK2+UP/DN adjusts the
RSSI noise floor. SK1+0 and SK1+3 work only while the sweep is active. Pressing
RED or another unhandled key stops the sweep, and that key is consumed. It does
not also switch modes or open its usual menu. Press the desired key again after
the display returns to normal VFO operation. LONG # opens Band Scope from VFO
but does not close it when pressed again inside the scope.

Band Scope has no user pause or resume shortcut and does not stop on an active
signal like a channel scan. It sweeps continuously until a stopping input is
received. The generic handler contains a reset branch for SK1+UP/DN or
SK1+rotary, but those reset combinations are not reachable on the MDUV380
keypad: its front arrows arrive as `KEY_FRONT_UP/DOWN`, while SK1+rotary is
handled first as the resolution control. I found no usable on-radio reset for
gain/noise-floor settings in this target, so the guide does not claim one.

**DMR**

| Key or state | Action |
|---|---|
| # in DMR | Open numeric entry, initially set to TG; press # again to select PC or contact entry |
| GREEN in numeric entry | Apply the entered TG/private-call ID or selected contact as a temporary operating override |
| SK2+# in DMR | Open the contact quick list; select with UP/DN and press GREEN to apply the contact temporarily |
| UP/DN in Channel/VFO | Step RX Group contacts when the current group has more than one entry |
| UP/DN with a TG/PC override | In Channel, clear the override without advancing; in VFO, TG clearing requires a configured RX Group, while a private-call state can be cleared without one |
| SHORT SK2 during displayed DMR caller data | On release, adopt a differing received TG/private ID and, when needed, its timeslot and colour code |
| SK2+RED after a private call | Restore the saved talkgroup when one is available |
| * in DMR | Toggle timeslot 1/2 and set a manual timeslot override |
| LONG * in DMR | Clear the manual timeslot override and restore the contact's configured timeslot |
| XLONG SK2 | Hold to enter DMR monitor from Channel or VFO, including from FM; release SK2 to restore the prior radio mode and receive settings |
| SK2+GREEN → Channel Details → DMR CC | Edit the colour code; hold SK2 while pressing GREEN to save a channel change to the codeplug |

In numeric entry, `#` cycles the selector through TG, PC, and Select Contact.
Enter the ID with the number keys and press GREEN. Select Contact in this
screen cycles codeplug contacts with UP/DN; SK2+# instead opens the separate
contact quick list. In analog FM, `#` opens DTMF entry rather than the DMR
selector. The number-entry and quick-list paths set the current operating
destination; they do not rewrite the channel's contact or RX Group in the
codeplug.

UP/DN only advances an RX Group when it contains multiple contacts and no
manual destination override is active. In Channel mode, the first arrow press
clears an active TG/private-call override without advancing. With no usable RX
Group, Channel arrows still clear the override but cannot select a contact. In
VFO mode, an RX Group must be configured to step contacts or clear a TG
override; a private-call state can still be cleared without a group. During
DMR channel or VFO scanning, the current configured contact is retained rather
than cycling through the RX Group.

Timeslot and received-caller adoption are also operating overrides. `*` sets a
manual timeslot; LONG `*` clears it and recalculates the configured contact's
timeslot. SHORT SK2 applies a displayed caller's different TG/private ID,
timeslot, or colour code to the current operation. It does not directly save
that received colour code to the channel's codeplug record. To edit persistent
channel data, open Channel Details, select DMR CC, then hold SK2 while pressing
GREEN to write the change to the codeplug. In VFO Details the DMR CC applies to
the VFO settings, not to a codeplug channel. The DMR CC row is unavailable in
FM mode. `SK2+RED` restores the TG saved before a private call; it has no action
when the radio has no saved prior talkgroup.

DMR monitor requires a selected radio mode and is unavailable during tone
scanning. It can start when ordinary scanning is stopped or paused; in VFO Band
Scope it pauses the sweep. The radio saves the prior mode, squelch, colour code,
timeslot, and receive filters, then restores them when SK2 is released. From an
FM channel or VFO, monitor temporarily switches to DMR autodetection.

**Side keys**

| Key | Action |
|---|---|
| SHORT SK1 | Repeat the current voice prompt; stop playback if a prompt is already playing |
| HOLD SK1 | Details when voice prompts are enabled |
| SHORT SK2 | During a displayed DMR caller, adopt its TG/private ID and differing TS/CC on release |
| HOLD SK2 | Monitor with squelch off; release to restore the prior mode and receive settings |
| SK1+GREEN | open the quick menu |
| SK2+GREEN | open Channel Details |
| SK1+RED (short) | toggle day/night theme |
| SK1+RED (long) | clear the theme override; return to automatic theme |
| SK1+5 | blackout on / off |
| SK1+9 twice | Confirm SOS on/off with two presses within 3 seconds |
| SK2+DIGIT | run the QuickKey assigned to that digit |

SK1 short and extra-long prompt actions depend on voice prompts being enabled. A
short SK1 release repeats the current prompt, or stops playback if a prompt is
already playing. Holding SK1 temporarily displays channel settings and
receive/transmit details; holding SK1 longer speaks those details when prompts
are enabled. If speech is playing, the short-release or long-hold
prompt action stops it. Channel scan must be stopped or fully paused before
these displays are available.

SK2 short release adopts incoming DMR caller settings while caller data is
displayed and the received TG/private ID, timeslot, or colour code differs from
the transmit settings. When needed, the firmware applies a manual timeslot
override. With no active caller data, SK2 short has no caller-adoption action.
Monitor starts after holding SK2 and is momentary; DMR squelch and filtering are
disabled until release restores the saved receive settings. While monitor is
active, other input first exits the monitor and is consumed, so press the
desired shortcut again. SK1+GREEN opens Quick Menu on release; holding SK2 as
well invokes the existing battery prompt.
SK1+RED short toggles the day/night override; a long press clears that override
and returns to automatic theme selection. SK1+9 requires a second press within
three seconds to confirm either SOS on or SOS off; the first press only asks for
confirmation. APRS side-key operations are listed on the APRS page below.
In idle VFO operation, holding SK1+SK2 temporarily reverses RX/TX; releasing
either key clears it. That modifier takes precedence over the extra-long SK1
voice announcement.

**APRS**

| Key or setting | Action |
|---|---|
| SK1+1 | enable or suspend beaconing when a beacon mode is selected |
| SK1+2 | request one beacon in Manual, Auto or Smart mode |
| SK1+4 | toggle background APRS reception |
| Main menu → APRS RX | open the APRS receive viewer; this is a menu entry, not a fixed key combo |
| `#` / UP/DN in APRS RX | cycle Frames, Stations, Radar and Messages views; move through the selected list |
| `1` / GREEN in APRS RX | `1` starts a new message; GREEN opens a reply to the selected station/message |
| Options → APRS | set beacon mode, location, power, timing, comment and canned replies |
| Channel Details → APRS Config | assign an APRS codeplug profile to the current channel |
| Options → QuickKeys | assign APRS RX to a slot, then open it with SK2+DIGIT |

The fixed shortcuts have separate jobs. SK1+1 toggles the enabled/suspended
state; it does not select a beacon mode. SK1+2 requests one beacon rather than
starting periodic beaconing. That key is handled in Manual, Auto and Smart
mode, but not when mode is Off or PTT. Auto sends on its configured interval;
Smart sends according to movement and turn rules; Manual sends only when
requested. A send also requires beaconing enabled, a valid APRS configuration
for the current channel, a usable position and permission to transmit. The
current channel must have an APRS codeplug profile. DMR beaconing additionally
needs an APRS transmit frequency in that profile; otherwise the normal channel
transmit frequency is used when allowed. TX inhibit, an active scan, or another
APRS transmission prevents a beacon.

In **Options → APRS**, select **Mode** (Off, Manual, PTT, Auto or Smart) and
**Location**. A GPS-based position uses the radio's current GPS fix when
available; a stored fixed position can be used when there is no fix. Channel
location uses the coordinates saved in the selected channel's APRS profile.
**Comment** edits the beacon comment for the current channel and writes it back
to the codeplug; it is unavailable when that channel has no APRS profile.
**Replies** edits the 12 canned message texts stored in radio flash.

The APRS RX viewer is separate from background reception. **SK1+4** toggles
background APRS reception while the operator remains in the normal radio UI.
Opening **Main menu → APRS RX** displays frames and stations received by the
APRS receiver; it does not tune the radio to a preset frequency. Select an
appropriate FM receive channel first. Both background capture and the viewer
pause when the radio is not in analog FM receive, during transmission, or while
audio/voice prompts use the shared capture path. These APRS RX controls are
compiled for `PLATFORM_MDUV380`, including the standard and +10W images.
`#` cycles Frames, Stations, Radar and Messages, while UP/DN moves through
entries. On a frame, `*` shows its raw contents. In Stations or Messages, GREEN opens a reply to the selected station
or message; bulletins cannot be replied to. Press `1` to start a new message and
enter its recipient. Choose a canned reply and press GREEN to send it as-is, or
RIGHT to edit it first. A typed message can also be entered and sent from the
editor. Message sending requires the current channel's APRS profile and an
allowed transmit path. To reach APRS RX with **SK2+DIGIT**, first assign the
APRS RX menu entry to that QuickKey slot in **Options → QuickKeys**; no fixed
SK2+digit assignment is reserved for APRS.

### Quickkeys menu — *Options → Quickkeys*

Upstream already supports ten **SK2 + digit** quickkeys. This menu lists slots
`0`–`9` with their current assignment and lets you change them. The on-radio
**QuickKeys** guide page also lists the assignments stored in the current codeplug:

The guide page is a read-only reference. It displays the current saved
assignments, does not edit or run them, and reads the codeplug again when opened.
To assign or change a slot, use **Options → QuickKeys**: select a slot, cycle
the assignment with the knob or LEFT/RIGHT, then press GREEN to save; RED exits
and discards unsaved changes. Return to Channel or VFO and use **SK2+digit** to
run an assignment. A menu assignment shows its 1-based entry number; a trailing
`<` or `>` means the stored function sends LEFT or RIGHT to that entry. Empty
out-of-range contacts and invalid action IDs display the localized “None” label;
a contact entry that has no codeplug data displays its contact number. Unknown
menu IDs and unavailable zone entries retain their numeric IDs.

For an APRS RX shortcut, assign the APRS RX menu to a QuickKey slot, then use
**SK2+digit**; the guide page shows the assigned slot. There is no fixed APRS RX
key combo.

| Key | Action |
|---|---|
| ▲ / ▼ or a digit | select slot |
| channel knob | cycle the assignment |
| GREEN | save changed slots (marked `*`) and exit |
| RED | discard changes and exit |

Besides the standard menu entries (RSSI, Last heard, Zones, Contacts, Radio
info, Satellite, GPS and APRS), this build offers APRS RX, Event log, PACE and
SSTV menu entries where those features are enabled. Fork **actions** include:

| Action | Result | Built-in key |
|---|---|---|
| APRS beacon | Send a beacon when APRS beaconing is configured | `SK1 + 2` |
| APRS on/off | Toggle APRS beaconing | `SK1 + 1` |
| Day/Night | Change the display theme | `SK1 + RED` |
| Band scope | Open VFO band scope from Channel or VFO; unavailable while transmitting | `LONG #` in VFO; no direct Channel combo (`LONG #` reverses the repeater there) |
| Scope: tune to peak | Tune VFO to the strongest carrier during a sweep | `SK1 + 0` while sweeping in VFO |
| APRS RX on/off | Toggle background APRS receive | `SK1 + 4` |
| SOS | Request SOS; use the action twice to start and stop | `SK1 + 9` twice |
| Blackout | Toggle blackout / silent mode | `SK1 + 5` |
| Position | Open the Position menu | No fixed key combo |
| Coverage | Open the Coverage menu | No fixed key combo |
| Radio check | Open the Radio Check menu | No fixed key combo |
| Net control | Open the Net Control menu | No fixed key combo |
| Waypoints | Open saved GPS waypoints | GPS waypoint page `*` |
| Sked | Open the PACE schedule | PACE `#` |
| Decoders | Open the DTMF / CW / STQC decoders | No fixed key combo |
| DMR SMS | Open the DMR SMS inbox | No fixed key combo |

Some actions and menu entries depend on the corresponding firmware feature.
Band scope can be launched by a QuickKey from Channel mode, but the direct
`LONG #` band-scope shortcut is available only in VFO mode.

Actions are stored as out-of-range contact indices. Upstream firmware ignores
these, so going back to upstream with the same codeplug is harmless.

### VFO band scope / waterfall

Start it with long `#` in VFO mode. `*` toggles between waterfall and bars.

* **Peak hold**: a dot above each bar marks the recent maximum. It decays a
  little every sweep.
* **Strongest-signal marker**: a small triangle at the top of the scope marks
  the strongest carrier of the last sweep.
* **`SK1 + 0`**: re-centre the VFO on that carrier, rounded to the VFO step.
  The waterfall history slides along instead of being cleared.
* **`SK1 + 3`**: jump to the next band preset. The presets are 144.800 APRS,
  145.500 2 m, 401/403/405 MHz radiosondes, 433.925 LPD, 438.800 70 cm
  repeaters and 446.100 PMR446. Each
  press goes to the next preset above the current frequency and wraps around
  after the last one.

### Fox-hunt mode — *RSSI screen*

Press `#` on the RSSI screen to toggle it.

* A short beep every 0.6 s. Its pitch rises with the signal: 300 Hz at
  −130 dBm, 2.4 kHz at −40 dBm.
* **Max-hold**: the strongest reading so far is shown as `Max: … dBm` and as a
  marker on the S-meter.
* With a GPS fix, the position of that maximum is stored. The screen then shows
  the distance and bearing from where you are now (`Max @ 120m 045 deg`).
* `0` resets the max-hold.

### GPS screen — *main menu → GPS*

Six pages in the EMCOM style (`▲▼` page, number in the title bar): status,
signal, sky plot, position / course, waypoint, trip. The classic style keeps
its five pages as they were (no status page).

| ![GPS status](docs/screens/gps_status.png) | ![GPS signal](docs/screens/gps_signal.png) | ![GPS sky plot](docs/screens/gps_sky.png) |
|---|---|---|

The receiver does not tell which satellites it uses for the fix, so the pages
tell satellites **with a signal** (SNR above 0) from satellites only **in
view**: `GPS 8/10` in the strip = 8 heard of 10 in view.

* **Status (1/6)**: fix state as a big field (`3D FIX` green, `2D FIX` amber,
  `NO FIX` red), the GPS UTC time, or while there is no fix the **search
  time** since the GPS was turned on or lost its fix (measures the time to
  first fix). Latitude / longitude (5 decimals, from the GPS), Maidenhead
  locator, altitude, HDOP with a word (`GOOD` up to 2, `FAIR` up to 5, else
  `POOR`), speed, course (when moving), `TTFF` of the last search, GPS date,
  `NMEA>USB` in the NMEA mode. GPS off: says so, `SK2`+`GREEN` turns it on
  (`SK2`+`RED` turns it off, on any page).
* **Signal (2/6)**: one bar per satellite, strongest first, SNR in dB-Hz
  (dotted lines every 10, denser at 30), the PRN number under each bar
  (two staggered rows when many). **GPS bars are solid, BeiDou bars hatched**
  (also blue / red; the shapes keep them apart in the red night palette and
  for colour-blind users); a satellite in view without a signal is a low
  hollow box with a grey number. Up to 24 bars, `+N` for the rest. Before
  the first satellites: *No satellites yet* with the search time.
* **Sky plot (3/6)**: north up, horizon and 30° / 60° rings (labelled where
  free), **GPS = discs, BeiDou = squares, filled with a signal, hollow
  without**; PRN numbers beside the satellites with a signal where they do
  not collide (strongest first). Right column: fix state, HDOP, legend.
* Pages 4–6: position / course, waypoint, trip computer (classic drawing).

### Waypoint page — *GPS menu, second-to-last page*

* Press **GREEN** to mark the current position (needs a GPS fix). The waypoint
  is kept in RAM until power-off.
* The page shows the distance and bearing back to the waypoint, plus an arrow:
  * when moving, the arrow is relative to your direction of travel (ahead = up);
  * when standing still, it is north-up.
* Within 5 m of the waypoint the arrow turns into a dot.
* **`#`** opens a keypad editor for the waypoint, for example to enter a
  radiosonde landing prediction from SondeHub:
  * coordinates are in decimal degrees;
  * `#` types the decimal point and `*` toggles the minus sign (S / W);
  * ▲ / ▼ switch between the lat and lon fields, RED deletes a character;
  * GREEN sets the waypoint.
* **`*`** opens the **saved waypoints** *(untested)* (also the *Waypoints*
  quickkey action): 8 named positions kept in the flash, each row with its
  distance, compass point and a north-up arrow from the GPS fix (`--` without
  a fix, `>` on the current target):
  * GREEN navigates: sets the waypoint and shows this page;
  * `*` saves the current position (`WP1`..`WP8`), `#` types lat / lon (same
    keypad entry as above) into a free slot;
  * ► renames (A-Z, 0-9, `-`), `0` then GREEN deletes;
  * on the APRS RX stations / radar view, long `*` sets a station as the
    waypoint and saves it under its callsign;
  * `MDUV380_firmware/tools/opengd77_coverage.py --waypoints wpts.gpx` exports
    them to a GPX file.

### Radiosonde hunting

The radio cannot decode RS41 / M20 telemetry. Its only digital audio path to
the MCU runs at 8 kHz through a voice-band filter, while the sondes send
4800 / 9600 bd GFSK. You can still find a sonde:

1. Find the carrier: VFO → long `#` → `SK1 + 3` to the 401/403/405 MHz presets.
   Use `SK2 + ▲` to widen the span to 2 MHz.
2. Tune to it with `SK1 + 0`.
3. Enter the landing prediction as a waypoint: GPS → waypoint page → `#`.
4. Close in with fox-hunt mode on the RSSI screen.

### APRS receive — *main menu → APRS RX (or `9` on the RSSI screen); background: `SK1+4`*

A software AFSK 1200 demodulator runs on the FM RX audio the HR-C6000
sends over I2S (8 kHz): mark/space correlators, four slicers covering
de-/pre-emphasis tone twist, DPLL bit clock, NRZI, HDLC, AX.25 FCS check.
It only owns the I2S while nothing else needs it (beeps, voice prompts,
DMR audio and TX take over and the capture restarts by itself).

From Channel or VFO, APRS RX has no reserved direct key combination: open it
from the main menu or assign its menu entry in **Options → QuickKeys**. The
RSSI screen has a separate `9` shortcut (with SK2 released) that works only
while that screen is open. The APRS RX screen has four views, cycled with `#`.
The status strip under the title shows the decoder
state (`RX` with the audio level, `PAUSE`, `NO CLK`, or `FM ONLY` on a DMR
channel), the frames decoded / with errors (`OK42 E3`) and, on the right, the
frequency it listens on (`144.800`, the channel / VFO RX frequency). The view
number sits right in the title bar; `MSG n` takes its place while there are
unread messages.

* **frames** — last 8 frames; `*` shows the selected one raw (full TNC2
  line + hex dump),
* **stations** — last heard stations / objects with distance, bearing, age,
  speed and course,
* **radar** — north-up plot around your position, auto range; the GPS
  waypoint is drawn as a square, `*` makes the selected station the waypoint,
* **messages** — APRS messages to you (acknowledged automatically, about 2 s
  later), bulletins and your own messages with their state (`...` waiting,
  `ACK`, `REJ`, `FAIL`, `noTX`). `GREEN` replies to the selected message, or
  starts a message to the station selected in the stations / radar view
  (`1`: to a callsign typed on the keypad). Pick the text: `GREEN` sends a
  canned text (`QSL`, `73`, `Roger`...) as it is, `►` opens it in the text
  editor first, the top row types a new one, `*` changes the recipient.
  After sending the screen goes back to the messages (the new one on top)
  with a `Sending to …` notification. Sent messages are retried
  every 30 s, 3 times at most. Your call is the radio name + the SSID of the
  channel APRS configuration, TX goes to its QSY frequency when set.

The DTMF (Goertzel, twist / energy checks), CW (repeater IDs, with WPM and
tone) and STQC selcall decoders have their own screen, *main menu → Decoders*.

Positions are decoded from uncompressed, compressed and Mic-E reports,
objects and items. Own position: GPS fix, else the location from the
settings. `SK1+4` on the VFO / channel screen (or the *APRS RX on/off*
quickkey action) keeps decoding in the background and pops a short
notification (`SP7ABC-9 12.3km`) per frame, DTMF sequences and APRS
messages; the setting survives a power cycle. The decoders and the parser
are hardware independent and have host tests
(`make -C MDUV380_firmware/tests/aprs_rx`).

### Satellites — *main menu → Satellite*

Pass predictions from the TLEs in the codeplug (CPS), Doppler corrected RX /
TX. In the EMCOM style the four views share the fork look (title with the
view number, status strip, key bar):

| ![Satellite list](docs/screens/sat_list.png) | ![Selected satellite](docs/screens/sat_selected.png) |
|---|---|

* **List (1/4)**: the strip shows **where the observer position comes
  from** — `GPS` (GPS on with a fix; the fix is written to the location
  setting) or `MANUAL` (typed in) — and the short lat / lon. Rows: name, AOS
  time (`NOW` while in view), maximum elevation. `▲▼` scroll, `GREEN` opens
  the top row (`SK2`+`GREEN`: wake-up alarm before AOS), **`*` edits the
  position**: Radio infos → Location opens, type `DD.DDDD DDD.DDDD`
  (13 digits; while typing `▲`/`▼` = N/S, with `SK2` E/W), `GREEN` saves,
  `SK2`+`GREEN` turns the GPS on, `RED` comes back to the list and the
  passes are predicted again for the new position. The Location page shows
  these keys in its key bar.
* **Selected satellite (2/4)**: AZ / EL, Doppler corrected RX / TX,
  power, countdown `AOS in` / `LOS in` and maximum elevation. `1` / `2` /
  `3` pick the voice / APRS / other frequency, on the ISS `4` picks its SSTV
  downlink 437.550 FM (RX only, not in the codeplug), `9` opens SSTV with the
  Doppler retune running, `#` jumps to the next satellite in view.
* **Sky plot (3/4)** and **pass details (4/4)** (`▲▼` switch views, `◄►`
  step through the passes, `RED` back to the list).

### SSTV receive — *main menu → SSTV*

Picture receive on FM: Robot 36/72, Martin M1/M2, Scottie S1/S2,
PD 90/120/180 (the ISS uses PD 120 on 145.800). The mode comes from the VIS
header, every line is re-timed on its sync pulse, the picture is scaled to
160x120 and drawn as it arrives under a status line (mode, line, audio
frequency). `0` clears and waits for the next picture, `GREEN` / `RED`
leave; also available as a quickkey. While the screen is open APRS / DTMF /
CW decoding is paused (the SSTV decoder borrows their memory), and so are
APRS beacons and message replies.

* **Frequency**: `UP` / `DOWN` step through the channel / VFO the screen was
  opened on, ISS 145.800, 437.800 and ISS SSTV 437.550 (FM, wide, no
  CTCSS). The presets are RX only (PTT just beeps); leaving the screen goes
  back to the channel.
* **Doppler**: on the satellite screen select a satellite and press `9`.
  SSTV opens on that satellite's frequency (on the ISS press `4` first for
  437.550) and keeps the Doppler retune running once a second (TLE, clock
  and position needed, as for the satellite screen). On 2 m FM it matters little (±3.5 kHz); on 70 cm
  (±10 kHz) it keeps the signal in the filter.
* **Saved pictures**: every picture of 30 lines or more is saved to the SPI
  flash with its UTC time, mode and frequency; the 8 newest are kept
  (320 KB taken from the end of the GPS NMEA log). Download them as PNG on
  [sp7tq.pl/rt3s/narzedzia](https://sp7tq.pl/rt3s/narzedzia/#sstv) (SSTV tab)
  or with `tools/opengd77_sstv.py -d pictures/`.

### Volume indicator

The header of the VFO / channel screens shows the volume knob position as
4 bars left of the GPS label (`x` when muted; on the EMCOM screen the unlit
bars are drawn dim at full height). The pop-up bar shown while
turning the knob is the upstream *Options → Display → Visual volume*
option.

On RT3S / MDUV380, analogue FM also uses the AT1846S's internal audio gain
over the lower half of the knob range, making the quietest settings quieter.
The existing C6000 gain control remains in place; DMR volume behavior is
unchanged. The AT1846S remains at its stock gain while APRS RX, the tone
decoders or SSTV are capturing audio for the HR-C6000 I2S input.

### Volume lock

The keypad lock (`*` on the main menu, or *Auto lock*) also locks the volume
knob, as in the Radiofoundry firmware: the knob is read by the firmware (it
is not in the audio path), so while the keypad is locked the volume stays
where it was and turning the knob only shows `Volume locked` (at most every
3 s). Unlocking hands the volume back to the knob, at its current position.
The knob still switches the radio off. *Options → General → Vol lock* `Off`
keeps the knob working with the keypad locked (the PTT lock alone never locks
the volume).

### GPS log to GPX

With the GPS mode set to *On+Log* the firmware records NMEA into the last
2 MB of the SPI flash. `MDUV380_firmware/tools/opengd77_gps_log_to_gpx.py
-o track.gpx` downloads it over USB (pyserial) and writes one GPX track
segment per logging session.

### Trip computer — *GPS menu, last page*

The radio collects these in the background, whatever screen is shown. They
are kept in RAM only:

* distance travelled;
* moving time;
* average and maximum speed;
* altitude gain and loss.

Only movement above about 2 km/h is counted, so GPS jitter while you stand
still is ignored. Altitude changes under 5 m are ignored as noise. A
**long GREEN** press resets the trip.

Plans and the on-radio test checklist are in [`PLANS/`](PLANS/). A Polish how-to is in [`PLANS/rt3s_instrukcja_pl.md`](PLANS/rt3s_instrukcja_pl.md).

## Local experiments

Branches under `feature/*` may contain in-progress experiments (for
example, converting the existing VFO sweep mode in
`MDUV380_firmware/application/source/user_interface/uiVFOMode.c` into a
proper scrolling waterfall display). These are not endorsed by upstream
and may be broken at any commit.

— 73, Marcin SP7TQ
