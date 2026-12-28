# K-WASUB · Specifications

A modern bass synth for the M-VAVE FM-1 (JieLi AC79, two cores, no FPU). Last update: **1.2.22b (BETA)**, tested in the emulator and by automatic tests, not yet on a real FM-1.
This document says where the project stands: what is done, what has to be checked, what is left, and ideas to go further.

## 1. Vision

- **Who it is for**: people who make DnB, dub, dubstep, techno and want a bass that moves, playable with two hands on a pocket device.
- **Promise**: a wobble you shape live, deep and clean bass, a complete sound without plugins, a readable interface.
- **Principles**: simple to play, complete to tune; nothing blocks the audio; everything is free and open; every screen says what it does; no function is removed without saying so.

## 2. Done

### Sound
| Area | Detail | Version |
|---|---|---|
| Engines | 9 engines per oscillator (Analog, 808 (1.0.27), CS, Wave, FM with 4 operators and 8 algorithms (1.0.28), Growl and Additive (1.0.29), Phase, Sync), each with a 4th setting (Fold; CS: Ring, 808: Click, FM: Algo, Growl: Type, Additive: Register); SUPER, WAVEFOLDER and VOCAL removed in 1.0.26 | 1.0.29 |
| Oscillators | A + B (Add, Ring, X-Mod, Sync), sub, noise, **Osc C sample** (18 sounds including 8 attacks, 9 textures; Start / End cut, speed 25–400 % at the same pitch, forward / reverse / ping-pong, loop / once; 0.9.55) | 0.9.9-4 |
| Filter | 9 characters (LP24, LP12, Band, High, Notch, Vowel, Comb, Diode, Band 24), drive, mod by envelope, keyboard, velocity | ≤ 0.9 |
| Modulation | 3 envelopes, 3 LFOs locked to the tempo (the 3rd global, whatever the patch) (round grid option), Step Effects (16 patterns), 4-slot matrix, 4 Macros × 4 targets (1 and 2 kept with the sound) | ≤ 0.9 |
| Effects | Saturation, compressor + PUMP, bitcrush, chorus, phaser, delay (4 types), reverb (4 types), glue, sub boost, **4-band EQ** | 0.9.3 → 0.9.9-3 |
| Master | **Deep Bass** (shelf +4 / +7 dB under 90 Hz), **always-on limiter**, **Auto Level** (normaliser) | 0.9.10 |
| Voices | Mono, legato, poly 4, glide with time | ≤ 0.9 |
| Presets | 123 factory sounds with tags, 32 user slots, favourites, Undo / Redo (16 steps) | ≤ 0.9 |
| SEQ / ARP / MIDI | Bass Sequencer (32 patterns of up to 64 steps, a chain of up to 16 (1.0.53), names, copy / paste, Piano Roll, probability, trig conditions and note length per step, 35 presets in 16/32/64, live REC; 0.9.53), **Drum Sequencer** (808 / 909 / Dub Techno with its echo / Acoustic (0.9.54), 8 patterns, 8 tracks, black keys = instrument, white keys = steps, OCT−/OCT+ = page, chance and conditions per step, 18 rhythm presets in 16/32/64, live REC; 0.9.53), **parameter locks** on the drums (Level, Tune, Decay, Tone, Ratchet, Echo: a step held + a knob) and Bass Sequencer (Cutoff, Reso, Filt Env, Drive, Wob Rate, A Shape, Smp Start), recorded live with REC (0.9.57); **automation**: REC held while it plays records any sound setting turned, step by step; REC held alone for 2 s erases it (0.9.59), Groove Generator (12 presets: a beat, a bassline, a scale and a tempo in a few turns), ARP (5 modes), MIDI: learn, clock in/out, start/stop, program change; **Sync Out** for Pocket Operators / Volcas (a pulse every eighth on the left, 0.9.56); **USB audio** to a computer, a larger buffer for K-WASUB's long renders (0.9.56) | ≤ 0.9.8 |

