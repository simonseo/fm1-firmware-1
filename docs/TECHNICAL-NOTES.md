# Buoyage · Technical notes

For the user guide see the [manual](../manual.html). These notes are for people who build, test or modify the firmware.

## The machine

M-VAVE FM-1: JieLi AC79, no FPU, code run in place from flash. Built directly on the [Felucca](https://github.com/hugelton/Felucca) FM-1 platform. Rules the code follows:
- integers only (Q15 / Q24 fixed point); no 64-bit division (64-bit multiplication is fine);
- the audio interrupt runs every 256 frames (5.8 ms) on core 0 and must stay short;
- a flash write stops the sound for a few tens of ms, so settings are written 2 s after the last change and only in silence;
- `build.sh` checks and prints the image, RAM, and pool sizes against the chip's limits (581,564, 98,304, and 344,064 bytes; the RESAMPLE buffer is 44 KB of the pool).

## Load and stability

- **Governor**: a block over 70 % twice in a row (or over 92 % once) thins the sound out one step: 1 reverb and chorus off, 2 two voices, 3 one voice. Two seconds under 45 % brings a step back. `CPU LOAD` shows `· -1`, `-2` or `-3`.
- **Audio budget**: the effects' time is measured every block, and the voices get what is left of 80 % of the block (at least a quarter). Without this, a heavy effect chain could starve the main loop, the watchdog (about 8 s, fed from the main loop) would fire, and the FM-1 would restart.
- **Last Stop**: the reset source (`fm1_boot.p3_rst`: power-on, low voltage, watchdog, long press, 1.2 V, soft) and a crash mark kept in `.noinit` (address of the fault) are read at start-up, shown at the bottom of HOME for 6 s after a stop nobody asked for, and in `GLO › Advanced`.
- **Output stage** (end of `fx_render`): optional multiband (3 bands, one-pole splits at 120 Hz and 2.5 kHz, block-rate gains), mono bass (two one-pole low-passes, 60–200 Hz), Deep Bass shelf (about 90 Hz), glue gain, DC removal, Auto Level (block-rate gain toward a mean level of 8000, x0.5 .. x2.5, up in about 3 s, down in about 0.7 s, still below a mean of 600), master volume, limiter (instant attack under a 29000 ceiling, about 50 ms release), soft clip.

## Patches and storage

- A patch has 138 parameters (`NP`), 140 at most (`NP_MAX`). A user slot keeps `NP_STORE` = 112 bytes in the first flash sector and the rest in `uext` (28 bytes a slot) in the second sector, at `UX_AT` (0x400), after `perf` (Bass Sequencer patterns 1..16, ARP, Macros, MIDI CC map, EQ, Morph choices). Static asserts keep `perf` under `UX_AT` and `uext` inside the sector.
- The 48 steps past 16 of each Bass Sequencer pattern (`sqx`) take the third sector; the Drum Sequencer (`dk`: 8 patterns of up to 64 steps, the kit, the track sounds) the fourth and fifth (0x9A000–0x9BFFF), with a magic and a sum (`dk_mark`). A step's `cond` byte: the trig condition in its low nibble, the note length (`SQ_GL`, 0 = half a step, 15 = Hold) in its high nibble. A drum step's chance (`DK_PROB`) is the high nibble of `pc`, its condition the low one. The drums are synthesised (`dk_start` / `dk_voice`, no samples; four kits, `DK_TMIN` / `DK_TRIM` per kit; Dub Techno sends snare, clap, toms, chord and open hats (`DK_SEND`) to its own echo, `dk_echo`: a dotted eighth at 11 kHz in a 6144-sample buffer, low-passed and fading) and mixed after Auto Level, before MASTER and the limiter; hits are placed at the 16-sample chunk (`sq_at`) where the step falls.
- PARAMETER LOCKS: one list `pl` of 512 `{pat, step, tp, v}` (pat: a drum pattern 0..7 or `PL_BASS` | the Bass Sequencer pattern; tp: the track << 4 | what), on the store's 6th sector (0x9C000). The sound reads it when a step plays: `dk_step_on` fills `dk_lkm` / `dk_lkv` for the tracks hitting (`dk_start` takes them instead of `dk.prm`; Ratchet re-triggers 1..4 times through the step, `dk_rn` / `dk_rc`; Echo replaces `DK_SEND`), `seq_step_on` fills `sq_lkm` / `sq_lkv` for the note, which `LKB()` puts in place of `F_CUT`, `F_RES`, `F_ENV`, `F_DRV`, LFO 1's `L1_DIV`, `A_P1` and `SM_START` until the next note. REC stays on in every view while it plays; a Bass Sequencer setting turned then is locked on `sq_now_step()` instead of changing the patch.
- Automation: in the same list `pl`, pat `PL_AUTO` | the Bass Sequencer pattern, tp a patch parameter (0..137). REC held while it plays (its hold action is then none, no Panic): a knob records the setting it moves on `sq_now_step()` (`aut_turn`); the main loop (`aut_play`) writes the step's values into `patch` when Bass Sequencer moves to it, keeping each touched setting's own value (`aut_base`, also updated by a hand turn) and putting it back at STOP. REC held alone 2 s (`HOLD_MS`): `aut_erasing`, the steps passed lose their automation.
- Bass Sequencer patterns 17..32, the pattern names and the Chain are `sqy`, on the store's 7th and 8th sectors (0x9D000–0x9EFFF, `STORE_HI` 0x9F000 in `buoyage.c`).
- USB audio (`usb.c`, UAC1, from Felucca): the ring is fed once a render ends while TIMER5 keeps sending a packet a ms, so its low point is the fill at render start minus a whole render. Buoyage's renders are long, so the ring holds the fill at 272..330 frames (48 kHz: 296..359) in a 1024-frame ring (~7 ms more latency, click-free under load).
- Sync Out (`set.sync`, `ks_sync`): while the sequencers play, a 2.5 ms pulse at each eighth of `ks_beats` on the left (amplitude raised against the MASTER knob, which the platform applies after), the sound in mono on the right: Pocket Operator / Volca sync, 2 pulses a beat.
- Settings (`set`) are one sector with a CRC (`SETTINGS_MAGIC` = `"BUYG"`).
- Item ids are `uint8_t` (`I_L1RATE` = 140 …); static asserts keep them under 255 (`ids_fit`) and the patch under them (`np_fits`).
- Osc C's samples: SAMPLE keeps 16 for RESAMPLE; samples 17–28 (`sm_desc`) step through in order with RESAMPLE last. A voice reads its sample between Start and End in either direction (`sm_adv`); at any Speed but 100 % two grains read at the pitch while the play moves slower or faster (up to 4x).
- Destinations are stored in patches: append only (`D_MORPHX/Y/MORPH` come after the phaser's).

## Sample layer

Osc C plays 8-bit mu-law sounds from flash (`KS_SMP`, 27 of them: 18 sounds and 9 textures, all generated by `source/tools/gen_buoyage.py`). Sample 16 is **RESAMPLE**: the final output, 4 samples averaged, mu-law encoded by a search in `KS_MULAW`, into a 44 100-byte RAM buffer (4 s at 11.025 kHz), played back with the same speed / grain code. It is lost at power-off.

## Data link (backup, WAV, samples)

`firmware/src/buoyage_link.c` answers SysEx frames on the updater's USB-MIDI port: `F0 7D 42 59 cmd pack7(body) F7` (answer: `cmd | 0x40`). HELLO, READ / BEGIN / WRITE / COMMIT for the backup (`BYG1` + the sizes of the user slots, the performance block and the slots' extension, then `ustore`, `perf`, `uext`, `sqx`, `dk`, `pl`, and `sqy`; CRC16 checked, written to flash from the main loop), RS INFO / RS READ / MULAW for the RESAMPLE recording (µ-law, 11 025 Hz), SMP BEGIN / WRITE / DONE for a sample into the same RAM (Osc C plays it until power-off). `web/link.js` is the host side (Web MIDI, or the emulator's exports `buoyage_link_*`); `data.html` is the page.

## Build

```sh
cd source
./build.sh --release 1.2.22b                 # build/buoyage-1.2.22b.fwsc (identity FM-1_97Y for 0.Y, FM-1_1990 for 1.Y)
APP_VER=1.2.22b bash web/make_emulator.sh    # ../emulator/index.html and site pages
bash web/make_installer.sh                   # ../installer.html with the newest install/buoyage-*.fwsc
sh web/make_data.sh                          # ../index.html, ../cheatsheet.html, ../data.html
node tests/link.mjs                          # the Data link against the emulator
bash tests/run_stress.sh                     # 34 512 parameter runs under UBSan
bash tests/run_knobs.sh                      # every knob on every page, saved patterns never written over
bash tests/run_loader_tests.sh               # both steps of an update, against the package just built
python3 tests/manual_shots.py                # the screens of the manual -> docs/screens, docs/img
python3 tools/make_manual.py                 # (from the repo root) manual.html
```
Toolchain and SDK: see [`source/BUILDING.md`](../source/BUILDING.md). The build checks the memory map, that no register address appears outside `hal/`, and that the package fits the loader's limits.

## Tests

`tests/run_stress.sh` renders random settings of every parameter under UBSan and fails on any integer overflow or late block. `tests/run_knobs.sh` drives the panel: every knob on every page, the tabs in CLASSIC and SHIFT, the holds, the random patterns, and that a saved pattern is never written over. `tests/levels.mjs` plays every factory preset and prints peak, RMS, clipping and DC. `tests/shots.mjs` drives the emulator with a script (`btn`, `down`, `up`, `on`, `off`, `enc`, `midi`, `shot`) and writes screens and a WAV.
