#!/usr/bin/env python3
"""The manual, short: manual.html. A fixed table of contents on
   the left, a search box that hides the chapters that do not match. Run from the repo root:
   python3 source/tools/make_manual.py      (the pictures: source/tests/manual_shots.py -> docs/img)"""
from pathlib import Path

EXTRA_CSS = """.card h3{margin-top:0}.chips{display:flex;flex-wrap:wrap;gap:6px;margin:10px 0}.chips span{border:1px solid var(--rule);border-radius:999px;padding:3px 11px;font-size:.82rem;color:var(--ink)}\n.grid.sm{grid-template-columns:repeat(auto-fill,minmax(140px,1fr));gap:10px}.grid.sm figcaption{font-size:.8rem}
ul.tight{margin:.4rem 0;padding-left:1.2rem}ul.tight li{margin:.15rem 0}
.layout{display:grid;grid-template-columns:230px 1fr;align-items:start;max-width:1280px;margin:0 auto}
.layout main{max-width:900px;margin:0;padding:30px 28px 80px}
aside.side{position:sticky;top:0;align-self:start;height:100vh;overflow:auto;padding:20px 16px;border-right:1px solid var(--rule)}
aside.side input[type=search]{width:100%;box-sizing:border-box;padding:9px 11px;border-radius:9px;border:1px solid var(--rule);
background:var(--panel2);color:var(--ink);font:.88rem var(--sans);margin-bottom:12px}
aside.side input[type=search]::placeholder{color:var(--mut)}
.side-toc{list-style:none;margin:0;padding:0;display:grid;gap:1px}
.side-toc a{display:block;padding:7px 10px;border-radius:7px;color:var(--mut);text-decoration:none;font-size:.9rem}
.side-toc a:hover{background:var(--panel2);color:var(--ink)}
.side-toc a.cur{background:var(--panel2);color:var(--lime)}
.side-toc li.nohit{display:none}
.chap.hide{display:none}
#noq{display:none;color:var(--mut);padding:30px 0}
@media(max-width:860px){.layout{display:block}aside.side{position:static;height:auto;border-right:0;border-bottom:1px solid var(--rule)}.layout main{max-width:none;margin:0 auto;padding:24px 18px 80px}}
"""
CSS = Path("source/web/manual.css.txt").read_text().replace("</style>", EXTRA_CSS + "</style>")
KOFI = "https://ko-fi.com/omnipotard"