### Playing and workflow
| Area | Detail | Version |
|---|---|---|
| Encoders | On every page: **K1–K4** change the settings in view, **SELECT** scrolls to the others, **ALGO** turns the tabs of the top bar, **PRESETS** steps through what is kept in the firmware or in memory: bass patterns on Bass Sequencer and Piano Roll, drum patterns on Drum Sequencer, groove presets on Groove Generator, sounds everywhere else. A library pattern is tried in an empty pattern, never over one of yours. Save Patch: PRESETS does nothing (the name being typed is safe) | 1.2.22b |
| Modes | CLASSIC (lists) and SHIFT (3 columns, OCT−/OCT+ = Shift); K1–K4 = the 4 rows of the page in view (SELECT scrolls; a row that erases, pastes or records asks first: turn, stop, turn again); knob acceleration | ≤ 0.9.7 |
| SEL | Six tabs: Filter, **Perform**, **Morph X/Y**, Live Effects, Macros, **Morph A/B** | 0.9.9-6 → 1.2.22b |
| **Effects Pads** | Hold FX: white keys = wobble speed (4 8 16 24 32 48, 1/2, 1 bar), depth, shape; black = reverse, stutter 1/8 and 1/16, pitch dive, tape stop, DJ low, DJ high, pump, saturation, freeze, crush; Quantize (Off to 1/64), OCT+ = Latch; Wobble Tap: LFO held + white keys 1–8 | 0.9.10 → 1.2.22b |
| Long presses | 2 s: HOME CLASSIC/SHIFT, REC Panic (playing: erase automation), FX Effects Pads, SEL A/B, PLAY Hold, SAVE write / favorite, EDIT random sound, SEQ random pattern; GLO Help (1 s); SAVE + OCT−/OCT+ Undo/Redo; LFO/ENV + knob quick assign | 1.2.22b |
| Visual feedback | Value big with the old one, modulation bars, loading bar for long presses, scrolling destination list | ≤ 0.9.8 |
| Start | Straight on HOME, no picture and no question; if the FM-1 stopped by itself, the reason shows for 6 s | 1.2.22b |
| Help | GLO held: what the chosen setting does, what its value means and why it may not be heard, then the page's controls | 1.2.22b |
| SHIFT tabs | Play, FX, Filter, Env, LFO, Edit: ALGO goes along them, each page button opens its own; the other pages are as in CLASSIC | 1.2.22b |
| Names | Settings and values in Title Case, units as written (Hz, kHz); buttons, sounds and patterns in capitals | 1.2.22b |

### Added in 0.9.11
| Area | Detail |
|---|---|
| Sound | **Multiband / OTT** 3 bands (per sound); adjustable **Mono Bass** (60–200 Hz); **Sub Lock** (sub = Osc A lower, in phase) |
| Resample | The output for 2 to 4 s (11 kHz, mu-law, RAM) into Osc C, then loop / once / speed / keyboard |
| Live | **Perform** window: 4 named macros, X/Y morph, wobble, pads on OCT+ held; Morph X/Y: the same sound in the 4 corners (as is, cutoff ¼ res ¾, wobble 1/8, wobble 1/16) |
| Presets | **Tags** (Sub, Reese, Growl, Wobble, Pluck, 808, Drone; Synth since) read from the settings, filter on K4; instant preset change (no question) with PRESETS, on every page but SEQ (its patterns) and Save Patch |
| Navigation | Each button opens the first view of its page; views and rows reordered by importance; K1–K4 marked on the rows they turn |

### Added in 0.9.12 – 0.9.13 and after
| Area | Detail |
|---|---|
| Brightness | **Brightness** Eco / Normal / Bright / Max (0.9.13): Max = every colour at its top, pure white, panel at 255 |
| Language | English only: the firmware, the web pages and the documents |

### Interface
6 colour themes on one layout (Daylight by default, Midnight, Braun Amber, Matcha Paper, Acid Lab, Crimson Tape; the older themes and palettes are gone), 3 fonts (Sans, Outfit, Tektur since 1.2.0b), Loupe, contrast MAX (deep black) by default, visuals everywhere (waves, envelopes with a dot, wavetable, FM operators, EQ…).

### Stability and tooling
Load governor; measured audio budget for the effects (the watchdog no longer sees the audio block); one core (the second is off since 0.9.52); **Last Stop** (watchdog, low voltage, crash + address); automatic tests of the sound under UBSan (34 512 settings), of every knob and hold (`run_knobs.sh`), of the update loader and of the data link; web emulator; one-page installer; standalone build.

## 3. To check on a real FM-1

This version has not been tried on the device. To look at first:

1. **Load**: `GLO › Advanced › CPU Load` while playing WIDE REESE in Poly with effects?
2. **Switch-offs**: if the FM-1 still switches off, note `Last Stop` at restart (and the address if it says Crash).
3. **Brightness and contrast**: Max clearly brighter than Normal? Blacks really black at the default contrast?
4. **Bass**: Deep Bass (Deep / Max) on speakers or headphones; OTT at full stays clean?; Auto Level too slow / too pumping?
5. **Effects Pads, Morph, long presses**: is the timing (2 s, the help 1 s) comfortable?
6. **Screen**: the six themes in daylight and in the dark; is the help comfortable to read? Morph X/Y: banding?
7. **Bounce to Osc C**: does it record and play back as in the emulator?

