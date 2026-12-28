#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# The pages with no firmware in them: home, cheat sheet, data (backup / restore, WAV export, samples: web/kwlink.js)
exec python3 "$(dirname "$0")/../tools/sitepage.py"
