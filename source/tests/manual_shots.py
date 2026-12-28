#!/usr/bin/env python3
"""Every screen of the manual and the site, from the firmware built for the computer (tests/manual_shots.c):
   ../docs/img/NAME.png at 480 x 480. The working screens in Daylight (the default), then each of the six themes.
   Then the web pages' own, 240 x 240 in all six themes: ../docs/screens/THEME/NAME.png, and web/wave.b64.
   python3 tests/manual_shots.py   (from source/)"""
import base64
import struct
import subprocess
import zlib
from pathlib import Path

OUT = Path("../docs/img"); OUT.mkdir(parents=True, exist_ok=True)
RAW = Path("build/shots"); RAW.mkdir(parents=True, exist_ok=True)
EXE = Path("build/host/shots"); EXE.parent.mkdir(parents=True, exist_ok=True)
subprocess.run(["cc", "-O1", "-DBUOYAGE_WASM", '-DAPP_VER="1.1"', "-Dsection(x)=unused", "-Ifirmware/src", "-Ifirmware/gen", "-Iweb",
                "-w", "tests/manual_shots.c", "-o", str(EXE), "-lm"], check=True)
for f in RAW.glob("*.raw"):
    f.unlink()
subprocess.run([str(EXE)], check=True)


def chunk(t, d): return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))


def pixels(f):                                  # RGB565 -> RGB
    return [((v >> 11) * 255 // 31, ((v >> 5) & 63) * 255 // 63, (v & 31) * 255 // 31) for v in struct.unpack("<57600H", f.read_bytes())]


def ihdr(w, h, kind): return chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, kind, 0, 0, 0))


def png(frames, out, delay=0):
    """240 x 240, a palette when 256 colours do; more frames: one under the other, or (delay, ms) played as an animation"""
    names = {}
    for f in frames:
        for c in f:
            names.setdefault(c, len(names))
    small = len(names) <= 256
    one = (lambda c: bytes((names[c],))) if small else bytes
    rows = [b"".join(b"\0" + b"".join(map(one, f[y * 240:y * 240 + 240])) for y in range(240)) for f in frames]
    pal = chunk(b"PLTE", b"".join(map(bytes, names))) if small else b""
    kind = 3 if small else 2
    data = b"\x89PNG\r\n\x1a\n"
    if delay:
        data += ihdr(240, 240, kind) + chunk(b"acTL", struct.pack(">II", len(frames), 0)) + pal
        seq = 0
        for i, r in enumerate(rows):
            data += chunk(b"fcTL", struct.pack(">IIIIIHHBB", seq, 240, 240, 0, 0, delay, 1000, 0, 0)); seq += 1
            z = zlib.compress(r, 9)
            if i:
                data += chunk(b"fdAT", struct.pack(">I", seq) + z); seq += 1
            else:
                data += chunk(b"IDAT", z)
    else:
        data += ihdr(240, 240 * len(frames), kind) + pal + chunk(b"IDAT", zlib.compress(b"".join(rows), 9))
    out.write_bytes(data + chunk(b"IEND", b""))


n = 0
for f in sorted(RAW.glob("*.raw")):             # large ones: each pixel twice across and down
    px = pixels(f)
    rows = b"".join((b"\0" + b"".join(bytes(c) * 2 for c in px[y * 240:y * 240 + 240])) * 2 for y in range(240))
    (OUT / f"{f.stem}.png").write_bytes(b"\x89PNG\r\n\x1a\n" + ihdr(480, 480, 2) + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))
    n += 1
print(n, "screens ->", OUT)

# the web pages': the same screens in each theme (../docs/screens/THEME/NAME.png), the pages show the ones of the theme chosen
WEB = Path("../docs/screens")
for i, theme in enumerate(("daylight", "midnight", "braun-amber", "matcha-paper", "acid-lab", "crimson-tape")):
    raw, out = RAW / str(i), WEB / theme
    raw.mkdir(exist_ok=True); out.mkdir(parents=True, exist_ok=True)
    for f in [*raw.glob("*"), *out.glob("*.png")]:
        f.unlink()
    subprocess.run([str(EXE), str(i)], check=True)
    for f in sorted(raw.glob("[!f]*.raw")):
        png([pixels(f)], out / f"{f.stem}.png")
    drums = [pixels(f) for f in sorted(raw.glob("f-drums-*.raw"))]
    png(drums[:1], out / "drums-still.png"); png(drums, out / "drums-play.png", 50)
    png([pixels(f) for f in sorted(raw.glob("f-home-*.raw"))], out / "home-frames.png")
    if i == 0:                                  # the bass of home-frames.png, 34 x 256 points, for the wave of the home page
        w = struct.unpack("<8704h", (raw / "wave.s16").read_bytes()); top = max(map(abs, w)) or 1
        Path("web/wave.b64").write_text(base64.b64encode(struct.pack("8704b", *(round(v * 127 / top) for v in w))).decode() + "\n")
    print(theme, len(list(out.glob("*.png"))), "screens,", sum(f.stat().st_size for f in out.glob("*.png")) // 1024, "KB")