## 4. Still to do

| Priority | Topic | Notes |
|---|---|---|
| High | Feedback from the first try on the FM-1 | fix whatever comes out of the test (cores, load, screen) |
| Medium | Turn on GitHub Pages for this repository (Settings › Pages › main / root) | so the home page, emulator and manual are online |
| Medium | Screen regression tests (compared screenshots) | `source/tests/manual_shots.py` is the base |
| Low | Demo B presets for the new functions (Morph, Effects Pads) | |

## 5. Ideas to go further

### Playing live: more reactive, more addictive
- **Custom PADS**: choose which effect goes on each black key, remember 4 pad sets (one per style).
- **Scene pads**: one key recalls a preset + a morph (drop, break, build) on the beat.
- **Build / drop**: one gesture (hold REC) that raises everything (filter, resonance, stutter, reverb) and releases on the downbeat.
- **Record movements**: 4 to 8 bars of gestures (knobs, pads) replayed in a loop, with overdub.
- **A visual that dances**: the morph dot leaves a trail, the wave pulses with the kick, colour by style.
- **Gesture lock**: a hold that locks the knobs (no wrong move on stage).
- **Velocity / pressure playing**: the keys also drive the filter or the morph if the keyboard sends pressure.

### More sound
- **Mono-bass assistant**: a crossover that follows the note (today Mono Bass is set by hand, 60 to 200 Hz).
- **Multiband distortion** (low / mid / high apart), giving wide basses without losing the sub.
- **Longer resample**, with several slots, and saving to flash.
- **More samples and wavetables** (growl, screech, varied 808s), including a bank installable on its own.
- **Oversampling** on the saturation and the wavefolder (less aliasing) if the CPU allows.
- **Presets**: one set per sub-genre (liquid, neuro, jump-up, minimal dub techno…), with a tag and a search by style.

### Stability and performance
- **Continuous measurement** of every effect's time, with an “economy mode” that switches off the heaviest effects by itself.
- **Crash log** (the last 3 `Last Stop` kept) readable in Advanced.
- **Start-up self-test** (voltage, flash, second core) with a clear message.
- **Safe saving**: two-step flash writes (no loss if power is cut while saving), export / import of patches over SysEx.
- **Tests on the device**: a 30-minute “burn-in” script (notes + morph + pads) with a load report.

### Interface and getting started
- **Guided tour** at the first start (4 screens: play, wobble, Effects Pads, record).
- **Custom themes**: choose accent and background colours, remembered.
- **Accessibility**: readable small font (done), contrast, text size, colour-blind friendly palettes (tested).
- **Manual and emulator**: “try this preset” links from the manual, sharing a patch by link.

### Community and project
- A community **preset bank**, installable from the page.
- A **download / version counter** on the home page, automatic changelog.
- A **contribution guide** (build, tests, screenshots) and sorted **issues** (bug / idea / sound).

## 6. Technical constraints (to keep in mind)

- Integers only, no 64-bit division (the processor has no FPU); the audio interrupt must stay short (256-sample blocks, 5.8 ms).
- RAM 96,496 bytes of 98,304, pool 342,048 of 344,064, image 560,972 of 581,564 (1.2.22b): RAM and pool are nearly full, about 20 KB of flash is left.
- Patches have 140 parameters at most; user patches keep 112 bytes in the first sector and the rest in the second. Item ids fit in one byte (static assert).
- A flash write stops the sound for a few tens of ms (so only in silence); core 1 then waits in RAM.
- Any change of the save format must stay readable by older saves (fields added at the end).

## 7. Decisions to take together

