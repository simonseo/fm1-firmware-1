#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Buoyage in a browser: the firmware compiled to WebAssembly (clang, wasm32, no libc), put into the page.
#   web/make_emulator.sh            -> build/web/buoyage.wasm, ../emulator/index.html (one file, works offline), then the other pages (tools/sitepage.py)
# Needs clang with the wasm32 target and wasm-ld (lld); nothing else.
set -e
cd "$(dirname "$0")/.."
mkdir -p build/web ../emulator
clang --target=wasm32 -O2 -nostdlib -ffreestanding -fno-builtin -Wall -Wextra -Wno-unused-parameter -Wno-unused-function \
    -Wno-sign-compare -DBUOYAGE_WASM -DAPP_VER="\"${APP_VER:-0.2}\"" -Ifirmware/src -Ifirmware/gen \
    -Wl,--no-entry -Wl,--export-dynamic -Wl,--initial-memory=4194304 -Wl,-z,stack-size=262144 \
    -o build/web/buoyage.wasm firmware/src/buoyage.c
python3 - <<'PY'
import base64, sys
from pathlib import Path
sys.path.insert(0, "tools")
import sitepage
wasm = Path("build/web/buoyage.wasm").read_bytes()
page = sitepage.wrap(Path("web/emulator.html").read_text().replace("__BUOYAGE_WASM__", base64.b64encode(wasm).decode()), "emulator/index.html")
Path("../emulator/index.html").write_text(page)
print("wasm", len(wasm), "B; page", len(page), "B")
sitepage.build()
PY
