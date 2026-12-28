#!/usr/bin/env node
// Repeatable "rerender all" generator for Buoyage FM-1 firmware screens.
// Loads source/build/web/buoyage.wasm, simulates real button/encoder inputs across
// every page, view, window, engine variation, theme, and workflow mode,
// writes crisp 240x240 PNGs into design/screens/, and builds design/screen-map.html.
//
// Usage: node source/tools/rerender_screen_map.mjs [--rebuild]
import fs from "fs";
import path from "path";
import zlib from "zlib";
import { execSync } from "child_process";
import { fileURLToPath } from "url";

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, "../..");
const WASM_PATH = path.join(ROOT, "source/build/web/buoyage.wasm");
const OUT_DIR = path.join(ROOT, "design");
const IMG_DIR = path.join(OUT_DIR, "screens");

if (process.argv.includes("--rebuild") || !fs.existsSync(WASM_PATH)) {
  const llvmBin = "/opt/homebrew/opt/llvm/bin:/opt/homebrew/opt/lld/bin";
  execSync(`PATH="${llvmBin}:$PATH" APP_VER=1.2.22b bash source/web/make_emulator.sh`, {
    cwd: ROOT,
    stdio: "inherit",
  });
}

fs.mkdirSync(IMG_DIR, { recursive: true });

// Hardware button & encoder IDs (from source/firmware/src/platform.c)
const BTN = {
  OCT_DOWN: 0, OCT_UP: 1, FX: 2, SEL: 3, ENV: 4, LFO: 5, EDIT: 6,
  GLO: 7, HOME: 8, SAVE: 9, ARP: 10, SEQ: 11, PLAY: 12, REC: 13,
};
const ENC = {
  SELECT: 0, ALGO: 1, K1: 2, K2: 3, K3: 4, K4: 5, PRESETS: 6,
};

// Pure-Node PNG encoder for 240x240 RGB565 framebuffers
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
    scan[rowOff] = 0; // filter None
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
const dataUriById = new Map();

async function makeSim() {
  const { instance } = await WebAssembly.instantiate(wasmBytes, {});
  const x = instance.exports;
  x.buoyage_init();
  let ms = 0;
  let keys = 0;
  function step(deltaMs) {
    const target = ms + deltaMs;
    while (ms < target) {
      x.buoyage_audio();
      x.buoyage_step();
      x.buoyage_step();
      ms += 256 / 44.1;
    }
  }
  function tap(btn, waitAfter = 120) {
    x.buoyage_button(btn, 1);
    step(30);
    x.buoyage_button(btn, 0);
    step(waitAfter);
  }
  function hold(btn, holdMs, waitAfter = 120) {
    x.buoyage_button(btn, 1);
    step(holdMs);
    x.buoyage_button(btn, 0);
    step(waitAfter);
  }
  function turn(enc, delta, waitAfter = 90) {
    x.buoyage_turn(enc, delta);
    step(waitAfter);
  }
  function keyOn(k) { keys |= (1 << k); x.buoyage_keys(keys); step(60); }
  function keyOff(k) { keys &= ~(1 << k); x.buoyage_keys(keys); step(30); }
  function capture(id) {
    step(90);
    const raw = Buffer.from(new Uint8Array(x.memory.buffer, x.buoyage_screen(), 115200));
    const png = rgb565ToPng(raw);
    const file = `${id}.png`;
    fs.writeFileSync(path.join(IMG_DIR, file), png);
    const uri = `data:image/png;base64,${png.toString("base64")}`;
    dataUriById.set(id, uri);
    return uri;
  }
  step(180);
  return { x, step, tap, hold, turn, keyOn, keyOff, capture };
}

// ---------- 1. Capture complete button navigation map (default theme: Daylight, CLASSIC mode) ----------
const navGroups = [];

async function captureNavGroup(group) {
  const sim = await makeSim();
  // Start from a neutral known page (GLO) if first action is HOME, otherwise HOME
  const cards = [];
  for (const item of group.steps) {
    await item.run(sim);
    const img = sim.capture(item.id);
    cards.push({
      id: item.id,
      title: item.title,
      action: item.action,
      layout: item.layout,
      knobs: item.knobs,
      notes: item.notes || "",
      img,
    });
  }
  navGroups.push({
    key: group.key,
    button: group.button,
    role: group.role,
    quirk: group.quirk || "",
    cards,
  });
}

await captureNavGroup({
  key: "home",
  button: "HOME",
  role: "Play page + Visualizer (2 tabs)",
  quirk: "HOME switches between PLAY and VISUALIZER, and PLAY always opens on its first four settings. ALGO turns the tabs, PRESETS steps through the sounds (on SEQ: through the patterns). Holding HOME switches between CLASSIC and SHIFT, always on PLAY.",
  steps: [
    { id: "nav-home-1", title: "CURRENT PATCH (PLAY)", action: "Boot / HOME ×1", layout: "LY_PLAY", knobs: "K1 Cutoff · K2 Wobble Rate · K3 Macro 1 · K4 Macro 2", run: async (s) => { s.step(40); } },
    { id: "nav-home-2", title: "CURRENT PATCH, page 2", action: "SELECT past the 4th setting", layout: "LY_PLAY", knobs: "K1 Sub · K2 Drive · K3 Delay · K4 Volume", run: async (s) => { s.turn(ENC.SELECT, 4); } },
    { id: "nav-home-3", title: "VISUAL (Fullscreen Scope)", action: "HOME ×2", layout: "win=10", knobs: "K1–K4 same as PLAY's first four", notes: "PRESETS changes the sound. Exits on any page button.", run: async (s) => { s.tap(BTN.HOME); } },
    { id: "nav-home-hold", title: "SHIFT MODE (Play)", action: "Hold HOME 2s", layout: "3 columns", knobs: "K1–K4 the left column (OCT− / OCT+ held: middle / right)", notes: "Hold HOME again for CLASSIC.", run: async (s) => { s.tap(BTN.HOME); s.hold(BTN.HOME, 2200); s.step(1500); } },
  ],
});

await captureNavGroup({
  key: "edit",
  button: "EDIT",
  role: "Oscillators, Sub/Noise, and Sample/Resample layer (5 views)",
  quirk: "First view is a 16-row 'BASS' summary; views 2–5 are individual oscillators. K1–K4 control the four rows in view; SELECT scrolls to the next four.",
  steps: [
    { id: "nav-edit-1", title: "BASS (A+B Summary)", action: "EDIT ×1", layout: "LY_LIST (16 rows)", knobs: "K1 A Eng · K2 B Eng · K3 A/B Mix · K4 X-Mode", run: async (s) => { s.tap(BTN.EDIT); } },
    { id: "nav-edit-2", title: "OSCILLATOR A", action: "EDIT ×2", layout: "LY_LIST (11 rows)", knobs: "K1 Engine · K2 P1 · K3 P2 · K4 P3", run: async (s) => { s.tap(BTN.EDIT); } },
    { id: "nav-edit-3", title: "OSCILLATOR B", action: "EDIT ×3", layout: "LY_LIST (11 rows)", knobs: "K1 Engine · K2 P1 · K3 P2 · K4 P3", run: async (s) => { s.tap(BTN.EDIT); } },
    { id: "nav-edit-4", title: "SUB + NOISE", action: "EDIT ×4", layout: "LY_LIST (7 rows)", knobs: "K1 Sub Lvl · K2 Sub Oct · K3 Sub Wave · K4 Noise Lvl", run: async (s) => { s.tap(BTN.EDIT); } },
    { id: "nav-edit-5", title: "OSC C · SAMPLE / RESAMPLE", action: "EDIT ×5", layout: "LY_LIST (11 rows)", knobs: "K1 Sample · K2 Level · K3 Start · K4 End", run: async (s) => { s.tap(BTN.EDIT); } },
  ],
});

