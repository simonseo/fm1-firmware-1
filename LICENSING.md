# Licensing

Buoyage is free software under the GNU General Public License, version 3 only (`GPL-3.0-only`, full text in
`LICENSE`). You may use, study, change and share it. If you distribute a firmware built from it, you must provide
its complete corresponding source under the same licence.

## Components

| | |
| --- | --- |
| Buoyage synth, UI, sequencers, tools, web pages, emulator, tests and docs (`source/firmware/src/buoyage*.c`, `source/firmware/gen/buoyage_*.h`, `source/tools/gen_buoyage.py`, `source/tests/`, `source/web/`, `emulator/`, `docs/`) | GPL-3.0-only |
| FM-1 platform (`source/firmware/hal/`, `source/firmware/loader/`, `crt0.S`, `app.ld`, `source/firmware/src/` (`platform.c`, `usb.c`, `ota.c`, `recovery.c`, `lcd.c`, `gfx.c`, `libc.c`, `bootguard.h`, `uac_fir.h`), `source/firmware/gen/felucca_font.h`, `source/tools/build.py`, `source/tools/fm1pkg_make.py`, `source/tools/lz4blk.py`, `source/tools/get_toolchain.sh`, `install/fm1_install.py`, `install/webinstall.js`) | Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments ([Felucca](https://github.com/hugelton/Felucca)), GPL-3.0-only |

## Sounds

Every built-in sound in Buoyage is synthesised. Osc C's 27 samples are generated programmatically by
`source/tools/gen_buoyage.py`; no third-party recordings are included.

## Third-party material

| What | Licence | Where |
| --- | --- | --- |
| Terminus font 8x16 (ter-u16n), rendered into `source/firmware/gen/felucca_font.h` | SIL OFL 1.1 | `source/firmware/gen/felucca_font.h` |
| DejaVu Sans (`docs/fonts/DejaVuSans.woff2`, `DejaVuSans-Bold.woff2`) and rendered glyphs in `source/firmware/gen/buoyage_fonts.h` | Bitstream Vera / DejaVu licence | `docs/fonts/LICENSE-DejaVu.txt` |
| Screen fonts Outfit and Tektur, rendered into `source/firmware/gen/buoyage_fonts.h` by `source/tools/gen_buoyage.py`: Outfit (Copyright 2021 The Outfit Project Authors) and Tektur (Copyright 2023 The Tektur Project Authors) | SIL OFL 1.1 | `source/assets/fonts/` (fonts and licences) |
| JieLi AC79 SDK: `uboot.boot`, `cfg_tool.bin`, `eq_cfg_hw.bin` are read from your SDK checkout at build time and placed in the package; no SDK files are in this tree | Apache-2.0 | <https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK> |

## Trademarks

"Felucca" and "Hügelton Instruments" are names of Hügelton Instruments; "M-VAVE" and "FM-1" belong to their
owners. Buoyage is not made or endorsed by them.
