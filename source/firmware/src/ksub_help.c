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
    case F_TYPE: return "Filter shape: LP, HP, Diode, Vowel...";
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
#define HELP_MAX 36u
#define HELP_VIS 8u                             /* the lines the sheet shows at once */
static const char *item_name(uint32_t id);
static int32_t dest_of(uint32_t id);
static const char *help_kname(uint32_t id)      /* a setting's name, whole: beside another page's or another effect's */
{
    const char *s;
    switch (id) {
    case X_MODE: return "X-MOD TYPE";
    case FE_A: return "FILTER ATTACK";
    case FE_D: return "FILTER DECAY";
    case FE_S: return "FILTER SUSTAIN";
    case FE_R: return "FILTER RELEASE";
    case ST_ON: return "STEP FX ON / OFF";
    case DR_ON: return "DRIVE ON / OFF";
    case DR_AMT: return "DRIVE AMOUNT";
    case DR_TYPE: return "DRIVE TYPE";
    case DR_MIX: return "DRIVE MIX";
    case CR_ON: return "CRUSH ON / OFF";
    case CR_BITS: return "CRUSH BITS";
    case CR_RATE: return "CRUSH RATE";
    case CR_MIX: return "CRUSH MIX";
    case RV_ON: return "REVERB ON / OFF";
    case RV_MIX: return "REVERB MIX";
    case RV_SIZE: return "REVERB SIZE";
    case RV_TYPE: return "REVERB TYPE";
    case RV_DAMP: return "REVERB DAMP";
    case DL_ON: return "DELAY ON / OFF";
    case DL_MIX: return "DELAY MIX";
    case DL_TIME: return "DELAY TIME";
    case DL_FB: return "DELAY FEEDBACK";
    case DL_TYPE: return "DELAY TYPE";
    case DL_TONE: return "DELAY TONE";
    case CH_ON: return "CHORUS ON / OFF";
    case PH_ON: return "PHASER ON / OFF";
    case CP_ON: return "COMPRESSOR ON / OFF";
    case MS_VOL: return "OUTPUT VOLUME";
    }
    s = item_name(id);
    return s[0] == '0' && s[1] && s[2] == ' ' ? s + 3 : s;   /* (the envelopes' "01 ATTACK") */
}
/* the lines for where we are; returns how many (the title first). One control to a line, always in this order: K1 to K4
 * (the settings they are on now), SELECT, PRESETS, ALGO, the page's button, then what is held, the keys and the notes.
 * Only OCT- and OCT+ share a line, and only as the two ways of one thing */
