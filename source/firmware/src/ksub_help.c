/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB: the HELP: what each setting does, what each button, key and knob does on each page. Included by ksub_ui.c,
 * where it stood. A line must fit the screen: tests/run_knobs.sh checks them all. */
/* ---- HELP (1.2.14b): GLO held shows what each button, key and knob does on the page shown; SELECT scrolls, any button closes it */
static uint8_t help_on, help_scroll;
static uint32_t help_sel(void)                  /* the setting its knob edits once the HELP is closed (I_NONE: a window, a list of sounds) */
{
    const view_t *v = view();
    if (win) return I_NONE;
    if (C3_ON) return COL3[page].id[c3_cur >> 2][c3_cur & 3u];
    return cursor[vidx()] < v->n ? v->it[cursor[vidx()]] : I_NONE;
}
static const char *help_item_desc(uint32_t id)  /* plain-English summary of what the selected setting does */
{
    switch (id) {
    /* Oscillators A & B */
    case A_ENG: case B_ENG: return "Picks the synth engine (9 types).";
    case A_LVL: case B_LVL: return "Oscillator output volume.";
    case A_P1: case B_P1: return "Main tone control for this engine.";
    case A_P2: case B_P2: return "Second tone control for this engine.";
    case A_P3: case B_P3: return "Third tone control for this engine.";
    case A_P4: case B_P4: return "Folds the wave (CS: ring mod).";
    case A_OCT: case B_OCT: return "Pitch shift in octaves.";
    case A_SEMI: case B_SEMI: return "Pitch shift in semitones.";
    case A_FINE: case B_FINE: return "Fine pitch detune in cents.";
    case I_ABMIX: return "Balance between Osc A and Osc B.";
    /* Sub, Noise, Combine */
    case S_LVL: return "Sub oscillator volume.";
    case S_OCT: return "Sub pitch relative to main note.";
    case S_WAVE: return "Sine, triangle, square or pulse.";
    case S_ROUTE: return "Sub through filter, or direct out.";
    case S_LOCK: return "Phase-locks sub to Osc A.";
    case N_LVL: return "Noise generator volume.";
    case N_COL: return "Noise tone (dark rumble to bright).";
    case X_MODE: return "How A and B mix: add, ring, mod, sync.";
    case X_AMT: return "Depth of ring or cross-modulation.";
    case X_DRIFT: return "Analog pitch drift between notes.";
    /* Filter & Envelopes */
    case F_TYPE: return "Filter shape (LP, BP, HP, Vowel, Comb).";
    case F_CUT: return "Filter cutoff frequency (brightness).";
    case F_RES: return "Filter resonance peak at cutoff.";
    case F_DRV: return "Overdrive going into the filter.";
    case F_ENV: return "How much Filter Env moves cutoff.";
    case F_KEY: return "Higher notes open the filter more.";
    case F_VEL: return "Harder hits open the filter more.";
    case AE_A: case FE_A: case ME_A: return "Attack: time to rise to peak.";
    case AE_D: case FE_D: case ME_D: return "Decay: time to fall after peak.";
    case AE_S: case FE_S: return "Sustain: level while key is held.";
    case AE_R: case FE_R: return "Release: fade time after key up.";
    case ME_AMT: return "Mod Env depth (negative inverts).";
    case ME_DST: return "Target moved by the Mod Envelope.";
    /* LFOs, Step FX, Mod Matrix */
    case I_L1RATE: case I_L2RATE: case L1_RATE: case L2_RATE: case G_L3_RATE:
        return "LFO speed: Hz, or beats when synced.";
    case L1_DEP: case L2_DEP: case G_L3_DEP: return "LFO modulation depth (+/-).";
    case L1_SHP: case L2_SHP: case G_L3_SHP: return "LFO waveform shape.";
    case L1_DST: case L2_DST: case G_L3_DST: return "Target parameter modulated by LFO.";
    case L1_SYNC: case L2_SYNC: case G_L3_SYNC: return "Syncs LFO speed to project BPM.";
    case L1_TRIG: case L2_TRIG: return "Restarts LFO phase on each note.";
    case L1_PH: case L2_PH: return "Starting phase offset of the LFO.";
    case L1_SMO: case L2_SMO: return "Smooths sharp edges in LFO wave.";
    case G_WOB_RCP: return "Loads a ready-made wobble.";
    case ST_ON: return "Turns rhythmic Step FX on or off.";
    case ST_PAT: return "16-step modulation pattern shape.";
    case ST_RATE: return "Speed of each Step FX step.";
    case ST_GATE: return "Length of each step pulse.";
    case ST_DST: return "Parameter modulated by Step FX.";
    case ST_DEP: return "Depth of Step FX modulation.";
    case ST_SMO: return "Smooths jumps between steps.";
    case M1_AMT: case M2_AMT: case M3_AMT: case M4_AMT: return "Mod Matrix slot depth (+/-).";
    case M1_SRC: case M2_SRC: case M3_SRC: case M4_SRC: return "Modulation source for this slot.";
    case M1_DST: case M2_DST: case M3_DST: case M4_DST: return "Target parameter for this slot.";
    /* FX */
    case DR_ON: return "Turns saturation drive on or off.";
    case DR_TYPE: return "Saturation circuit flavor.";
    case DR_AMT: return "Saturation distortion intensity.";
    case DR_MIX: return "Dry/wet blend of saturation.";
    case CR_ON: return "Turns bitcrusher on or off.";
    case CR_BITS: return "Reduces bit depth for grit.";
    case CR_RATE: return "Lowers sample rate for aliasing.";
    case CR_MIX: return "Dry/wet blend of bitcrusher.";
    case RV_ON: return "Turns reverb on or off.";
    case RV_MIX: return "Reverb wet/dry mix.";
    case RV_SIZE: return "Reverb room size and decay tail.";
    case RV_TYPE: return "Room, hall, plate or spring.";
    case RV_DAMP: return "Darkens high frequencies in reverb.";
    case DL_ON: return "Turns stereo delay on or off.";
    case DL_MIX: return "Delay wet/dry mix.";
    case DL_TIME: return "Delay echo time (synced to BPM).";
    case DL_FB: return "Number of repeating delay echoes.";
    case DL_TYPE: return "Ping-pong, tape, digital or dub.";
    case DL_TONE: return "Tone filter on delay repeats.";
    case CH_ON: return "Turns chorus on or off.";
    case CH_MIX: return "Chorus wet/dry blend.";
    case CH_RATE: return "Chorus modulation speed.";
    case CH_DEP: return "Chorus pitch detune depth.";
    case PH_ON: return "Turns phaser on or off.";
    case PH_MIX: return "Phaser wet/dry blend.";
    case PH_RATE: return "Phaser sweep speed.";
    case PH_DEP: return "Phaser sweep depth.";
    case PH_FB: return "Phaser resonance feedback.";
    case CP_ON: return "Turns bus compressor on or off.";
    case CP_AMT: return "Compression squeeze amount.";
    case CP_ATK: return "Compressor attack speed.";
    case CP_REL: return "Compressor release speed.";
    case CP_PUMP: return "Sidechain-style rhythmic ducking.";
    case CP_PRATE: return "Rhythm rate of the pump ducking.";
    case OT_AMT: return "Squashes 3 bands: loud and dense.";
    case OT_LOW: return "OTT low band boost or cut.";
    case OT_HIGH: return "OTT high band boost or cut.";
    case MS_VOL: return "Final patch output volume.";
    case MS_GLUE: return "Master bus glue compression.";
    case MS_SUB: return "Master sub-bass boost.";
    case MB_MONO: return "Sums bass to mono below this freq.";
    /* OSC C Sample */
    case SM_SEL: return "Picks sample (or Resample buffer).";
    case SM_LVL: return "Sample layer volume.";
    case SM_START: return "Sample playback start trim point.";
    case SM_END: return "Sample playback end trim point.";
    case SM_SPEED: return "Playback speed; the pitch stays.";
    case SM_DIR: return "Forward, Reverse, or Ping-Pong.";
    case SM_MODE: return "Loop continuously or play once.";
    case SM_TUNE: return "Sample pitch shift in semitones.";
    case SM_KEY: return "Follows the keys, or stays fixed.";
    case G_RS_GO: return "Records the output into OSC C.";
    case G_RS_LEN: return "Resample recording length (2-4 s).";
    /* Voice, Macros, Mutate */
    case V_MODE: return "Mono, Legato, or 4-voice Poly.";
    case V_GLIDE: return "Portamento pitch slide time.";
    case V_BEND: return "MIDI pitch wheel range (semitones).";
    case V_VEL: return "How much velocity sets the volume.";
    case G_MC1: case G_MC2: case G_MC3: case G_MC4: return "Macro knob driving up to 4 targets.";
    case G_MUTATE: return "A new sound close by (0: back).";
    case G_MU_LOCK: return "What MUTATE must leave alone.";
    /* Sequencers & Arp */
    case G_SQ_PRESET: return "Loads a built-in bassline pattern.";
    case G_SQ_LEN: return "Pattern length in steps (up to 64).";
    case G_SQ_STEP: return "Selects step to inspect or edit.";
    case G_SQ_NOTE: return "Note pitch for the selected step.";
    case G_SQ_GATE: return "Note duration for the selected step.";
    case G_SQ_TYPE: return "Rest, note, accent or slide.";
    case G_SQ_PROB: return "Chance (%) that this step plays.";
    case G_SQ_COND: return "Which loops it plays on (1/2, 2/4...).";
    case G_SQ_PAT: return "Active bass pattern slot (1-32).";
    case G_SQ_SWING: return "Delays off-beats for groove swing.";
    case G_SQ_RATE: return "Sequencer step speed division.";
    case G_SQ_ON: return "Bass seq on/off, or keys transpose.";
    case G_SQ_COPY: return "Right: copy. Left, again: paste.";
    case G_SQ_LKP: return "Parameter to lock on this step.";
    case G_SQ_LKV: return "Locked value for this step.";
    case G_SQ_CHAIN: return "Chains patterns to play in order.";
    case G_SQ_CHPOS: return "Position in the pattern chain.";
    case G_SQ_CHPAT: return "Pattern played at this chain slot.";
    case G_DK_LVL: return "Volume of the selected drum track.";
    case G_DK_TUNE: return "Pitch tuning of the selected drum.";
    case G_DK_DEC: return "Decay length of the selected drum.";
    case G_DK_TONE: return "How bright the selected drum is.";
    case G_DK_PAT: return "Active drum pattern slot.";
    case G_DK_PRE: return "Loads a preset drum rhythm.";
    case G_DK_KIT: return "Drum kit (808, 909, Dub, Acoustic).";
    case G_DK_LEN: return "Drum pattern length in steps.";
    case G_DK_TRK: return "Which drum you are editing.";
    case G_DK_STEP: return "Selects drum step to edit.";
    case G_DK_HIT: return "This step: off, on or accent.";
    case G_DK_PROB: return "Chance (%) that this drum hit plays.";
    case G_DK_COND: return "Which loops it plays on (1/2, 2/4...).";
    case G_DK_VOL: return "Volume of all the drums.";
    case G_DK_KSAT: return "Warm saturation on the kick drum.";
    case G_DK_SNAP: return "Snare wires: louder and longer.";
    case G_DK_ECHO: return "Echo of the DUB TECHNO kit only.";
    case G_DK_MODE: return "What PLAY starts: bass, drums, both.";
    case G_DK_SWING: return "Swing feel for the drum pattern.";
    case G_GR_PRE: return "One-turn preset: drums, bass & sound.";
    case G_GR_STYLE: return "The rhythm style GROOVE writes.";
    case G_GR_DENS: return "How busy the drum pattern is.";
    case G_GR_VAR: return "Picks a new pattern variation.";
    case G_GR_FILL: return "Adds fills at the end of bars.";
    case G_GR_SCALE: return "Musical scale for keys and bass.";
    case G_GR_ROOT: return "Root note of the musical scale.";
    case G_GR_BDENS: return "How busy the generated bassline is.";
    case G_GR_BOCT: return "Octave jump range for bass notes.";
    case G_GR_BSLIDE: return "Amount of bass slides and accents.";
    case G_GR_KICK: return "Places bass on or between kicks.";
    case G_GR_LEN: return "Generated groove length in steps.";
    case G_CLEAR: return "Erases the pattern. It asks first.";
    case G_AR_ON: return "Turns the arpeggiator on or off.";
    case G_AR_MODE: return "Arp order (Up, Down, UpDn, Rand...).";
    case G_AR_RATE: return "Arpeggiator note speed division.";
    case G_AR_OCT: return "Octave range repeated by the arp.";
    case G_AR_GATE: return "Length of each arpeggiated note.";
    /* System & MIDI */
    case G_BPM: return "Project tempo in beats per minute.";
    case G_DEEP: return "Low-end boost + sub harmonics.";
    case G_GRID: return "LFO beats: all, or straight only.";
    case G_THEME: return "Picks one of 6 Studio color themes.";
    case G_FONT: return "UI typeface (Sans, Outfit, Tektur).";
    case G_UI: return "Classic (lists) or Shift (3 columns).";
    case G_ZOOM: return "Loupe: enlarges UI labels & values.";
    case G_BRI: return "Screen backlight brightness.";
    case G_QLFO: return "Default LFO for LFO-held + knob.";
    case G_ASAVE: return "Auto-saves current patch every min.";
    case G_NORM: return "Auto-levels patch output volume.";
    case G_CLICK: return "Click: off, recording, or playing.";
    case G_CPU: return "Live DSP CPU load (read-only).";
    case G_RST: return "Reason for last restart (read-only).";
    case G_ACCEL: return "Knob turn acceleration speed.";
    case G_ASK: return "Asks CLASSIC or SHIFT at start.";
    case G_CON: return "LCD display contrast level.";
    case G_NEWSONG: return "Erases sound + patterns. Asks first.";
    case G_MLEARN: return "Turn a knob, then send MIDI CC.";
    case G_MMAP: return "Shows or clears MIDI CC mappings.";
    case G_MIDICH: return "MIDI receive channel (All or 1-16).";
    case G_CLOCK: return "Syncs BPM to external MIDI clock.";
    case G_MSTART: return "Starts/stops seq on MIDI Start/Stop.";
    case G_MPROG: return "MIDI Program Change loads a sound.";
    case G_MCLK: return "Sends clock, keys, or both.";
    case G_SYNC: return "Sync pulse on the left output.";
    case G_MIDIMON: return "Shows incoming MIDI messages.";
    default: return "Adjusts this parameter.";
    }
}
#define HELP_MAX 24u
static const char *row_sname(const view_t *v, uint32_t id);
static uint32_t help_lines(const char **l)      /* the lines for where we are; returns how many (the title first) */
{
    uint32_t n = 0, vi = vidx();
#define HL(x) do { if (n < HELP_MAX) l[n++] = (x); } while (0)
    if (win) {
        switch (win) {
        case 1u:
            HL("FX LIVE");
            HL("K1-K4: THE ROWS IN VIEW");
            HL("SELECT: SCROLL (2 MORE ROWS)");
            HL("LIVE ONLY: NOT SAVED WITH PATCH");
            HL("SEL / ALGO: MACROS");
            break;
        case 2u:
            HL("MACROS");
            HL("SELECT: PICK ONE OF THE TARGETS");
            HL("K1: WHAT IT MOVES \xB7 K2: HOW MUCH");
            HL("K3: NEXT MACRO \xB7 K4: TURN IT");
            HL("EACH MACRO DRIVES UP TO 4 TARGETS");
            HL("M1-M2 SAVE WITH PATCH (HOME K3-K4)");
            HL("M3-M4 STAY GLOBAL (DIRT, SPACE)");
            HL("SEL / ALGO: MORPH A/B");
            break;
        case 3u:
            HL("4-BAND EQ");
            HL("SELECT: PICK BAND 1-4");
            HL("K1 FREQ \xB7 K2 GAIN \xB7 K3 Q \xB7 K4 SHAPE");
            HL("LFO/ENV HELD + K1/K2: MODULATE");
            HL("FX / ALGO: MASTER");
            break;
        case 4u:
            HL("MORPH X/Y");
            HL("K1: MOVE X \xB7 K2: MOVE Y");
            HL("K3 / SELECT: CORNER A-D");
            HL("K4: THAT CORNER'S SOUND");
            HL("BLENDS 4 SOUNDS IN REAL TIME");
            HL("LFO HELD + K1/K2: MODULATE X/Y");
            HL("SEL / ALGO: FX LIVE");
            break;
        case 5u:
            HL("MORPH A/B");
            HL("K1: MORPH POSITION A TO B");
            HL("K2: SOUND B \xB7 K3: PARTS \xB7 K4: TIME");
            HL("PLAY: AUTO-MORPH ON THE BEAT");
            HL("SEL / ALGO: FILTER");
            break;
        case 6u:
            HL("FX PADS");
            HL("WHITE 1-8: WOBBLE SPEED");
            HL("WHITE 9-16: WOBBLE DEPTH, SHAPE");
            HL("BLACK 1-4: REV, STUT 1/8, 1/16, DIVE");
            HL("BLACK 5-11: TAPE, DJ, PUMP, SAT, FRZ");
            HL("K1 CUT \xB7 K2 RESO \xB7 K3 TYPE \xB7 K4 A/B");
            HL("SELECT RIGHT: K1 IS QUANTIZE");
            HL("OCT+: LATCH PADS");
            HL("FX HELD AGAIN: EXIT FX PADS");
            return n;
        case 7u:
            HL("PERFORM");
            HL("K1-K4: THE 4 MACROS");
            HL("SELECT ON X, Y: K1 X \xB7 K2 Y");
            HL("OCT+ HELD: KEYS BECOME FX PADS");
            HL("SEL / ALGO: MORPH X/Y");
            break;
        case 8u:
            HL("PIANO ROLL");
            HL("K1 / SELECT: STEP \xB7 K2: NOTE");
            HL("K3: LENGTH \xB7 K4: TYPE");
            HL("STOPPED + KEYS: WRITE NOTES IN ORDER");
            HL("PLAY: START / STOP \xB7 REC: LIVE REC");
            HL("SAVE: NAME PATTERN \xB7 SEL: SEQ BASS");
            HL("SEQ / ALGO: DRUMS");
            break;
        case 9u:
            HL("PATTERN NAME");
            HL("KEYS: LETTERS (BLACK A-K, WHITE L-Z)");
            HL("K1 / SELECT: CURSOR \xB7 K2: CHAR");
            HL("SAVE: KEEP NAME \xB7 SEL: CANCEL");
            return n;
        case 10u:
            HL("VISUALIZER");
            HL("K1-K4: SAME AS HOME (LIVE CONTROLS)");
            HL("HOME / ALGO: PLAY");
            break;
        default:
            HL("WINDOW");
            HL("ANY PAGE BUTTON: CLOSE WINDOW");
            break;
        }
        HL(win == 8u ? "PRESETS: NEXT PATTERN" : "PRESETS: NEXT SOUND");
        HL("OCT- + OCT+: PANIC (ALL NOTES OFF)");
        HL("SAVE HELD + OCT- / OCT+: UNDO / REDO");
        return n;
    }
    switch (vi) {
    case 0u:
        HL("HOME \xB7 PLAY");
        HL("K1 CUT \xB7 K2 RATE \xB7 K3-K4 MACROS");
        HL("SELECT: SUB, DRIVE, DELAY, VOLUME");
        HL("ONE KIND ONLY: SAVE x2, THEN K4");
        HL("HOME / ALGO: VISUALIZER");
        HL("HOME HELD: BASS \xB7 FX HELD: FX PADS");
        HL("PLAY HELD: HOLD NOTES \xB7 REC: TAP BPM");
        break;
    case 1u:
        HL("EDIT \xB7 BASS");
        HL("K1 OSC A \xB7 K2 OSC B \xB7 K3 A/B \xB7 K4 X-MOD");
        HL("MUTATE: NEW SOUND NEARBY (0 = RESET)");
        HL("LOCK: PROTECT PARTS FROM MUTATE");
        HL("EDIT HELD: RANDOM SOUND");
        HL("EDIT / ALGO: OSC A, B, SUB, OSC C");
        break;
    case 2u: case 3u:
        HL(vi == 2u ? "EDIT \xB7 OSC A" : "EDIT \xB7 OSC B");
        HL("K1 ENGINE \xB7 K2-K4 ENGINE CONTROLS");
        HL("9 ENGINES: ANALOG, 808, CS, WAVE, FM,");
        HL("  GROWL, ADDITIVE, PHASE, SYNC");
        HL("SELECT: FOLD, LEVEL, OCT, SEMI, FINE");
        HL("LFO/ENV HELD + KNOB: MODULATE IT");
        HL("EDIT / ALGO: NEXT EDIT VIEW");
        break;
    case 4u:
        HL("EDIT \xB7 SUB + NOISE");
        HL("K1 SUB LVL \xB7 K2 OCT \xB7 K3 WAVE \xB7 K4 NOISE");
        HL("SUB LOCK: PHASE-LOCK SUB TO OSC A");
        HL("ROUTE: SUB THROUGH FILTER, OR DIRECT");
        HL("EDIT / ALGO: NEXT EDIT VIEW");
        break;
    case 5u:
        HL("EDIT \xB7 OSC C SAMPLE");
        HL("K1 SAMPLE \xB7 K2 LVL \xB7 K3 START \xB7 K4 END");
        HL("RESAMPLE: RECORD 2-4 S OF OUTPUT");
        HL("SELECT: SPEED, DIR, MODE, TUNE, KEY");
        HL("EDIT / ALGO: NEXT EDIT VIEW");
        break;
    case 6u:
        HL("ENV \xB7 AMP");
        HL("K1 ATTACK \xB7 K2 DECAY");
        HL("K3 SUSTAIN \xB7 K4 RELEASE");
        HL("ENV HELD + ANY KNOB: MOD ENV ON IT");
        HL("ENV / ALGO: MOD ENVELOPE");
        break;
    case 7u:
        HL("ENV \xB7 MOD");
        HL("K1 ATTACK \xB7 K2 DECAY");
        HL("K3 AMOUNT \xB7 K4 DESTINATION");
        HL("ENV HELD + ANY KNOB: ROUTE TO IT");
        HL("ENV / ALGO: AMP ENVELOPE");
        break;
    case 8u:
        HL("SEL \xB7 FILTER");
        HL("K1 CUTOFF \xB7 K2 RESO \xB7 K3 ENV \xB7 K4 TYPE");
        HL("7 TYPES: LP24, LP12, BP, HP, NOTCH,");
        HL("  VOWEL, COMB (SELECT FOR ENV ADSR)");
        HL("SEL HELD: COMPARE WITH SAVED SOUND");
        HL("SEL / ALGO: PERFORM, MORPH...");
        break;
    case V_SEQ:
        HL("SEQ BASS");
        HL("WHITE KEYS: STEPS ON / OFF");
        HL("HOLD STEP + K1 NOTE, K2 LEN, K3 COND");
        HL("HOLD STEP + K4 VELOCITY");
        HL("REC: RECORD \xB7 PLAY: START / STOP");
        HL("OCT- / OCT+: PAGE OF 16 STEPS");
        HL("OCT- HELD + BLACK 10: CLEAR PATTERN");
        HL("SEQ / ALGO: PIANO ROLL, DRUMS...");
        break;
    case V_DRUM:
        HL("DRUMS");
        HL("BLACK 1-8: PICK & PLAY INSTRUMENT");
        HL("WHITE KEYS: STEPS FOR THAT TRACK");
        HL("BLACK 9: MUTE \xB7 BLACK 10: CLEAR TRACK");
        HL("OCT- HELD + BLACK 1-8: MUTE TRACK");
        HL("OCT- HELD + BLACK 10: CLEAR ALL");
        HL("HOLD STEP + K1-K4: LOCK SOUND");
        HL("  SELECT RIGHT: K1 RATCHET, K2 ECHO");
        HL("REC + PLAY: RECORD LIVE");
        HL("SEQ / ALGO: GROOVE");
        break;
    case V_GROOVE:
        HL("GROOVE");
        HL("K1 STYLE \xB7 K2 DENSITY");
        HL("K3 VARIATION \xB7 K4 FILL");
        HL("ROW 1 PRESET: SETS BEAT, BASS, SOUND");
        HL("SCALE & ROOT: KEEPS KEYS IN TUNE");
        HL("PLAY: HEAR IT \xB7 EDIT IN SEQ / DRUMS");
        HL("LAST ROW: CLEAR PATTERN");
        break;
    case 12u: case 13u:
        HL(vi == 12u ? "LFO 1 \xB7 WOBBLE" : "LFO 2 \xB7 MOTION");
        HL("K1 RATE \xB7 K2 DEPTH \xB7 K3 SHAPE \xB7 K4 DEST");
        HL("LFO HELD + KNOB: LFO 2 ON IT");
        HL("  + OCT-: LFO 1 \xB7 + OCT+: LFO 3");
        if (vi == 12u) {
            HL("LFO HELD + WHITE 1-8: WOBBLE TAP");
            HL("RECIPE ROW: INSTANT WOBBLE PRESET");
        }
        HL("LFO / ALGO: NEXT LFO VIEW");
        break;
    case 14u:
        HL("LFO 3 \xB7 GLOBAL");
        HL("K1 RATE \xB7 K2 DEPTH \xB7 K3 SHAPE \xB7 K4 DEST");
        HL("STAYS ACTIVE ACROSS PATCH CHANGES");
        HL("LFO HELD + OCT+ + KNOB: ROUTE LFO 3");
        HL("LFO / ALGO: STEP FX, MOD MATRIX");
        break;
    case 15u:
        HL("LFO \xB7 STEP FX");
        HL("K1 PATTERN \xB7 K2 RATE \xB7 K3 GATE \xB7 K4 DEP");
        HL("SELECT: ON/OFF, DESTINATION, SMOOTH");
        HL("RHYTHMIC STEPPED MODULATION");
        HL("LFO / ALGO: MOD MATRIX");
        break;
    case 16u:
        HL("LFO \xB7 MOD MATRIX");
        HL("K1-K4: AMOUNTS FOR SLOTS 1-4");
        HL("SELECT: PICK SLOT SOURCE OR DEST");
        HL("K1-K4: CHANGE THE ONES IN VIEW");
        HL("LFO / ALGO: BACK TO LFO 1");
        break;
    case 17u:
        HL("FX \xB7 DIRT");
        HL("K1 ON \xB7 K2 DRIVE \xB7 K3 TYPE \xB7 K4 MIX");
        HL("SELECT: BITCRUSH (ON, BITS, RATE, MIX)");
        HL("FX HELD: FX PADS \xB7 FX: SPACE");
        break;
    case 18u:
        HL("FX \xB7 SPACE");
        HL("K1 REV ON \xB7 K2 REV MIX");
        HL("K3 DLY ON \xB7 K4 DLY MIX");
        HL("SELECT: REVERB, DELAY, CHORUS, PHASER");
        HL("FX HELD: FX PADS \xB7 FX: DYNAMICS");
        break;
    case 19u:
        HL("FX \xB7 DYNAMICS");
        HL("K1 ON \xB7 K2 COMP \xB7 K3 OTT \xB7 K4 PUMP");
        HL("SELECT: ATTACK, RELEASE, OTT BANDS");
        HL("FX HELD: FX PADS \xB7 FX: 4-BAND EQ");
        break;
    case 21u:
        HL("FX \xB7 MASTER");
        HL("K1 OUTPUT \xB7 K2 GLUE");
        HL("K3 SUB BOOST \xB7 K4 MONO BASS");
        HL("MONO BASS: MONO BELOW 120 HZ");
        HL("FX HELD: FX PADS \xB7 FX: DIRT");
        break;
    case 22u: case 23u:
        HL(vi == 22u ? "PATCH BANK A (FACTORY)" : "PATCH BANK B (USER)");
        HL("SELECT / K1: SCROLL \xB7 K3: LOAD");
        HL("K2: FAVORITES \xB7 K4: CATEGORY FILTER");
        HL("SAVE HELD: TOGGLE FAVORITE");
        HL("SAVE: NEXT BANK / SAVE PATCH");
        break;
    case 24u:
        HL("SAVE PATCH");
        HL("K1 SLOT \xB7 K2 PLACE \xB7 K3 LETTER");
        HL("K4: STYLE, THE KIND OF SOUND");
        HL("KEYS: TYPE NAME (BLACK A-K, WHITE L-Z)");
        HL("SAVE HELD: WRITE TO SLOT");
        HL("SEL: LOAD SLOT \xB7 SELECT TO NEW: K1");
        break;
    case V_ARP:
        HL("ARPEGGIATOR");
        HL("K1 ON/OFF \xB7 K2 MODE \xB7 K3 RATE \xB7 K4 OCT");
        HL("SELECT: GATE LENGTH");
        HL("PLAY HELD: LATCH HELD NOTES");
        break;
    case 26u:
        HL("GLO \xB7 GLOBAL SETUP");
        HL("K1 BPM \xB7 K2 VOICE \xB7 K3 GLIDE \xB7 K4 DEEP");
        HL("SELECT: THEME (6), FONT (3), UI MODE,");
        HL("  LOUPE, BRIGHTNESS, AUTOSAVE");
        HL("GLO / ALGO: ADVANCED, MIDI");
        break;
    case 27u:
        HL("GLO \xB7 ADVANCED");
        HL("CPU LOAD \xB7 LAST STOP \xB7 KNOB ACCEL");
        HL("CONTRAST \xB7 NEW SONG");
        HL("LAST STOP SHOWS WHY IT RESTARTED");
        HL("GLO / ALGO: MIDI");
        break;
    default:
        HL("GLO \xB7 MIDI");
        HL("K1 MIDI LEARN \xB7 K2 MAP \xB7 K3 CH \xB7 K4 CLK");
        HL("MIDI LEARN: TURN KNOB, SEND ANY CC");
        HL("CC 1 WHEEL \xB7 74 CUT \xB7 71 RES \xB7 123 OFF");
        HL("GLO / ALGO: GLOBAL SETUP");
        break;
    }
    if (!C3_ON && view()->n > 4u) {
        if (cursor[vi] >= 4u) {                 /* past the first page: what the knobs turn there, not what the lines above say of the first */
            static char kl[2][48];
            uint32_t i, j, m = 1;
            for (i = 1; i < n; i++) if (!(l[i][0] == 'K' && l[i][1] >= '1' && l[i][1] <= '4')) l[m++] = l[i];
            for (i = m; i > 1u; i--) l[i + 1u] = l[i - 1u];
            n = m + 2u;
            for (i = 0; i < 2u; i++) {
                char *p = kl[i];
                for (j = 0; j < 2u; j++) {
                    uint32_t q = i * 2u + j, id = vrow(view(), q);
                    if (j) p = str_cat(p, " \xB7 ");
                    *p++ = 'K'; *p++ = (char)('1' + q); *p++ = ' ';
                    p = str_cat(p, id == I_NONE ? "-" : row_sname(view(), id));
                }
                l[1u + i] = kl[i];
            }
        }
        HL("SELECT: SCROLL \xB7 K1-K4 FOLLOW");
    }
    if (vi == V_SEQ || vi == V_DRUM) { HL("PRESETS: YOUR PATTERNS, THEN THE"); HL("  LIBRARY'S (IN AN EMPTY ONE)"); }
    else if (vi == V_GROOVE) HL("PRESETS: NEXT GROOVE");
    else if (view()->lay != LY_SAVE) HL("PRESETS: NEXT SOUND");
    HL("OCT- + OCT+: PANIC (ALL NOTES OFF)");
    if (vi == V_SEQ || vi == V_DRUM) HL("SAVE HELD + OCT- / OCT+: UNDO / REDO");   /* (OCT held alone: the pages, the mutes) */
    else HL("OCT- / OCT+ HELD: UNDO / REDO");
#undef HL
    return n;
}
