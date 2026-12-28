#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# K-WASUB's knobs and saved patterns, driven through the panel (tests/knobs.c): tests/run_knobs.sh
set -e
cd "$(dirname "$0")/.."
mkdir -p build/host
${CC:-cc} -O1 -g -DKAWA_WASM '-Dsection(x)=unused' -Ifirmware/src -Ifirmware/gen -w \
    -fsanitize=address,bounds -fno-sanitize-recover=all -o build/host/knobs tests/knobs.c
build/host/knobs
