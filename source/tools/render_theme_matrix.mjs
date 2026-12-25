#!/usr/bin/env node
// Captures REAL K-WASUB FM-1 firmware 240x240 PNG screenshots from ksub.wasm
// for all 23 pages across all 8 original themes (184 PNGs total) into design/screens/matrix/.
// Usage: node source/tools/render_theme_matrix.mjs
import fs from "fs";
import path from "path";
import zlib from "zlib";
import { fileURLToPath } from "url";

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, "../..");
const WASM_PATH = path.join(ROOT, "source/build/web/ksub.wasm");
const MATRIX_DIR = path.join(ROOT, "design/screens/matrix");

fs.mkdirSync(MATRIX_DIR, { recursive: true });

const BTN = {
  OCT_DOWN: 0, OCT_UP: 1, FX: 2, SEL: 3, ENV: 4, LFO: 5, EDIT: 6,
  GLO: 7, HOME: 8, SAVE: 9, ARP: 10, SEQ: 11, PLAY: 12, REC: 13,
};
const ENC = {
  SELECT: 0, ALGO: 1, K1: 2, K2: 3, K3: 4, K4: 5, PRESETS: 6,
};

const crcTable = new Uint32Array(256);
for (let n = 0; n < 256; n++) {
  let c = n;
  for (let k = 0; k < 8; k++) c = (c & 1) ? (0xedb88320 ^ (c >>> 1)) : (c >>> 1);
  crcTable[n] = c >>> 0;
}
function crc32(buf) {
  let c = 0xffffffff;
  for (let i = 0; i < buf.length; i++) c = crcTable[(c ^ buf[i]) & 0xff] ^ (c >>> 8);
  return (c ^ 0xffffffff) >>> 0;
}
function pngChunk(type, data) {
  const len = Buffer.alloc(4);
  len.writeUInt32BE(data.length, 0);
  const tb = Buffer.from(type, "ascii");
  const crcBuf = Buffer.alloc(4);
  crcBuf.writeUInt32BE(crc32(Buffer.concat([tb, data])), 0);
  return Buffer.concat([len, tb, data, crcBuf]);
}
function rgb565ToPng(raw) {
  const W = 240, H = 240;
  const stride = W * 3 + 1;
  const scan = Buffer.alloc(stride * H);
  for (let y = 0; y < H; y++) {
    const rowOff = y * stride;
    scan[rowOff] = 0;
    for (let x = 0; x < W; x++) {
      const i = (y * W + x) * 2;
      const v = raw[i] | (raw[i + 1] << 8);
      const r = (((v >> 11) & 31) * 255 / 31) | 0;
      const g = (((v >> 5) & 63) * 255 / 63) | 0;
      const b = ((v & 31) * 255 / 31) | 0;
      const p = rowOff + 1 + x * 3;
      scan[p] = r; scan[p + 1] = g; scan[p + 2] = b;
    }
  }
  const ihdr = Buffer.alloc(13);
  ihdr.writeUInt32BE(W, 0); ihdr.writeUInt32BE(H, 4);
  ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
  const idat = zlib.deflateSync(scan, { level: 6 });
  return Buffer.concat([
    Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]),
    pngChunk("IHDR", ihdr),
    pngChunk("IDAT", idat),
    pngChunk("IEND", Buffer.alloc(0)),
  ]);
}

const wasmBytes = fs.readFileSync(WASM_PATH);

async function makeThemeSim(themePos) {
  const { instance } = await WebAssembly.instantiate(wasmBytes, {});
  const x = instance.exports;
  x.ksub_init();
  let ms = 0;
  let keys = 0;
  function step(deltaMs) {
    const target = ms + deltaMs;
    while (ms < target) {
      x.ksub_audio();
      x.ksub_step();
      x.ksub_step();
      ms += 256 / 44.1;
    }
  }
  function tap(btn, waitAfter = 120) {
    x.ksub_button(btn, 1);
    step(30);
    x.ksub_button(btn, 0);
    step(waitAfter);
  }
  function hold(btn, holdMs, waitAfter = 120) {
    x.ksub_button(btn, 1);
    step(holdMs);
    x.ksub_button(btn, 0);
    step(waitAfter);
  }
  function turn(enc, delta, waitAfter = 90) {
    x.ksub_turn(enc, delta);
    step(waitAfter);
  }
  function keyOn(k) { keys |= (1 << k); x.ksub_keys(keys); step(60); }
  function capture(fileBase) {
    step(100);
    const raw = Buffer.from(new Uint8Array(x.memory.buffer, x.ksub_screen(), 115200));
    const png = rgb565ToPng(raw);
    fs.writeFileSync(path.join(MATRIX_DIR, `${fileBase}.png`), png);
  }

  step(180);
  keyOn(5);
  step(80);

  // Switch to the target theme (row 5 in GLO ×1; default boot theme is pos 1 = RIBBON CLASSIC)
  if (themePos !== 1) {
    tap(BTN.GLO);
    turn(ENC.SELECT, 5, 80);
    turn(ENC.ALGO, themePos - 1, 120);
    step(1300); // let theme change popup clear
    tap(BTN.HOME);
  }

  return { step, tap, hold, turn, capture };
}

