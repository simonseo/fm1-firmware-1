# K-WASUB · FM1 modern Bass firmware

**A modern bass synth for the M-VAVE FM-1**: DnB, dub, dubstep, techno. Live wobble, reese, sub, 808, an EQ, a morph between four sounds, effects on the keys. Free and open source (GPL-3.0).

<p align="center">
<img src="design/screens/nav-home-1.png" width="180" alt="The Play page in CLASSIC mode">
<img src="design/screens/shift-0.png" width="180" alt="The Play page in SHIFT mode: 12 settings in 3 columns">
<img src="design/screens/nav-seq-2.png" width="180" alt="The Piano Roll">
<img src="design/screens/nav-sel-1.png" width="180" alt="The Filter page">
</p>

> **This is a fork** of [Guizmoh/K-WASUB_Firmware_for_FM1](https://github.com/Guizmoh/K-WASUB_Firmware_for_FM1), with a reworked interface. Version **1.2.22b (BETA)**: tested in the emulator and by automatic tests, **not yet on a real FM-1**. For the original firmware, use [Guizmoh's repository](https://github.com/Guizmoh/K-WASUB_Firmware_for_FM1) and [site](https://guizmoh.github.io/K-WASUB_Firmware_for_FM1/).

The pages are online at **[simonseo.github.io/fm1-firmware-1](https://simonseo.github.io/fm1-firmware-1/)**. The links below show their source on GitHub; to use them offline, [download the repository](https://github.com/simonseo/fm1-firmware-1/archive/refs/heads/main.zip), unzip it, then open them.

| | |
|---|---|
| 🎛 **Try it** (browser) | [`emulator/index.html`](emulator/index.html) |
| ⬇️ **Install** on the FM-1 | [`installer.html`](installer.html) (Chrome or Edge, USB) · or `install/INSTALL-Windows.bat` / `install/INSTALL-Mac.command` / `install/INSTALL-Linux.sh` |
| 📖 **Manual** (illustrated) | [`manual.html`](manual.html) |
| 🧾 **Cheat sheet** (one page, printable) | [`cheatsheet.html`](cheatsheet.html) · [PDF](cheatsheet.pdf) |
| 💾 **Back up and restore** your sounds | [`data.html`](data.html) (Chrome or Edge, USB) |
| 🗺 **Specifications** | [`docs/SPECIFICATIONS.md`](docs/SPECIFICATIONS.md): done, to do, ideas |
| 📜 Technical notes | [`docs/TECHNICAL-NOTES.md`](docs/TECHNICAL-NOTES.md) |

## What this fork changes

Compared with the original 1.2.21b:

- **One job per knob, on every page**: `K1`–`K4` change the settings in view, `SELECT` scrolls to the others, `ALGO` changes tab, `PRESETS` goes through the sounds (on the SEQ pages, the patterns).
- **SHIFT mode**: the tabs are Play, FX, Filter, Env, LFO and Edit, and each page button opens its own. Hold `HOME` to switch between SHIFT and CLASSIC.
- **Help that explains**: hold `GLO` for 1 second. It says what the selected setting does and what its current value means.
- **Simpler holds**: the other timed holds all take 2 seconds. Undo and redo are `SAVE` held + `OCT−` / `OCT+` only. The [cheat sheet](cheatsheet.html) lists them all.
- **Random patterns**: hold `SEQ` for a new bass line (on Drum Sequencer a beat, on Groove Generator both). It goes in an empty pattern, never over one of yours.
- **New look**: one layout in six colour themes, with names in Title Case. No start screen: it opens on Play.
- **English only**.

The DIODE and BAND 24 filters and the DIODE ACID and TIGHT WOBBLE sounds of the original 1.2.21b are included; its VIOLET palette is not.

## Key features

1. **9 engines** per oscillator (Analog, **808**, CS, Wave, **FM 4 operators**, **Growl**, **Additive**, Phase, Sync), each with a 4th setting: **Fold** (CS: **Ring**, 808: **Click**, FM: **Algo**, 8 ways to wire the operators).
2. **Drum sequencer with conditions & parameter locks** (on the bass too: hold a step, turn a knob) and **automation** (hold REC while it plays and turn any knob; hold REC alone for 2 seconds to erase): 8 tracks (808, 909, dub techno, acoustic kits), chance and trig conditions on every step, black keys choose the instrument, white keys (pads) place its steps, OCT−/OCT+ turn the pages; live REC; sync out for Pocket Operators and Volcas.
3. **LFO learn**: hold `LFO` and turn any knob, LFO 2 is assigned to that setting in one gesture (`OCT−` too: LFO 1, `OCT+` too: LFO 3).
4. **CLASSIC** or **SHIFT** mode (`OCT−` / `OCT+`) for a faster workflow: hold `HOME` to go from one to the other.
5. **Not only basses** (1.2.1b): 24 **Synth** presets (plucks, dub chords and echoes, guitars, piano, e-piano, organ, DnB leads and pads, super saw) and INIT SYNTH. **Groove Generator** (1.2.0b): a beat and a bassline in a few turns: drum style, density, variation, fill, scale lock and root, bass density, octaves, slides, on or between the kicks. **SEL windows**: Perform, Morph, Live Effects, Macros (ready: Growl, Wobble, Dirt, Space).
6. **A/B morph**: blend two sounds live.
7. **Three LFOs** (the third one global: it stays when you change sound) and a live **LFO page** to reshape your wobble basses while you play.
8. **Bass Sequencer** (up to 64 steps, probability, trig conditions and note length per step, 35 presets, live REC), **Osc C** samples (attacks, textures; start / end cut, faster or slower, reverse, ping-pong), **Drum Sequencer** (808 / 909 / dub techno / acoustic kits, 8 tracks, rhythm presets: techno, dub, dnb…), **ARP**, **MIDI**.
9. **Sound design** (1.2.0b): **Mutate** (a new sound near yours, back to 0 to undo; lock the engines or the filter), **Wobble Recipes** (Yoy, Wub, Neuro, Talk), **Bounce** to Osc C, **Effects Pads** with Reverse and Pitch Dive. Fewer, clearer pages: Bass, Filter, Distortion, Space Effects.
10. Animated oscillator visuals, live.
11. **9 filter types** (low pass 24 and 12 dB, band, band 24, high, notch, vowel, comb, diode) and a visual **EQ**.
12. Six colour **themes** (Daylight, Midnight, Braun Amber, Matcha Paper, Acid Lab, Crimson Tape): one layout, your colours.
13. **Brightness**, contrast, fonts and size.

## Install

1. FM-1 over USB (a **data** cable), other MIDI software closed.
2. Open [`installer.html`](installer.html) in Chrome or Edge → “Install K-WASUB”.
3. The packages are in [`install/`](install/) (`k-wasub-X.fwsc`, older ones in `install/older/`, checksums in `SHA256SUMS`).

You can go back to KAWA (from [its own repository](https://github.com/Guizmoh/Kawa-Tracker-Fm1)) or to the stock firmware (M-UPGRADE) at any time; holding `OCT−` at power-on = USB rescue.

## Build

```sh
cd source
./build.sh --release 1.2.22b          # -> build/k-wasub-1.2.22b.fwsc
APP_VER=1.2.22b bash web/make_emulator.sh      # emulator
bash web/make_installer.sh                    # installer.html with the newest package
bash tests/run_stress.sh                      # load tests (UBSan)
bash tests/run_knobs.sh                       # every knob on every page, the holds, saved patterns never written over
bash tests/run_loader_tests.sh                # the update loader: damaged packages refused
python3 tests/manual_shots.py                 # the manual's screenshots (docs/screens, docs/img)
```
JieLi toolchain and AC79 SDK: see `source/BUILDING.md` and `source/tools/get_toolchain.sh`.

## Support

If you like K-WASUB, a coffee on [Ko-fi](https://ko-fi.com/omnipotard) supports the original project, not this fork ☕

## Credits and license

GPL-3.0. This fork is based on [K-WASUB](https://github.com/Guizmoh/K-WASUB_Firmware_for_FM1) by Guizmoh, itself born from [KAWA](https://github.com/Guizmoh/Kawa-Tracker-Fm1) (Omnipotard / Leo Kuroshita, Hügelton Instruments), whose FM-1 platform it reuses (boot, USB, audio, screen). See [`LICENSING.md`](LICENSING.md). Not affiliated with M-VAVE.