await captureNavGroup({
  key: "env",
  button: "ENV",
  role: "Amp & Mod Envelopes (2 views)",
  quirk: "Filter Envelope is NOT here — it lives inside SEL → FILTER. Hold ENV + turn any knob for Quick Assign.",
  steps: [
    { id: "nav-env-1", title: "AMP ENVELOPE", action: "ENV ×1", layout: "LY_BOX (ADSR)", knobs: "K1 Attack · K2 Decay · K3 Sustain · K4 Release", run: async (s) => { s.tap(BTN.ENV); } },
    { id: "nav-env-2", title: "MOD ENVELOPE", action: "ENV ×2", layout: "LY_BOX (AD)", knobs: "K1 Attack · K2 Decay · K3 Amount · K4 Dest", run: async (s) => { s.tap(BTN.ENV); } },
  ],
});

await captureNavGroup({
  key: "seq",
  button: "SEQ",
  role: "Bass Sequencer, Piano Roll, Drums, Groove Generator (4 screens)",
  quirk: "SEQ ×2 opens PIANO ROLL as a modal window (win=8) rather than a normal view; SEQ ×3 closes it and moves to DRUMS.",
  steps: [
    { id: "nav-seq-1", title: "SEQ BASS", action: "SEQ ×1", layout: "LY_LIST + 16-step bar", knobs: "K1 Preset · K2 Len · K3 Step · K4 Note (white keys = steps)", run: async (s) => { s.tap(BTN.SEQ); } },
    { id: "nav-seq-2", title: "PIANO ROLL", action: "SEQ ×2", layout: "win=8 (Roll)", knobs: "K1 Step · K2 Note · K3 Len · K4 Type (SEL = back)", run: async (s) => { s.tap(BTN.SEQ); } },
    { id: "nav-seq-3", title: "DRUMS (8 Tracks)", action: "SEQ ×3", layout: "LY_LIST + Drum grid", knobs: "K1 Lvl · K2 Tune · K3 Decay · K4 Tone (black=trk, white=step)", run: async (s) => { s.tap(BTN.SEQ); } },
    { id: "nav-seq-4", title: "GROOVE GENERATOR", action: "SEQ ×4", layout: "LY_LIST (16 rows)", knobs: "K1 Preset · K2 Style · K3 Density · K4 Variation", run: async (s) => { s.tap(BTN.SEQ); } },
  ],
});

await captureNavGroup({
  key: "lfo",
  button: "LFO",
  role: "3 LFOs, Step FX, Mod Matrix (5 views)",
  quirk: "Hold LFO + turn any knob = quick-assign LFO 2 (+OCT− = LFO 1, +OCT+ = LFO 3). Mod Matrix splits slots across 12 flat rows.",
  steps: [
    { id: "nav-lfo-1", title: "LFO 1 · WOBBLE", action: "LFO ×1", layout: "LY_LFO (10 rows)", knobs: "K1 Rate · K2 Depth · K3 Shape · K4 Dest", run: async (s) => { s.tap(BTN.LFO); } },
    { id: "nav-lfo-2", title: "LFO 2 · MOTION", action: "LFO ×2", layout: "LY_LFO (9 rows)", knobs: "K1 Rate · K2 Depth · K3 Shape · K4 Dest", run: async (s) => { s.tap(BTN.LFO); } },
    { id: "nav-lfo-3", title: "LFO 3 · GLOBAL", action: "LFO ×3", layout: "LY_LIST (5 rows)", knobs: "K1 Rate · K2 Depth · K3 Shape · K4 Dest", run: async (s) => { s.tap(BTN.LFO); } },
    { id: "nav-lfo-4", title: "STEP FX", action: "LFO ×4", layout: "LY_STEP (7 rows)", knobs: "K1 Pattern · K2 Rate · K3 Gate · K4 Depth", run: async (s) => { s.tap(BTN.LFO); } },
    { id: "nav-lfo-5", title: "MOD MATRIX", action: "LFO ×5", layout: "LY_LIST (12 rows)", knobs: "K1–K4 the four rows in view (source, destination, amount)", run: async (s) => { s.tap(BTN.LFO); } },
  ],
});

await captureNavGroup({
  key: "fx",
  button: "FX",
  role: "Effects Rack, 4-Band EQ, Master, FX Pads (5 views + 1 hold)",
  quirk: "FX ×4 opens the EQ as a custom window (win=3). Holding FX (2s) opens FX PADS (win=6) turning the 27 keys into live FX.",
  steps: [
    { id: "nav-fx-1", title: "DIRT (Sat + Bitcrush)", action: "FX ×1", layout: "LY_LIST (8 rows)", knobs: "K1 On · K2 Drive · K3 Type · K4 Mix", run: async (s) => { s.tap(BTN.FX); } },
    { id: "nav-fx-2", title: "SPACE (Rev/Dly/Chr/Phs)", action: "FX ×2", layout: "LY_LIST (20 rows)", knobs: "K1 Rev On · K2 Rev Mix · K3 Dly On · K4 Dly Mix", run: async (s) => { s.tap(BTN.FX); } },
    { id: "nav-fx-3", title: "DYNAMICS (Comp + OTT)", action: "FX ×3", layout: "LY_LIST (9 rows)", knobs: "K1 Comp On · K2 Comp Amt · K3 OTT Amt · K4 Pump", run: async (s) => { s.tap(BTN.FX); } },
    { id: "nav-fx-4", title: "4-BAND VISUAL EQ", action: "FX ×4", layout: "LY_EQ / win=3", knobs: "K1 Freq · K2 Gain · K3 Q · K4 Shape (SELECT=band)", run: async (s) => { s.tap(BTN.FX); } },
    { id: "nav-fx-5", title: "MASTER (Vol/Glue/Mono)", action: "FX ×5", layout: "LY_LIST (4 rows)", knobs: "K1 Vol · K2 Glue · K3 Sub Boost · K4 Mono Bass", run: async (s) => { s.tap(BTN.FX); } },
    { id: "nav-fx-hold", title: "FX PADS (Live Keys)", action: "Hold FX 2s", layout: "win=6", knobs: "K1 Cut · K2 Res · K3 Type · K4 Morph (keys=FX)", run: async (s) => { s.hold(BTN.FX, 2200); } },
  ],
});

await captureNavGroup({
  key: "sel",
  button: "SEL",
  role: "Filter + 5 Performance Windows (6 screens)",
  quirk: "Biggest IA surprise: SEL opens FILTER first, then cycles 5 completely different fullscreen performance windows (PERFORM → MORPH X/Y → FX LIVE → MACROS → MORPH A/B). Hold SEL = Compare.",
  steps: [
    { id: "nav-sel-1", title: "FILTER (Cut/Res/Env)", action: "SEL ×1", layout: "LY_LIST (11 rows)", knobs: "K1 Cutoff · K2 Reso · K3 Filt Env · K4 Type", run: async (s) => { s.tap(BTN.SEL); } },
    { id: "nav-sel-2", title: "PERFORM (Macros + XY)", action: "SEL ×2", layout: "win=7", knobs: "K1–K4 Macros 1–4 · SELECT to X, Y: K1 X · K2 Y", run: async (s) => { s.tap(BTN.SEL); } },
    { id: "nav-sel-3", title: "MORPH X/Y (4 Corners)", action: "SEL ×3", layout: "win=4", knobs: "K1 X · K2 Y · K3/K4 Corner Sound", run: async (s) => { s.tap(BTN.SEL); } },
    { id: "nav-sel-4", title: "FX LIVE", action: "SEL ×4", layout: "win=1", knobs: "K1 DJ Filter · K2 Pump · K3 Stutter · K4 Tape Stop", run: async (s) => { s.tap(BTN.SEL); } },
    { id: "nav-sel-5", title: "MACROS (Editor)", action: "SEL ×5", layout: "win=2", knobs: "SELECT = target · K1 Target · K2 Amount · K3 Macro · K4 Turn it", run: async (s) => { s.tap(BTN.SEL); } },
    { id: "nav-sel-6", title: "MORPH A/B", action: "SEL ×6", layout: "win=5", knobs: "K1 Morph · K2 B · K3 Parts · K4 Time · PLAY=auto-morph across", run: async (s) => { s.tap(BTN.SEL); } },
  ],
});

