# Building K-WASUB

This is for changing the firmware itself. To put K-WASUB on an FM-1, see the [README](../README.md): the ready
package is in [`../install/`](../install/). How the firmware works inside is in the
[technical notes](../docs/TECHNICAL-NOTES.md). Run every command below from this `source/` folder.

The build tools and the update loader come from KAWA, Dinghy, Felucca and SLOOP: see [`LICENSING.md`](../LICENSING.md).

## In a browser: the emulator

```sh
APP_VER=1.2.22b bash web/make_emulator.sh    # -> ../emulator/index.html, then the home, cheat sheet and data pages
```

This needs clang with the wasm32 target and wasm-ld (`lld`). No libc and no Emscripten are needed. On macOS, use
Homebrew's `llvm` and `lld`, with their `bin` folders first in `PATH`.

`web/wasm_host.c` is the FM-1 for the browser and `web/emulator.html` is the page. The wasm module is embedded in
the page, so `../emulator/index.html` stands alone.

## For the FM-1: the package

- Linux x86-64, or another system with Docker running.
- Python 3 with Pillow (`PYTHON` picks another Python).
- The JieLi toolchain (clang for pi32v2): `tools/get_toolchain.sh` installs it to `~/.jieli/toolchain`.
- Three files of the JieLi AC79 SDK (Apache-2.0), at their tested version:

  ```sh
  git clone --depth 1 --branch AC79NN_SDK_V1.2.1_2023-12-13 \
      https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK.git ~/fw-AC79_AIoT_SDK
  ```

  Only `cpu/wl82/tools/uboot.boot`, `cfg_tool.bin` and `cfg/eq_cfg_hw.bin` are used. `tools/build.py` checks their
  SHA-256 values and stops if one differs.

```sh
./build.sh --release 1.2.22b    # -> build/k-wasub-1.2.22b.fwsc
```

`JIELI_TOOLCHAIN` and `AC79_SDK` override the default locations. The package's identity is `FM-1_97Y` for a version
0.Y and `FM-1_1990` for every 1.Y; a major 2 is refused until there is a new scheme.

The whole firmware is one C file for the compiler: `firmware/src/ksub.c` includes the others.

### What the build checks

It fails on what would break an FM-1:

- an image, RAM or pool that is too big (581,564, 98,304 and 344,064 bytes);
- a call into the chip ROM, a register touched outside `hal/`, or a call from code that runs while the flash is busy;
- a flash map that is not the expected one: the app area ends at or below `0x93000` (all that the update loader
  writes), the store stays clear of the update staging `0xE0000..0xE5000` and of the settings `0xFC000`, and neither
  the app nor the loader can write the flash head;
- a loader (`ota.bin`) over 19,456 bytes, the most the stock firmware stages for a first install.

The chip has no FPU: the code uses integers only, and no 64-bit division.

### Making a release

1. Build the package, then copy it to `../install/` and to the top of the repository (the file people download). The two
   copies must be the same.
2. Write its SHA-256 in `../install/SHA256SUMS`: `cd ../install && shasum -a 256 k-wasub-1.2.22b.fwsc > SHA256SUMS`.
3. Make the pages again (next section).

A push to `main` that changes the `k-wasub-*.fwsc` at the top tags that version and publishes a GitHub release
(`.github/workflows/auto-tag.yml`, then `release.yml`). Put `[skip ci]` in the commit message to push without one.

## The pages and pictures

