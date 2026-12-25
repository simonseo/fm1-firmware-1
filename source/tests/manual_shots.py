#!/usr/bin/env python3
"""Every screen of the manual and the site, from the firmware built for the computer (tests/manual_shots.c):
   ../docs/img/NAME.png at 480 x 480. The working screens in Daylight (the default), then each of the six themes.
   python3 tests/manual_shots.py   (from source/)"""
import struct
import subprocess
import zlib
from pathlib import Path

OUT = Path("../docs/img"); OUT.mkdir(parents=True, exist_ok=True)
RAW = Path("build/shots"); RAW.mkdir(parents=True, exist_ok=True)
EXE = Path("build/host/shots"); EXE.parent.mkdir(parents=True, exist_ok=True)
subprocess.run(["cc", "-O1", "-DKAWA_WASM", '-DAPP_VER="1.1"', "-Dsection(x)=unused", "-Ifirmware/src", "-Ifirmware/gen", "-Iweb",
                "-w", "tests/manual_shots.c", "-o", str(EXE), "-lm"], check=True)
for f in RAW.glob("*.raw"):
    f.unlink()
subprocess.run([str(EXE)], check=True)


def chunk(t, d): return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))


n = 0
for f in sorted(RAW.glob("*.raw")):
    px = struct.unpack("<57600H", f.read_bytes())
    rows = b""
    for y in range(240):                        # RGB565 -> RGB, each pixel twice across and down
        row = b"".join(bytes(((v >> 11) * 255 // 31, ((v >> 5) & 63) * 255 // 63, (v & 31) * 255 // 31)) * 2 for v in px[y * 240:y * 240 + 240])
        rows += (b"\0" + row) * 2
    (OUT / f"{f.stem}.png").write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", 480, 480, 8, 2, 0, 0, 0))
                                       + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))
    n += 1
print(n, "screens ->", OUT)