await captureNavGroup({
  key: "save",
  button: "SAVE",
  role: "Save Patch + Preset Browsers A & B (3 views)",
  quirk: "Preset browsing lives under SAVE (×2 = Bank A, ×3 = Bank B), NOT under ARP or HOME. Hold SAVE on SAVE to write; hold SAVE in a bank to Favorite.",
  steps: [
    { id: "nav-save-1", title: "SAVE PATCH", action: "SAVE ×1", layout: "LY_SAVE", knobs: "K1 Slot · K2 Letter · K3 Pos · K4 Style (keys type name)", run: async (s) => { s.tap(BTN.SAVE); } },
    { id: "nav-save-2", title: "PRESET BANK A (Factory)", action: "SAVE ×2", layout: "LY_PRESET", knobs: "K1 Scroll · K2 Favs · K3 Load · K4 Tag Filter", run: async (s) => { s.tap(BTN.SAVE); } },
    { id: "nav-save-3", title: "PRESET BANK B (User 32)", action: "SAVE ×3", layout: "LY_PRESET", knobs: "K1 Scroll · K2 Favs · K3 Load · K4 Tag Filter", run: async (s) => { s.tap(BTN.SAVE); } },
  ],
});

await captureNavGroup({
  key: "arp",
  button: "ARP",
  role: "Arpeggiator (1 view)",
  quirk: "Single-view button (internally shares PG_PRE with SAVE/Presets, but ARP always jumps directly to view 3).",
  steps: [
    { id: "nav-arp-1", title: "ARPEGGIATOR", action: "ARP ×1", layout: "LY_LIST (5 rows)", knobs: "K1 On · K2 Mode · K3 Rate · K4 Octaves", run: async (s) => { s.tap(BTN.ARP); } },
  ],
});

await captureNavGroup({
  key: "glo",
  button: "GLO",
  role: "System Setup, Advanced, MIDI, and Context Help (3 views + 1 hold)",
  quirk: "Theme, Font, UI Mode (CLASSIC/SHIFT), Loupe, and Brightness are rows 6–10 of a 16-row GLOBAL SETUP list.",
  steps: [
    { id: "nav-glo-1", title: "GLOBAL SETUP", action: "GLO ×1", layout: "LY_SYS (16 rows)", knobs: "K1 BPM · K2 Voice · K3 Glide · K4 Deep Bass", run: async (s) => { s.tap(BTN.GLO); } },
    { id: "nav-glo-2", title: "ADVANCED", action: "GLO ×2", layout: "LY_SYS (6 rows)", knobs: "CPU Load · Last Stop · Knob Accel · Contrast · New Song", run: async (s) => { s.tap(BTN.GLO); } },
    { id: "nav-glo-3", title: "MIDI & SYNC", action: "GLO ×3", layout: "LY_SYS (9 rows)", knobs: "MIDI Learn · Map · Channel · Clock · Sync Out · Monitor", run: async (s) => { s.tap(BTN.GLO); } },
    { id: "nav-glo-hold", title: "BUILT-IN HELP OVERLAY", action: "Hold GLO 1s", layout: "Overlay", knobs: "Contextual help for whichever page is open", run: async (s) => { s.tap(BTN.HOME); s.hold(BTN.GLO, 1400); } },
  ],
});

// ---------- 2. Parameter-driven visual variations ----------
const engineCards = [];
{
  const sim = await makeSim();
  sim.tap(BTN.EDIT); // BASS
  sim.tap(BTN.EDIT); // OSC A (row 0 = A_ENG, K1 = A_ENG)
  // Reset engine to 0 by turning K1 -15
  sim.turn(ENC.K1, -15, 160);
  // Wait for value popup to fade (~1.3s)
  sim.step(1500);
  const ENGINES = [
    ["ANALOG", "Subtractive VA (Sin/Tri/Saw/Sqr + PW + Drive + Fold)"],
    ["808 / KICK", "Pitch-drop sine bass (Punch, Drop, Drive, Click)"],
    ["CS / DUAL", "CS-80 dual channel (Wave, Detune, Motion, Ring)"],
    ["WAVETABLE", "8 wavetables (Table, Pos, Warp, Fold)"],
    ["FM 4-OP", "4-operator FM with 8 algorithm diagrams"],
    ["GROWL", "FM into 3 vowel formants (Growl, Vowel, Bite, Type)"],
    ["ADDITIVE", "24 harmonic drawbars (Tilt, Harm, Odd/Even, Register)"],
    ["PHASE DIST", "CZ-style phase distortion"],
    ["HARD SYNC", "Synced oscillator pair"],
  ];
  for (let i = 0; i < ENGINES.length; i++) {
    if (i > 0) {
      sim.turn(ENC.K1, 1, 100);
      sim.step(1500); // let popup close so we see the clean engine graphic
    }
    const img = sim.capture(`eng-${i}`);
    engineCards.push({ title: ENGINES[i][0], desc: ENGINES[i][1], action: `OSC A · K1 = ${i}`, img });
  }
}

const filterCards = [];
{
  const sim = await makeSim();
  sim.tap(BTN.SEL); // FILTER (K4 = F_TYPE)
  sim.turn(ENC.K4, -10, 100);
  sim.step(1500);
  const FILTERS = [
    [0, "DARK EDGE (LP 24 dB)"],
    [2, "BAND RAZOR (BP 12 dB)"],
    [5, "TALK BOX (Vowel Formant)"],
    [6, "METAL COMB (Tuned Comb)"],
    [7, "ACID DIODE (LP 18 dB)"],
    [8, "TIGHT BAND (BP 24 dB)"],
  ];
  let cur = 0;
  for (const [idx, label] of FILTERS) {
    if (idx !== cur) {
      sim.turn(ENC.K4, idx - cur, 100);
      cur = idx;
      sim.step(1500);
    }
    const img = sim.capture(`flt-${idx}`);
    filterCards.push({ title: label, action: `SEL ×1 · K4 = ${idx}`, img });
  }
}

const transientCards = [];
{
  const sim = await makeSim();
  sim.tap(BTN.EDIT);
  sim.tap(BTN.EDIT);
  sim.turn(ENC.K1, 1, 60); // capture while value popup is visible!
  transientCards.push({
    title: "VALUE POPUP (Transient)",
    action: "Turn any knob",
    desc: "Shows new value + previous value ('WAS ...') for ~1.2s, floating over the list.",
    img: sim.capture("tr-popup"),
  });
}
{
  const sim = await makeSim();
  sim.x.buoyage_button(BTN.LFO, 1);
  sim.step(350);
  sim.turn(ENC.K1, 3, 60);
  transientCards.push({
    title: "LFO QUICK-ASSIGN",
    action: "Hold LFO + turn K1",
    desc: "Assigns LFO 2 to any knob in one gesture (with OCT− = LFO 1, OCT+ = LFO 3).",
    img: sim.capture("tr-lfoqa"),
  });
  sim.x.buoyage_button(BTN.LFO, 0);
}

