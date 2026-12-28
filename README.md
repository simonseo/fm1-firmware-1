# Buoyage · FM-1 Bass Synthesizer Firmware

**A modern bass synth for the M-VAVE FM-1**: DnB, dub, dubstep, techno. Live wobble, reese, sub, 808, an EQ, a morph between four sounds, effects on the keys. Free and open source (GPL-3.0).

<p align="center">
<img src="design/screens/nav-home-1.png" width="180" alt="The Play page in CLASSIC mode">
<img src="design/screens/shift-0.png" width="180" alt="The Play page in SHIFT mode: 12 settings in 3 columns">
<img src="design/screens/nav-seq-2.png" width="180" alt="The Piano Roll">
<img src="design/screens/nav-sel-1.png" width="180" alt="The Filter page">
</p>

> **Version 1.2.22b (BETA)**: tested in the emulator and by automatic tests, **not yet on a real FM-1**.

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

## Key features

1. **One job per knob, on every page**: `K1`–`K4` change the settings in view, `SELECT` scrolls to the others, `ALGO` changes tab, `PRESETS` steps through sounds (on the SEQ pages, patterns).
2. **9 engines** per oscillator (Analog, **808**, CS, Wave, **FM 4 operators**, **Growl**, **Additive**, Phase, Sync), each with a 4th setting: **Fold** (CS: **Ring**, 808: **Click**, FM: **Algo**, 8 ways to wire the operators).
3. **Drum sequencer with conditions & parameter locks** (on the bass too: hold a step, turn a knob) and **automation** (hold REC while it plays and turn any knob; hold REC alone for 2 seconds to erase): 8 tracks (808, 909, dub techno, acoustic kits), chance and trig conditions on every step, black keys choose the instrument, white keys (pads) place its steps, OCT−/OCT+ turn the pages; live REC; sync out for Pocket Operators and Volcas.
4. **LFO learn**: hold `LFO` and turn any knob, LFO 2 is assigned to that setting in one gesture (`OCT−` too: LFO 1, `OCT+` too: LFO 3).
5. **CLASSIC** or **SHIFT** mode (`OCT−` / `OCT+`) for a faster workflow: hold `HOME` for 2 seconds to switch between them.
6. **Not only basses**: 24 **Synth** presets (plucks, dub chords and echoes, guitars, piano, e-piano, organ, DnB leads and pads, super saw) and INIT SYNTH. **Groove Generator**: a beat and a bassline in a few turns (drum style, density, variation, fill, scale lock and root, bass density, octaves, slides, on or between the kicks). **SEL windows**: Filter, Perform, Morph X/Y, Live Effects, Macros (Growl, Wobble, Dirt, Space), Morph A/B.
7. **Three LFOs** (the third one global: it stays when you change sound) and a live **LFO page** to reshape your wobble basses while you play.
8. **Bass Sequencer** (up to 64 steps, Piano Roll, probability, trig conditions and note length per step, 35 presets, live REC, random pattern on `SEQ` hold), **Osc C** samples (attacks, textures; start / end cut, speed, reverse, ping-pong), **ARP**, **MIDI** (USB and TRS).
9. **Sound design**: **Mutate** (a new sound near yours, back to 0 to undo; lock engines or filter), **Wobble Recipes** (Yoy, Wub, Neuro, Talk), **Bounce** to Osc C, **Effects Pads** with Reverse and Pitch Dive, and contextual **Help** (hold `GLO` for 1 second).
10. **9 filter types** (low pass 24 and 12 dB, band, band 24, high, notch, vowel, comb, diode) and a visual **EQ**.
11. **Six colour themes** (Daylight, Midnight, Braun Amber, Matcha Paper, Acid Lab, Crimson Tape), brightness, fonts, and Loupe.

## Install

1. FM-1 over USB (a **data** cable), other MIDI software closed.
2. Open [`installer.html`](installer.html) in Chrome or Edge → “Install Buoyage”.
3. The package is in [`install/`](install/) (`buoyage-X.fwsc`, checksum in `SHA256SUMS`).

You can go back to [Felucca](https://github.com/hugelton/Felucca) or to the stock firmware (M-UPGRADE) at any time; holding `OCT−` at power-on enters USB rescue mode.

## Build

```sh
cd source
./build.sh --release 1.2.22b                   # -> build/buoyage-1.2.22b.fwsc
APP_VER=1.2.22b bash web/make_emulator.sh      # emulator and site pages
bash web/make_installer.sh                     # installer.html with the newest package
bash tests/run_stress.sh                       # load tests (UBSan)
bash tests/run_knobs.sh                        # every knob on every page, holds, saved patterns
bash tests/run_loader_tests.sh                 # update loader: damaged packages refused
python3 tests/manual_shots.py                  # manual and site screenshots (docs/screens, docs/img)
```
JieLi toolchain and AC79 SDK: see `source/BUILDING.md` and `source/tools/get_toolchain.sh`.

## Credits and license

GPL-3.0. Built on the [Felucca](https://github.com/hugelton/Felucca) FM-1 platform by Leo Kuroshita (Hügelton Instruments). See [`LICENSING.md`](LICENSING.md). Not affiliated with M-VAVE.
