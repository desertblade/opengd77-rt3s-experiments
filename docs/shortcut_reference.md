# Radio shortcut reference

This document collects detailed operating shortcuts that supplement the
on-radio Radio Guide.

## Channel screen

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

## VFO screen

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

## Modes & locks

| Key | Action |
|---|---|
| SK2+* | switch between FM and DMR in normal Channel or VFO operation |
| * FM | switch between FM and FMN bandwidth |
| * DMR | toggle timeslot 1 / 2 and set a manual override |
| LONG * | clear the manual timeslot override |
| LONG 0 | mute / unmute audio |
| SK2+UP/DN | TX Power |
| MENU + * | lock the keypad from the main menu |
| MENU + # | toggle PTT lock from the main menu |
| SK2+* on the lock screen | unlock the keypad and PTT locks |
| RED | switch between Channel and VFO when idle |
| LONG GREEN | open the context-specific guide page; see the state table below |

SK2+* has two state-dependent actions: it switches FM/DMR on an unlocked,
normal Channel or VFO screen, and it unlocks the keypad and PTT locks
from the lock screen. MENU + * and MENU + # take their lock actions while the main
menu is open. LONG SK2+UP jumps directly to the highest available transmit
power setting. RED switches between Channel and VFO only when frequency or
channel-number entry is not active; RED cancels those entries instead. In
normal operation, `*` in DMR changes the timeslot and sets a manual override;
LONG `*` clears that override. Scanning takes priority over the normal star and
arrow actions.

LONG GREEN opens the Radio Guide page for the current operating context:

| Operating state | LONG GREEN behavior |
|---|---|
| Channel idle | Open the Channel guide |
| Channel scanning | Stop scanning and open the Channel Scan guide |
| VFO idle, no frequency entry active | Open the VFO guide |
| VFO scan setup | Open the VFO Scan guide |
| VFO scanning | Stop scanning and open the VFO Scan guide |
| Dual Watch | Stop Dual Watch and open its guide |
| Band Scope | Stop the sweep and open its guide |

Short GREEN stops an active Channel or VFO scan. Numeric channel and frequency
entry are not interrupted by LONG GREEN.

On the topic index, keys **1–9** open topics 1–9 and **0** opens topic 10.
**LONG 1** opens topic 11, APRS; a short **1** still opens topic 1.

## Channel Scan

| Key | Action |
|---|---|
| LONG UP (SK2 released) | Start scanning the current zone |
| UP or clockwise KNOB | While paused, advance one channel in the scan direction and resume |
| DN while moving | Reverse scan direction |
| DN while paused | Stop scanning; it does not reverse |
| * while fully paused | Add the active channel to the temporary nuisance list and resume |
| ANY KEY | Stop scanning; the first press is consumed |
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

## VFO Scan

| Key | Action |
|---|---|
| First LONG UP from normal VFO | Enter scan setup; scanning is not active yet |
| Second LONG UP in setup | Start the frequency scan |
| NUMBERS in setup | Enter six digits for the lower limit, then six for the upper |
| GREEN during a partial limit | Fill the remaining digits of that limit with zeros |
| UP or clockwise KNOB | Step one frequency in the scan direction and continue/resume |
| DN | Reverse direction, including while paused |
| * while fully paused | Add the active frequency to the temporary nuisance list and resume |
| ANY KEY | Stop the active scan; the first press is consumed |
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
fully confirmed signal pause (not the short signal-check pause) and SK2
released. It is available only in normal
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

## Dual Watch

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

## Band Scope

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
| ANY KEY | Stop Band Scope; the stopping key is consumed |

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

## DMR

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
| HOLD SK2 | Enter DMR monitor from Channel or VFO, including from FM |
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
timeslot, and receive filters. From an FM channel or VFO, monitor temporarily
switches to DMR autodetection.

## Side keys

| Key | Action |
|---|---|
| SHORT SK1 | Repeat the current voice prompt; stop playback if a prompt is already playing |
| HOLD SK1 | Show channel settings and receive/transmit details while held |
| XLONG SK1 | Announce those details; requires voice prompts enabled |
| SHORT SK2 | During a displayed DMR caller, adopt its TG/private ID and differing TS/CC on release |
| HOLD SK2 | Enter DMR monitor |
| SK1+GREEN | open the quick menu |
| SK2+GREEN | open Channel Details |
| SK1+RED (short) | toggle day/night theme |
| SK1+RED (long) | clear the theme override; return to automatic theme |
| SK1+5 | blackout on / off |
| SK1+9 twice | Confirm SOS on/off with two presses within 3 seconds |
| SK2+DIGIT | run the Quickkey assigned to that digit |

