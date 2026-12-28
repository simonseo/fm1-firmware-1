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
           ("sel", "SEL · Perform"), ("pads", "Effects Pads"), ("seq", "SEQ · Drum Sequencer"), ("looks", "Themes"),
           ("sound", "Sound"), ("data", "Data"), ("help", "Help")]

    chaps = []  # (id, title, html) -- each becomes its own <section class="chap">, searched and listed in the TOC

    # 1 start
    inst = "installer.html"
    chaps.append(("start", "1 · Start",
                  '<div class="card"><ol>' + f'<li><b>Install</b>: <a href="{inst}">installer.html</a> in Chrome or Edge, FM-1 plugged in with a USB data cable. Without it: <code>INSTALL-*</code> scripts (Python 3).</li>'
                      '<li><b>First start</b>: no question: CLASSIC mode, Daylight theme, straight on the Play page.</li>'
                      '<li><b>Play</b>: the keys; <kbd>PRESETS</kbd> changes the sound at once on every page (the factory ones, then yours); on SEQ it goes through the patterns instead. Each session starts at octave −1.</li>'
                      '<li><b>Autosave</b> keeps the sound you are making every minute; it comes back at the next start. <kbd>SAVE</kbd> opens the Save Patch page (pressed again: Preset Bank A, then B, round) and <b>SAVE held</b> there keeps the sound for good in one of 32 slots (K1 the slot); on the naming screen the <b>keys are a letter keyboard</b>: black keys A B C · D E · F G H · I J · K, white keys L to Z then a space; each key writes its letter and moves on (K2 the place, K3 digits and signs, K4 the Style); the keyboard is drawn on the screen, the keys down lit. <b>SEL loads</b> the sound in the slot chosen with K1 (“Slot (SEL load)”), and you stay on Save Patch. The last row, <b>New</b> (scroll to it with SELECT, K1 turns it), starts again. Left, <b>New Preset</b>: the INIT sound with an empty name. It asks first: turn, stop, then turn again within 3 s; SAVE held + OCT− brings the old sound back. <b>New Song</b>: the same row to the right, or GLO › Advanced › New Song: the INIT sound, the drums, Bass Sequencer, the parameter locks and the automation all start empty and the EQ goes back flat (the EQ belongs to the song); your saved patches, macros and settings stay.</li>'
                  + '</ol></div>'
                  + '<div class="card tip"><h3>' + "Quick start: a beat and a bassline in one minute" + '</h3><ol>' + '<li>Press <kbd>SEQ</kbd> until <b>Groove Generator</b> shows. Turn <b>K1</b> for a groove preset, <b>K2</b> for a drum style (TECHNO, DNB, DUB…), <b>K3</b> for more or fewer hats, <b>K4</b> for another take. Or hold <kbd>SEQ</kbd> for a random one.</li>'
                      '<li>Press <kbd>PLAY</kbd>: the drums and a bassline play. Turn K4 again while it plays until you like it.</li>'
                      '<li>Set <b>Scale</b> (Minor is a safe start): the keys and the bassline stay in it, no wrong note.</li>'
                      '<li>To record your own bassline: <kbd>SEQ</kbd> to <b>Bass Sequencer</b>, <kbd>REC</kbd>, then play the keys while it runs (the <b>Metronome</b> ticks while you record). OCT− held + black key 10 clears the pattern to start again.</li>'
                      '<li>Change the sound with <kbd>PRESETS</kbd>. That’s it: the rest of the manual is for when you want more.</li>' + '</ol></div>'))

    # 2 buttons
    rows = [("HOME", "Play (K1 Cutoff, K2 Rate / Sync, K3 · K4 the sound's two Macros; SELECT further: Sub Level, distortion Amount, delay Mix, Output), Visualizer (a shape the sound bends)", "<b>SHIFT / CLASSIC</b> mode, back and forth, always on Play"),
            ("EDIT", "Bass (A + B, Mutate, Bounce), Oscillator A, Oscillator B, Sub & Noise, Sampler (Osc C)", "random: the bass sound"),
            ("ENV", "amp, mod envelopes", "+ knob: the mod envelope on it"),
            ("SEQ", "Bass Sequencer, Piano Roll, Drum Sequencer, Groove Generator", "random: a new bass pattern, in the scale (on Drum Sequencer: drums; on Groove Generator: both), in an empty pattern, so none of yours is written over"),
            ("LFO", "LFO 1 (wobble), LFO 2, LFO 3, Step Effects, Modulation Matrix", "+ knob: LFO 2 on it · with OCT−: LFO 1 · with OCT+: LFO 3"),
            ("FX", "Distortion, Space Effects, Dynamics, 4-Band Equalizer, Master Output", "<b>Effects Pads</b>"),
            ("ARP", "the Arpeggiator, on its own page", ""),
            ("GLO", "Device Setup, Advanced, MIDI", "<b>Help</b>: what the chosen setting does, what the value it is on means and why you may not hear it, then the page's controls (any button closes it)"),
            ("SEL", "Filter (with its envelope), Perform, Morph X/Y, Live Effects, Macros, Morph A/B", "hear the saved sound (compare)"),
            ("SAVE", "Save Patch, Preset Bank A, Preset Bank B", "on Save Patch: write the sound · in a bank: favourite · + OCT− Undo / OCT+ Redo (16 steps)"),
            ("PLAY", "start / stop the sequencers", "Hold: the keys stay on"),
            ("REC", "tap tempo · on SEQ: step record", "stopped: <b>Panic</b> · playing: <b>Automation</b> (turn knobs, at once), alone for 2 seconds: erase"),
            ("OCT− OCT+", "octave", "+ knob, in SHIFT: the middle / right column")]
    chaps.append(("panel", "2 · The buttons",
                  f'<table><tr><th></th><th>Press</th><th>Hold (2 seconds, a bar fills; GLO: 1)</th></tr>'
                  + "".join(f'<tr><td>{" ".join(key(k) for k in b.split())}</td><td>{p}</td><td>{h}</td></tr>' for b, p, h in rows) + "</table>"
                  + f'<p>Pressing a page button again shows its next view. K1–K4 turn the four rows marked on the screen: scroll past them with <kbd>SELECT</kbd> and the knobs follow. A row that erases, pastes or records asks first: turn, stop, then turn again. <b>Knob Accel</b> (GLO › Advanced): Off, On, Fast, Ultra.</p>'
                  + '<ul class="tight">'
                        '<li><b>The PRESETS knob</b> goes through what is kept in the FM-1, either way, round: on Bass Sequencer and the Piano Roll your bass patterns then the library\'s, on Drum Sequencer the drum patterns, on Groove Generator its presets, everywhere else the sounds, factory then yours. A library pattern is tried in an empty pattern, so none of yours is written over: change a note and it stays there, go on and it leaves. With no empty pattern left, only yours are shown. On Save Patch it does nothing, so the name you are typing is safe.</li>'
                        '<li><b>The ALGO knob</b> turns the tabs at the top of the screen, either way, round: the same as pressing the page button again, and backwards. <kbd>ARP</kbd> and Effects Pads have one view, so it does nothing there.</li>'
                        '<li><b>Hold</b>: hold <kbd>PLAY</kbd> (the bar fills). The keys you are holding stay on after you let them go, as a drone, until you play a new phrase or hold <kbd>PLAY</kbd> again. “Hold on” / “Hold off” shows; the PLAY light is dim while it is on.</li>'
                        '<li><b>Panic</b>: hold <kbd>REC</kbd> while stopped, or press <kbd>OCT−</kbd> + <kbd>OCT+</kbd> together (any time, playing too, CLASSIC or SHIFT). All notes go off at once, with the Effects Pads and their effects, and the delay, reverb and dub echo are emptied. “All notes off” shows. Use it for a stuck note.</li></ul>'))

    # 3 pages -- one picture (HOME); every view listed as text, grouped by the button that opens it (complete, not a
    # sample: FX alone has 10 views, showing a thumbnail of each would not fit a short manual)
    pages = [("HOME", "Play (eight settings: the sound, then its live mix), Visualizer (HOME again); HOME always opens on the first four. To stay in one kind of sound (Sub, Reese, Growl, Wobble, Pluck, 808, Drone, Synth), choose it with K4 on a sound list (<kbd>SAVE</kbd> twice): <kbd>PRESETS</kbd> then keeps to it on HOME too"),
             ("EDIT", "Bass (both engines, A/B mix, X-Mod, Mutate, Lock, Bounce), Oscillator A, Oscillator B, Sub & Noise, Sampler (Osc C)"),
             ("ENV", "Amplitude Envelope (ADSR), Modulation Envelope (the filter envelope is on the Filter page)"),
             ("SEL", "Filter (type, cutoff, resonance, drive, its envelope), then the windows (Perform, Morph, Live Effects, Macros)"),
             ("SEQ", "Bass Sequencer (opens first), Piano Roll, Drum Sequencer, Groove Generator"),
             ("LFO", "Low Freq Osc 1 (LFO 1, the wobble, with the Wobble Recipes), Low Freq Osc 2, Global LFO 3, Step Effects, Modulation Matrix"),
             ("FX", "Distortion (saturation + crush), Space Effects (reverb, delay, chorus, phaser), Dynamics (compressor + OTT), 4-Band Equalizer, Master Output (each effect\'s first row: its On / Off)"),
             ("SAVE", "Save Patch, then Preset Bank A (factory), Preset Bank B (yours), round; SAVE held on Save Patch writes; K4 the category (CAT), on its own bar at the top"),
             ("ARP", "Arpeggiator (a small window on top: how many octaves it repeats over, the notes held)"),
             ("GLO", "Device Setup (tempo, voice, glide, deep bass, theme, font, loupe, brightness…), Advanced (CPU, last stop, knobs, contrast, new song; after a crash its details stay under the title: R = return address, B = last branch, V = type, T = seconds after power-on, # = how many: send a photo with a report), MIDI")]
    chaps.append(("pages", "3 · The pages",
                  '<div class="row">' + fig("p-home", "HOME, the first view")
                  + '<div><ul class="tight">' + "".join(f'<li>{key(b)} {v}</li>' for b, v in pages) + '</ul></div></div>'
                  + '<ul class="tight">' + '<li><b>EQ</b>: SELECT a band; K1 Freq, K2 Gain, K3 Q, K4 Shape.</li>'
                      '<li><b>Sampler (Osc C)</b>: 18 sounds (808, kick, snare, vox, reese, growl, pluck, bell, metal, brass; attacks Pick, Mallet, Chiff, Hammer, Zap, Slap, Click, Scratch) and 9 textures (vinyl, tape hiss, rain, wind, data, Shimmer, Dark Pad, Bubbles, Machine). K3 <b>Start</b> and K4 <b>End</b> cut the beginning and the end (the cut parts dim on the picture); <b>Speed</b> 25 %–400 %, the pitch kept (right: slower, left: faster); <b>Dir</b> Forward, Reverse or Ping-Pong; Play Auto / Loop / Once.</li>''<li><b>Bounce</b> (Bass page, also on Sampler): records 2–4 s of the output, Osc C plays it back (loop, speed, keys): bounce a wobble, then mangle it. Kept until power-off.</li>''<li><b>Mutate</b> (Bass page): turn it up from 0 and the sound moves towards a new one drawn near it (engines, shapes, filter, wobble length, drive); back to 0 gives the sound back exactly; up again draws another. <b>Lock</b> keeps the Engines, the Filter or Both. Like it? SAVE it.</li>''<li><b>Wobble Recipe</b> (Low Freq Osc 1): Yoy, Wub, Neuro, Talk set LFO 1, the filter and a matrix slot for that wobble in one turn (Undo takes it back).</li>'
                      '<li><b>Not only basses</b>: 24 <b>Synth</b> presets after the basses (category Synth): plucks (BRIGHT, FM, KALIMBA, HOUSE), dub (CHORD, SKANK, ECHO LEAD, ECHO PAD), guitars (PLUCK, CLEAN, DRIVE), keys (E-PIANO, PIANO, ORGAN, HOUSE KEYS), DnB (LEAD, LIQUID PAD, STAB, ATMOS BELL), SUPER SAW, SYNC LEAD, WARM PAD, GLASS KEYS, and <b>INIT SYNTH</b> to start your own. The style <b>Synth</b> (chosen in SAVE) leaves Deep Bass out; play them an octave up, poly. The envelopes\' Attack works again past 2 ms (1.2.1b), for pads.</li>'
                      '<li>Almost anything is a <b>destination</b> (LFOs, matrix, macros, quick assign): every level, shape, filter and effect setting, Morph X, Y and A/B, A / B Mix, the <b>EQ</b> (each band\'s Freq and Gain), the <b>envelopes</b> (attack, decay, sustain, release), Glide, Drift, Key Track, Osc C (level, tune, speed, start, end), the compressor, OTT, phaser feedback, delay time. Quick assign: hold <kbd>LFO</kbd> (or <kbd>ENV</kbd>) and turn the knob, in the EQ, Effects Pads and Morph windows too. <b>Three LFOs</b> (an LFO can move another one: set LFO 2’s Dest to Wob Depth or L1 Rate, or LFO 1’s to L2 Depth / L2 Rate): LFO 1 and 2 belong to the sound; <b>LFO 3</b> (the LFO page\'s third tab: Rate / Division, Depth, Shape, Dest, Sync) is global, it stays when you change sound; hold LFO + OCT+ and turn a knob to send it there. An LFO has one destination: for several, use the matrix (LFO 3 is a source there too). Not destinations: the switches and lists (engines, types, On / Off), the EQ\'s Q and shape, the drums and the sequencers.</li>' + '</ul>'))

    # 4 SEL -- one picture (Morph X/Y, the one that needs a picture: a point dragged in a square); the rest as text
    chaps.append(("sel", "4 · SEL: live windows",
                  grid([("x-sel-filter", "SEL: Filter first"), ("x-save", "SAVE: SEL loads, SAVE held writes"), ("x-presets", "Preset Bank: the category on its bar")]) +
                  '<div class="row">' + fig("w-morph-xy", "Morph X/Y: 4 versions of the sound in the corners, a point blends them")
                  + '<div><ul class="tight">' + '<li><b>Perform</b>: K1–K4 the 4 macros; SELECT goes on to the morph, K1 its X, K2 its Y.</li>'
                      '<li><b>Morph X/Y</b>: K1 / K2 move the point (an LFO can too), K3 or SELECT picks a corner, K4 its sound; the four corners are A, B, C, D.</li>'
                      '<li><b>Live Effects</b>: DJ filter, pump, stutter, tape stop, resonance, live, not stored.</li>'
                      '<li><b>Macros</b>: 4 knobs, each wired to up to 4 destinations. <b>Macros 1 and 2 belong to the sound</b> (1.2.14b): a factory sound brings two that suit it (a bass Growl + Wobble or Bite, a synth Tone + Motion; Dirt and Space stay on 3 and 4), SAVE keeps yours with your sound, and they are K3 and K4 on HOME for playing live. Macros 3 and 4 stay the same for every sound. Ready from the start: <b>Growl</b> (cutoff, resonance, both shapes), <b>Wobble</b> (depth, rate), <b>Dirt</b> (filter drive, saturation, X-Mod, noise), <b>Space</b> (reverb, delay, chorus: switched on at mix 0 when the knob first moves).</li>'
                      '<li><b>Morph A/B</b>: PLAY makes the trip between two sounds on the beat.</li>' + '</ul></div></div>'
                  + f'<p>In Perform, <kbd>OCT+</kbd> held turns the keys into Effects Pads. A page button closes a window.</p>'))

    # 5 pads -- the keybed heat-map: genuinely clearer as a picture than as more rows of text
    chaps.append(("pads", f'5 · Effects Pads (FX held)',
                  f'<div class="row">{fig("w-pads", "Effects Pads")}<div><table>'
                  + '<tr><td>White 1–8</td><td>wobble speed</td></tr><tr><td>White 9–16</td><td>wobble depth, shape</td></tr>'
                        '<tr><td>Black 1–4</td><td><b>Reverse</b> (the last 0.7 s backwards), stutter 1/8, stutter 1/16, <b>Pitch Dive</b> (down two octaves while held)</td></tr><tr><td>OCT+</td><td><b>Latch</b>: a black pad stays on when let go, off at its next press (OCT+ again: all off)</td></tr><tr><td>Black 5–11</td><td>tape stop, DJ filters, pump, saturate, <b>freeze</b> (the delay\'s last echo held as a loop, without feedback: it does not grow; the delay must be on), crush</td></tr>'
                  + f'</table><p>K1 Cutoff · K2 Resonance · K3 Filter Type · K4 Morph A/B · SELECT right, then K1: <b>Quantize</b> (Off to 1/64): a key waits for the next division, so it lands on time. <b>Wobble Tap</b>: hold <kbd>LFO</kbd> and press white keys 1–8 (1/2, 1/4, 1/8, 1/16, 1/32, 1/4T, 1/8T, 1/16T): LFO 1 jumps to that division, synced, on the next Quantize step (at once when Off).</p></div></div>'))

    # 6 sequencers -- the drums' grid and the keys that fill it
    chaps.append(("seq", "6 · Bass Sequencer and Drum Sequencer",
                  grid([("d-groove", "Groove Generator"), ("d-drums", "Drum Sequencer · TECHNO"), ("d-lock", "Parameter lock"), ("d-drums-dub", "Dub Techno kit"), ("d-seq", "Bass Sequencer"), ("x-piano-roll", "Piano Roll"), ("v-sample-cut", "Osc C: Start / End")])
                  + '<p><b>PLAY</b> starts both sequencers (Bass Sequencer and Drum Sequencer) on the tempo; <b>REC</b> on their views records: stopped, step by step; playing, live. '
                        'SEQ opens Bass Sequencer, then (press again) its Piano Roll, Drum Sequencer and Groove Generator.</p>''<p><b>Groove Generator</b> (the last view of SEQ): a beat and a bassline in a few turns. Its first row, <b>Groove Preset</b>, sets everything in one turn: the drums\' style and kit, the bass line, the scale, the tempo and a sound to go with it (DNB ROLLER, NEURO, JUNGLE, DUBSTEP HALF, TRAP 808, DUB TECHNO, DUB SKANK, TECHNO DRIVE, HOUSE PLUCK, UK GARAGE, MINIMAL, ELECTRO ACID). It is on K1; K2 <b>Drum Style</b> (the 18 rhythms), K3 <b>Drum Density</b> (fewer or more hats and percussion), K4 <b>Variation</b> (a new take of the drums and the bass); then, with SELECT, <b>Fill</b>, the drum <b>Kit</b> (808, 909, Dub Techno, Acoustic), <b>Scale</b> (Off, Minor, Major, Dorian, Phrygian, Min Penta, Harm Minor, Blues) and <b>Root</b>, the bass\'s <b>Density</b>, <b>Octaves</b>, <b>Slides</b>, <b>Kick</b> (free, on the kicks, between the kicks), <b>Steps</b> (16 / 32 / 64), Swing, Tempo. Each turn writes the patterns again, at once, playing or not; edit them after on Bass Sequencer and Drum Sequencer. <b>Hold SEQ</b> for a random beat and bassline, made the same way but in empty patterns, so none of yours is written over; hold it again for another. With a Scale set, the keys and the Bass Sequencer notes stay in it. The Bass Sequencer presets are still there.</p>'
                        '<table><tr><td>Black keys 1–8</td><td>choose the instrument and play it (REC + PLAY: record it now)</td></tr>'
                        '<tr><td>Black key 9 · 10</td><td>mute the instrument · clear its track</td></tr>'
                        '<tr><td>OCT− held + black 10 · or Clear Pattern</td><td><b>clear the whole pattern</b> (every track; on Bass Sequencer: every step). Clear Pattern is the last row of Bass Sequencer, Drum Sequencer and Groove Generator (there: both); turn it twice</td></tr>'
                        '<tr><td>OCT− held + black 1–8</td><td>mute that instrument, or bring it back, without choosing it</td></tr>'
                        '<tr><td>White keys 1–16</td><td>its steps on the page shown (on / off)</td></tr>'
                        '<tr><td>OCT− · OCT+</td><td>previous · next page of 16 steps (32 and 64-step patterns)</td></tr>'
                        '<tr><td>K1–K4</td><td>Level, Tune, Decay, Tone of the instrument</td></tr>'
                        '<tr><td>A white key held + K1–K4 · SELECT</td><td><b>parameter lock</b> on that step: its own Level, Tune, Decay, Tone (K1–K4); SELECT right: K1 Ratchet (2–4 hits), K2 Echo (Dub Techno); a white corner marks it. Held + black 10: its locks cleared. Let go untouched: the step goes off</td></tr>'
                        '<tr><td>SELECT, then K1–K4</td><td>the other settings: Step, Hit (on / accent), Prob (chance), Cond, Pat (8 patterns), Preset, Steps, Kit, Vol, Plays, Swing</td></tr></table>'
                        '<p><b>Colour</b>: all the tracks take the theme\u2019s accent colour (the track chosen has a bigger sphere); muted tracks go grey. '
                        'Each step is a shaded sphere with a thick black outline (an accent is bigger and lighter); a hollow dot has a chance or a condition, a white spark a parameter lock. The light column is the step playing.</p>'
                        '<p><b>Conditions</b> (per step, Bass Sequencer too): 1/2, 2/2, 1/4…4/4 (that time round), Start / Not Start (the first time round), If Before (the step before played), If After (the next one plays). '
                        '<b>Kits</b>: 808, 909, Dub Techno (deep kick, chord stab on Perc, its own dub echo), Acoustic (beater kick, snare wires, toms, conga, ride). Under the kit: <b>Kick Drive</b> (Off, 1..7: the kick into a soft clip), <b>Snare Snappy</b> (Off, 1..7: the wires louder and longer), <b>Dub Echo</b> (On / Off: the Dub Techno kit dry). '
                        '<b>Presets</b>: 18 rhythms (TECHNO, HOUSE, DUB, DNB, JUNGLE, DUBSTEP, BREAKBEAT, UK GARAGE, ELECTRO, MINIMAL, HALFTIME, TRAP, ROLLING HATS, FOUR FLOOR, DUB TECHNO, ROCK, FUNK, JAZZ RIDE) in 16, 32 and 64 steps; My Pattern brings yours back. '
                        '<b>Plays</b>: bass + drums, drums only, bass only. <b>Metronome</b> (on Bass Sequencer, Drum Sequencer and GLO): a tick on each beat, higher on the bar\'s first, While Recording (by default), While Playing or Off.</p>'
                        '<p><b>Bass Sequencer</b>: per step a note, a Note Length (1/8 step to 64 steps, or Hold), a type (accent, slide), a chance and a condition; the basslines at the pattern\'s length: 32 steps the riff and its fill, 64 twice as long, 16 the riff alone (change Length: the preset follows). <b>Parameter locks</b>: the rows P-Lock (Cutoff, Reso, Filt Env, Drive, Wob Rate, A Shape, Smp Start) and Lock Value give the cursor\'s step its own value (Off below the range); a cyan corner marks it. <b>REC while it plays</b>: turning one of these settings, in any view, locks it on the step playing, for the bass, and K1–K4 on the drums.</p>'
                        '<p><b>Automation</b>: while it plays, <b>hold REC and turn the knobs</b> you want to automate (any sound setting, on any page): each one is recorded on the Bass Sequencer step playing (\u201cStep 5 · Auto Cutoff 498 Hz\u201d) and played back at every round, held until the next automated step; STOP gives the sound its own values back. A violet line marks the automated steps on Bass Sequencer. To erase: <b>hold REC for 2 seconds without touching anything</b> (\u201cErasing automation...\u201d), the steps it passes are cleared; hold it a whole round to clear them all (\u201cAutomation erased\u201d when you let go). A short tap of REC still does what it did.</p>'
                        '<p><b>Sync</b>: GLO › MIDI › Sync Out = PO / Volca puts a pulse every eighth note on the left output while it plays, the sound in mono on the right: '
                        'a stereo-to-two-mono cable to a Pocket Operator (SY mode that follows) or a Volca\'s SYNC IN. MIDI clock in / out is in the same view. <b>MIDI Out</b> (same view): Keys sends the FM-1\'s keys over USB MIDI (on the MIDI channel, 1 when Omni) to record them in a DAW, Clock the tempo, or both; Keys is on by default. <b>MIDI In</b> works over USB and, from 1.2.5b, over the <b>TRS jack</b> too (notes, CC, program change, clock). If notes play twice, turn off the DAW\'s MIDI thru / echo to the FM-1.</p>'))

    # 6 looks -- the Theme changes the colours only: one picture of the same screen in each
    chaps.append(("looks", "7 · Themes and fonts",
                  '<div class="card tip" id="themes"><h3>' + "Theme" + '</h3><p>'
                  + "In GLO › Device Setup › Theme: 6 colour themes. The layout is the same in all of them, only the colours change. <b>Daylight</b> by default; the first start asks nothing." + '</p>'
                  + grid([("t-daylight", "<b>Daylight</b> Warm light grey and cobalt blue."),
                          ("t-midnight", "<b>Midnight</b> Dark graphite and sky blue, for dark rooms."),
                          ("t-braun-amber", "<b>Braun Amber</b> Warm charcoal and orange."),
                          ("t-matcha-paper", "<b>Matcha Paper</b> Pale green paper and pine green."),
                          ("t-acid-lab", "<b>Acid Lab</b> Black-green and acid lime."),
                          ("t-crimson-tape", "<b>Crimson Tape</b> Warm off-white and red.")], "grid")
                  + '</div>'
                  + '<div class="card" id="uimode"><h3>' + "Display mode and the rest" + '</h3><p>'
                  + "Device Setup also holds Font (3: Sans, Outfit, Tektur; Sans by default), Loupe (off by default: the names and values bigger) and Brightness. Two modes: <b>CLASSIC</b> (lists) and <b>SHIFT</b> (3 columns, OCT− / OCT+ held for the middle and right ones). In SHIFT the tabs are Play, FX, Filter, Env, LFO and Edit: ALGO goes along them, and HOME, FX, SEL, ENV, LFO and EDIT each open their own. SEQ, ARP, SAVE, GLO, PLAY and REC work as in CLASSIC. The detailed pages (Osc A, Modulation Matrix, Perform…) are in CLASSIC. Hold HOME to go from one mode to the other." + '</p>'
                  + grid([("s-osc", "SHIFT")]) + '</div>'))

    # 7 sound
    chaps.append(("sound", "8 · The sound",
                  '<ul class="tight">' + '<li><b>Engines</b> (9, on both oscillators): Analog, <b>808</b> (a sine falling from Punch, up to 4 octaves, to the note over Drop, 5 to 300 ms; Drive; the 4th row is Click, a 3 ms bite), <b>CS</b> (a CS-80 voice\'s two channels: Wave saw / both / pulse, Detune, Motion = PWM then drift and noise), Wave, <b>FM</b> (4 operators like the FM-1\'s own: Index, Ratio sets operators 2, 3 and 4, Feedback on the top one; the 4th row is <b>Algo</b>, 8 ways to wire them: 2>1, 4>3>2>1, 34>2>1, 3>2>1<4, 4>3>1<2, 2>1 4>3, 4>123, and 1+2+3+4 where Index is the level of 2, 3 and 4, like drawbars; the screen draws the wiring), <b>Growl</b> (an FM pair driven into three vowel formants: Growl the FM, Vowel glides U O A E I, put an LFO on it for the yoy, Bite the formants\' resonance and the drive; the 4th row is <b>Type</b>: Classic, Hollow, Sub Growl, Snarl, Metal, Talk, Screech, Rip), <b>Additive</b> (16 partials like drawbars: Tilt darkens the top, Harmonics how many, Odd/Even takes out one or the other; the 4th row is <b>Register</b>: Saw, Jazz 888, Sub 880, Full, Gospel, Hollow, Flute, Church; the screen shows the bars), Phase (phase distortion), Sync (hard sync). Each has a 4th row, <b>Fold</b>: the wave folded back past full level, 1 to 6 times (on CS: <b>Ring</b>, channel I times channel II); an LFO can move it</li>'
                      '<li><b>Filter</b>: LP 24, LP 12, Band, High, Notch, Vowel, Comb, Diode (acid, 18 dB, it saturates), Band 24 (a narrow band).</li>'
                      '<li><b>Low end</b>: Mono Bass (mono under 120 Hz), Sub Lock (sub in phase with Osc A), Deep Bass (+4 / +7 dB under 90 Hz; Sub Harmonics: harmonics of the sub so it is heard on small speakers, the low end not louder), OTT.</li>'
                      '<li><b>Output</b>: Auto Level (same loudness for every sound), limiter always on, MASTER volume last.</li>'
                      '<li><b>Presets</b>: 123 factory sounds (with tags: Sub, Reese, Growl, Wobble, Pluck, 808, Drone), 32 of yours.</li>'
                      '<li><b>Bass Sequencer</b>: <b>Sequence</b> (further down the list): <b>On · KEYS PLAY</b> (the keys play free notes over the sequence, Hold too), <b>On · KEYS TRANSPOSE</b> (a key moves the whole line), <b>Off (bass live)</b> (the drums run, the bass sequence is silent); 32 patterns of up to 64 steps (on Bass Sequencer the <b>white keys are the steps</b> of the page shown, OCT−/OCT+ the page: tap one to turn it on / off, hold it and turn K1 Note, K2 Length, K3 Condition, K4 Velocity; Length 16, 32, 64…; <b>Copy / Paste</b>: right copies the pattern, left twice pastes it; <b>Chain</b>: up to 16 patterns played in turn; <b>Piano Roll</b>: press SEQ again on Bass Sequencer, K1 step, K2 note, K3 length, K4 type, SAVE names the pattern; stopped, the keys write the notes there one step after the other, REC playing records live), each step with a <b>Probability</b> (%) and a <b>Trig Condition</b>: 1/2, 2/2, 1/4…4/4 (that time round), Start / Not Start (the first time round), If Before (the step before played), If After (the step after plays). A white dot marks such steps, the marks top right the page of 16 shown. Each step also has a <b>Note Length</b> (1/8 step to 64 steps, or Hold: continuous notes and drones). <b>Preset</b>: 35 basslines (DNB ROLL, DUB STEPPA, ACID, DRONE, SUSTAIN, WOBBLE HALF…), each in 16, 32 and 64 steps; My Pattern brings yours back. <b>REC</b>: stopped, the keys write step by step; playing, they record live (the time held sets Note Length).</li><li><b>Drum Sequencer</b> (SEQ, 3rd tab): 8 tracks, 4 kits (808, 909, <b>Dub Techno</b>: deep kick, noisy hats, a minor chord stab on Perc and a dub echo; <b>Acoustic</b>: beater kick, snare wires, toms, conga, ride). <b>Black keys</b> choose the instrument (and play it), the 9th mutes it, the 10th clears it; <b>white keys</b> = the 16 steps of the page, <b>lit</b> where the chosen instrument hits (a landmark you can see on the keyboard); <b>OCT− / OCT+</b> = previous / next page. Level, Tune, Decay, Tone per track; per step Hit (accent), Prob (chance) and Cond (conditions). Preset: TECHNO, HOUSE, DUB, DNB, JUNGLE, DUBSTEP, BREAKBEAT, UK GARAGE, ELECTRO, MINIMAL, HALFTIME, TRAP, DUB TECHNO, ROCK, FUNK, JAZZ RIDE… in 16 / 32 / 64 steps (fills; toms on Acoustic). Plays: bass + drums, drums only or bass only. <b>REC</b> while playing: the black keys record live. <b>ARP</b>: 5 modes. <b>MIDI</b>: learn, clock in / out, program change.</li>' + '</ul>'))

    # 8 data
    data = "data.html"
    chaps.append(("data", "9 · Data page (USB)",
                  '<p>' + f'<a href="{data}"><b>Data</b></a> (Chrome / Edge): back up and restore your sounds (<code>.kwsub</code>), save a recording made with Bounce to Osc C as WAV, send a sound file of yours to Osc C (until power-off). The backup holds your 32 sounds, the patterns with their locks and automation, the arpeggiator, the macros, the MIDI CC map, the EQ and the Morph choices.' + '</p>'))

    # 9 help
    GH = "https://github.com/simonseo/fm1-firmware-1"

    def table(head, rows):
        return ("<table><tr>" + "".join(f"<th>{h}</th>" for h in head) + "</tr>" +
                "".join("<tr>" + "".join(f"<td>{c}</td>" for c in r) + "</tr>" for r in rows) + "</table>")

    fix = [
        ("No sound",
         "Turn <kbd>MASTER</kbd> up, then check FX › Master Output › Output. If the screen shows a Last Stop, read it in the table below."),
        ("Notes stuck on",
         "Hold <kbd>REC</kbd> while stopped (Panic), or press <kbd>OCT−</kbd> and <kbd>OCT+</kbd> together. MIDI CC 123 also stops every note."),
        ("Undo a change",
         "Hold <kbd>SAVE</kbd> and press <kbd>OCT−</kbd> to undo, <kbd>OCT+</kbd> to redo (16 steps, on every page). It is for the sound: a pattern is not undone."),
        ("Not sure what a button or knob does here",
         "Hold <kbd>GLO</kbd>: Help lists what each button, key and knob does on the page you are on. Any button closes it."),
        ("The installer does not work",
         "Use Chrome or Edge, with a data cable (not a charge-only one), and close other MIDI software. Or run the <code>INSTALL-*</code> script (Python 3) from the install folder."),
        ("The screen says K-WASUB USB RESCUE",
         "Rescue mode: only USB and the updater run, no sound. Reinstall with <code>installer.html</code> or the <code>INSTALL-*</code> script. You enter it on purpose by holding <kbd>OCT−</kbd> at power-on."),
        ("It restarted or switched off",
         "Read Last Stop at the bottom of the screen as it starts, or later in GLO › Advanced, then use the table below."),
    ]
    stop = [
        ("<code>Watchdog (too busy)</code>",
         "The firmware was overloaded and restarted itself.",
         "Run fewer effects at once. If it comes back, send a report."),
        ("<code>Low voltage (power)</code> · <code>1.2 V low (power)</code>",
         "The power dipped: the battery, the cable or the port.",
         "Use a data cable in a direct USB port, with a charged battery if you run on one."),
        ("<code>Crash</code> + RET, VEC, AT, #",
         "A bug in the firmware. The numbers say where.",
         "Send a report with those numbers."),
    ]
    chaps.append(("help", "10 · Help",
                  '<p>' + "Find your problem in the first table. Last Stop tells you why the FM-1 restarted." + '</p>'
                  '<h3>' + "Quick fixes" + '</h3>' +
                  table(["Problem", "What to do"], fix) +
                  '<h3>' + "Last Stop: why it restarted" + '</h3>' +
                  table(["Reads", "Means", "Do"], stop) +
                  '<h3>' + "Keep your sounds" + '</h3>' +
                  '<p>' + f'Back them up on the <a href="{data}"><b>Data</b></a> page (Chrome / Edge) before an update, as <code>.kwsub</code> files.' + '</p>' +
                  '<h3>' + "Report a problem" + '</h3>' +
                  '<p>' + f'Send these to the author of this version, on <a href="{GH}" target="_blank" rel="noopener">GitHub</a>:' + '</p>' +
                  '<ol>' + '<li>The firmware version (press <kbd>GLO</kbd>: it is beside the title, e.g. 1.2.22b).</li>'
                      '<li>The Last Stop line, word for word.</li>'
                      '<li>What you did just before: the page, the keys, whether a sequence was playing.</li>'
                      '<li>A photo of the screen.</li>' + '</ol>'))

    o = [f'<!doctype html>\n<!-- SPDX-License-Identifier: GPL-3.0-only -- K-WASUB: the manual, generated by source/tools/make_manual.py -->\n'
         f'<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">\n'
         f'<title>K-WASUB · Manual</title>\n'
         f'<meta name="description" content="The K-WASUB manual, short: the buttons, the pages, the live tools, the themes, the sound. A table of contents and a search box on the left.">\n{CSS}</head><body>',
         f'<header class="top"><a class="logo" href="index.html">K-WA<b>Sub</b></a>\n<nav style="margin-left:auto;display:flex;gap:14px;align-items:center">' +
         f'<a href="{KOFI}" target="_blank" rel="noopener" style="color:#f08c3c;font-weight:700">☕ Donate</a>' +
         '</nav></header>\n'
         '<div class="layout">'
         f'<aside class="side"><input type="search" id="q" placeholder="Search the manual…" aria-label="Search">'
         '<ul class="side-toc" id="toc">' + "".join(f'<li><a href="#{a}">{n}</a></li>' for a, n in nav) + '</ul></aside>'
         '<main>']
    o.append(f'<section class="hero"><h1>The <em>K-WASUB</em> manual <small>(BETA)</small></h1>'
             f'<p class="lead">A modern bass synth for the M-VAVE FM-1. The 27 keys play, K1–K4 set what the screen shows (marked K1–K4 on it), the buttons open the pages. Short on purpose: what you see on the screen is not explained again.</p>'
             f'<img src="{img}promo.png" alt="K-WASUB"></section>')
    dbar = f'<div class="dbar"><span>K-WASUB is free. If it helps your sounds, a coffee supports the original project.</span><a href="{KOFI}" target="_blank" rel="noopener">Donate on Ko-fi</a></div>'
    o.append(dbar)
    o.append('<ul class="feat">' + "<li><b>9 engines</b> + Fold, two oscillators, a sub, a sample / resample oscillator</li><li><b>3 LFOs</b>, <b>LFO learn</b>: hold LFO, turn a knob</li>"
        "<li><b>Effects Pads</b> with quantize, <b>Perform</b>, <b>Morph</b> X/Y and A/B</li><li><b>Bass Sequencer</b>, ARP, MIDI</li>"
        "<li>Deep, tight low end: OTT, Mono Bass, Sub Lock, auto level</li><li><b>6 colour themes</b>, 3 fonts</li>" + '</ul>'
             + f'<p class="more"><b>And more is coming.</b> A donation, even small, supports the original project.</p>')

    for a, title, html in chaps:
        o.append(f'<section class="chap" id="{a}"><h2>{title}</h2>{html}</section>')

    o.append(f'<p id="noq">Nothing matches that search.</p>')
    o.append(dbar)
    spec = "docs/SPECIFICATIONS.md"
    o.append(f'<footer>K-WASUB is free software (GPL-3.0). This version is a <a href="{GH}">fork</a> of <a href="https://github.com/Guizmoh/K-WASUB_Firmware_for_FM1">Guizmoh\'s K-WASUB</a>, born from <a href="https://github.com/Guizmoh/Kawa-Tracker-Fm1">KAWA</a> (Omnipotard / Leo Kuroshita, Hügelton Instruments). '
             f'BETA version 1.2.22b, not yet tested on the FM-1 hardware. <a href="index.html">← Home</a> · <a href="{spec}">Specifications</a></footer>')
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