// ---------- 3. All 6 Studio Themes (side by side on HOME and OSC A) ----------
// In GLOBAL SETUP (GLO ×1): row 5 = THEME (0=Daylight, 1=Midnight, 2=Braun Amber, 3=Matcha Paper, 4=Acid Lab, 5=Crimson Tape)
const THEMES = [
  { pos: 0, name: "DAYLIGHT STUDIO (Default)", desc: "Warm architectural stone (#ece9e1) + Cobalt (#1a56db) — Braun/TE daylight studio." },
  { pos: 1, name: "MIDNIGHT STUDIO", desc: "Deep graphite (#111317) + Sky Cyan (#38bdf8) — dark room / club mode." },
  { pos: 2, name: "BRAUN AMBER", desc: "Warm charcoal (#141413) + Signal Orange (#f97316) — Dieter Rams hardware." },
  { pos: 3, name: "MATCHA PAPER", desc: "Sage paper (#e7ece4) + Deep Pine (#0f766e) — calm studio daylight." },
  { pos: 4, name: "ACID LAB", desc: "Olive-black (#0d100d) + Acid Lime (#a3e635) — TB-303 / jungle lab." },
  { pos: 5, name: "CRIMSON TAPE", desc: "Warm bone (#f0ece6) + Vermilion (#c8281e) — reel-to-reel studio." },
];

const themeCards = [];
for (const th of THEMES) {
  const sim = await makeSim();
  if (th.pos !== 0) {
    sim.tap(BTN.GLO);
    sim.turn(ENC.SELECT, 5, 80); // row 5 = THEME (starts at pos 0 = Daylight)
    sim.turn(ENC.K2, th.pos, 120); // K2: the 2nd of rows 4-7
    sim.step(1400);
    sim.tap(BTN.HOME);
  }
  const homeImg = sim.capture(`th-${th.pos}-home`);
  sim.tap(BTN.EDIT);
  sim.tap(BTN.EDIT);
  const oscImg = sim.capture(`th-${th.pos}-osc`);
  themeCards.push({ ...th, homeImg, oscImg });
}

// ---------- 4. SHIFT Mode (3-column workflow) ----------
// In GLOBAL SETUP (GLO ×1): row 7 = UI MODE (0=CLASSIC, 1=SHIFT)
const shiftCards = [];
{
  const sim = await makeSim();
  sim.tap(BTN.GLO);
  sim.turn(ENC.SELECT, 7, 80); // row 7 = UI MODE
  sim.turn(ENC.K4, 1, 120);    // K4: the 4th of rows 4-7 -> SHIFT
  sim.step(1400);
  const shiftPages = [
    ["HOME (PLAY · LIVE)", BTN.HOME, "Col 1: LIVE · OCT−: MIX · OCT+: TONE"],
    ["FX (FX RACK)", BTN.FX, "Col 1: DRIVE · OCT−: DYNAMICS · OCT+: SPACE"],
    ["SEL (FILTER)", BTN.SEL, "Col 1: FILTER · OCT−: KEYS · OCT+: SUB"],
    ["ENV (ENVELOPES)", BTN.ENV, "Col 1: AMP · OCT−: FILTER · OCT+: MOD"],
    ["LFO (LIVE)", BTN.LFO, "Col 1: WOBBLE · OCT−: LFO 1 · OCT+: LFO 2"],
    ["EDIT (OSCILLATORS)", BTN.EDIT, "Col 1: MIX · OCT−: OSC A · OCT+: OSC B"],
  ];
  for (let i = 0; i < shiftPages.length; i++) {
    const [title, btn, cols] = shiftPages[i];
    sim.tap(btn);
    shiftCards.push({ title, cols, img: sim.capture(`shift-${i}`) });
  }
}

// ---------- Build interactive HTML Screen Map (Colour Chapters · Switzer · Sky & Sand) ----------
const totalScreens =
  navGroups.reduce((a, g) => a + g.cards.length, 0) +
  engineCards.length + filterCards.length + transientCards.length +
  themeCards.length * 2 + shiftCards.length;

const auditCases = [
  {
    id: "ribbon",
    label: "One top bar per button",
    summary: "The top bar shows only the views of the button you pressed (1 to 6), with their names spelled out. It scrolls sideways when they do not all fit.",
    screen: dataUriById.get("nav-home-1"),
    caption: "HOME ×1 · The top bar lists Play and Visualizer, the two HOME views.",
  },
  {
    id: "sel",
    label: "SEL mixes two unrelated worlds",
    summary: "Pressing SEL once opens Filter (sound design); pressing SEL two to six times cycles five fullscreen performance windows (Perform, Morph X/Y, FX Live, Macros, Morph A/B).",
    screen: dataUriById.get("nav-sel-2"),
    caption: "SEL ×2 · PERFORM sits directly after FILTER in the same button cycle.",
  },
  {
    id: "hidden",
    label: "Presets hide behind SAVE",
    summary: "Preset Banks A and B require pressing SAVE twice or three times. Meanwhile Filter Envelope lives inside SEL rather than ENV, and Piano Roll is a modal window inside SEQ.",
    screen: dataUriById.get("nav-save-2"),
    caption: "SAVE ×2 · PRESET BANK A is reached from the Save button rather than Home or Arp.",
  },
  {
    id: "engines",
    label: "Nine incompatible layout engines",
    summary: "Thirty-nine core screens mix list layouts, box layouts, knob arcs, custom windows, and modal overlays, causing inconsistent K1–K4 bindings and clipped rows.",
    screen: dataUriById.get("nav-fx-4"),
    caption: "FX ×4 · 4-BAND EQ uses a completely different visual grammar from DIRT, SPACE, and DYNAMICS.",
  },
];

const esc = (s) => String(s).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;");