| File | Made by | From |
| --- | --- | --- |
| `../emulator/index.html` | `web/make_emulator.sh` | `web/emulator.html`, the firmware |
| `../index.html`, `../cheatsheet.html`, `../data.html` | `web/make_data.sh` (`web/make_emulator.sh` runs it too) | `web/home.html` with the news in `web/news.html`; `web/cheatsheet.html`; `web/data.html` with `web/kwlink.js` |
| `../installer.html` | `web/make_installer.sh` | `web/installer.html`, `../install/webinstall.js`, the newest `../install/k-wasub-*.fwsc` |
| `../manual.html` | `tools/make_manual.py` | the text in it, `web/manual.css` |
| the pages' screens in `../docs/screens/` (six themes), larger ones in `../docs/img/`, `web/wave.b64` | `tests/manual_shots.py` | the firmware itself |
| `../design/screen-map.html` and `../design/screens/` | `tools/rerender_screen_map.mjs`, `tools/render_theme_matrix.mjs` | the emulator |
| `../cheatsheet.pdf` | printed from `../cheatsheet.html` with Chrome, on one page (this one is Daylight on white, from before the page printed in the theme chosen) | |

Every page gets its top bar, its close, `web/site.css` and `web/site.js` from `tools/sitepage.py`. Never edit the pages
themselves. The look is described in [`DESIGN.md`](../DESIGN.md). To add a version to the news, run
`tools/add_news.py`, then `web/make_data.sh`.

## Generated code

| File | Made by | |
| --- | --- | --- |
| `firmware/gen/ksub_tables.h` | `tools/gen_ksub.py` | fixed-point tables: pitch, envelopes, filters, waves |
| `firmware/gen/ksub_fonts.h` | `tools/gen_ksub.py` | the screen fonts, from `assets/fonts/` (needs Pillow) |
| `firmware/gen/ksub_samples.h` | `tools/gen_ksub.py` | Osc C's 27 samples, synthesised: nothing is recorded |
| `firmware/gen/felucca_font.h` | Dinghy | Terminus 8 x 16 (SIL OFL 1.1) |

## Tests

They run on a computer, with no FM-1.

| Command | What it checks |
| --- | --- |
| `bash tests/run_knobs.sh` | the panel, through the firmware's own input code: every knob on every page, the tabs in CLASSIC and SHIFT, the holds, the random patterns, and that a saved pattern is never written over |
| `bash tests/run_stress.sh` | the sound under UBSan with the settings at their ends (34,512 runs): it stops at the first integer that wraps, because on the FM-1 that is a full-scale click |
| `bash tests/run_loader_tests.sh` | both steps of an update against the package just built (needs `./build.sh` first, and `AC79_SDK`) |
| `node tests/link.mjs` | the Data page's link: backup, restore, WAV, samples (needs the emulator built) |
| `node tests/levels.mjs` | every factory sound: peak, RMS, clipping, DC |

## The update loader

The loader (`firmware/loader/`, Felucca's) reads the package's whole `flash.bin` once and checks it against the
package's CRC16 before it erases anything, so a damaged or cut package leaves the old firmware as it is. On that pass
it keeps two CRC16s of every app sector. Then it writes the app area `0x4000..0x93000` only, sector by sector: a sector
that comes in different from the checked pass is read again, never written, and every written sector is read back and
compared.

Until the host says "success" the update record stays: after a power cut or a lost cable the FM-1 starts in the loader
again and the host can resume. On an unknown flash chip it writes nothing and the old firmware starts again.

## Safety: rescue, and back to the official firmware

- **Rescue.** Hold `OCT−` while switching on: the screen shows `K-WASUB USB RESCUE`. A firmware that fails to start
  twice in a row goes there by itself. There is no sound; only USB and the same checked updater run, so a package can be
  installed from there (`../installer.html`, `../install/fm1_install.py`, or M-UPGRADE for the official firmware).
- **A cut install.** Switched on again, the FM-1 starts in the loader and `../install/fm1_install.py` finishes the write.
- **Back to the official firmware.** Use M-UPGRADE with M-VAVE's official package. K-WASUB hands over to the official
  updater only if it is M-VAVE's own loader (its CRCs are known, `firmware/src/ota.c`) and only if the package's flash
  head `0..0x4000` is byte for byte the one already on this FM-1. If either check fails, nothing is written and K-WASUB
  keeps running. This step is the riskiest one, because the official loader is not ours: use a stable power supply and a
  data cable, and do not unplug it while it runs. Back up your sounds first, on the [Data page](../data.html).