def build():
    img = "docs/img/"

    def fig(name, cap): return f'<figure><img src="{img}{name}.png" alt=""><figcaption>{cap}</figcaption></figure>'

    def grid(items, cls="grid sm"): return f'<div class="{cls}">' + "".join(fig(n, c) for n, c in items) + "</div>"

    def key(k): return f'<span class="key k">{k}</span>'

    nav = [("start", "Start"), ("panel", "Buttons"), ("pages", "Pages"),
           ("sel", "SEL · PERFORM"), ("pads", "FX PADS"), ("seq", "SEQ · DRUMS"), ("looks", "Themes"),
           ("sound", "Sound"), ("data", "Data"), ("help", "Help")]

    chaps = []  # (id, title, html) -- each becomes its own <section class="chap">, searched and listed in the TOC

    # 1 start
    inst = "installer.html"
    chaps.append(("start", "1 · Start",
                  '<div class="card"><ol>' + f'<li><b>Install</b>: <a href="{inst}">installer.html</a> in Chrome or Edge, FM-1 plugged in with a USB data cable. Without it: <code>INSTALL-*</code> scripts (Python 3).</li>'
                      '<li><b>First start</b>: no question: CLASSIC mode, Daylight theme. The start picture waits for any button or key.</li>'
                      '<li><b>Play</b>: the keys; <kbd>PRESETS</kbd> changes the sound at once on every page (the factory ones, then yours); on SEQ it goes through the patterns instead. Each session starts at octave −1.</li>'
                      '<li><b>AUTOSAVE</b> keeps the sound you are making every minute; it comes back at the next start. <kbd>SAVE</kbd> opens the SAVE page (pressed again: SELECT PATCH A, then B, round) and <b>SAVE held</b> there keeps the sound for good in one of 32 slots (K1 the slot); on the naming screen the <b>keys are a letter keyboard</b>: black keys A B C · D E · F G H · I J · K, white keys L to Z then a space; each key writes its letter and moves on (K2 the place, K3 digits and signs, K4 the STYLE); the keyboard is drawn on the screen, the keys down lit. <b>SEL loads</b> the sound in the slot chosen with K1 (SLOT · SEL LOAD), and you stay on SAVE. The last row, <b>NEW</b> (scroll to it with SELECT, K1 turns it), starts again. Left, <b>NEW PRESET</b>: the INIT sound with an empty name. It asks first: turn, stop, then turn again within 3 s; SAVE held + OCT− brings the old sound back. <b>NEW SONG</b>: the same row to the right, or SYSTEM › NEW SONG: the INIT sound, the drums, SEQ BASS, the parameter locks and the automation all start empty and the EQ goes back flat (the EQ belongs to the song); your saved patches, macros and settings stay.</li>'
                  + '</ol></div>'
                  + '<div class="card tip"><h3>' + "Quick start: a beat and a bassline in one minute" + '</h3><ol>' + '<li>Press <kbd>SEQ</kbd> until <b>GROOVE</b> shows. Turn <b>K1</b> for a groove preset, <b>K2</b> for a drum style (TECHNO, DNB, DUB…), <b>K3</b> for more or fewer hats, <b>K4</b> for another take. Or hold <kbd>SEQ</kbd> for a random one.</li>'
                      '<li>Press <kbd>PLAY</kbd>: the drums and a bassline play. Turn K4 again while it plays until you like it.</li>'
                      '<li>Set <b>SCALE</b> (MINOR is a safe start): the keys and the bassline stay in it, no wrong note.</li>'
                      '<li>To record your own bassline: <kbd>SEQ</kbd> to <b>SEQ BASS</b>, <kbd>REC</kbd>, then play the keys while it runs (the <b>METRONOME</b> ticks while you record). OCT− held + black key 10 clears the pattern to start again.</li>'
                      '<li>Change the sound with <kbd>PRESETS</kbd>. That’s it: the rest of the manual is for when you want more.</li>' + '</ol></div>'))

    # 2 buttons
    rows = [("HOME", "PLAY (K1 CUTOFF, K2 RATE / SYNC, K3 · K4 the sound's two MACROS; SELECT further: SUB, DRIVE, DELAY, VOLUME), VISUALIZER (a shape the sound bends)", "<b>SHIFT / CLASSIC</b> mode, back and forth, always on PLAY"),
            ("EDIT", "BASS (A + B, MUTATE, BOUNCE), OSC A, OSC B, SUB, OSC C (sample)", "random: the bass sound"),
            ("ENV", "amp, mod envelopes", "+ knob: the mod envelope on it"),
            ("SEQ", "SEQ BASS, PIANO ROLL, DRUMS, GROOVE", "random: a new bass pattern, in the scale (on DRUMS: drums; on GROOVE: both), in an empty pattern, so none of yours is written over"),
            ("LFO", "LFO 1 (wobble), LFO 2, STEP, matrix, LFO 3", "+ knob: LFO 2 on it · with OCT−: LFO 1 · with OCT+: LFO 3"),
            ("FX", "DIRT, SPACE, DYNAMICS, EQ, MASTER", "<b>FX PADS</b>"),
            ("ARP", "the ARPEGGIATOR, on its own page", ""),
            ("GLO", "SYSTEM, MIDI", "<b>HELP</b>: what the chosen setting does, what the value it is on means and why you may not hear it, then the page's controls (any button closes it)"),
            ("SEL", "FILTER (with its envelope) → PERFORM → MORPH X/Y → FX LIVE → MACROS → MORPH A/B", "hear the saved sound (compare)"),
            ("SAVE", "save", "+ OCT− UNDO / OCT+ REDO (16 steps); on presets: favourite"),
            ("PLAY", "SEQ start / stop", "HOLD: the keys stay on"),
            ("REC", "tap tempo · on SEQ: step record", "stopped: <b>PANIC</b> · playing: <b>AUTOMATION</b> (turn knobs), alone: erase"),
            ("OCT− OCT+", "octave", "+ knob, in SHIFT: the middle / right column")]
    chaps.append(("panel", "2 · The buttons",
                  f'<table><tr><th></th><th>Press</th><th>Hold (2 seconds, a bar fills; GLO: 1)</th></tr>'
                  + "".join(f'<tr><td>{" ".join(key(k) for k in b.split())}</td><td>{p}</td><td>{h}</td></tr>' for b, p, h in rows) + "</table>"
                  + f'<p>Pressing a page button again shows its next view. K1–K4 turn the four rows marked on the screen: scroll past them with <kbd>SELECT</kbd> and the knobs follow. A row that erases, pastes or records asks first: turn, stop, then turn again. <kbd>KNOB ACCEL</kbd> (SYSTEM): OFF, ON, FAST, ULTRA.</p>'
                  + '<ul class="tight">'
                        '<li><b>The PRESETS knob</b> goes through what is kept in the FM-1, either way, round: on SEQ BASS and the PIANO ROLL your bass patterns then the library\'s, on DRUMS the drum patterns, on GROOVE its presets, everywhere else the sounds, factory then yours. A library pattern is tried in an empty pattern, so none of yours is written over: change a note and it stays there, go on and it leaves. With no empty pattern left, only yours are shown. On SAVE PATCH it does nothing, so the name you are typing is safe.</li>'
                        '<li><b>The ALGO knob</b> turns the tabs at the top of the screen, either way, round: the same as pressing the page button again, and backwards. <kbd>ARP</kbd> and FX PADS have one view, so it does nothing there.</li>'
                        '<li><b>HOLD</b>: hold <kbd>PLAY</kbd> (the bar fills). The keys you are holding stay on after you let them go, as a drone, until you play a new phrase or hold <kbd>PLAY</kbd> again “HOLD ON” / “HOLD OFF” shows; the PLAY light is dim while it is on.</li>'
                        '<li><b>PANIC</b>: hold <kbd>REC</kbd> while stopped, or press <kbd>OCT−</kbd> + <kbd>OCT+</kbd> together (any time, playing too, CLASSIC or SHIFT). All notes go off at once, with the FX PADS and their effects, and the delay, reverb and dub echo are emptied. “ALL NOTES OFF” shows. Use it for a stuck note.</li></ul>'))

    # 3 pages -- one picture (HOME); every view listed as text, grouped by the button that opens it (complete, not a
    # sample: FX alone has 10 views, showing a thumbnail of each would not fit a short manual)
    pages = [("HOME", "PLAY (eight settings: the sound, then its live mix), VISUALIZER (HOME again); HOME always opens on the first four. To stay in one kind of sound (SUB, REESE, GROWL, WOBBLE, PLUCK, 808, DRONE, SYNTH), choose it with K4 on a sound list (<kbd>SAVE</kbd> twice): <kbd>PRESETS</kbd> then keeps to it on HOME too"),
             ("EDIT", "BASS (both engines, A/B mix, X-MOD, MUTATE, LOCK, BOUNCE), OSCILLATOR A, OSCILLATOR B, SUB + NOISE, OSCILLATOR C · SAMPLE"),
             ("ENV", "AMP ENVELOPE (ADSR), PITCH / MOD ENVELOPE (the filter envelope is on the FILTER view)"),
             ("SEL", "FILTER (type, cutoff, resonance, drive, its envelope), then the windows (PERFORM, MORPH, FX LIVE, MACROS)"),
             ("SEQ", "SEQ BASS (opens first), PIANO ROLL, DRUMS, GROOVE"),
             ("LFO", "LFO 1 · WOBBLE (with the WOBBLE RECIPES), LFO 2, LFO 3 · GLOBAL, STEP FX, MOD MATRIX"),
             ("FX", "DIRT (saturation + crush), SPACE (reverb, delay, chorus, phaser), DYNAMICS (compressor + OTT), EQ, MASTER (each effect\'s first row: its ON / OFF)"),
             ("SAVE", "SAVE PATCH, then SELECT PATCH A (factory), SELECT PATCH B (yours), round; SAVE held on SAVE PATCH writes; CAT (K4) the category, on its own bar at the top"),
             ("ARP", "ARPEGGIATOR (a small window on top: how many octaves it repeats over, the notes held)"),
             ("GLO", "GLOBAL SETUP (tempo, voice, glide, deep bass, theme, font, loupe, brightness…), ADVANCED (CPU, last stop, knobs, contrast, new song; after a crash its details stay under the title: R = return address, B = last branch, V = type, T = seconds after power-on, # = how many: send a photo with a report), MIDI")]
    chaps.append(("pages", "3 · The pages",
                  '<div class="row">' + fig("p-home", "HOME, the first view")
                  + '<div><ul class="tight">' + "".join(f'<li>{key(b)} {v}</li>' for b, v in pages) + '</ul></div></div>'
                  + '<ul class="tight">' + '<li><b>EQ</b>: SELECT a band; K1 FREQ, K2 GAIN, K3 Q, K4 SHAPE.</li>'
                      '<li><b>OSC C · SAMPLE</b>: 18 sounds (808, kick, snare, vox, reese, growl, pluck, bell, metal, brass; attacks PICK, MALLET, CHIFF, HAMMER, ZAP, SLAP, CLICK, SCRATCH) and 9 textures (vinyl, tape hiss, rain, wind, data, SHIMMER, DARK PAD, BUBBLES, MACHINE). K3 <b>START</b> and K4 <b>END</b> cut the beginning and the end (the cut parts dim on the picture); <b>SPEED</b> 25 %–400 %, the pitch kept (right: slower, left: faster); <b>DIR</b> FORWARD, REVERSE or PING-PONG; PLAY AUTO / LOOP / ONCE.</li>''<li><b>BOUNCE</b> (BASS view, also on OSC C): records 2–4 s of the output, OSC C plays it back (loop, speed, keys): bounce a wobble, then mangle it. Kept until power-off.</li>''<li><b>MUTATE</b> (BASS view): turn it up from 0 and the sound moves towards a new one drawn near it (engines, shapes, filter, wobble length, drive); back to 0 gives the sound back exactly; up again draws another. <b>LOCK</b> keeps the ENGINES, the FILTER or BOTH. Like it? SAVE it.</li>''<li><b>WOBBLE RECIPE</b> (LFO 1 view): YOY, WUB, NEURO, TALK set LFO 1, the filter and a matrix slot for that wobble in one turn (UNDO takes it back).</li>'
                      '<li><b>Not only basses</b>: 24 <b>SYNTH</b> presets after the basses (CAT SYNTH): plucks (BRIGHT, FM, KALIMBA, HOUSE), dub (CHORD, SKANK, ECHO LEAD, ECHO PAD), guitars (PLUCK, CLEAN, DRIVE), keys (E-PIANO, PIANO, ORGAN, HOUSE KEYS), DnB (LEAD, LIQUID PAD, STAB, ATMOS BELL), SUPER SAW, SYNC LEAD, WARM PAD, GLASS KEYS, and <b>INIT SYNTH</b> to start your own. The style <b>SYNTH</b> (chosen in SAVE) leaves DEEP BASS out; play them an octave up, poly. The envelopes\' ATTACK works again past 2 ms (1.2.1b), for pads.</li>'
                      '<li>Almost anything is a <b>destination</b> (LFOs, matrix, macros, quick assign): every level, shape, filter and effect setting, MORPH X / Y / A-B, A/B MIX, the <b>EQ</b> (each band\'s FREQ and GAIN), the <b>envelopes</b> (attack, decay, sustain, release), GLIDE, DRIFT, KEY TRACK, OSC C (level, tune, speed, start, end), the compressor, OTT, phaser feedback, delay time. Quick assign: hold <kbd>LFO</kbd> (or <kbd>ENV</kbd>) and turn the knob, in the EQ, FX PADS and MORPH windows too. <b>Three LFOs</b> (an LFO can move another one: set LFO 2’s DEST to WOB DEPTH or L1 RATE, or LFO 1’s to L2 DEPTH / L2 RATE): LFO 1 and 2 belong to the sound; <b>LFO 3</b> (the LFO page\'s last view: RATE / DIVISION, DEPTH, SHAPE, DEST, SYNC) is global, it stays when you change sound; hold LFO + OCT+ and turn a knob to send it there. An LFO has one destination: for several, use the matrix (LFO 3 is a source there too). Not destinations: the switches and lists (engines, types, ON / OFF), the EQ\'s Q and shape, the drums and the sequencers.</li>' + '</ul>'))

    # 4 SEL -- one picture (MORPH X/Y, the one that needs a picture: a point dragged in a square); the rest as text
    chaps.append(("sel", "4 · SEL: live windows",
                  grid([("x-sel-filter", "SEL: FILTER first"), ("x-save", "SAVE: SEL loads, SAVE held writes"), ("x-presets", "SELECT PATCH: CAT on its bar")]) +
                  '<div class="row">' + fig("w-morph-xy", "MORPH X/Y: 4 versions of the sound in the corners, a point blends them")
                  + '<div><ul class="tight">' + '<li><b>PERFORM</b>: K1–K4 the 4 macros; SELECT goes on to the morph, K1 its X, K2 its Y.</li>'
                      '<li><b>MORPH X/Y</b>: K1 / K2 move the point (an LFO can too), K3 or SELECT picks a corner, K4 its sound; the four corners are A, B, C, D.</li>'
                      '<li><b>FX LIVE</b>: DJ filter, pump, stutter, tape stop, resonance, live, not stored.</li>'
                      '<li><b>MACROS</b>: 4 knobs, each wired to up to 4 destinations. <b>MACROS 1 and 2 belong to the sound</b> (1.2.14b): a factory sound brings two that suit it (a bass GROWL + WOBBLE or BITE, a synth TONE + MOTION; DIRT and SPACE stay on 3 and 4), SAVE keeps yours with your sound, and they are K3 and K4 on HOME for playing live. MACROS 3 and 4 stay the same for every sound. Ready from the start: <b>GROWL</b> (cutoff, resonance, both shapes), <b>WOBBLE</b> (depth, rate), <b>DIRT</b> (filter drive, saturation, X-MOD, noise), <b>SPACE</b> (reverb, delay, chorus: switched on at mix 0 when the knob first moves).</li>'
                      '<li><b>MORPH A/B</b>: PLAY makes the trip between two sounds on the beat.</li>' + '</ul></div></div>'
                  + f'<p>In PERFORM, <kbd>OCT+</kbd> held turns the keys into FX PADS. A page button closes a window.</p>'))

    # 5 pads -- the keybed heat-map: genuinely clearer as a picture than as more rows of text
    chaps.append(("pads", f'5 · FX PADS (FX held)',
                  f'<div class="row">{fig("w-pads", "FX PADS")}<div><table>'
                  + '<tr><td>White 1–8</td><td>wobble speed</td></tr><tr><td>White 9–16</td><td>wobble depth, shape</td></tr>'
                        '<tr><td>Black 1–4</td><td><b>REVERSE</b> (the last 0.7 s backwards), stutter 1/8, stutter 1/16, <b>PITCH DIVE</b> (down two octaves while held)</td></tr><tr><td>OCT+</td><td><b>LATCH</b>: a black pad stays on when let go, off at its next press (OCT+ again: all off)</td></tr><tr><td>Black 5–11</td><td>tape stop, DJ filters, pump, saturate, <b>freeze</b> (the delay\'s last echo held as a loop, without feedback: it does not grow; the delay must be on), crush</td></tr>'
                  + f'</table><p>K1 CUTOFF · K2 RESONANCE · K3 FILTER TYPE · K4 MORPH A/B · SELECT right, then K1: <b>QUANTIZE</b> (OFF to 1/64): a key waits for the next division, so it lands on time. <b>WOBBLE TAP</b>: hold <kbd>LFO</kbd> and press white keys 1–8 (1/2, 1/4, 1/8, 1/16, 1/32, 1/4T, 1/8T, 1/16T): LFO 1 jumps to that division, synced, on the next QUANTIZE step (at once when OFF).</p></div></div>'))

    # 6 sequencers -- the drums' grid and the keys that fill it
    chaps.append(("seq", "6 · SEQ BASS and DRUMS",
                  grid([("d-groove", "GROOVE"), ("d-drums", "DRUMS · TECHNO"), ("d-lock", "PARAMETER LOCK"), ("d-drums-dub", "DUB TECHNO kit"), ("d-seq", "SEQ BASS"), ("x-piano-roll", "PIANO ROLL"), ("v-sample-cut", "OSC C: START / END")])
                  + '<p><b>PLAY</b> starts both sequencers (SEQ BASS and DRUMS) on the tempo; <b>REC</b> on their views records: stopped, step by step; playing, live. '
                        'SEQ opens SEQ BASS, then (press again) its PIANO ROLL, DRUMS and GROOVE.</p>''<p><b>GROOVE</b> (the last view of SEQ): a beat and a bassline in a few turns. Its first row, <b>GROOVE PRESET</b>, sets everything in one turn: the drums\' style and kit, the bass line, the scale, the tempo and a sound to go with it (DNB ROLLER, NEURO, JUNGLE, DUBSTEP HALF, TRAP 808, DUB TECHNO, DUB SKANK, TECHNO DRIVE, HOUSE PLUCK, UK GARAGE, MINIMAL, ELECTRO ACID). K1 <b>DRUM STYLE</b> (the 18 rhythms), K2 <b>DENSITY</b> (fewer or more hats and percussion), K3 <b>VARIATION</b> (a new take of the drums and the bass), K4 <b>FILL</b>; then the drum <b>KIT</b> (808, 909, DUB TECHNO, ACOUSTIC), <b>SCALE</b> (OFF, MINOR, MAJOR, DORIAN, PHRYGIAN, MIN PENTA, HARM MINOR, BLUES) and <b>ROOT</b>, the bass\'s <b>DENSITY</b>, <b>OCTAVES</b>, <b>SLIDES</b>, <b>KICK</b> (free, on the kicks, between the kicks), <b>STEPS</b> (16 / 32 / 64), SWING, BPM. Each turn writes the patterns again, at once, playing or not; edit them after on SEQ BASS and DRUMS. With a SCALE set, the keys and the SEQ BASS notes stay in it. The SEQ BASS presets are still there.</p>'
                        '<table><tr><td>Black keys 1–8</td><td>choose the instrument and play it (REC + PLAY: record it now)</td></tr>'
                        '<tr><td>Black key 9 · 10</td><td>mute the instrument · clear its track</td></tr>'
                        '<tr><td>OCT− held + black 10 · or CLEAR PATTERN</td><td><b>clear the whole pattern</b> (every track; on SEQ BASS: every step). CLEAR PATTERN is the last row of SEQ BASS, DRUMS and GROOVE (there: both); turn it twice</td></tr>'
                        '<tr><td>OCT− held + black 1–8</td><td>mute that instrument, or bring it back, without choosing it</td></tr>'
                        '<tr><td>White keys 1–16</td><td>its steps on the page shown (on / off)</td></tr>'
                        '<tr><td>OCT− · OCT+</td><td>previous · next page of 16 steps (32 and 64-step patterns)</td></tr>'
                        '<tr><td>K1–K4</td><td>LEVEL, TUNE, DECAY, TONE of the instrument</td></tr>'
                        '<tr><td>A white key held + K1–K4 · SELECT</td><td><b>parameter lock</b> on that step: its own LEVEL, TUNE, DECAY, TONE (K1–K4); SELECT right: K1 RATCHET (2–4 hits), K2 ECHO (DUB TECHNO); a white corner marks it. Held + black 10: its locks cleared. Let go untouched: the step goes off</td></tr>'
                        '<tr><td>SELECT, then K1–K4</td><td>the other settings: STEP, HIT (on / accent), PROB (chance), COND, PAT (8 patterns), PRESET, STEPS, KIT, VOL, PLAYS, SWING</td></tr></table>'
                        '<p><b>Colour</b>: all the tracks take the theme\u2019s accent colour (the track chosen has a bigger sphere); muted tracks go grey. '
                        'Each step is a shaded sphere with a thick black outline (an accent is bigger and lighter); a hollow dot has a chance or a condition, a white spark a parameter lock. The light column is the step playing.</p>'
                        '<p><b>Conditions</b> (per step, SEQ BASS too): 1/2, 2/2, 1/4…4/4 (that time round), START / NOT START (the first time round), IF BEFORE (the step before played), IF AFTER (the next one plays). '
                        '<b>Kits</b>: 808, 909, DUB TECHNO (deep kick, chord stab on PERC, its own dub echo), ACOUSTIC (beater kick, snare wires, toms, conga, ride). Under the kit: <b>KICK DRIVE</b> (OFF, 1..7: the kick into a soft clip), <b>SNARE SNAPPY</b> (OFF, 1..7: the wires louder and longer), <b>DUB ECHO</b> (ON / OFF: the DUB TECHNO kit dry). '
                        '<b>Presets</b>: 18 rhythms (TECHNO, HOUSE, DUB, DNB, JUNGLE, DUBSTEP, BREAKBEAT, UK GARAGE, ELECTRO, MINIMAL, HALFTIME, TRAP, ROLLING HATS, FOUR FLOOR, DUB TECHNO, ROCK, FUNK, JAZZ RIDE) in 16, 32 and 64 steps; MY PATTERN brings yours back. '
                        '<b>PLAYS</b>: bass + drums, drums only, bass only. <b>METRONOME</b> (on SEQ BASS, DRUMS and GLO): a tick on each beat, higher on the bar\'s first, WHILE RECORDING (by default), WHILE PLAYING or OFF.</p>'
                        '<p><b>SEQ BASS</b>: per step a note, a NOTE LEN (1/8 step to 64 steps, or HOLD), a type (accent, slide), a chance and a condition; the basslines at the pattern\'s length: 32 steps the riff and its fill, 64 twice as long, 16 the riff alone (change LENGTH: the preset follows). <b>Parameter locks</b>: the rows P-LOCK (CUTOFF, RESO, FILT ENV, DRIVE, WOB RATE, A SHAPE, SMP START) and LOCK VALUE give the cursor\'s step its own value (OFF below the range); a cyan corner marks it. <b>REC while it plays</b>: turning one of these settings, in any view, locks it on the step playing, for the bass, and K1–K4 on the drums.</p>'
                        '<p><b>Automation</b>: while it plays, <b>hold REC and turn the knobs</b> you want to automate (any sound setting, on any page): each one is recorded on the SEQ BASS step playing (\u201cSTEP 5 · AUTO CUTOFF 498 HZ\u201d) and played back at every round, held until the next automated step; STOP gives the sound its own values back. A violet line marks the automated steps on SEQ BASS. To erase: <b>hold REC again without touching anything</b> (\u201cERASING AUTOMATION…\u201d), the steps it passes are cleared; hold it a whole round to clear them all (\u201cAUTOMATION ERASED\u201d when you let go). A short tap of REC still does what it did.</p>'
                        '<p><b>Sync</b>: SYSTEM › MIDI › SYNC OUT = PO / VOLCA puts a pulse every eighth note on the left output while it plays, the sound in mono on the right: '
                        'a stereo-to-two-mono cable to a Pocket Operator (SY mode that follows) or a Volca\'s SYNC IN. MIDI clock in / out is in the same view. <b>MIDI OUT</b> (same view): KEYS sends the FM-1\'s keys over USB MIDI (on the MIDI channel, 1 when OMNI) to record them in a DAW, CLOCK the tempo, or both; KEYS is on by default. <b>MIDI IN</b> works over USB and, from 1.2.5b, over the <b>TRS jack</b> too (notes, CC, program change, clock). If notes play twice, turn off the DAW\'s MIDI thru / echo to the FM-1.</p>'))

    # 6 looks -- the THEME changes the colours only: one picture of the same screen in each
    chaps.append(("looks", "7 · Themes and fonts",
                  '<div class="card tip" id="themes"><h3>' + "THEME" + '</h3><p>'
                  + "In GLO › THEME: 6 colour themes. The layout is the same in all of them, only the colours change. <b>Daylight</b> by default; the first start asks nothing." + '</p>'
                  + grid([("t-daylight", "<b>Daylight</b> Warm light grey and cobalt blue."),
                          ("t-midnight", "<b>Midnight</b> Dark graphite and sky blue, for dark rooms."),
                          ("t-braun-amber", "<b>Braun Amber</b> Warm charcoal and orange."),
                          ("t-matcha-paper", "<b>Matcha Paper</b> Pale green paper and pine green."),
                          ("t-acid-lab", "<b>Acid Lab</b> Black-green and acid lime."),
                          ("t-crimson-tape", "<b>Crimson Tape</b> Warm off-white and red.")], "grid")
                  + '</div>'
                  + '<div class="card" id="uimode"><h3>' + "Display mode and the rest" + '</h3><p>'
                  + "SYSTEM also holds FONT (3: SANS, OUTFIT, TEKTUR; SANS by default), LOUPE (off by default: the names and values bigger) and BRIGHTNESS. Two modes: <b>CLASSIC</b> (lists) and <b>SHIFT</b> (3 columns, OCT− / OCT+ held for the middle and right ones). In SHIFT the tabs are Play, FX, Filter, Env, LFO and Edit: ALGO goes along them, and HOME, FX, SEL, ENV, LFO and EDIT each open their own. SEQ, ARP, SAVE, GLO, PLAY and REC work as in CLASSIC. The detailed pages (Osc A, Mod Matrix, Perform…) are in CLASSIC. Hold HOME to go from one mode to the other." + '</p>'
                  + grid([("s-osc", "SHIFT")]) + '</div>'))

    # 7 sound
    chaps.append(("sound", "8 · The sound",
                  '<ul class="tight">' + '<li><b>Engines</b> (9, on both oscillators): ANALOG, <b>808</b> (a sine falling from PUNCH, up to 4 octaves, to the note over DROP, 5 to 300 ms; DRIVE; the 4th row is CLICK, a 3 ms bite), <b>CS</b> (a CS-80 voice\'s two channels: WAVE saw / both / pulse, DETUNE, MOTION = PWM then drift and noise), WAVE, <b>FM</b> (4 operators like the FM-1\'s own: INDEX, RATIO sets operators 2, 3 and 4, FEEDBACK on the top one; the 4th row is <b>ALGO</b>, 8 ways to wire them: 2>1, 4>3>2>1, 34>2>1, 3>2>1<4, 4>3>1<2, 2>1 4>3, 4>123, and 1+2+3+4 where INDEX is the level of 2, 3 and 4, like drawbars; the screen draws the wiring), <b>GROWL</b> (an FM pair driven into three vowel formants: GROWL the FM, VOWEL glides U O A E I, put an LFO on it for the yoy, BITE the formants\' resonance and the drive; the 4th row is <b>TYPE</b>: CLASSIC, HOLLOW, SUB GROWL, SNARL, METAL, TALK, SCREECH, RIP), <b>ADDITIVE</b> (16 partials like drawbars: TILT darkens the top, HARMONICS how many, ODD/EVEN takes out one or the other; the 4th row is <b>REGISTER</b>: SAW, JAZZ 888, SUB 880, FULL, GOSPEL, HOLLOW, FLUTE, CHURCH; the screen shows the bars), PHASE DIST, HARD SYNC. Each has a 4th row, <b>FOLD</b>: the wave folded back past full level, 1 to 6 times (on CS: <b>RING</b>, channel I times channel II); an LFO can move it</li>'
                      '<li><b>Filter</b>: LP 24, LP 12, BAND, HIGH, NOTCH, VOWEL, COMB, DIODE (acid, 18 dB, it saturates), BAND 24 (a narrow band).</li>'
                      '<li><b>Low end</b>: MONO BASS (mono under 120 Hz), SUB LOCK (sub in phase with OSC A), DEEP BASS (+4 / +7 dB under 90 Hz; SUB HARMONICS: harmonics of the sub so it is heard on small speakers, the low end not louder), OTT.</li>'
                      '<li><b>Output</b>: AUTO LEVEL (same loudness for every sound), limiter always on, MASTER volume last.</li>'
                      '<li><b>Presets</b>: 123 factory sounds (with tags: SUB, REESE, GROWL, WOBBLE, PLUCK, 808, DRONE), 32 of yours.</li>'
                      '<li><b>SEQ BASS</b>: <b>SEQUENCE</b> at the top of the list: <b>ON · KEYS PLAY</b> (the keys play free notes over the sequence, HOLD too), <b>ON · KEYS TRANSPOSE</b> (a key moves the whole line), <b>OFF (BASS LIVE)</b> (the drums run, the bass sequence is silent); 32 patterns of up to 64 steps (on SEQ BASS the <b>white keys are the steps</b> of the page shown, OCT−/OCT+ the page: tap one to turn it on / off, hold it and turn K1 NOTE, K2 LENGTH, K3 CONDITION, K4 VELOCITY; LENGTH 16, 32, 64…; <b>COPY / PASTE</b>: right copies the pattern, left twice pastes it; <b>CHAIN</b>: up to 16 patterns played in turn; <b>PIANO ROLL</b>: press SEQ again on SEQ BASS, K1 step, K2 note, K3 length, K4 type, SAVE names the pattern; stopped, the keys write the notes there one step after the other, REC playing records live), each step with a <b>PROBABILITY</b> (%) and a <b>TRIG CONDITION</b>: 1/2, 2/2, 1/4…4/4 (that time round), START / NOT START (the first time round), IF BEFORE (the step before played), IF AFTER (the step after plays). A white dot marks such steps, the marks top right the page of 16 shown. Each step also has a <b>NOTE LEN</b> (1/8 step to 64 steps, or HOLD: continuous notes and drones). <b>PRESET</b>: 30 basslines (DNB ROLL, DUB STEPPA, ACID, DRONE, SUSTAIN, WOBBLE HALF…), each in 16, 32 and 64 steps; MY PATTERN brings yours back. <b>REC</b>: stopped, the keys write step by step; playing, they record live (the time held sets NOTE LEN).</li><li><b>DRUMS</b> (SEQ, 4th view): 8 tracks, 4 kits (808, 909, <b>DUB TECHNO</b>: deep kick, noisy hats, a minor chord stab on PERC and a dub echo; <b>ACOUSTIC</b>: beater kick, snare wires, toms, conga, ride), one colour each (kick red, snare green, clap pink, closed hat yellow, open hat orange, tom blue, perc violet, cymbal cyan). <b>Black keys</b> choose the instrument (and play it), the 9th mutes it, the 10th clears it; <b>white keys</b> = the 16 steps of the page, <b>lit</b> where the chosen instrument hits (a landmark you can see on the keyboard); <b>OCT− / OCT+</b> = previous / next page. LVL, TUNE, DEC, TONE per track; per step HIT (accent), PROB (chance) and COND (conditions). PRESET: TECHNO, HOUSE, DUB, DNB, JUNGLE, DUBSTEP, BREAKBEAT, UK GARAGE, ELECTRO, MINIMAL, HALFTIME, TRAP, DUB TECHNO, ROCK, FUNK, JAZZ RIDE… in 16 / 32 / 64 steps (fills; toms on ACOUSTIC). PLAYS: bass + drums, drums only or bass only. <b>REC</b> while playing: the black keys record live. <b>ARP</b>: 5 modes. <b>MIDI</b>: learn, clock in / out, program change.</li>' + '</ul>'))

    # 8 data
    data = "data.html"
    chaps.append(("data", "9 · Data page (USB)",
                  '<p>' + f'<a href="{data}"><b>Data</b></a> (Chrome / Edge): back up and restore your sounds (<code>.kwsub</code>), save a RESAMPLE recording as WAV, send a sound file of yours to OSC C (until power-off).' + '</p>'))

    # 9 help
    GH = "https://github.com/Guizmoh/Kawa-Tracker-Fm1"

    def table(head, rows):
        return ("<table><tr>" + "".join(f"<th>{h}</th>" for h in head) + "</tr>" +
                "".join("<tr>" + "".join(f"<td>{c}</td>" for c in r) + "</tr>" for r in rows) + "</table>")

    fix = [
        ("No sound",
         "Turn <kbd>MASTER</kbd> up, then check FX › MASTER › OUTPUT. If the screen shows a LAST STOP, read it in the table below."),
        ("Notes stuck on",
         "Hold <kbd>REC</kbd> while stopped (PANIC), or press <kbd>OCT−</kbd> and <kbd>OCT+</kbd> together. MIDI CC 123 also stops every note."),
        ("Undo a change",
         "Hold <kbd>SAVE</kbd> and press <kbd>OCT−</kbd> to undo, <kbd>OCT+</kbd> to redo (16 steps, on every page). It is for the sound: a pattern is not undone."),
        ("Not sure what a button or knob does here",
         "Hold <kbd>GLO</kbd>: HELP lists what each button, key and knob does on the page you are on. Any button closes it."),
        ("The installer does not work",
         "Use Chrome or Edge, with a data cable (not a charge-only one), and close other MIDI software. Or run the <code>INSTALL-*</code> script (Python 3) from the install folder."),
        ("The screen says USB RESCUE",
         "Rescue mode: only USB and the updater run, no sound. Reinstall with <code>installer.html</code> or the <code>INSTALL-*</code> script. You enter it on purpose by holding <kbd>OCT−</kbd> at power-on."),
        ("It restarted or switched off",
         "Read LAST STOP at the bottom of the screen as it starts, or later in GLO › ADVANCED, then use the table below."),
    ]
    stop = [
        ("<code>WATCHDOG (TOO BUSY)</code>",
         "The firmware was overloaded and restarted itself.",
         "Run fewer effects at once. If it comes back, send a report."),
        ("<code>LOW VOLTAGE (POWER)</code> · <code>1.2 V LOW (POWER)</code>",
         "The power dipped: the battery, the cable or the port.",
         "Use a data cable in a direct USB port, with a charged battery if you run on one."),
        ("<code>CRASH</code> + RET, VEC, AT, #",
         "A bug in the firmware. The numbers say where.",
         "Send a report with those numbers."),
    ]
    chaps.append(("help", "10 · Help",
                  '<p>' + "Find your problem in the first table. LAST STOP tells you why the FM-1 restarted." + '</p>'
                  '<h3>' + "Quick fixes" + '</h3>' +
                  table(["Problem", "What to do"], fix) +
                  '<h3>' + "LAST STOP: why it restarted" + '</h3>' +
                  table(["Reads", "Means", "Do"], stop) +
                  '<h3>' + "Keep your sounds" + '</h3>' +
                  '<p>' + f'Back them up on the <a href="{data}"><b>Data</b></a> page (Chrome / Edge) before an update, as <code>.kwsub</code> files.' + '</p>' +
                  '<h3>' + "Report a problem" + '</h3>' +
                  '<p>' + f'Send these on <a href="{GH}" target="_blank" rel="noopener">GitHub Issues</a>:' + '</p>' +
                  '<ol>' + '<li>The firmware version (press <kbd>GLO</kbd>: it is beside the title, e.g. 1.2.22b).</li>'
                      '<li>The LAST STOP line, word for word.</li>'
                      '<li>What you did just before: the page, the keys, whether a sequence was playing.</li>'
                      '<li>A photo of the screen.</li>' + '</ol>'))

    o = [f'<!doctype html>\n<!-- SPDX-License-Identifier: GPL-3.0-only -- K-WASUB: the manual, generated by source/tools/make_manual.py -->\n'
         f'<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">\n'
         f'<title>K-WASUB · Manual</title>\n'
         f'<meta name="description" content="The K-WASUB manual, short: the buttons, the pages, the live tools, the themes, the sound. A table of contents and a search box on the left.">\n{CSS}</head><body>',
         f'<header class="top"><a class="logo" href="index.html">K-WA<b>SUB</b></a>\n<nav style="margin-left:auto;display:flex;gap:14px;align-items:center">' +
         f'<a href="{KOFI}" target="_blank" rel="noopener" style="color:#f08c3c;font-weight:700">☕ Donate</a>' +
         '</nav></header>\n'
         '<div class="layout">'
         f'<aside class="side"><input type="search" id="q" placeholder="Search the manual…" aria-label="Search">'
         '<ul class="side-toc" id="toc">' + "".join(f'<li><a href="#{a}">{n}</a></li>' for a, n in nav) + '</ul></aside>'
         '<main>']
    o.append(f'<section class="hero"><h1>The <em>K-WASUB</em> manual <small>(BETA)</small></h1>'
             f'<p class="lead">A modern bass synth for the M-VAVE FM-1. The 27 keys play, K1–K4 set what the screen shows (marked K1–K4 on it), the buttons open the pages. Short on purpose: what you see on the screen is not explained again.</p>'
             f'<img src="{img}promo.png" alt="K-WASUB"></section>')
    dbar = f'<div class="dbar"><span>K-WASUB is free. If it helps your sounds, a coffee keeps it going.</span><a href="{KOFI}" target="_blank" rel="noopener">Donate on Ko-fi</a></div>'
    o.append(dbar)
    o.append('<ul class="feat">' + "<li><b>9 engines</b> + FOLD, two oscillators, a sub, a sample / resample oscillator</li><li><b>3 LFOs</b>, <b>LFO learn</b>: hold LFO, turn a knob</li>"
        "<li><b>FX PADS</b> with quantize, <b>PERFORM</b>, <b>MORPH</b> X/Y and A/B</li><li><b>SEQ BASS</b>, ARP, MIDI</li>"
        "<li>Deep, tight low end: OTT, MONO BASS, SUB LOCK, auto level</li><li><b>6 colour themes</b>, 3 fonts</li>" + '</ul>'
             + f'<p class="more"><b>And more is coming.</b> Tell me what would help you most; a donation, even small, helps enormously.</p>')

    for a, title, html in chaps:
        o.append(f'<section class="chap" id="{a}"><h2>{title}</h2>{html}</section>')

    o.append(f'<p id="noq">Nothing matches that search.</p>')
    o.append(dbar)
    spec = "docs/SPECIFICATIONS.md"
    o.append(f'<footer>K-WASUB is free software (GPL-3.0), born from <a href="https://github.com/Guizmoh/Kawa-Tracker-Fm1">KAWA</a> (Omnipotard / Leo Kuroshita, Hügelton Instruments). '
             f'BETA version 1.2.22b, not yet tested on the FM-1 hardware. Tell me what you see on yours (GitHub, Issues). <a href="index.html">← Home</a> · <a href="{spec}">Specifications</a></footer>')
    o.append('</main></div>')
    o.append(f'<a class="fab" href="{KOFI}" target="_blank" rel="noopener">☕ Support K-WASUB</a>')
    o.append('''<script>
(function(){
  var q=document.getElementById("q"), toc=document.getElementById("toc"), noq=document.getElementById("noq");
  var chaps=[].slice.call(document.querySelectorAll(".chap"));
  var items=[].slice.call(toc.querySelectorAll("li"));
  q.addEventListener("input",function(){
    var v=q.value.trim().toLowerCase(), any=false;
    chaps.forEach(function(c){
      var hit=!v||c.textContent.toLowerCase().indexOf(v)>-1;
      c.classList.toggle("hide",!hit); if(hit)any=true;
    });
    items.forEach(function(li){
      var a=li.querySelector("a"), c=document.getElementById(a.getAttribute("href").slice(1));
      li.classList.toggle("nohit",!(!v||(c&&c.textContent.toLowerCase().indexOf(v)>-1)));
    });
    noq.style.display=(v&&!any)?"":"none";
  });
  if("IntersectionObserver" in window){
    var links={}; toc.querySelectorAll("a").forEach(function(a){links[a.getAttribute("href").slice(1)]=a;});
    var obs=new IntersectionObserver(function(es){
      es.forEach(function(e){var a=links[e.target.id]; if(a)a.classList.toggle("cur",e.isIntersecting);});
    },{rootMargin:"-10% 0px -70% 0px"});
    chaps.forEach(function(c){obs.observe(c);});
  }
})();
</script>''')
    o.append('</body></html>\n')
    return "\n".join(o)


page = build()
Path("manual.html").write_text(page)
print("manual.html", len(page), "B")