// 8 Original Themes in TH_ORD:
// 0: CLASSIC GLOW, 1: RIBBON CLASSIC, 2: STUDIO, 3: PURE, 4: RACK, 5: TECH, 6: RIBBON, 7: CLASSIC (Flat)
const THEME_POSITIONS = [0, 1, 2, 3, 4, 5, 6, 7];

let total = 0;
for (const pos of THEME_POSITIONS) {
  const p = (id) => `th-${pos}-${id}`;

  // HOME + VISUAL + HELP
  {
    const s = await makeThemeSim(pos);
    s.capture(p("home")); total++;
    s.tap(BTN.HOME); // MIX
    s.tap(BTN.HOME); // VISUAL (win=10)
    s.capture(p("visual")); total++;
  }
  {
    const s = await makeThemeSim(pos);
    s.hold(BTN.GLO, 700); // BUILT-IN HELP OVERLAY on HOME
    s.capture(p("help")); total++;
  }

  // EDIT -> OSC A
  {
    const s = await makeThemeSim(pos);
    s.tap(BTN.EDIT); // BASS
    s.tap(BTN.EDIT); // OSC A
    s.capture(p("fm")); total++;
  }

  // ENV -> AMP
  {
    const s = await makeThemeSim(pos);
    s.tap(BTN.ENV); // AMP ENV
    s.capture(p("env")); total++;
  }

  // SEQ -> SEQ BASS, PIANO ROLL, DRUMS
  {
    const s = await makeThemeSim(pos);
    s.tap(BTN.SEQ); // SEQ BASS
    s.capture(p("seq")); total++;
    s.tap(BTN.SEQ); // PIANO ROLL (win=8)
    s.capture(p("pianoroll")); total++;
    s.tap(BTN.SEQ); // DRUMS
    s.capture(p("drums")); total++;
  }

  // LFO -> LFO 1, LFO 3, MOD MATRIX
  {
    const s = await makeThemeSim(pos);
    s.tap(BTN.LFO); // LFO 1
    s.capture(p("lfo")); total++;
    s.tap(BTN.LFO); // LFO 2
    s.tap(BTN.LFO); // LFO 3
    s.capture(p("lfo3")); total++;
    s.tap(BTN.LFO); // STEP FX
    s.tap(BTN.LFO); // MOD MATRIX
    s.capture(p("matrix")); total++;
  }

  // FX -> DYNAMICS, 4-BAND EQ, MASTER
  {
    const s = await makeThemeSim(pos);
    s.tap(BTN.FX); // DIRT
    s.tap(BTN.FX); // SPACE
    s.tap(BTN.FX); // DYNAMICS
    s.capture(p("dynamics")); total++;
    s.tap(BTN.FX); // 4-BAND EQ
    s.capture(p("eq")); total++;
    s.tap(BTN.FX); // MASTER
    s.capture(p("master")); total++;
  }

  // Hold FX -> FX PADS
  {
    const s = await makeThemeSim(pos);
    s.hold(BTN.FX, 700);
    s.capture(p("fxpads")); total++;
  }

  // SEL -> FILTER, PERFORM, MORPH X/Y, FX LIVE, MORPH A/B
  {
    const s = await makeThemeSim(pos);
    s.tap(BTN.SEL); // FILTER
    s.capture(p("filter")); total++;
    s.tap(BTN.SEL); // PERFORM
    s.capture(p("perform")); total++;
    s.tap(BTN.SEL); // MORPH X/Y
    s.capture(p("morphxy")); total++;
    s.tap(BTN.SEL); // FX LIVE
    s.capture(p("fxlive")); total++;
    s.tap(BTN.SEL); // MACROS
    s.tap(BTN.SEL); // MORPH A/B
    s.capture(p("morphab")); total++;
  }

  // SAVE -> SAVE PATCH, PRESET BANK A
  {
    const s = await makeThemeSim(pos);
    s.tap(BTN.SAVE); // SAVE PATCH
    s.capture(p("save")); total++;
    s.tap(BTN.SAVE); // PRESET BANK A
    s.capture(p("presets")); total++;
  }

  // GLO -> GLOBAL SETUP
  {
    const s = await makeThemeSim(pos);
    s.tap(BTN.GLO);
    s.capture(p("system")); total++;
  }

  process.stdout.write(`Theme ${pos}/7 done (${total} PNGs)\n`);
}

console.log(`Captured ${total} real firmware PNGs into design/screens/matrix/`);