const html = `<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Buoyage FM-1 · Screen Atlas</title>
<link rel="preconnect" href="https://api.fontshare.com">
<link rel="preconnect" href="https://cdn.fontshare.com" crossorigin>
<link href="https://api.fontshare.com/v2/css?f[]=switzer@400,500,600&display=swap" rel="stylesheet">
<style>
  :root {
    --bg: #111214;
    --surface: #181a1e;
    --ink: #e8eaed;
    --muted: #b4bac4;
    --accent: #e07b39;
    --accent-ink: #0f1012;
    --field-1: #111214;  --field-1-ink: #e8eaed;  --field-1-surf: #191b1f;
    --field-2: #181a1f;  --field-2-ink: #e8eaed;  --field-2-surf: #21242b;
    --field-3: #14161a;  --field-3-ink: #e8eaed;  --field-3-surf: #1c1f25;
    --field-4: #0d0e10;  --field-4-ink: #e8eaed;  --field-4-surf: #17191d;
    --step-small: 0.875rem;
    --step-body: 1.125rem;
    --step-lead: 1.5rem;
    --step-head: clamp(2.25rem, 1.5rem + 3vw, 4rem);
    --step-display: clamp(2.75rem, 1.8rem + 5.2vw, 6rem);
    --margin: clamp(16px, 2.5vw, 32px);
    --ease: cubic-bezier(0.16, 1, 0.3, 1);
  }
  *, *::before, *::after { box-sizing: border-box; }
  html { scroll-behavior: smooth; }
  body {
    margin: 0;
    background: var(--field-1);
    color: var(--ink);
    font-family: "Switzer", -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif;
    font-size: var(--step-body);
    line-height: 1.5;
    letter-spacing: -0.005em;
    -webkit-font-smoothing: antialiased;
    overflow-x: hidden;
  }
  a { color: inherit; }
  img { display: block; max-width: 100%; height: auto; }
  button { font: inherit; color: inherit; cursor: pointer; border: 0; background: none; }
  :focus-visible { outline: 3px solid var(--accent); outline-offset: 3px; }

  .wrap {
    width: 100%;
    max-width: 1408px;
    margin: 0 auto;
    padding-left: var(--margin);
    padding-right: var(--margin);
  }

  /* Navigation: plain bar on Field 1 */
  .site-nav {
    background: var(--field-1);
    color: var(--field-1-ink);
    padding: 20px 0;
  }
  .nav-inner {
    display: flex;
    flex-wrap: wrap;
    align-items: center;
    justify-content: space-between;
    gap: 16px 28px;
  }
  .wordmark {
    font-size: var(--step-body);
    font-weight: 600;
    letter-spacing: -0.03em;
    text-decoration: none;
  }
  .nav-links {
    display: flex;
    flex-wrap: wrap;
    align-items: center;
    gap: 20px;
  }
  .nav-links a {
    font-size: var(--step-small);
    font-weight: 500;
    text-decoration: none;
    transition: opacity 160ms var(--ease);
  }
  .nav-links a:hover { opacity: 0.65; }
  .btn-primary {
    display: inline-flex;
    align-items: center;
    justify-content: center;
    background: var(--accent);
    color: var(--accent-ink);
    padding: 11px 20px;
    font-size: var(--step-small);
    font-weight: 600;
    text-decoration: none;
    border-radius: 0;
    transition: transform 180ms var(--ease), background-color 180ms var(--ease);
  }
  .btn-primary:hover { transform: translateY(-2px); background: #ee8c4b; }
  .btn-primary:active { transform: translateY(0); }

  /* Chapters: full-bleed flat colour fields */
  .chapter {
    width: 100%;
    padding: clamp(72px, 9vw, 136px) 0;
    overflow-x: clip;
  }
  .ch-sky { background: var(--field-1); color: var(--field-1-ink); }
  .ch-sand { background: var(--field-2); color: var(--field-2-ink); }
  .ch-yellow { background: var(--field-3); color: var(--field-3-ink); }
  .ch-dark { background: var(--field-4); color: var(--field-4-ink); }

  /* Hero: Mosaic masthead, title on axis */
  .hero {
    min-height: 82svh;
    padding: clamp(20px, 3vw, 40px) 0 clamp(48px, 6vw, 88px);
    display: flex;
    align-items: center;
  }
  .hero-grid {
    display: grid;
    grid-template-columns: minmax(0, 1.15fr) minmax(0, 0.85fr);
    gap: clamp(28px, 4vw, 64px);
    align-items: center;
  }
  .hero-title {
    margin: 0;
    font-size: var(--step-display);
    font-weight: 600;
    line-height: 0.94;
    letter-spacing: -0.04em;
  }
  .line-mask {
    display: block;
    overflow: hidden;
    padding-bottom: 0.06em;
  }
  .line-inner {
    display: block;
    transform: translateY(108%);
    animation: rise-line 900ms var(--ease) forwards;
  }
  .line-mask:nth-child(2) .line-inner { animation-delay: 110ms; }
  @keyframes rise-line {
    to { transform: translateY(0); }
  }
  .hero-sub {
    margin: 28px 0 32px;
    font-size: var(--step-lead);
    line-height: 1.35;
    max-width: 34ch;
    opacity: 0;
    transform: translateY(18px);
    animation: fade-up 700ms var(--ease) 260ms forwards;
  }
  .hero-actions {
    display: flex;
    flex-wrap: wrap;
    align-items: center;
    gap: 20px;
    opacity: 0;
    transform: translateY(18px);
    animation: fade-up 700ms var(--ease) 340ms forwards;
  }
  .hero-stat {
    font-size: var(--step-small);
    font-weight: 500;
    font-variant-numeric: tabular-nums;
  }
  @keyframes fade-up {
    to { opacity: 1; transform: translateY(0); }
  }

  /* Hero live mosaic specimen */
  .hero-mosaic {
    display: grid;
    grid-template-columns: 1.35fr 0.65fr;
    gap: 12px;
    align-items: start;
  }
  .hero-main-shot {
    background: #0a0a0a;
    padding: 14px;
    position: relative;
  }
  .hero-main-shot img {
    width: 100%;
    aspect-ratio: 1 / 1;
    image-rendering: pixelated;
    transition: opacity 280ms var(--ease), transform 360ms var(--ease);
  }
  .hero-main-cap {
    margin-top: 10px;
    color: #f2f2f2;
    font-size: var(--step-small);
    font-weight: 500;
    display: flex;
    justify-content: space-between;
    gap: 8px;
  }
  .hero-side-stack {
    display: grid;
    gap: 12px;
  }
  .hero-mini {
    background: #0a0a0a;
    padding: 8px;
    transition: transform 220ms var(--ease);
  }
  .hero-mini:hover { transform: translateY(-3px); }
  .hero-mini img {
    width: 100%;
    aspect-ratio: 1 / 1;
    image-rendering: pixelated;
  }

  /* Section headings */
  .sec-head {
    margin: 0 0 20px;
    font-size: var(--step-head);
    font-weight: 600;
    line-height: 0.96;
    letter-spacing: -0.04em;
    max-width: 16ch;
  }
  .sec-lead {
    margin: 0 0 48px;
    font-size: var(--step-lead);
    line-height: 1.38;
    max-width: 48ch;
  }

  /* Chapter 1 (intro): Edge-to-edge heavy paragraph + clean open typography columns */
  .heavy-statement {
    margin: 0 0 48px;
    font-size: var(--step-lead);
    font-weight: 500;
    line-height: 1.32;
    letter-spacing: -0.02em;
    max-width: 44ch;
  }
  .term-columns {
    display: grid;
    grid-template-columns: repeat(2, minmax(0, 1fr));
    gap: 40px 64px;
  }
  .term-block {
    padding: 0;
  }
  .term-block h3 {
    margin: 0 0 10px;
    font-size: var(--step-lead);
    font-weight: 600;
    letter-spacing: -0.025em;
    line-height: 1.15;
  }
  .term-block p {
    margin: 0;
    font-size: var(--step-body);
    line-height: 1.5;
  }

  /* Chapter 2 (list): Interactive Button-to-Screen Atlas on Signal Yellow */
  .deck-bar {
    display: flex;
    flex-wrap: wrap;
    gap: 8px;
    margin-bottom: 36px;
  }
  .deck-btn {
    padding: 12px 18px;
    font-size: var(--step-small);
    font-weight: 600;
    background: var(--field-3-surf);
    color: var(--field-3-ink);
    transition: transform 160ms var(--ease), background-color 160ms var(--ease), color 160ms var(--ease);
  }
  .deck-btn:hover { transform: translateY(-2px); background: #2a2e37; color: #ffffff; }
  .deck-btn[aria-pressed="true"] { background: #e8eaed; color: #111214; }
  .deck-btn.is-all[aria-pressed="true"] { background: var(--accent); color: var(--accent-ink); }

  .atlas-group {
    margin-bottom: 48px;
  }
  .atlas-group[hidden] { display: none; }
  .atlas-meta {
    display: grid;
    grid-template-columns: minmax(0, 0.9fr) minmax(0, 1.1fr);
    gap: 24px 48px;
    align-items: baseline;
    margin-bottom: 24px;
  }
  .atlas-meta h3 {
    margin: 0 0 6px;
    font-size: var(--step-head);
    font-weight: 600;
    letter-spacing: -0.03em;
    line-height: 1;
  }
  .atlas-role {
    margin: 0;
    font-size: var(--step-lead);
    font-weight: 500;
    line-height: 1.3;
  }
  .atlas-quirk {
    margin: 0;
    font-size: var(--step-body);
    font-weight: 500;
    background: var(--field-3-surf);
    padding: 16px 20px;
  }

  /* Banded agenda rows instead of identical boxed cards */
  .agenda {
    display: grid;
    gap: 8px;
  }
  .agenda-row {
    display: grid;
    grid-template-columns: 168px minmax(0, 1fr) 240px;
    gap: 20px 32px;
    align-items: center;
    background: var(--field-3-surf);
    padding: 16px 20px;
    transition: transform 200ms var(--ease);
  }
  .agenda-row:nth-child(even) { background: #21252d; }
  .agenda-row:hover { transform: translateX(4px); }
  .agenda-act {
    font-size: var(--step-body);
    font-weight: 600;
    font-variant-numeric: tabular-nums;
  }
  .agenda-layout {
    display: block;
    font-size: var(--step-small);
    font-weight: 400;
    margin-top: 4px;
  }
  .agenda-info h4 {
    margin: 0 0 6px;
    font-size: var(--step-lead);
    font-weight: 600;
    letter-spacing: -0.02em;
    line-height: 1.15;
  }
  .agenda-info p {
    margin: 0;
    font-size: var(--step-body);
  }
  .agenda-note {
    margin-top: 8px !important;
    font-size: var(--step-small) !important;
    font-weight: 500;
  }
  .agenda-shot {
    background: #0a0a0a;
    padding: 8px;
    justify-self: end;
  }
  .agenda-shot img {
    width: 224px;
    height: 224px;
    image-rendering: pixelated;
  }

  /* Chapter 3 (showcase): Object on a disc — Navigation Friction Audit */
  .disc-layout {
    display: grid;
    grid-template-columns: minmax(0, 1fr) minmax(0, 1fr);
    gap: clamp(32px, 5vw, 72px);
    align-items: center;
  }
  .audit-list {
    display: grid;
    gap: 12px;
  }
  .audit-btn {
    text-align: left;
    padding: 20px 24px;
    background: var(--field-4-surf);
    color: var(--field-4-ink);
    transition: background-color 180ms var(--ease), transform 180ms var(--ease);
  }
  .audit-btn:hover { transform: translateX(4px); background: #23262c; }
  .audit-btn[aria-pressed="true"] { background: var(--accent); color: var(--accent-ink); }
  .audit-btn strong {
    display: block;
    font-size: var(--step-lead);
    font-weight: 600;
    letter-spacing: -0.02em;
    line-height: 1.15;
    margin-bottom: 6px;
  }
  .audit-btn span {
    display: block;
    font-size: var(--step-body);
    line-height: 1.45;
  }
  .disc-stage {
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 20px;
  }
  .disc-circle {
    width: min(100%, 420px);
    aspect-ratio: 1 / 1;
    border-radius: 50%;
    background: #1f232b;
    display: grid;
    place-items: center;
    padding: 44px;
    transition: background-color 320ms var(--ease);
  }
  .disc-circle img {
    width: 240px;
    height: 240px;
    image-rendering: pixelated;
    transition: opacity 240ms var(--ease), transform 280ms var(--ease);
  }
  .disc-caption {
    margin: 0;
    max-width: 40ch;
    text-align: center;
    font-size: var(--step-body);
    color: var(--field-4-ink);
  }

  /* Chapter 4 (gallery): Parameter-driven variations on Sky */
  .var-split {
    display: grid;
    grid-template-columns: minmax(0, 1.35fr) minmax(0, 0.65fr);
    gap: 32px;
    align-items: start;
  }
  .engine-wall {
    display: grid;
    grid-template-columns: repeat(3, minmax(0, 1fr));
    gap: 28px 20px;
  }
  .var-tile {
    padding: 0;
    transition: transform 200ms var(--ease);
  }
  .var-tile:first-child {
    grid-column: span 2;
  }
  .var-tile:hover { transform: translateY(-4px); }
  .var-tile img {
    width: 100%;
    aspect-ratio: 1 / 1;
    image-rendering: pixelated;
    background: #0a0a0a;
  }
  .var-tile h4 {
    margin: 12px 0 4px;
    font-size: var(--step-body);
    font-weight: 600;
    line-height: 1.2;
  }
  .var-tile p {
    margin: 0;
    font-size: var(--step-small);
    line-height: 1.4;
  }
  .side-rail {
    display: grid;
    gap: 20px;
  }
  .side-rail-head {
    margin: 0 0 8px;
    font-size: var(--step-lead);
    font-weight: 600;
    letter-spacing: -0.02em;
  }
  .rail-item {
    display: grid;
    grid-template-columns: 112px minmax(0, 1fr);
    gap: 16px;
    align-items: center;
    padding: 0;
  }
  .rail-item img {
    width: 112px;
    height: 112px;
    image-rendering: pixelated;
    background: #0a0a0a;
  }
  .rail-item h4 {
    margin: 0 0 4px;
    font-size: var(--step-body);
    font-weight: 600;
    line-height: 1.2;
  }
  .rail-item p {
    margin: 0;
    font-size: var(--step-small);
  }

  /* Chapter 5 (work): All 6 Themes + SHIFT Mode on Obsidian */
  .theme-list {
    display: grid;
    gap: 16px;
    margin-bottom: 72px;
  }
  .theme-band {
    display: grid;
    grid-template-columns: minmax(0, 1fr) 240px 240px;
    gap: 20px 28px;
    align-items: center;
    background: var(--field-4-surf);
    padding: 20px 24px;
  }
  .theme-band h3 {
    margin: 0 0 8px;
    font-size: var(--step-lead);
    font-weight: 600;
    letter-spacing: -0.02em;
  }
  .theme-band p {
    margin: 0;
    font-size: var(--step-body);
  }
  .theme-band img {
    width: 240px;
    height: 240px;
    image-rendering: pixelated;
    background: #000;
  }
  .shift-wall {
    display: grid;
    grid-template-columns: repeat(2, minmax(0, 1fr));
    gap: 36px 28px;
  }
  .shift-tile {
    padding: 0;
    display: grid;
    grid-template-columns: 200px minmax(0, 1fr);
    gap: 20px;
    align-items: center;
  }
  .shift-tile img {
    width: 200px;
    height: 200px;
    image-rendering: pixelated;
    background: #000;
  }
  .shift-tile h4 {
    margin: 0 0 6px;
    font-size: var(--step-lead);
    font-weight: 600;
    line-height: 1.15;
  }
  .shift-tile p {
    margin: 0;
    font-size: var(--step-body);
  }

  /* Footer: The mark, built large on Sand */
  .site-footer {
    background: var(--field-2);
    color: var(--field-2-ink);
    padding: clamp(56px, 7vw, 96px) 0 40px;
    overflow-x: clip;
  }
  .mark-blocks {
    display: grid;
    grid-template-columns: repeat(7, minmax(0, 1fr));
    gap: 6px;
    align-items: end;
    height: clamp(120px, 22vw, 240px);
    margin-bottom: 56px;
  }
  .mark-b {
    background: #232730;
    color: var(--field-2-ink);
    display: flex;
    align-items: flex-end;
    justify-content: center;
    font-weight: 600;
    font-size: var(--step-display);
    line-height: 0.88;
    padding-bottom: 10px;
    letter-spacing: -0.04em;
  }
  .mark-b:nth-child(1) { height: 100%; }
  .mark-b:nth-child(2) { height: 68%; background: var(--accent); color: var(--accent-ink); }
  .mark-b:nth-child(3) { height: 92%; }
  .mark-b:nth-child(4) { height: 76%; }
  .mark-b:nth-child(5) { height: 100%; }
  .mark-b:nth-child(6) { height: 82%; }
  .mark-b:nth-child(7) { height: 96%; }
  .footer-row {
    display: flex;
    flex-wrap: wrap;
    justify-content: space-between;
    align-items: center;
    gap: 20px;
  }
  .footer-cmd {
    margin: 0;
    font-size: var(--step-body);
  }
  .footer-cmd code {
    font-family: ui-monospace, SFMono-Regular, Menlo, monospace;
    background: var(--field-2-surf);
    padding: 4px 8px;
    font-size: 0.9em;
  }

  /* Scroll-triggered entrance motion (graceful fallback if no JS) */
  .js .reveal {
    opacity: 0;
    transform: translateY(24px);
    transition: opacity 620ms var(--ease), transform 620ms var(--ease);
  }
  .js .reveal.is-in {
    opacity: 1;
    transform: translateY(0);
  }

  @media (max-width: 1024px) {
    .hero-grid, .disc-layout, .var-split, .atlas-meta, .shift-wall { grid-template-columns: 1fr; }
    .theme-band { grid-template-columns: 1fr 1fr; }
    .theme-band > div:first-child { grid-column: 1 / -1; }
    .agenda-row { grid-template-columns: 1fr 224px; }
    .agenda-act-col { grid-column: 1 / -1; }
  }
  @media (max-width: 720px) {
    .term-columns, .engine-wall, .shift-wall, .shift-tile { grid-template-columns: 1fr; }
    .var-tile:first-child { grid-column: span 1; }
    .agenda-row { grid-template-columns: 1fr; }
    .agenda-shot { justify-self: start; }
    .theme-band { grid-template-columns: 1fr; }
    .hero-mosaic { grid-template-columns: 1fr; }
    .hero-side-stack { grid-template-columns: repeat(3, 1fr); }
  }
  @media (prefers-reduced-motion: reduce) {
    .line-inner, .hero-sub, .hero-actions, .js .reveal {
      animation: none !important;
      transition: none !important;
      opacity: 1 !important;
      transform: none !important;
    }
  }
</style>
<script>document.documentElement.classList.add("js");</script>
</head>
<body>
<nav class="site-nav" aria-label="Chapters">
  <div class="wrap nav-inner">
    <a class="wordmark" href="#top">Buoyage FM-1</a>
    <div class="nav-links">
      <a href="#terms">Terms</a>
      <a href="#atlas">Button atlas</a>
      <a href="#audit">Friction audit</a>
      <a href="#variations">Engines</a>
      <a href="#themes">Themes &amp; Shift</a>
      <a class="btn-primary" href="#atlas">Explore ${totalScreens} screens</a>
    </div>
  </div>
</nav>

<main id="top">
  <section class="chapter ch-sky hero">
    <div class="wrap hero-grid">
      <div>
        <h1 class="hero-title">
          <span class="line-mask"><span class="line-inner">All ${totalScreens} FM-1</span></span>
          <span class="line-mask"><span class="line-inner">screens.</span></span>
        </h1>
        <p class="hero-sub">Every page, engine, theme, and Shift view of Buoyage 1.2.22b, rendered live from WebAssembly.</p>
        <div class="hero-actions">
          <a class="btn-primary" href="#atlas">Open button deck</a>
          <span class="hero-stat">10 panel buttons · 39 core screens · 9 engines · 6 themes</span>
        </div>
      </div>
      <div class="hero-mosaic">
        <div class="hero-main-shot">
          <img id="hero-live-img" src="${dataUriById.get("nav-home-1")}" alt="Live captured Buoyage FM-1 screen" width="240" height="240">
          <div class="hero-main-cap">
            <span id="hero-live-name">CURRENT PATCH · HOME ×1</span>
            <span id="hero-live-idx">1 / 6</span>
          </div>
        </div>
        <div class="hero-side-stack">
          <div class="hero-mini"><img src="${dataUriById.get("nav-fx-4")}" alt="4-Band Visual EQ screen" width="240" height="240"></div>
          <div class="hero-mini"><img src="${dataUriById.get("nav-seq-2")}" alt="Seq Bass Piano Roll screen" width="240" height="240"></div>
          <div class="hero-mini"><img src="${dataUriById.get("eng-4")}" alt="FM 4-Op Oscillator screen" width="240" height="240"></div>
        </div>
      </div>
    </div>
  </section>

  <section class="chapter ch-sand" id="terms">
    <div class="wrap">
      <h2 class="sec-head reveal">Classic, Shift, and themes</h2>
      <p class="heavy-statement reveal">Buoyage separates workflow mode (how buttons map to controls) from visual theme (how the panel draws them).</p>
      <div class="term-columns">
        <article class="term-block reveal">
          <h3>Classic mode</h3>
          <p>The default workflow in Global Setup. Each physical button cycles through full views of 4 to 21 rows. Encoders K1 through K4 edit the four rows marked on screen; Select scrolls and they follow; Algorithm changes the highlighted value.</p>
        </article>
        <article class="term-block reveal">
          <h3>Shift mode</h3>
          <p>An alternative three-column grid workflow showing twelve parameters at once across six pages. K1 through K4 edit column one; holding Octave Down shifts to column two; holding Octave Up shifts to column three.</p>
        </article>
        <article class="term-block reveal">
          <h3>One layout</h3>
          <p>Every page has the same frame: a top bar with the view names, a line with the title and status, a picture, and four cards that show what K1 through K4 are set to.</p>
        </article>
        <article class="term-block reveal">
          <h3>Six colour themes</h3>
          <p>Daylight (the default), Midnight, Braun Amber, Matcha Paper, Acid Lab and Crimson Tape. They change the colours only; the layout stays the same.</p>
        </article>
      </div>
    </div>
  </section>

  <section class="chapter ch-yellow" id="atlas">
    <div class="wrap">
      <h2 class="sec-head reveal">Button-to-screen atlas</h2>
      <p class="sec-lead reveal">Pick any FM-1 button to inspect its exact tap and hold sequence in Classic mode.</p>

      <div class="deck-bar reveal" role="toolbar" aria-label="Filter by physical FM-1 button">
        <button class="deck-btn is-all" type="button" data-btn="all" aria-pressed="true">All 10 buttons (${navGroups.reduce((a, g) => a + g.cards.length, 0)})</button>
        ${navGroups.map(g => `<button class="deck-btn" type="button" data-btn="${g.key}" aria-pressed="false">${esc(g.button)} (${g.cards.length})</button>`).join("")}
      </div>

      ${navGroups.map(g => `
      <div class="atlas-group" data-group="${g.key}">
        <div class="atlas-meta reveal">
          <div>
            <h3>${esc(g.button)}</h3>
            <p class="atlas-role">${esc(g.role)}</p>
          </div>
          ${g.quirk ? `<p class="atlas-quirk">${esc(g.quirk)}</p>` : ""}
        </div>
        <div class="agenda">
          ${g.cards.map(c => `
          <article class="agenda-row reveal">
            <div class="agenda-act-col">
              <span class="agenda-act">${esc(c.action)}</span>
              <span class="agenda-layout">${esc(c.layout)}</span>
            </div>
            <div class="agenda-info">
              <h4>${esc(c.title)}</h4>
              <p>${esc(c.knobs)}</p>
              ${c.notes ? `<p class="agenda-note">${esc(c.notes)}</p>` : ""}
            </div>
            <div class="agenda-shot">
              <img src="${c.img}" alt="${esc(c.title)}" width="240" height="240" loading="lazy">
            </div>
          </article>`).join("")}
        </div>
      </div>`).join("")}
    </div>
  </section>

  <section class="chapter ch-dark" id="audit">
    <div class="wrap">
      <h2 class="sec-head reveal">Why navigation feels fractured</h2>
      <p class="sec-lead reveal">Four structural patterns explain why moving through the top bar and physical buttons feels unpredictable before a single pixel is restyled.</p>
      <div class="disc-layout">
        <div class="audit-list reveal">
          ${auditCases.map((a, idx) => `
          <button class="audit-btn" type="button" data-audit="${idx}" aria-pressed="${idx === 0 ? "true" : "false"}">
            <strong>${esc(a.label)}</strong>
            <span>${esc(a.summary)}</span>
          </button>`).join("")}
        </div>
        <div class="disc-stage reveal">
          <div class="disc-circle" id="disc-circle">
            <img id="disc-img" src="${auditCases[0].screen}" alt="${esc(auditCases[0].label)}" width="240" height="240">
          </div>
          <p class="disc-caption" id="disc-caption">${esc(auditCases[0].caption)}</p>
        </div>
      </div>
    </div>
  </section>

  <section class="chapter ch-sky" id="variations">
    <div class="wrap">
      <h2 class="sec-head reveal">Engines, filters, and popups</h2>
      <p class="sec-lead reveal">The same oscillator and filter pages reshape their graphics as you turn K1 or K4. Turning any knob or holding LFO triggers transient overlays.</p>
      <div class="var-split">
        <div>
          <h3 class="side-rail-head reveal">All nine Oscillator A engines (EDIT ×2, turn K1)</h3>
          <div class="engine-wall">
            ${engineCards.map(c => `
            <article class="var-tile reveal">
              <img src="${c.img}" alt="${esc(c.title)}" width="240" height="240" loading="lazy">
              <h4>${esc(c.title)}</h4>
              <p>${esc(c.desc)}</p>
            </article>`).join("")}
          </div>
        </div>
        <div class="side-rail">
          <h3 class="side-rail-head reveal">Filter curves &amp; overlays</h3>
          ${filterCards.map(c => `
          <article class="rail-item reveal">
            <img src="${c.img}" alt="${esc(c.title)}" width="240" height="240" loading="lazy">
            <div>
              <h4>${esc(c.title)}</h4>
              <p>${esc(c.action)}</p>
            </div>
          </article>`).join("")}
          ${transientCards.map(c => `
          <article class="rail-item reveal">
            <img src="${c.img}" alt="${esc(c.title)}" width="240" height="240" loading="lazy">
            <div>
              <h4>${esc(c.title)}</h4>
              <p>${esc(c.desc)}</p>
            </div>
          </article>`).join("")}
        </div>
      </div>
    </div>
  </section>

  <section class="chapter ch-dark" id="themes">
    <div class="wrap">
      <h2 class="sec-head reveal">Six Studio themes and Shift mode</h2>
      <p class="sec-lead reveal">Every theme in Global Setup rendered on the exact same Hoover DnB patch (Home left, Oscillator A right), followed by all six three-column Shift views.</p>
      <div class="theme-list">
        ${themeCards.map(t => `
        <article class="theme-band reveal">
          <div>
            <h3>${esc(t.name)}</h3>
            <p>${esc(t.desc)}</p>
          </div>
          <img src="${t.homeImg}" alt="${esc(t.name)} Home" width="240" height="240" loading="lazy">
          <img src="${t.oscImg}" alt="${esc(t.name)} Oscillator A" width="240" height="240" loading="lazy">
        </article>`).join("")}
      </div>

      <h3 class="sec-head reveal" style="margin-bottom:24px;">Shift mode grid</h3>
      <div class="shift-wall">
        ${shiftCards.map(c => `
        <article class="shift-tile reveal">
          <img src="${c.img}" alt="${esc(c.title)}" width="240" height="240" loading="lazy">
          <div>
            <h4>${esc(c.title)}</h4>
            <p>${esc(c.cols)}</p>
          </div>
        </article>`).join("")}
      </div>
    </div>
  </section>
</main>

<footer class="site-footer">
  <div class="wrap">
    <div class="mark-blocks" aria-hidden="true">
      <div class="mark-b">K</div>
      <div class="mark-b">-</div>
      <div class="mark-b">W</div>
      <div class="mark-b">A</div>
      <div class="mark-b">S</div>
      <div class="mark-b">U</div>
      <div class="mark-b">B</div>
    </div>
    <div class="footer-row">
      <p class="footer-cmd">Regenerate all ${totalScreens} screens from firmware: <code>node source/tools/rerender_screen_map.mjs --rebuild</code></p>
      <a class="btn-primary" href="#top">Back to top</a>
    </div>
  </div>
</footer>

<script>
(() => {
  // 1. Live cycling hero specimen
  const heroSlides = [
    [${JSON.stringify(dataUriById.get("nav-home-1"))}, "CURRENT PATCH · HOME ×1"],
    [${JSON.stringify(dataUriById.get("nav-fx-4"))}, "4-BAND EQ · FX ×4"],
    [${JSON.stringify(dataUriById.get("nav-sel-2"))}, "PERFORM · SEL ×2"],
    [${JSON.stringify(dataUriById.get("nav-seq-2"))}, "PIANO ROLL · SEQ ×2"],
    [${JSON.stringify(dataUriById.get("eng-4"))}, "FM 4-OP · EDIT ×2"],
    [${JSON.stringify(dataUriById.get("shift-1"))}, "SHIFT OSCILLATORS · SHIFT MODE"],
  ];
  const heroImg = document.getElementById("hero-live-img");
  const heroName = document.getElementById("hero-live-name");
  const heroIdx = document.getElementById("hero-live-idx");
  let slide = 0;
  const reduced = window.matchMedia("(prefers-reduced-motion: reduce)").matches;
  if (!reduced && heroImg) {
    setInterval(() => {
      slide = (slide + 1) % heroSlides.length;
      heroImg.style.opacity = "0.2";
      setTimeout(() => {
        heroImg.src = heroSlides[slide][0];
        heroName.textContent = heroSlides[slide][1];
        heroIdx.textContent = (slide + 1) + " / " + heroSlides.length;
        heroImg.style.opacity = "1";
      }, 150);
    }, 2800);
  }

  // 2. Interactive button deck filter
  const deckBtns = [...document.querySelectorAll(".deck-btn")];
  const groups = [...document.querySelectorAll(".atlas-group")];
  deckBtns.forEach((btn) => {
    btn.addEventListener("click", () => {
      const target = btn.dataset.btn;
      deckBtns.forEach((b) => b.setAttribute("aria-pressed", String(b === btn)));
      groups.forEach((g) => {
        g.hidden = target !== "all" && g.dataset.group !== target;
      });
    });
  });

  // 3. Interactive Friction Audit disc spotlight
  const audits = ${JSON.stringify(auditCases)};
  const discColours = ["#1f232b", "#2a241f", "#1d2729", "#28212b"];
  const auditBtns = [...document.querySelectorAll(".audit-btn")];
  const discImg = document.getElementById("disc-img");
  const discCap = document.getElementById("disc-caption");
  const discCircle = document.getElementById("disc-circle");
  auditBtns.forEach((btn) => {
    btn.addEventListener("click", () => {
      const i = Number(btn.dataset.audit);
      auditBtns.forEach((b) => b.setAttribute("aria-pressed", String(b === btn)));
      discImg.style.opacity = "0";
      setTimeout(() => {
        discImg.src = audits[i].screen;
        discCap.textContent = audits[i].caption;
        discCircle.style.backgroundColor = discColours[i % discColours.length];
        discImg.style.opacity = "1";
      }, 140);
    });
  });

  // 4. Staggered scroll reveals
  const reveals = [...document.querySelectorAll(".reveal")];
  if (reduced || !("IntersectionObserver" in window)) {
    reveals.forEach((el) => el.classList.add("is-in"));
  } else {
    const io = new IntersectionObserver((entries) => {
      let delay = 0;
      entries.forEach((entry) => {
        if (!entry.isIntersecting) return;
        const el = entry.target;
        el.style.transitionDelay = Math.min(delay, 240) + "ms";
        delay += 60;
        el.classList.add("is-in");
        io.unobserve(el);
      });
    }, { threshold: 0.08, rootMargin: "0px 0px -30px 0px" });
    reveals.forEach((el) => io.observe(el));
  }
})();
</script>
</body>
</html>
`;

const outHtml = path.join(OUT_DIR, "screen-map.html");
fs.writeFileSync(outHtml, html);
console.log(`Rendered ${totalScreens} screens -> ${outHtml}`);