SK1 short-release and extra-long announcement actions require voice prompts to
be enabled. A short SK1 release repeats the current prompt, or stops playback
if a prompt is already playing. Separately, holding SK1 displays channel
settings and receive/transmit details while held; the visual display does not
require voice prompts. An extra-long SK1 hold announces those details when
prompts are enabled. If speech is playing, either prompt action stops it.
Channel scan must be stopped or fully paused before the visual details can be
displayed.

SK2 short release adopts incoming DMR caller settings while caller data is
displayed and the received TG/private ID, timeslot, or colour code differs from
the transmit settings. When needed, the firmware applies a manual timeslot
override. With no active caller data, SK2 short has no caller-adoption action.
Monitor starts when SK2 is held and is momentary; DMR squelch and filtering are
disabled temporarily, with saved receive settings restored when monitoring ends.
While monitor is active, other input first exits the monitor and is consumed, so
press the desired shortcut again. SK1+GREEN opens Quick Menu on release; holding
SK2 as well invokes the existing battery prompt.
SK1+RED short toggles the day/night override; a long press clears that override
and returns to automatic theme selection. SK1+9 requires a second press within
three seconds to confirm either SOS on or SOS off; the first press only asks for
confirmation. APRS side-key operations are listed on the APRS page below.
In idle VFO operation, holding SK1+SK2 temporarily reverses RX/TX; releasing
either key clears it. That modifier takes precedence over the extra-long SK1
voice announcement.

## APRS

| Key or setting | Action |
|---|---|
| SK1+1 | enable or suspend beaconing when a beacon mode is selected |
| SK1+2 | request one beacon in Manual, Auto or Smart mode |
| SK1+4 | toggle background APRS reception |
| Main menu → APRS RX | open the APRS receive viewer; this is a menu entry, not a fixed key combo |
| `9` on the RSSI screen | open the APRS receive viewer |
| `#` / UP/DN in APRS RX | cycle Frames, Stations, Radar and Messages views; move through the selected list |
| `1` / GREEN in APRS RX | `1` starts a new message; GREEN opens a reply to the selected station/message |
| Options → APRS | set beacon mode, location, power, timing, comment and canned replies |
| Options → APRS → Global | select a global beacon profile or choose Off to use the channel profile |
| Channel Details → APRS Config | assign an APRS codeplug profile to the current channel |
| Options → Quickkeys | assign APRS RX to a slot, then open it with SK2+DIGIT |

The fixed shortcuts have separate jobs. SK1+1 toggles the enabled/suspended
state; it does not select a beacon mode. SK1+2 requests one beacon rather than
starting periodic beaconing. That key is handled in Manual, Auto and Smart
mode, but not when mode is Off or PTT. Auto sends on its configured interval;
Smart sends according to movement and turn rules; Manual sends only when
requested. A send also requires beaconing enabled, a valid APRS configuration
for the current channel, a usable position and permission to transmit. The
channel needs an APRS codeplug profile or a global profile must be selected.
Global profiles require a transmit frequency and can beacon during channel or
VFO scans. Automatic global beacons wait while the channel is busy or a scan is
paused on a signal. Tone scans and VFO sweeps pause beaconing. DMR beaconing
also requires an APRS transmit frequency. With a channel profile, the normal
channel transmit frequency is used when permitted and no APRS frequency is set.

In **Options → APRS**, select **Mode** (Off, Manual, PTT, Auto or Smart) and
**Location**. A GPS-based position uses the radio's current GPS fix when
available; a stored fixed position can be used when there is no fix. Channel
location uses the coordinates saved in the selected channel's APRS profile.
**Comment** edits the beacon comment in the selected channel or global profile
and writes it back to the codeplug.
**Replies** edits the 12 canned message texts stored in radio flash.

The APRS RX viewer is separate from background reception. **SK1+4** toggles
background APRS reception while the operator remains in the normal radio UI.
Opening **Main menu → APRS RX** displays frames and stations received by the
APRS receiver; the RSSI screen also opens it with `9`. It does not tune the radio
to a preset frequency. Select an appropriate FM receive channel first. Both background capture and the viewer
pause when the radio is not in analog FM receive, during transmission, or while
audio/voice prompts use the shared capture path. These APRS RX controls are
compiled for `PLATFORM_MDUV380`, including the standard and +10W images.
`#` cycles Frames, Stations, Radar and Messages, while UP/DN moves through
entries. On a frame, `*` shows its raw contents. In Stations or Messages, GREEN opens a reply to the selected station
or message; bulletins cannot be replied to. Press `1` to start a new message and
enter its recipient. Choose a canned reply and press GREEN to send it as-is, or
RIGHT to edit it first. A typed message can also be entered and sent from the
editor. Message sending uses the channel's APRS profile or falls back to a valid
global profile and requires an allowed transmit path. To reach APRS RX with
**SK2+DIGIT**, first assign the APRS RX menu entry to that Quickkey slot in
**Options → Quickkeys**; no fixed
SK2+digit assignment is reserved for APRS.