static uint32_t help_lines(const char **l)
{
    static char kl[4][40];
    static const char *const BT[NPAGE] = {"HOME: NEXT TAB", "EDIT: NEXT TAB", "ENV: NEXT TAB", "SEL: NEXT TAB", "LFO: NEXT TAB", "FX: NEXT TAB", "SAVE: NEXT TAB", "GLO: NEXT TAB"};
    const view_t *v = view();
    uint32_t n = 0, vi = vidx(), i, sel = help_sel();
    const char *kn[4] = {0, 0, 0, 0}, *se = 0, *bt = BT[page];
    uint8_t id[4] = {I_NONE, I_NONE, I_NONE, I_NONE};   /* (a knob on a setting: its name is asked for as its line is written, they share a buffer) */
    int algo = 1, pre = 1;
#define HL(x) do { if (n < HELP_MAX) l[n++] = (x); } while (0)
#define KN(a, b, c, d) do { kn[0] = a; kn[1] = b; kn[2] = c; kn[3] = d; } while (0)
    /* ---- the title, the knobs, SELECT */
    if (win) {
        bt = BT[PG_FILT];
        switch (win) {
        case 1u:
            HL("FX LIVE"); se = "SELECT: SCROLL TO MORE ROWS";
            for (i = 0; i < 4u; i++) if ((win_cur & ~3u) + i < sizeof LV_IT) id[i] = LV_IT[(win_cur & ~3u) + i];
            break;
        case 2u: HL("MACROS"); KN("WHAT THE TARGET MOVES", "HOW MUCH", "NEXT MACRO", "TURN THIS MACRO"); se = "SELECT: PICK A TARGET"; break;
        case 3u: HL("4-BAND EQ"); KN("FREQUENCY", "GAIN", "Q (WIDTH)", "SHAPE"); se = "SELECT: PICK BAND 1-4"; bt = BT[PG_FX]; break;
        case 4u: HL("MORPH X/Y"); KN("MOVE X", "MOVE Y", "PICK CORNER A-D", "THAT CORNER'S SOUND"); se = "SELECT: PICK CORNER A-D"; break;
        case 5u: HL("MORPH A/B"); KN("FROM A TO B", "SOUND B", "PARTS THAT MORPH", "TIME IT TAKES"); break;
        case 6u:
            HL("FX PADS"); algo = 0; bt = 0;
            if (win_cur >= 4u) { KN("QUANTIZE THE PADS", 0, 0, 0); se = "SELECT LEFT: BACK TO CUTOFF"; }
            else { KN("CUTOFF", "RESONANCE", "FILTER TYPE", "MORPH A/B"); se = "SELECT RIGHT: QUANTIZE"; }
            break;
        case 7u:
            HL("PERFORM");
            if (win_cur >= 4u) { KN("MORPH X", "MORPH Y", 0, 0); se = "SELECT LEFT: THE MACROS"; }
            else { for (i = 0; i < 4u; i++) id[i] = (uint8_t)(G_MC1 + i); se = "SELECT RIGHT: MORPH X, Y"; }
            break;
        case 8u: HL("PIANO ROLL"); KN("STEP", "NOTE", "NOTE LENGTH", "STEP TYPE"); se = "SELECT: STEP"; bt = "SEQ: NEXT TAB"; break;
        case 9u: HL("PATTERN NAME"); KN("CURSOR", "LETTER", 0, 0); se = "SELECT: CURSOR"; algo = pre = 0; bt = 0; break;
        case 10u: HL("VISUALIZER"); for (i = 0; i < 4u; i++) id[i] = VIEWS[0].it[i]; bt = BT[PG_PLAY]; break;
        default: HL("WINDOW"); algo = 0; bt = 0; break;
        }
    } else {
        static const char *const T[] = {"HOME \xB7 PLAY", "EDIT \xB7 BASS", "EDIT \xB7 OSC A", "EDIT \xB7 OSC B", "EDIT \xB7 SUB + NOISE", "EDIT \xB7 OSC C SAMPLE", "ENV \xB7 AMP", "ENV \xB7 MOD",
            "SEL \xB7 FILTER", "SEQ BASS", "DRUMS", "GROOVE", "LFO 1 \xB7 WOBBLE", "LFO 2 \xB7 MOTION", "LFO 3 \xB7 GLOBAL", "LFO \xB7 STEP FX", "LFO \xB7 MOD MATRIX", "FX \xB7 DIRT", "FX \xB7 SPACE",
            "FX \xB7 DYNAMICS", "FX \xB7 EQ", "FX \xB7 MASTER", "PRESET BANK A (FACTORY)", "PRESET BANK B (YOURS)", "SAVE PATCH", "ARPEGGIATOR", "GLO \xB7 GLOBAL SETUP", "GLO \xB7 ADVANCED", "GLO \xB7 MIDI"};
        typedef char help_titles_fit[sizeof T / sizeof T[0] == sizeof VIEWS / sizeof VIEWS[0] ? 1 : -1];
        HL(T[vi]);
        (void)sizeof(help_titles_fit);
        if (C3_ON) { for (i = 0; i < 4u; i++) id[i] = COL3[page].id[c3_cur >> 2][i]; se = "SELECT: MOVE THE HIGHLIGHT"; }
        else if (v->lay == LY_PRESET) { KN("SCROLL", "FAVORITES ONLY", "LOAD THE SOUND", "CATEGORY"); se = "SELECT: SCROLL"; }
        else if (v->lay == LY_SAVE) {
            pre = 0;
            if (cursor[vi] >= 4u) { HL("K1 LEFT, TWICE: NEW PRESET"); HL("K1 RIGHT, TWICE: NEW SONG"); se = "SELECT LEFT: BACK TO THE SLOT"; }
            else { KN("SLOT", "PLACE IN THE NAME", "LETTER", "KIND OF SOUND"); se = "SELECT: DOWN TO NEW"; }
        } else {
            for (i = 0; i < 4u; i++) id[i] = (uint8_t)vrow(v, i);
            if (v->n > 4u) se = "SELECT: SCROLL TO MORE ROWS";
        }
        if (vi == V_SEQ || vi == V_DRUM || vi == V_GROOVE) bt = "SEQ: NEXT TAB";
        if (vi == V_ARP) { algo = 0; bt = 0; }
    }
    for (i = 0; i < 4u; i++) if (kn[i] || id[i] != I_NONE) {
        char *p = kl[i];
        *p++ = 'K'; *p++ = (char)('1' + i); *p++ = ':'; *p++ = ' ';
        str_cat(p, kn[i] ? kn[i] : help_kname(id[i]));
        HL(kl[i]);
    }
    /* ---- the other knobs, the page's button */
    if (se) HL(se);
    if (pre) {
        if (win == 8u || (!win && (vi == V_SEQ || vi == V_DRUM))) { HL("PRESETS: YOUR PATTERNS, THEN THE"); HL("  LIBRARY'S (IN AN EMPTY ONE)"); }
        else HL(!win && vi == V_GROOVE ? "PRESETS: NEXT GROOVE" : "PRESETS: NEXT SOUND");
    }
    if (algo) HL("ALGO: TABS, LEFT OR RIGHT");
    if (bt) HL(bt);
    if (!win && C3_ON) HL("OCT- / OCT+ HELD: SIDE COLUMNS");
    if (sel != I_NONE && dest_of(sel) >= 0 && page != PG_LFO && page != PG_ENV) { HL("LFO HELD + THE KNOB: LFO ON IT"); HL("ENV HELD + THE KNOB: MOD ENV ON IT"); }
    /* ---- what is held, the keys, the notes */
    if (win) switch (win) {
    case 1u: HL("LIVE ONLY: NOT SAVED WITH THE SOUND"); break;
    case 2u: HL("EACH MACRO MOVES UP TO 4 TARGETS"); HL("MACROS 1, 2: SAVED WITH THE SOUND"); HL("MACROS 3, 4: THE SAME FOR ALL"); break;
    case 3u: HL("LFO HELD + THE KNOB: LFO ON IT"); HL("ENV HELD + THE KNOB: MOD ENV ON IT"); break;
    case 4u: HL("LFO HELD + THE KNOB: LFO ON X, Y"); HL("BLENDS 4 SOUNDS AS YOU PLAY"); break;
    case 5u: HL("PLAY: MORPH ACROSS, ON THE BEAT"); break;
    case 6u:
        HL("OCT+: LATCH THE PADS");
        HL("FX HELD: LEAVE THE PADS");
        HL("WHITE 1-8: WOBBLE SPEED");
        HL("WHITE 9-12: WOBBLE DEPTH");
        HL("WHITE 13-16: WOBBLE SHAPE");
        HL("BLACK 1: REVERSE");
        HL("BLACK 2: STUTTER 1/8");
        HL("BLACK 3: STUTTER 1/16");
        HL("BLACK 4: PITCH DIVE");
        HL("BLACK 5: TAPE STOP");
        HL("BLACK 6: DJ FILTER LOW");
        HL("BLACK 7: DJ FILTER HIGH");
        HL("BLACK 8: PUMP");
        HL("BLACK 9: SATURATE");
        HL("BLACK 10: FREEZE");
        HL("BLACK 11: BIT CRUSH");
        break;
    case 7u: HL("OCT+ HELD: THE KEYS ARE FX PADS"); break;
    case 8u:
        HL("PLAY: START, STOP");
        HL("REC: RECORD");
        HL("SAVE: NAME THE PATTERN");
        HL("SEL: BACK TO SEQ BASS");
        HL("KEYS, STOPPED: WRITE STEP BY STEP");
        break;
    case 9u:
        HL("SAVE: KEEP THE NAME");
        HL("SEL: CANCEL");
        HL("BLACK KEYS: A TO K");
        HL("WHITE KEYS: L TO Z, SPACE");
        return n;
    } else switch (vi) {
    case 0u:
        HL("HOME HELD: THE BASS PAGE");
        HL("FX HELD: FX PADS");
        HL("PLAY: START, STOP");
        HL("PLAY HELD: HOLD THE NOTES");
        HL("REC: TAP THE TEMPO");
        HL("PRESETS KEEPS TO BANK A'S CATEGORY");
        break;
    case 1u:
        HL("EDIT HELD: RANDOM SOUND");
        HL("MUTATE: A NEW SOUND CLOSE BY");
        HL("MUTATE LOCK: PARTS TO LEAVE ALONE");
        break;
    case 2u: case 3u:
        HL("9 ENGINES: ANALOG, 808, CS, WAVE,");
        HL("  FM, GROWL, ADDITIVE, PHASE, SYNC");
        break;
    case 4u:
        HL("SUB LOCK: PHASE-LOCK SUB TO OSC A");
        HL("SUB ROUTE: THE FILTER, OR DIRECT");
        break;
    case 5u: HL("BOUNCE: RECORD 2-4 S OF OUTPUT"); break;
    case 6u: case 7u: HL("ENV HELD + ANY KNOB: MOD ENV ON IT"); break;
    case 8u:
        HL("SEL HELD: HEAR THE SAVED SOUND");
        HL("9 TYPES: LP24, LP12, BAND, HIGH,");
        HL("  NOTCH, VOWEL, COMB, DIODE, BAND 24");
        break;
    case V_SEQ:
        HL("PLAY: START, STOP");
        HL("REC: RECORD");
        HL("SEQ HELD: RANDOM PATTERN");
        HL("OCT- / OCT+: PAGE OF 16 STEPS");
        HL("WHITE KEYS: STEPS ON, OFF");
        HL("STEP HELD + K1: NOTE");
        HL("STEP HELD + K2: NOTE LENGTH");
        HL("STEP HELD + K3: CONDITION");
        HL("STEP HELD + K4: VELOCITY");
        HL("OCT- HELD + BLACK 10: CLEAR IT ALL");
        break;
    case V_DRUM:
        HL("PLAY: START, STOP");
        HL("REC: RECORD LIVE");
        HL("SEQ HELD: RANDOM PATTERN");
        HL("OCT- / OCT+: PAGE OF 16 STEPS");
        HL("BLACK 1-8: PICK THE INSTRUMENT");
        HL("BLACK 9: MUTE IT");
        HL("BLACK 10: CLEAR ITS TRACK");
        HL("WHITE KEYS: ITS STEPS ON, OFF");
        HL("STEP HELD + K1: LOCK LEVEL");
        HL("STEP HELD + K2: LOCK TUNE");
        HL("STEP HELD + K3: LOCK DECAY");
        HL("STEP HELD + K4: LOCK TONE");
        HL("STEP HELD + SELECT RIGHT:");
        HL("  K1: RATCHET");
        HL("  K2: ECHO");
        HL("OCT- HELD + BLACK 1-8: MUTE THAT ONE");
        HL("OCT- HELD + BLACK 10: CLEAR IT ALL");
        break;
    case V_GROOVE:
        HL("PLAY: HEAR IT");
        HL("SEQ HELD: RANDOM PATTERN");
        HL("GROOVE PRESET: BEAT, BASS + SOUND");
        HL("SCALE: KEEPS THE KEYS IN TUNE");
        break;
    case 12u: case 13u:
        HL(set.qlfo ? "LFO HELD + ANY KNOB: LFO 2 ON IT" : "LFO HELD + ANY KNOB: LFO 1 ON IT");
        HL(set.qlfo ? "  WITH OCT- TOO: LFO 1" : "  WITH OCT- TOO: LFO 2");
        HL("  WITH OCT+ TOO: LFO 3");
        HL("LFO HELD + WHITE 1-8: WOBBLE TAP");
        if (vi == 12u) HL("WOBBLE RECIPE: A READY-MADE WOBBLE");
        break;
    case 14u:
        HL("LFO, OCT+ HELD + ANY KNOB: LFO 3");
        HL("IT STAYS ON WHEN THE SOUND CHANGES");
        break;
    case 17u: case 18u: case 19u: HL("FX HELD: FX PADS"); break;
    case 21u: HL("FX HELD: FX PADS"); HL("MONO BASS: MONO BELOW 120 HZ"); break;
    case 22u: case 23u: HL("SAVE HELD: FAVORITE ON, OFF"); break;
    case 24u:
        HL("SAVE HELD: WRITE TO THE SLOT");
        HL("SEL: LOAD THE SLOT");
        HL("BLACK KEYS: A TO K");
        HL("WHITE KEYS: L TO Z, SPACE");
        break;
    case V_ARP: HL("PLAY HELD: HOLD THE NOTES"); break;
    case 27u: HL("LAST STOP: WHY IT RESTARTED"); break;
    case 28u: HL("MIDI LEARN: TURN A KNOB, SEND A CC"); HL("CC 1 WHEEL, 74 CUTOFF, 71 RESONANCE"); break;
    default: break;
    }
    HL("OCT- + OCT+: PANIC (ALL NOTES OFF)");
    if (win || vi == V_SEQ || vi == V_DRUM) HL("SAVE HELD + OCT- / OCT+: UNDO / REDO");   /* (OCT held alone: the pages, the mutes) */
    else HL("OCT- / OCT+ HELD: UNDO / REDO");
#undef KN
#undef HL
    return n;
}