1. Names: K-WASUB everywhere (done in the firmware, the pages and the packages); this version is [simonseo/fm1-firmware-1](https://github.com/simonseo/fm1-firmware-1), a fork of [Guizmoh's K-WASUB](https://github.com/Guizmoh/K-WASUB_Firmware_for_FM1).
2. Next priority: **animated LFO shapes (drawn)**, **custom PADS**, **scenes**.

## 8. What Pure SUB and Serum do that would be worth adding here

Ranked by **value for a bass** and **cost on the FM-1** (CPU, RAM, a screen with a few buttons and 4 knobs). Pure SUB's functions are given from its general reputation; check before borrowing details.

| # | Function | From | Value | Cost | Remark |
|---|---|---|---|---|---|
| 1 | **Drag-and-drop-like mod matrix** (assign with one gesture, see the range on every setting) | Serum, Pure SUB | very high | low | already: LFO held + knob, violet bars. Left: ENV/VEL/MACRO sources, several amounts per knob, a view of assignments per page |
| 2 | **Drawn envelope and LFO curves** (free shape, 8 points) | Serum | high | medium | a 16-point “custom” LFO locked to the tempo: the signature wobble |
| 3 | **Wavetable warp modes** (bend, sync, mirror, PWM, FM from B) | Serum | high | medium | adds to WARP: a truly “living table” with a modulatable position |
| 4 | **Unison with blend, stereo and detune** per engine | Serum | high | medium | SUPER has part of it; add stereo spread and blend |
| 5 | **Multiband / OTT** (3-band compression, very “bass music”) | Serum (FX) | very high | medium | **done in 0.9.11** |
| 6 | **Clean sub and “mono bass”** (sub in phase, mono under a frequency) | Pure SUB | very high | low | **done in 0.9.11** |
| 7 | **Several saturation / distortion types**, in series or in parallel | Serum, Pure SUB | high | low | 4 types; add parallel (dry/wet) and a “tape” type |
| 8 | **More filters** (formant, comb, phaser, flanger as filters) | Serum | medium | low | Vowel and Comb exist; add more curves and an adjustable slope |
| 9 | **Voices: mono / legato / glide / portamento per note** | Serum, Pure SUB | medium | low | glide done; add “glide in legato only” and a per-note time from the SEQ |
| 10 | **Named macros + performance page** | Serum, Pure SUB | high | low | **done in 0.9.11** (Perform) |
| 11 | **Preset browser with tags and search** | Serum | high | low | **done in 0.9.11** (tags on K4) |
| 12 | **Resample** (record the output into an oscillator) | Serum, DnB practice | very high | medium | **done in 0.9.11** |
| 13 | **Noise oscillator and textures** | Serum | medium | low | 5 textures already; add filtered, pitchable noise |
| 14 | **Visualisers (spectrum, waveform)** | Serum | medium | medium | 16-band spectrum on the FX page or the master |
| 15 | **MPE / full aftertouch** | Serum | low here | medium | only if an external controller justifies it |

**Next**: 2 (drawn LFO), 3 (wavetable modes), 4 (stereo unison), 7 (parallel saturation).

## 9. The most effective optimisations

### Workflow (what changes when you play)
1. **Performance page**: one page with 4 macros, the morph and the pads, no navigating during a song (**done**: Perform).
2. **Scenes**: one press recalls a preset + a morph + a wobble speed. A drop in one key.
3. **Copy / paste a setting or a page** (hold a row, paste it on another).
4. **The most used settings always first** (K1–K4) and a “FAVOURITES” page made of your 12 favourite settings.
5. **Fewer steps for common gestures**: A/B of presets on two keys.
6. **Tutorial at the first start** (4 screens, skippable).

### Program (what changes in the firmware)
1. **Modulation at block rate** for everything that is not audible per sample (already done for the effects): generalise to slow LFOs and macros.
2. **Tables instead of calculation**: saturation curves, sine, wavefold, envelopes as Q15 tables (faster, more stable).
3. **The second core**: off since 0.9.52, after a crash report. If it comes back: the voices first, then chorus / phaser / delay when it has room.
4. **Smart voice stealing** and **economy mode**: switch off the least audible effects first when the load rises (today: reverb and chorus, then the voices).
5. **Draw the screen by changed zones** (already by 40 px bands): add a small cache of the fixed elements (grids, titles) to lighten the busiest pages (Morph X/Y).
6. **Flash**: group the writes, limit erase cycles (settings 2 s after the last change, done), circular crash log.
7. **Tests**: compared screenshots to spot broken screens (like the ARP title), load test extended to Effects Pads / Morph / limiter, a 30-minute burn-in on the device.
8. **Measurement**: show in Advanced the maximum load over the last 10 seconds (not only the instant one) so you can tune without guessing.

## 10. Versions

- **0.9.19**: one firmware. The separate versions A (4 engines) and B (8 engines) are merged: `SYSTEM › ENGINES` picked four engines or all eight. The setting is gone since: the nine engines are always there.
- **1.2.22b**: this fork's version. What changed is in the [README](../README.md) and in What's new on the home page.
