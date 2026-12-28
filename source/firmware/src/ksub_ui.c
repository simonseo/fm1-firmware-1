/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB: the pages, the panel, the presets, MIDI, app_main.
 *
 *   HOME PLAY, VISUAL    EDIT BASS, OSC A, B, SUB, OSC C    ENV the envelopes    LFO LFO 1-3, STEP FX, MATRIX
 *   FX   the effects, EQ    SEQ SEQ BASS, PIANO ROLL, DRUMS, GROOVE    SEL FILTER, then its windows (PERFORM, MORPH...)
 *   ARP  the arpeggiator    SAVE SAVE PATCH, the two sound banks       GLO SYSTEM, ADVANCED, MIDI
 *   the page's button again: its next view
 *   SELECT: scrolls   ALGORITHM: the tabs   K1..K4: the four rows in view   PRESETS: the next sound, or pattern on SEQ
 *   PLAY: the sequencers play / stop   REC: TAP tempo (SEQ view: step record)   OCT- / OCT+: octave (both: all off)
 * Held buttons, 2 s (a loading bar says what comes: hold_label; how long: hold_time): HOME: SHIFT or CLASSIC, on PLAY;
 * GLO (1 s): HELP; FX: FX PADS; SEL: hear the saved sound (COMPARE); PLAY: HOLD; REC: PANIC, or AUTOMATION while it
 * plays; SAVE: write the sound on SAVE PATCH, FAVORITE on a sound bank; EDIT, SEQ: RANDOM. SAVE held + OCT- / OCT+: UNDO /
 * REDO. OCT- / OCT+ held + a knob: SHIFT's middle / right column. LFO or ENV held + a knob: that LFO, or the mod envelope,
 * onto what the knob sets (QUICK ASSIGN).
 * Page buttons, SEL and PLAY act on release. */
enum { PG_PLAY, PG_BASS, PG_ENV, PG_FILT, PG_LFO, PG_FX, PG_PRE, PG_SYS, NPAGE };
static const uint8_t PAGE_BTN[NPAGE] = {BTN_HOME, BTN_EDIT, BTN_ENV, BTN_SEQ, BTN_LFO, BTN_FX, BTN_ARP, BTN_GLO};
enum { LY_PLAY, LY_LIST, LY_BOX, LY_STEP, LY_LFO, LY_PRESET, LY_SAVE, LY_SYS, LY_EQ };
enum { I_L1RATE = 140, I_L2RATE, I_ABMIX, G_MIDICH, G_BPM, G_CLOCK, G_OCT, G_MUTATE, G_CPU, G_MU_LOCK, G_THEME, G_PAL, G_FONT, G_GRID, G_CLICK, G_ACCEL, G_GR_PRE, G_UI, G_ASK, G_ZOOM, G_MLEARN, G_MMAP, G_MSTART, G_MPROG, G_MCLK,
       G_SQ_STEP, G_SQ_NOTE, G_SQ_TYPE, G_SQ_PAT, G_SQ_LEN, G_SQ_RATE, G_SQ_SWING,   /* SEQ BASS */
       G_AR_ON, G_AR_MODE, G_AR_RATE, G_AR_OCT, G_AR_GATE,                          /* ARP */
       G_LV_FLT, G_LV_PUMP, G_LV_STUT, G_LV_TAPE, G_LV_PRATE, G_LV_FRES,             /* SEL: FX LIVE */
       G_MC1, G_MC2, G_MC3, G_MC4, G_MC_DST, G_MC_AMT,                               /* SEL: MACROS */
       G_EQ_F, G_EQ_G, G_EQ_T, G_EQ_Q,                                               /* FX held: the EQ (the band eq_cur) */
       G_RST, G_CON, G_NORM, G_DEEP,                                                 /* SYSTEM: why the last stop; CONTRAST; AUTO LEVEL; DEEP BASS */
       G_RS_GO, G_RS_LEN,                                                            /* OSC C: RESAMPLE (record), its length */
       G_BRI, G_QLFO, G_WOB_RCP, G_ASAVE, G_LANG,                                        /* SYSTEM: BRIGHTNESS; which LFO LFO held assigns; ENGINES (4 or 8); AUTOSAVE; G_LANG unused, its number kept */
       G_SQ_PROB, G_SQ_COND,                                                         /* SEQ BASS: the step's chance, its condition (last: MIDI LEARN keeps the ids) */
       G_SQ_GATE, G_SQ_PRESET,                                                       /* SEQ BASS: the step's note length; a pattern from the library */
       G_DK_LVL, G_DK_TUNE, G_DK_DEC, G_DK_TONE, G_DK_TRK, G_DK_STEP, G_DK_HIT, G_DK_PROB, G_DK_COND,   /* DRUMS: the track's sound; the step */
       G_DK_PAT, G_DK_PRE, G_DK_LEN, G_DK_KIT, G_DK_VOL, G_DK_MODE, G_DK_SWING,       /* DRUMS: the pattern, the kit */
       G_SYNC,                                                                       /* SYNC OUT (POCKET OPERATOR, VOLCA) */
       G_SQ_LKP, G_SQ_LKV,                                                           /* SEQ BASS: the step's PARAMETER LOCK (what, its value) */
       G_SQ_ON,                                                                      /* SEQ BASS: the sequence ON / OFF (OFF: the drums play, the bass is free to play live) */
       G_NEWSONG,                                                                    /* SYSTEM: NEW SONG (the sound, every pattern, the locks and the automation back to empty) */
       G_L3_RATE, G_L3_DEP, G_L3_SHP, G_L3_DST, G_L3_SYNC,                           /* LFO 3 (in the settings: whatever the patch) */
       G_DK_KSAT, G_DK_SNAP, G_DK_ECHO,                                              /* DRUMS: KICK DRIVE, SNAPPY, DUB ECHO (1.0.32, in dk.pad) */
       G_MIDIMON, G_CLEAR,                                                           /* MIDI: the last messages that came in (1.0.46); CLEAR (1.2.13b: the id of the old LAST START / STOP row, now in MIDI MONITOR's) */
       G_SQ_COPY, G_SQ_CHAIN, G_SQ_CHPOS, G_SQ_CHPAT,                                /* SEQ BASS (1.0.53): COPY / PASTE a pattern; the CHAIN, its place, the pattern there */
       G_GR_STYLE, G_GR_DENS, G_GR_VAR, G_GR_FILL, G_GR_SCALE, G_GR_ROOT, G_GR_BDENS, G_GR_BOCT, G_GR_BSLIDE, G_GR_KICK, G_GR_LEN,   /* GROOVE (1.2.0b; MUTATE, its LOCK and the WOBBLE RECIPE took the unused CORES, FIRMWARE and ENGINES ids) */
       G_LAST_ID,
       I_NONE = 255 };
typedef char item_ids_fit[G_LAST_ID < I_NONE ? 1 : -1];

typedef struct {
    uint8_t lay;
    const char *cat;
    uint8_t n, it[25];                          /* the rows, in the order shown, four to a page: K1..K4 are the four of the page the cursor is on */
    const char *tag;
} view_t;
#define OSCV(L, X) {LY_LIST, "OSCILLATOR " L, 11, {X##_ENG, X##_P1, X##_P2, X##_P3, X##_P4, X##_LVL, X##_OCT, X##_SEMI, X##_FINE, V_MODE, V_GLIDE}, "EDIT"}   /* (the voice mode and the glide at the bottom: one voice plays both oscillators) */
#define FXV(...) {LY_LIST, "FX RACK", 4, {__VA_ARGS__}, "FX"}
static const view_t VIEWS[] = {               /* (1.2.0b: fewer pages, the main settings on each button's first view) */
    {LY_PLAY, "CURRENT PATCH", 8, {F_CUT, I_L1RATE, G_MC1, G_MC2, S_LVL, DR_AMT, DL_MIX, MS_VOL}, "HOME"},   /* (1.2.14b: K3 K4 the sound's two MACROS; 1.2.17b: K2 the wobble's RATE / SYNC again; then the live mix) */
    {LY_LIST, "BASS", 16, {A_ENG, B_ENG, I_ABMIX, X_MODE, X_AMT, A_P1, B_P1, A_P4, B_P4, S_LVL, G_MUTATE, G_MU_LOCK, G_RS_GO, A_LVL, B_LVL, X_DRIFT}, "EDIT"},   /* (the two engines and how they meet; HOME held opens it too) */
    OSCV("A", A), OSCV("B", B),
    {LY_LIST, "SUB + NOISE", 7, {S_LVL, S_OCT, S_WAVE, N_LVL, S_LOCK, N_COL, S_ROUTE}, "EDIT"},
    {LY_LIST, "OSCILLATOR C \xB7 SAMPLE", 11, {SM_SEL, SM_LVL, SM_START, SM_END, G_RS_GO, G_RS_LEN, SM_SPEED, SM_DIR, SM_MODE, SM_TUNE, SM_KEY}, "EDIT"},
    {LY_BOX, "AMP ENVELOPE", 4, {AE_A, AE_D, AE_S, AE_R}, "ENV"},
    {LY_BOX, "MOD ENVELOPE", 4, {ME_A, ME_D, ME_AMT, ME_DST}, "ENV"},
    {LY_LIST, "FILTER", 11, {F_CUT, F_RES, F_ENV, F_TYPE, F_DRV, F_KEY, F_VEL, FE_A, FE_D, FE_S, FE_R}, "FX"},   /* (SEL: the filter, its modulation and its envelope in one) */
    {LY_LIST, "SEQ BASS", 20, {G_SQ_PRESET, G_SQ_LEN, G_SQ_STEP, G_SQ_NOTE, G_SQ_GATE, G_SQ_TYPE, G_SQ_PROB, G_SQ_COND, G_SQ_PAT, G_SQ_SWING, G_CLICK, G_SQ_RATE, G_SQ_ON,
                               G_SQ_COPY, G_SQ_LKP, G_SQ_LKV, G_SQ_CHAIN, G_SQ_CHPOS, G_SQ_CHPAT, G_CLEAR}, "SEQ"},   /* (PRESET and LENGTH first; 1.2.11b: the everyday rows, then COPY, the locks and the CHAIN at the bottom) */
    {LY_LIST, "DRUMS", 21, {G_DK_LVL, G_DK_TUNE, G_DK_DEC, G_DK_TONE, G_DK_PAT, G_DK_PRE, G_DK_KIT, G_DK_LEN, G_DK_TRK, G_DK_STEP, G_DK_HIT, G_DK_PROB, G_DK_COND,
                            G_DK_VOL, G_DK_KSAT, G_DK_SNAP, G_DK_ECHO, G_DK_MODE, G_DK_SWING, G_CLICK, G_CLEAR}, "SEQ"},   /* (black keys: the track, white: its steps, OCT: the page; K1-K4 the sound, then the pattern) */
    {LY_LIST, "GROOVE", 16, {G_GR_PRE, G_GR_STYLE, G_GR_DENS, G_GR_VAR, G_GR_FILL, G_DK_KIT, G_GR_SCALE, G_GR_ROOT, G_GR_BDENS, G_GR_BOCT, G_GR_BSLIDE, G_GR_KICK,
                             G_GR_LEN, G_SQ_SWING, G_BPM, G_CLEAR}, "SEQ"},   /* (1.2.0b; 1.2.1b: SEQ's last view, the drum KIT in it too) */
    {LY_LFO, "LFO 1 \xB7 WOBBLE", 10, {I_L1RATE, L1_DEP, L1_SHP, L1_DST, G_GRID, G_WOB_RCP, L1_SYNC, L1_TRIG, L1_PH, L1_SMO}, "LFO"},
    {LY_LFO, "LFO 2 \xB7 MOTION", 9, {I_L2RATE, L2_DEP, L2_SHP, L2_DST, G_GRID, L2_SYNC, L2_TRIG, L2_PH, L2_SMO}, "LFO"},
    {LY_LIST, "LFO 3 \xB7 GLOBAL", 5, {G_L3_RATE, G_L3_DEP, G_L3_SHP, G_L3_DST, G_L3_SYNC}, "LFO"},   /* (1.0.17: the third LFO, whatever the patch) */
    {LY_STEP, "STEP FX", 7, {ST_PAT, ST_RATE, ST_GATE, ST_DEP, ST_ON, ST_DST, ST_SMO}, "LFO"},
    {LY_LIST, "MOD MATRIX", 12, {M1_AMT, M2_AMT, M3_AMT, M4_AMT, M1_SRC, M1_DST, M2_SRC, M2_DST, M3_SRC, M3_DST, M4_SRC, M4_DST}, "LFO"},
    {LY_LIST, "FX RACK", 8, {DR_ON, DR_AMT, DR_TYPE, DR_MIX, CR_ON, CR_BITS, CR_RATE, CR_MIX}, "FX"},   /* DIRT: saturation + crush (1.2.0b) */
    {LY_LIST, "FX RACK", 20, {RV_ON, RV_MIX, DL_ON, DL_MIX, RV_SIZE, RV_TYPE, RV_DAMP, DL_TIME, DL_FB, DL_TYPE, DL_TONE,
                              CH_ON, CH_MIX, CH_RATE, CH_DEP, PH_ON, PH_MIX, PH_RATE, PH_DEP, PH_FB}, "FX"},   /* SPACE: reverb, delay, chorus, phaser (1.2.0b) */
    {LY_LIST, "FX RACK", 9, {CP_ON, CP_AMT, OT_AMT, CP_PUMP, CP_ATK, CP_REL, CP_PRATE, OT_LOW, OT_HIGH}, "FX"},   /* DYNAMICS: the compressor and the OTT (1.0.54) */
    {LY_EQ, "EQ", 0, {0}, "FX"},                /* (the EQ: opens as the window it is, win 3) */
    {LY_LIST, "FX RACK", 4, {MS_VOL, MS_GLUE, MS_SUB, MB_MONO}, "FX"},
    {LY_PRESET, "PRESET BANK A", 0, {0}, "PRESET"},
    {LY_PRESET, "PRESET BANK B", 0, {0}, "PRESET"},
    {LY_SAVE, "SAVE PATCH", 0, {0}, "PRESET"},
    {LY_LIST, "ARPEGGIATOR", 5, {G_AR_ON, G_AR_MODE, G_AR_RATE, G_AR_OCT, G_AR_GATE}, "ARP"},
    {LY_SYS, "GLOBAL SETUP", 16, {G_BPM, V_MODE, V_GLIDE, G_DEEP, G_GRID, G_THEME, G_FONT, G_UI, G_ZOOM, G_BRI, G_QLFO, G_ASAVE, G_NORM, V_BEND, V_VEL,
                                  G_CLICK}, "SYSTEM"},   /* (1.2.0b: the display's rows here too) */
    {LY_SYS, "ADVANCED", 6, {G_CPU, G_RST, G_ACCEL, G_ASK, G_CON, G_NEWSONG}, "SYSTEM"},
    {LY_SYS, "MIDI", 9, {G_MLEARN, G_MMAP, G_MIDICH, G_CLOCK, G_MSTART, G_MPROG, G_MCLK, G_SYNC, G_MIDIMON}, "SYSTEM"},
};
#define NFXV 5u                                /* the FX page's views, in order: their ON (0: none), their title */
static const uint8_t FX_ON[NFXV] = {DR_ON, RV_ON, CP_ON, 0, 0};
static const uint8_t PAGE_V0[NPAGE + 1] = {0, 1, 6, 8, 12, 17, 22, 26, 29};   /* each page's first view */
#define V_EQ 20u
#define ARP_VIEW 3u                             /* the ARP button's page: PRESET BANK A, B, SAVE, then ARPEGGIATOR (its view 3); the button opens it first */
#define V_SMP 5u
#define V_SEQ 9u                                /* (1.2.1b) SEQ: SEQ BASS, its PIANO ROLL, DRUMS, GROOVE */
#define V_DRUM 10u
#define V_MATRIX 16u
#define V_GROOVE 11u
#define V_ARP 25u
static const char *const FX_TITLE[NFXV] = {"Dirt", "Space", "Dynamics", "EQ", "Master"};
static const char *const FT_TITLE[NFT] = {"Dark Edge", "Soft Edge", "Band Razor", "Thin Air", "Hollow", "Talk Box", "Metal Comb", "Acid Diode", "Tight Band"};
static const char *const FT_SUB[NFT] = {"Low Pass \xB7 24 dB", "Low Pass \xB7 12 dB", "Band Pass \xB7 12 dB", "High Pass \xB7 24 dB",
                                        "Notch \xB7 12 dB", "Formant \xB7 A E I O U", "Comb \xB7 tuned by cutoff", "Low Pass \xB7 18 dB", "Band Pass \xB7 24 dB"};

/* ---- state */
static char pname[14];
static uint8_t new_arm;                         /* SAVE, K4 turned once: turn it again to start a new preset */
static uint32_t new_ms;
static uint8_t page, vcur[NPAGE], cursor[sizeof VIEWS / sizeof VIEWS[0]], pre_cur[2], save_slot, save_pos, hold;
static uint8_t key_note[27], latched[128], phys[128];
static uint32_t prev_keys, toast_ms, set_ms, last_turn_ms, turn_start_ms, tap_ms[4];
static uint8_t set_dirty, prev_dirty = 1;
static char toast_txt[40];
static int16_t prev_wave[224], prev_a[112], prev_b[112], prev_s[112];   /* the pictures of the sound */
static uint8_t led_want[41];
#define OCT ((int32_t)(int8_t)set.oct)

static void toast(const char *s)
{
    uint32_t i;
    for (i = 0; i < 39u && s[i]; i++) toast_txt[i] = s[i];
    toast_txt[i] = 0;
    toast_ms = fm1_ms | 1u;
}
static const view_t *view(void) { return &VIEWS[PAGE_V0[page] + vcur[page]]; }
static uint32_t vidx(void) { return PAGE_V0[page] + vcur[page]; }

#if KS_DUAL
#define DUAL_MAGIC 0x4B533143u                  /* "KS1C": a start on two cores not yet confirmed (survives a reset) */
static uint32_t dual_mark[2] __attribute__((section(".noinit")));
static uint32_t dual_ms;
#endif

#include "ksub_store.c"
/* ---- SEQ BASS, ARP: kept apart from the patches (a line goes on when the sound changes) */
static uint8_t sq_cur_step, perf_dirty;
static uint32_t perf_ms;
static const char *const L_SQTYPE[5] = {"Rest", "Note", "Accent", "Slide", "Acc+Slide"};
static const uint8_t SQ_FL[5] = {0, SF_ON, SF_ON | SF_ACC, SF_ON | SF_SLIDE, SF_ON | SF_ACC | SF_SLIDE};
static const char *const L_ARMODE[5] = {"Up", "Down", "Up-Down", "Random", "Order"};
static const char *const NOTE_N[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
#include "ksub_patlib.c"
static uint8_t perf_sum(void)                   /* (up to the macros: they check themselves, mc_magic) */
{
    const uint8_t *b = (const uint8_t *)&perf;
    uint32_t i, x = 0x3C, n = (uint32_t)((const uint8_t *)&perf.mc_magic - b);
    for (i = 2; i < n; i++) x = (x * 5u + b[i]) & 0xFFu;
    return (uint8_t)x;
}
/* the first MACROS (1.2.0b): GROWL (cutoff, resonance, both oscillators' shape), WOBBLE (depth, rate), DIRT (filter drive,
 * saturation, X-MOD, noise), SPACE (reverb, delay, chorus: turned on at their mix 0 when the knob first moves) */
static const uint8_t MC_D[16] = {D_CUT, D_RES, D_AP1, D_BP1, D_WOB, D_L1RATE, 0, 0, D_DRV, D_DRAMT, D_XMOD, D_NOISE, D_RVMIX, D_DLMIX, D_CHMIX, 0};
static const int8_t MC_A[16] = {30, 25, 40, 40, 48, 16, 0, 0, 60, 50, 30, 12, 55, 40, 45, 0};
static const char *const MC_NM[4] = {"Growl", "Wobble", "Dirt", "Space"};
static void perf_touch(void);
static uint8_t umc_sum(void) { const uint8_t *b = (const uint8_t *)umc.m; uint32_t i, x = 0x55; for (i = 0; i < sizeof umc.m; i++) x = (x * 5u + b[i]) & 0xFFu; return (uint8_t)x; }
/* (1.2.14b) MACROS 1 and 2 belong to the sound: a user slot keeps its own; a factory sound gets two that suit it */
static void mc_set(uint32_t k, const uint8_t *d, const int8_t *a) { memcpy(perf.mc_dst + k * 4u, d, 4); memcpy(perf.mc_amt + k * 4u, a, 4); }
static const uint8_t MCS_D[7][4] = {{D_CUT, D_RES, D_AP1, D_BP1}, {D_WOB, D_L1RATE, 0, 0}, {D_DRV, D_DRAMT, D_XMOD, D_NOISE}, {D_RVMIX, D_DLMIX, D_CHMIX, 0}, {D_CUT, D_RES, D_FENV, 0},
                                     {D_FENV, D_XMOD, D_AP2, 0}, {D_L2DEP, D_CHMIX, 0, 0}};
static const int8_t MCS_A[7][4] = {{30, 25, 40, 40}, {48, 16, 0, 0}, {60, 50, 30, 12}, {55, 40, 45, 0}, {40, 20, 30, 0}, {40, 35, 35, 0}, {45, 45, 0, 0}};
static const char *const MCS_N[7] = {"Growl", "Wobble", "Dirt", "Space", "Tone", "Bite", "Motion"};   /* (1.2.16b: BITE, MOTION: not DIRT and SPACE twice, those are M3 and M4) */
static void mc_for(const int8_t *p)             /* a factory sound's two: GROWL or TONE, then WOBBLE, BITE or MOTION */
{
    int syn = p[P_STYLE] == ST_SYNTH, wob = (p[L1_DEP] >= 16 || p[L1_DEP] <= -16) && p[L1_DST];
    mc_set(0u, MCS_D[syn ? 4 : 0], MCS_A[syn ? 4 : 0]);
    mc_set(1u, MCS_D[syn ? 6 : wob ? 1 : 5], MCS_A[syn ? 6 : wob ? 1 : 5]);
}
static void mc_of_preset(uint32_t bank, uint32_t k, const int8_t *p)
{
    if (perf.mc_magic != MC_MAGIC) return;
    if (bank && k < NUSER && umc.magic == UMC_MAGIC && umc.sum == umc_sum() && (uint8_t)umc.m[k][0] != 0xFFu) {
        uint32_t j;
        for (j = 0; j < 8u; j++) { perf.mc_dst[j] = (uint8_t)umc.m[k][j] < ND ? (uint8_t)umc.m[k][j] : 0u; perf.mc_amt[j] = umc.m[k][8u + j]; }
    } else mc_for(p);
    mc_val[0] = mc_val[1] = 0;
    perf_touch();
}
static void mc_to_slot(uint32_t k)              /* SAVE: the macros 1 and 2 go with the sound */
{
    uint32_t j;
    if (k >= NUSER) return;
    if (umc.magic != UMC_MAGIC || umc.sum != umc_sum()) { memset(umc.m, 0xFF, sizeof umc.m); umc.magic = UMC_MAGIC; }
    for (j = 0; j < 8u; j++) { umc.m[k][j] = (int8_t)perf.mc_dst[j]; umc.m[k][8u + j] = perf.mc_amt[j]; }
    umc.sum = umc_sum();
}
static void mc_defaults(void)
{
    memcpy(perf.mc_dst, MC_D, 16);
    memcpy(perf.mc_amt, MC_A, 16);
    perf.mc_magic = MC_MAGIC;
}
/* ---- the SEL windows: 1 FX LIVE, 2 MACROS (SEL again: the next, then back to the page) */

/* ---- the EQ (the FX page's EQ view): four bands, one set at a time: SELECT the band, K1 FREQ, K2 GAIN, K3 Q, K4 SHAPE;
 * on every sound, kept with SEQ BASS */
static const char *const L_EQT[NEQT] = {"Off", "Low Cut", "Low Shelf", "Bell", "Notch", "High Shelf", "High Cut"};
static const char *const L_EQS[NEQT] = {"Off", "LCut", "LShf", "Bell", "Ntch", "HShf", "HCut"};
static uint8_t eq_cur, eq_dirty = 1;
static int16_t eq_curve[112];                   /* the response, dB x 16, 20 Hz .. 18 kHz (the EQ window) */
static void eq_defaults(void)
{
    static const uint8_t T[4] = {EQ_LOSH, EQ_BELL, EQ_BELL, EQ_HISH}, F[4] = {10, 19, 32, 41};
    uint32_t k;
    for (k = 0; k < 4u; k++) { perf.eq_t[k] = T[k]; perf.eq_f[k] = F[k]; perf.eq_q[k] = 3; perf.eq_g[k] = 0; }
    perf.eq_magic = 0x45u;
}
static int eq_live(uint32_t k)                  /* a band that does something */
{
    uint32_t t = perf.eq_t[k];
    return t == EQ_LOCUT || t == EQ_HICUT || t == EQ_NOTCH || ((t == EQ_LOSH || t == EQ_BELL || t == EQ_HISH) && perf.eq_g[k]);
}
static int32_t q24_div(int64_t n, int64_t d)    /* n * 2^24 / d, rounded, by hand (the FM-1 has no 64-bit division) */
{
    uint64_t un = (uint64_t)(n < 0 ? -n : n) << 24, ud = (uint64_t)(d < 0 ? -d : d), q = 0, r = 0;
    int i;
    if (!ud) return 0;
    for (i = 63; i >= 0; i--) {
        r = r << 1 | (un >> i & 1u);
        if (r >= ud) { r -= ud; q |= 1ull << i; }
    }
    if (2u * r >= ud) q++;
    return (int32_t)((n < 0) != (d < 0) ? -(int64_t)q : (int64_t)q);
}
static void eq_coef(uint32_t k, int32_t *o, int32_t fq8, int32_t gdb)   /* RBJ's biquads, Q24 (a0 divided out exactly: q24_div)        */
{                                                                        /* fq8: the frequency step, Q8 (between two steps: in between) */
    const int64_t ONE = 1 << 24;
    uint32_t fi, fr, ph, gi = (uint32_t)clampi(gdb + 12, 0, 24);
    fq8 = clampi(fq8, 0, 47 * 256);
    fi = (uint32_t)fq8 >> 8; fr = (uint32_t)fq8 & 255u;
    ph = fi < 47u ? KS_EQ_INC[fi] + (uint32_t)(((uint64_t)(KS_EQ_INC[fi + 1u] - KS_EQ_INC[fi]) * fr) >> 8) : KS_EQ_INC[47];
    int64_t s = (int64_t)sin32(ph) << 9, hs = (int64_t)sin32(ph >> 1) << 9, c = ONE - ((2 * hs * hs) >> 24);   /* (cos as 1 - 2 sin^2(w/2): exact near 0, where a narrow notch needs it) */
    int64_t al = (s * KS_EQ_IQ[perf.eq_q[k] & 7u]) >> 14, A = (int64_t)KS_EQ_A[gi] << 10, IA = (int64_t)KS_EQ_IA[gi] << 10;
    int64_t Ap = A + ONE, Am = A - ONE, sa = ((int64_t)KS_EQ_SQ[gi] << 10) * al >> 23, b0, b1, b2, a0, a1, a2;
    switch (perf.eq_t[k]) {
    case EQ_LOCUT: b0 = (ONE + c) / 2; b1 = -(ONE + c); b2 = b0; a0 = ONE + al; a1 = -2 * c; a2 = ONE - al; break;
    case EQ_HICUT: b0 = (ONE - c) / 2; b1 = ONE - c; b2 = b0; a0 = ONE + al; a1 = -2 * c; a2 = ONE - al; break;
    case EQ_NOTCH: b0 = ONE; b1 = -2 * c; b2 = ONE; a0 = ONE + al; a1 = -2 * c; a2 = ONE - al; break;
    case EQ_LOSH:
        b0 = (A * (Ap - (Am * c >> 24) + sa)) >> 24; b1 = (2 * A * (Am - (Ap * c >> 24))) >> 24; b2 = (A * (Ap - (Am * c >> 24) - sa)) >> 24;
        a0 = Ap + (Am * c >> 24) + sa; a1 = -2 * (Am + (Ap * c >> 24)); a2 = Ap + (Am * c >> 24) - sa; break;
    case EQ_HISH:
        b0 = (A * (Ap + (Am * c >> 24) + sa)) >> 24; b1 = (-2 * A * (Am + (Ap * c >> 24))) >> 24; b2 = (A * (Ap + (Am * c >> 24) - sa)) >> 24;
        a0 = Ap - (Am * c >> 24) + sa; a1 = 2 * (Am - (Ap * c >> 24)); a2 = Ap - (Am * c >> 24) - sa; break;
    default:                                    /* BELL */
        b0 = ONE + (al * A >> 24); b1 = -2 * c; b2 = ONE - (al * A >> 24); a0 = ONE + (al * IA >> 24); a1 = -2 * c; a2 = ONE - (al * IA >> 24); break;
    }
    /* (each one divided by a0 in full: the old 1/a0 in Q16 left the low narrow notches' */
    o[0] = q24_div(b0, a0); o[1] = q24_div(b1, a0); o[2] = q24_div(b2, a0);   /* sums off, a rumble and a hiss) */
    o[3] = q24_div(a1, a0); o[4] = q24_div(a2, a0);
}
static int eq_coefs(void)                       /* the coefficients to the audio (once it took the last), an LFO's move included */
{
    int32_t q[4][5];
    uint32_t k, mask = 0;
    if (eq_new) return 0;                       /* (the audio has not taken the last ones yet: next time) */
    for (k = 0; k < 4u; k++) {
        int32_t mf = gmod[D_EQ1F + k], mg = gmod[D_EQ1G + k];   /* (the whole depth: +-48 steps, +-12 dB) */
        int32_t gdb = perf.eq_g[k] + ((mg * 3) >> 13);
        uint32_t t = perf.eq_t[k];
        if (!eq_live(k) && !(mg && (t == EQ_LOSH || t == EQ_BELL || t == EQ_HISH))) continue;
        eq_coef(k, q[k], (int32_t)(perf.eq_f[k] % 48u) * 256 + ((mf * 3) >> 3), gdb);
        mask |= 1u << k;
    }
    memcpy(eq_n, q, sizeof q);
    eq_nmask = (uint8_t)mask;
    eq_new = 1;
    return 1;
}
static void eq_update(void)                     /* the coefficients, the curve */
{
    uint32_t k, x, mask = 0;
    if (!eq_coefs()) return;
    eq_dirty = 0;
    for (k = 0; k < 4u; k++) if (eq_live(k)) mask |= 1u << k;
    for (x = 0; x < 112u; x++) {                /* the curve: each band's shape in octaves from its frequency (the sound */
        int32_t fq8 = (int32_t)(x * 47u * 256u / 111u), db = 0;   /* itself is the biquads: this is their picture) */
        for (k = 0; k < 4u; k++) {
            int32_t d = (fq8 - (int32_t)(perf.eq_f[k] % 48u) * 256) * 53 / 256, q2 = (int32_t)KS_EQ_Q10[perf.eq_q[k] & 7u] * 2 / 10 + 1;
            int32_t g = perf.eq_g[k] * 16, u, sm, ad = d < 0 ? -d : d;   /* (d: octaves Q8, 0.209 octave a step) */
            if (!(mask >> k & 1u)) continue;
            u = d * q2;
            sm = clampi(128 - d * 64 / 256, 0, 256);                   /* (a shelf's slope: 0 to 1 over 4 octaves) */
            switch (perf.eq_t[k]) {
            case EQ_BELL: db += g * 256 / (256 + (int32_t)(((int64_t)u * u) >> 8)); break;
            case EQ_NOTCH: db += -24 * 16 * 256 / (256 + (int32_t)(((int64_t)u * u * 16) >> 8)); break;
            case EQ_LOSH: db += g * sm / 256; break;
            case EQ_HISH: db += g * (256 - sm) / 256; break;
            case EQ_LOCUT: db += d < 0 ? -48 - 12 * 16 * ad / 256 : -48 * 256 / (256 + ((int32_t)(((int64_t)d * d) >> 8)) * 8); break;
            default: db += d > 0 ? -48 - 12 * 16 * ad / 256 : -48 * 256 / (256 + ((int32_t)(((int64_t)d * d) >> 8)) * 8); break;   /* HIGH CUT */
            }
        }
        eq_curve[x] = (int16_t)clampi(db, -24 * 16, 24 * 16);
    }
}
/* BRIGHTNESS: the backlight is on, full (PA2 is a plain switch: no steps there); the lower steps dim the colours (theme_set), MAX leaves them as
 * drawn. Nothing is sent to the panel: WRCTRLD / WRDISBV (0x53, 0x51) broke the FM-1's screen (letters eaten, grey cards gone, until a restart) */
/* CONTRAST on the panel: MAX picks the ST7789's darker gamma curve (GAMSET 0x26: 1 = 2.2, the default; 4 = 2.5) */
static void lcd_contrast(uint32_t c)
{
#if !defined(KAWA_WASM) && !defined(DINGHY_HOST)
    static uint8_t gm;
    lcd_sync();
    gm = c >= 2u ? 0x04u : 0x01u;
    lcd_cmd(0x26);
    lcd_data(&gm, 1);
#else
    (void)c;
#endif
}
/* ---- why it stopped last time (the reset's source, a crash's mark): said once at the start and in SYSTEM */
static char rst_why[28], rst_info[48];         /* the last stop; a crash's details (1.2.3b): RET, VEC, when, how many */
static uint8_t rst_bad;                         /* a stop that was not asked for */
static void hex8(char *p, uint32_t v) { int i; for (i = 28; i >= 0; i -= 4) *p++ = "0123456789ABCDEF"[(v >> i) & 15u]; *p = 0; }
static uint32_t cr_u32(const uint8_t *b) { return b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24; }
static void cr_text(void)                       /* the saved crash in words: "CRASH 20ED5AA9", "RET 0200ABCD VEC 3 AT 0.21 S #2" */
{
    char *p;
    uint32_t up = set.cr[12] | (uint32_t)set.cr[13] << 8;
    if (!set.cr[15]) { rst_info[0] = 0; return; }
    p = str_cat(rst_info, "R"); hex8(p, cr_u32(set.cr + 4)); p += 8;
    p = str_cat(p, " B"); hex8(p, cr_u32(set.cr + 8)); p += 8;
    p = str_cat(p, " V"); p = fmt_u(p, set.cr[14], 0);
    p = str_cat(p, " T"); p = fmt_u(p, up / 100u, 0); *p++ = '.'; p = fmt_u(p, up / 10u % 10u, 0);   /* (T: seconds after power-on) */
    p = str_cat(p, " #"); fmt_u(p, set.cr[15], 0);
}
static void rst_read(void)
{
#if defined(KAWA_WASM)
    str_cat(rst_why, "-");
#else
    uint8_t r = fm1_boot.p3_rst;
    const char *t = r & 4u ? "Watchdog (too busy)" : r & 2u ? "Low voltage (power)" : r & 0x20u ? "1.2 V low (power)" : r & 0x10u ? "Long press" : 0;
    if (set.cr[15] && set.cr[14] == 0xFFu) memset(set.cr, 0, sizeof set.cr);   /* (1.2.8b: a "crash" kept with no report of its own was not one: gone) */
    if (fm1_crash_mark[0] == 0xC4A54ED0u && !(fm1_crash.magic == FM1_CRASH_MAGIC && fm1_crash.pc == fm1_crash_mark[1])) fm1_crash_mark[0] = 0;   /* (1.2.8b: the mark alone, without the
                                                 * crash's own report that the fault handler writes first, is what the RAM held at power-on on some FM-1s: no crash) */
    if (fm1_crash_mark[0] == 0xC4A54ED0u) {     /* a crash: its details kept in the settings (1.2.3b), the count of them too */
        int ok = 1;
        uint32_t pc = fm1_crash_mark[1], ret = ok ? fm1_crash.rets : 0u, br = ok ? fm1_crash.etm[0] : 0u, up = ok ? fm1_crash.uptime_ms / 10u : 0u, i;
        t = "Crash"; fm1_crash_mark[0] = 0;
        for (i = 0; i < 4u; i++) { set.cr[i] = (uint8_t)(pc >> (8u * i)); set.cr[4u + i] = (uint8_t)(ret >> (8u * i)); set.cr[8u + i] = (uint8_t)(br >> (8u * i)); }
        if (up > 65535u) up = 65535u;
        set.cr[12] = (uint8_t)up; set.cr[13] = (uint8_t)(up >> 8);
        set.cr[14] = ok ? (uint8_t)fm1_crash.vec : 0xFFu;
        if (set.cr[15] < 255u) set.cr[15]++;
        set_dirty = 1; set_ms = fm1_ms;
    }
    rst_bad = t && !(r & 0x10u);
    str_cat(rst_why, t ? t : r & 1u ? "Power off" : "Restart");
    if (t && t[0] == 'C') { rst_why[5] = ' '; hex8(rst_why + 6, cr_u32(set.cr)); }   /* CRASH: the address, to look up in the map */
#endif
    cr_text();
}
static uint8_t mm_st, mm_d1, mm_d2, mm_n, mm_rt, mm_rn;   /* the last channel message in, and the last system one but the clock (the MIDI page shows them) */
static uint8_t ml_state, ml_id;                 /* MIDI LEARN: 1 waits for a setting, 2 for a CC; the setting */
static uint32_t cc_count(void) { uint32_t k, n = 0; if (perf.cc_magic == CC_MAGIC) for (k = 0; k < 16u; k++) n += perf.cc_num[k] != 0xFFu; return n; }
static uint8_t first_run;                       /* no settings yet: the very first start (it asks CLASSIC or SHIFT, once) */
static uint8_t rs_secs = 1, rs_rec_on;          /* RESAMPLE: its length - 2 (s); a recording was started (its end selects it) */
static uint8_t win, win_cur, mc_pos;            /* the window, its row (FX LIVE), the target being edited (MACROS: 0..31) */
static const uint8_t LV_IT[6] = {G_LV_FLT, G_LV_PUMP, G_LV_STUT, G_LV_TAPE, G_LV_PRATE, G_LV_FRES};
static void perf_defaults(void)
{
    uint32_t k, i;
    memset(&perf, 0, sizeof perf);
    perf.magic = PF_MAGIC; perf.ar_rate = 3; perf.ar_oct = 0; perf.ar_gate = 5;
    for (k = 0; k < SQ_NLO; k++) {
        seqpat_t *q = &perf.pat[k];
        uint8_t gl[16];
        q->len = 16; q->rate = 3;
        if (k < 8u) sq_parse(SQ_DEF[k][1], q->note, q->fl, gl);
    }
    (void)i;
    perf.sum = perf_sum();
    mc_defaults();
}
static void perf_touch(void) { perf.sum = perf_sum(); perf_dirty = 1; perf_ms = fm1_ms; }
static void sqx_touch(void) { sq_mark_k(perf.cur); perf_touch(); }
static seqpat_t *sq_pat(void) { return sq_hd(perf.cur); }
static void dk_touch(void) { dk_mark(); perf_touch(); }
static dkpat_t *dk_pp(void) { return &dk.pat[dk.cur % DK_NPAT]; }
static uint32_t dk_len(void) { uint32_t l = dk_pp()->len; return l >= 1u && l <= DK_MAX ? l : 16u; }
static uint32_t sq_len(void) { uint32_t l = sq_pat()->len; return l >= 1u && l <= SQ_MAX ? l : 16u; }
static const char *dk_tname(uint32_t t)
{
    static const char *const N[NDK] = {"Kick", "Snare", "Clap", "Closed Hat", "Open Hat", "Tom", "Perc", "Cymbal"};
    static const char *const PERC[DK_NKIT] = {"Cowbell", "Rimshot", "Chord", "Conga"};
    return t % NDK == DK_PERC ? PERC[dk.kit % DK_NKIT] : N[t % NDK];
}
static const char *dk_kname(uint32_t k)
{
    static const char *const K[DK_NKIT] = {"808", "909", "Dub Techno", "Acoustic"};
    return K[k % DK_NKIT];
}
static const char *const SC_NAME[NSC] = {"Always", "1/2", "2/2", "1/4", "2/4", "3/4", "4/4", "Start", "Not Start", "If Before", "If After"};
#include "ksub_seq.c"
static uint8_t up_sum(const upatch_t *u)
{
    uint32_t i, s = 0x5A;
    for (i = 0; i < sizeof u->name; i++) s += (uint8_t)u->name[i];
    for (i = 0; i < NP_STORE; i++) s = (s * 3u + (uint8_t)u->p[i]) & 0xFFu;
    return (uint8_t)s;
}
static int up_valid(uint32_t k) { return k < NUSER && ustore[k].magic == UP_MAGIC && ustore[k].sum == up_sum(&ustore[k]); }
static void user_get(uint32_t k, int8_t *p)     /* a user slot, whole: sector 1, then its rest (or the defaults) */
{
    patch_defaults(p);
    memcpy(p, ustore[k].p, NP_STORE);
    if (uext.magic == UX_MAGIC && uext.sum == ux_sum()) memcpy(p + NP_STORE, uext.p[k], NP_MAX - NP_STORE);
    patch_sanitize(p);
}

/* the engines a patch plays: "CS + ANALOG", "FM x WAVE" (ring), "GROWL < FM" (B cross-modulates A) */
static char *eng_str(char *p, const int8_t *pp)
{
    int a = pp[A_LVL] || pp[X_MODE] == 1, b = pp[B_LVL] || pp[X_MODE];
    if (a) p = str_cat(p, L_ENG[(uint32_t)pp[A_ENG] % NENG]);
    if (a && b) p = str_cat(p, pp[X_MODE] == 1 ? " x " : pp[X_MODE] == 2 ? " < " : " + ");
    if (b) p = str_cat(p, L_ENG[(uint32_t)pp[B_ENG] % NENG]);
    if (!a && !b) p = str_cat(p, "Sub");
    return p;
}
static uint8_t dpop_id;                         /* the destination list on screen (for this parameter) */
static uint32_t dpop_ms;
static uint8_t pdirty;                          /* the sound changed since it was loaded or saved */
static uint8_t pend_on, pend_bank, pend_k;      /* a load waiting for SEL (the sound changed) */
static uint32_t pend_ms;

/* ---- undo: the patch before each change (turns of the same knob within 1.5 s are one change), 16 deep */
#define NUNDO 16u
static int8_t undo_p[NUNDO][NP_MAX];
static char undo_nm[NUNDO][14];
static uint32_t undo_w, undo_n, undo_ms, undo_id = 0xFFFFu;
static uint8_t booted;
static int8_t redo_p[NUNDO][NP_MAX];             /* what UNDO took back, for REDO (a new change clears it) */
static char redo_nm[NUNDO][14];
static uint32_t redo_n;
static uint8_t ur_on;                           /* SAVE held: OCT- UNDO, OCT+ REDO */
static void undo_keep(void)                     /* the sound now onto the undo ring */
{
    memcpy(undo_p[undo_w], patch, NP_MAX);
    memcpy(undo_nm[undo_w], pname, 14);
    undo_w = (undo_w + 1u) % NUNDO;
    if (undo_n < NUNDO) undo_n++;
}
static void undo_push(void)
{
    if (!booted) return;
    undo_keep();
    redo_n = 0;
}
static void undo_mark(uint32_t id)              /* a parameter is about to change */
{
    pdirty = 1;
    if (id != undo_id || fm1_ms - undo_ms > 1500u) undo_push();
    undo_id = id;
    undo_ms = fm1_ms;
}
static void undo(void)
{
    char t[16], *p;
    if (!undo_n) { toast("Nothing to undo"); return; }
    if (redo_n == NUNDO) {                      /* (full: the oldest goes) */
        uint32_t k;
        for (k = 1; k < NUNDO; k++) { memcpy(redo_p[k - 1u], redo_p[k], NP_MAX); memcpy(redo_nm[k - 1u], redo_nm[k], 14); }
        redo_n--;
    }
    memcpy(redo_p[redo_n], patch, NP_MAX);
    memcpy(redo_nm[redo_n], pname, 14);
    redo_n++;
    undo_w = (undo_w + NUNDO - 1u) % NUNDO;
    undo_n--;
    memcpy(patch, undo_p[undo_w], NP_MAX);
    memcpy(pname, undo_nm[undo_w], 14);
    undo_id = 0xFFFFu;
    prev_dirty = 1;
    p = str_cat(t, "Undo \xB7 ");
    p = fmt_u(p, undo_n, 0);
    str_cat(p, " left");
    toast(t);
}
static void redo(void)
{
    char t[16], *p;
    if (!redo_n) { toast("Nothing to redo"); return; }
    undo_keep();
    redo_n--;
    memcpy(patch, redo_p[redo_n], NP_MAX);
    memcpy(pname, redo_nm[redo_n], 14);
    undo_id = 0xFFFFu;
    prev_dirty = 1;
    pdirty = 1;
    p = str_cat(t, "Redo \xB7 ");
    p = fmt_u(p, redo_n, 0);
    str_cat(p, " left");
    toast(t);
}

/* ---- favorites: a bit for each preset (A, then the user's B) */
static uint32_t fav_i(uint32_t bank, uint32_t k) { return bank ? NFACTORY + k : k; }
static uint8_t *fav_b(uint32_t i) { return i < 96u ? &set.fav[i >> 3] : i < 128u ? &set.fav2[(i - 96u) >> 3] : &set.fav3[(i - 128u) >> 3 & 3u]; }   /* (the byte holding favourite i, 0 .. 159) */
static int fav_is(uint32_t bank, uint32_t k) { uint32_t i = fav_i(bank, k); return i < 160u && (*fav_b(i) >> (i & 7u) & 1u); }
static int fav_any(void) { uint32_t i; for (i = 0; i < 160u; i += 8u) if (*fav_b(i)) return 1; return 0; }

/* ---- compare: SEL held plays the saved sound, released the edited one comes back */
static int8_t cmp_buf[NP_MAX];
static uint8_t cmp_on;

/* ---- the value being turned, big, for a second (before -> after) */
static uint8_t vpop_id;
static uint32_t vpop_ms;
static char vpop_before[32];
static uint8_t pre_old, pre_idx_new, font_old;           /* (1.1.03's new preset order: a save to convert; the start sound already found by name) */
static struct { uint8_t b, used, fired; uint32_t at, next; } hb = {0xFF, 0, 0, 0, 0};   /* the button held */
/* SHIFT mode (SYSTEM > UI MODE, asked at each start): a page's first screen is 12 settings in three columns of four,
 * one row a knob: the knobs alone move the left column (the base), OCT- held the middle one, OCT+ held the right one
 * (OCT tapped: the octave). The page's button (or SEL) then goes through its other views, and back. CLASSIC: the views
 * only, OCT is the octave. ini: the cell's initials (0: the engine's) */
typedef struct { const char *title, *head[3]; uint8_t id[3][4]; const char *ini[3][4]; } col3_t;
static const col3_t COL3[NPAGE] = {
    [PG_PLAY] = {"Play \xB7 Live", {"Live", "Mix", "Tone"},
                 {{F_CUT, I_L1RATE, L1_DEP, F_RES}, {S_LVL, DR_AMT, DL_MIX, MS_VOL}, {A_P1, B_P1, X_AMT, F_ENV}},
                 {{"Cutoff", "Rate", "Depth", "Reso"}, {"Sub", "Sat", "Delay", "Vol"}, {"A1", "B1", "XMix", "Env"}}},
    [PG_BASS] = {"Edit \xB7 Oscillators", {"Mix", "Osc A", "Osc B"},
                 {{A_LVL, B_LVL, I_ABMIX, X_AMT}, {A_ENG, A_P1, A_P2, A_P3}, {B_ENG, B_P1, B_P2, B_P3}},
                 {{"A", "B", "A/B", "XMix"}, {"Engine", 0, 0, 0}, {"Engine", 0, 0, 0}}},   /* (the engine on top, K1) */
    [PG_ENV] = {"Envelopes", {"Amp", "Filter", "Mod"},
                {{AE_A, AE_D, AE_S, AE_R}, {FE_A, FE_D, FE_S, FE_R}, {ME_A, ME_D, ME_AMT, ME_DST}},
                {{"A", "D", "S", "R"}, {"A", "D", "S", "R"}, {"A", "D", "Amt", "Dest"}}},
    [PG_FILT] = {"Filter", {"Filter", "Keys", "Sub"},
                 {{F_CUT, F_RES, F_DRV, F_ENV}, {F_TYPE, F_KEY, F_VEL, S_ROUTE}, {S_WAVE, S_OCT, S_LOCK, N_LVL}},
                 {{"Cutoff", "Reso", "Drive", "Env"}, {"Type", "Key", "Vel", "Route"}, {"Wave", "Oct", "Lock", "Noise"}}},
    [PG_LFO] = {"LFO \xB7 Live", {"Wobble", "LFO 1", "LFO 2"},
                {{I_L1RATE, L1_DEP, L1_DST, G_GRID}, {L1_SHP, L1_PH, L1_SMO, L1_TRIG}, {L2_SHP, I_L2RATE, L2_DEP, L2_DST}},
                {{"Rate", "Depth", "Dest", "Grid"}, {"Shape", "Phase", "Smooth", "Retrig"}, {"Shape", "Rate", "Depth", "Dest"}}},
    [PG_FX] = {"FX Rack", {"Drive", "Dynamics", "Space"},   /* (what changes a bass most on the knobs alone) */
               {{DR_AMT, OT_AMT, DR_MIX, DR_TYPE}, {CP_AMT, CP_PUMP, MB_MONO, MS_VOL}, {DL_MIX, DL_TIME, DL_FB, RV_MIX}},
               {{"Sat", "OTT", "Mix", "Type"}, {"Comp", "Pump", "Mono", "Vol"}, {"Delay", "Time", "Fdbk", "Reverb"}}},
};
static const uint8_t C3_TAB[6] = {PG_PLAY, PG_FX, PG_FILT, PG_ENV, PG_LFO, PG_BASS};   /* SHIFT's tabs, in the order of its top bar: ALGO goes along it */
static uint8_t c3_cur;
static int filt_zone(void);
#define FILT_N 1u                               /* (1.2.0b) the PG_FILT page: the filter's view(s), SEL's, then SEQ's */
#define SEQ_N ((uint32_t)(PAGE_V0[PG_FILT + 1] - PAGE_V0[PG_FILT]) - FILT_N)
static uint8_t ask_on, ask_sel;                 /* the start's question: CLASSIC or SHIFT */
static uint32_t ask_ms;
#define C3_ON (set.ui && COL3[page].title && !(page == PG_FILT && vcur[PG_FILT] >= FILT_N))   /* (SHIFT: always the 3 columns on these pages; SEQ, SAVE, ARP and GLO are as in CLASSIC) */
static uint32_t c3_col(void) { return hb.b == BTN_OCT_DOWN ? 1u : hb.b == BTN_OCT_UP ? 2u : 0u; }
static uint32_t hold_time(uint32_t b);
#define PRE_BROWSING (page == PG_PRE && vcur[PG_PRE] < 2u)   /* (SAVE held there: a favorite) */
static const char *hold_label(uint32_t b);
/* K1..K4 turn the group of four SELECT is in (SHIFT: a view's first four). The rows that erase or record ask first: a turn, a stop, a turn again (never one brushed knob) */
static int row_ask(uint32_t id) { return id == G_CLEAR || id == G_NEWSONG || id == G_SQ_COPY || id == G_RS_GO; }
static uint32_t vrow(const view_t *v, uint32_t i)   /* the row knob i is on */
{
    if (v->lay == LY_PRESET || v->lay == LY_SAVE) return I_NONE;
    if (v == view() && !win && !C3_ON) i += cursor[vidx()] & ~3u;
    return i >= v->n ? I_NONE : v->it[i];
}
static uint32_t vknob(const view_t *v, uint32_t i) { uint32_t id = vrow(v, i); return id == I_NONE || row_ask(id) ? I_NONE : id; }   /* ... the setting it turns (none: a row that asks first) */
#include "ksub_help.c"
static uint32_t ui_rng = 0x2545F491u;
static void ui_stir(void) { ui_rng = (ui_rng + fm1_ms) * 1664525u | 1u; }   /* (a press: its moment goes in, so the RANDOMs differ after each power-on; never 0) */
static uint32_t ui_rnd(void) { ui_rng ^= ui_rng << 13; ui_rng ^= ui_rng >> 17; ui_rng ^= ui_rng << 5; return ui_rng; }

/* a macro's name: what its first target moves (MACROS sets them) */
static const char *dst_name(uint32_t d);
static const char *mc_name(uint32_t k)
{
    static char t[4][14];
    uint32_t j;
    k &= 3u;
    if (perf.mc_magic == MC_MAGIC && !memcmp(perf.mc_dst + k * 4u, MC_D + k * 4u, 4) && !memcmp(perf.mc_amt + k * 4u, MC_A + k * 4u, 4)) return MC_NM[k];
    if (perf.mc_magic == MC_MAGIC) for (j = 0; j < 7u; j++) if (!memcmp(perf.mc_dst + k * 4u, MCS_D[j], 4)) return MCS_N[j];   /* (1.2.14b: the sets the sounds use, by their targets) */
    for (j = 0; j < 4u; j++) {
        uint32_t q = k * 4u + j;
        if (perf.mc_magic == MC_MAGIC && perf.mc_dst[q] && perf.mc_amt[q] && perf.mc_dst[q] < ND) {
            const char *n = dst_name(perf.mc_dst[q]);
            uint32_t i;
            for (i = 0; i < 13u && n[i]; i++) t[k][i] = n[i];
            t[k][i] = 0;
            return t[k];
        }
    }
    t[k][0] = 'M'; t[k][1] = (char)('1' + k); t[k][2] = 0;
    return t[k];
}

/* TAGS (the PRESETS views, K4): what a sound is, read from its settings: SUB REESE GROWL WOBBLE PLUCK 808 DRONE */
enum { TG_SUB, TG_REESE, TG_GROWL, TG_WOBBLE, TG_PLUCK, TG_808, TG_DRONE, TG_SYNTH, NTAG };   /* (SYNTH: 1.2.1b, the style SYNTH) */
static const char *const L_TAG[NTAG + 1] = {"All", "Sub", "Reese", "Growl", "Wobble", "Pluck", "808", "Drone", "Synth"};
static uint8_t pre_tag, tag_c[NFACTORY + NUSER], tag_ok;
static uint32_t tag_of(const int8_t *p)
{
    uint32_t t = 0, k;
    int ga = p[A_LVL] > 0, gb = p[B_LVL] > 0;
    for (k = 0; k < 2u; k++) {
        int32_t e = p[k ? B_ENG : A_ENG];
        if (!(k ? gb : ga)) continue;
        if (e == E_CS && p[k ? B_P2 : A_P2] >= 40) t |= 1u << TG_REESE;   /* (CS, two channels well apart: the reese's beating) */
        if (e == E_FM || e == E_GROWL || e == E_PHASE || p[k ? B_P4 : A_P4] >= 40) t |= 1u << TG_GROWL;   /* (FM, PHASE, or folded hard) */
    }
    if (p[F_TYPE] == FT_VOWEL) t |= 1u << TG_GROWL;
    if (p[S_LVL] >= 70 || (p[F_CUT] <= 45 && !ga && !gb)) t |= 1u << TG_SUB;
    if ((p[L1_DEP] >= 16 || p[L1_DEP] <= -16) && p[L1_DST]) t |= 1u << TG_WOBBLE;
    if (p[AE_S] < 40 && p[AE_D] < 75) t |= 1u << TG_PLUCK;
    if ((p[SM_SEL] == 1 && p[SM_LVL]) || (p[S_LVL] >= 60 && p[AE_S] < 40 && p[AE_D] >= 70)) t |= 1u << TG_808;
    if ((p[AE_S] >= 100 && p[AE_R] >= 70) || p[AE_A] >= 40) t |= 1u << TG_DRONE;
    if (p[P_STYLE] == ST_SYNTH) t = (t & ((1u << TG_PLUCK) | (1u << TG_DRONE))) | 1u << TG_SYNTH;   /* (a synth: not a sub, a reese, a growl...) */
    return t;
}
static void tags_make(void)
{
    int8_t pp[NP_MAX];
    char nb[14];
    uint32_t k;
    for (k = 0; k < NFACTORY; k++) { preset_factory(k, pp, nb); tag_c[k] = (uint8_t)tag_of(pp); }
    for (k = 0; k < NUSER; k++) { if (up_valid(k)) { user_get(k, pp); tag_c[NFACTORY + k] = (uint8_t)tag_of(pp); } else tag_c[NFACTORY + k] = 0; }
    tag_ok = 1;
}
static int pre_match(uint32_t bank, uint32_t k)
{
    if (bank && !up_valid(k)) return !pre_tag;
    if (!pre_tag) return 1;
    if (!tag_ok) tags_make();
    return (tag_c[bank ? NFACTORY + k : k] >> (pre_tag - 1u)) & 1u;
}
static uint32_t pre_count(uint32_t bank) { uint32_t k, n = 0, m = bank ? NUSER : NFACTORY; for (k = 0; k < m; k++) n += (uint32_t)pre_match(bank, k); return n; }

/* MORPH's state (the module is after save_user): a load lets go of the morph */
/* ---- MUTATE (the BASS view, 1.2.0b): from 0 up, a new sound drawn near this one, reached by turning; back to 0: the sound
 * as it was; up again: another. LOCK keeps the engines, the filter or both. Ranges a bass keeps working in; a list setting
 * (an engine, the filter's type, the wobble's length) changes past the middle. */
static const struct { uint8_t id, grp; int8_t lo, hi; } MU[] = {
    {A_ENG, 1, 0, 0}, {B_ENG, 1, 0, 0}, {X_MODE, 1, 0, 3}, {A_P1, 1, 0, 127}, {A_P2, 1, 0, 110}, {A_P3, 1, 0, 100}, {A_P4, 1, 0, 70},
    {B_P1, 1, 0, 127}, {B_P2, 1, 0, 110}, {B_P3, 1, 0, 100}, {B_P4, 1, 0, 70}, {X_AMT, 1, 0, 90},
    {F_TYPE, 2, 0, 0}, {F_CUT, 2, 24, 112}, {F_RES, 2, 0, 100}, {F_DRV, 2, 0, 100}, {F_ENV, 2, -16, 56}, {FE_D, 2, 20, 90},
    {L1_DIV, 0, 6, 13}, {L1_SHP, 0, 0, 7}, {DR_AMT, 0, 10, 100}, {N_LVL, 0, 0, 24}};
#define NMU (sizeof MU / sizeof MU[0])
static int8_t mu_base[NMU], mu_tgt[NMU];
static uint8_t mu_amt, mu_lock, wob_rcp;
static void mu_draw(void)
{
    static const uint8_t FT[6] = {FT_LP24, FT_LP12, FT_BP, FT_VOWEL, FT_COMB, FT_DIODE};
    uint32_t i;
    for (i = 0; i < NMU; i++) {
        uint32_t id = MU[i].id, r = ui_rnd();
        int32_t b = mu_base[i] = patch[id], t;
        if ((MU[i].grp & mu_lock) || (id == B_ENG && !patch[B_LVL]) || (id == DR_AMT && !patch[DR_ON])) { mu_tgt[i] = (int8_t)b; continue; }
        if (id == A_ENG || id == B_ENG) t = ENG_ORDER[r % NENGO];
        else if (id == F_TYPE) t = FT[r % 6u];
        else {                                  /* (halfway between here and anywhere in its range: near, not lost) */
            t = MU[i].lo + (int32_t)(r % (uint32_t)(MU[i].hi - MU[i].lo + 1));
            if (PD[id].fmt != FM_LIST && id != L1_DIV) t = (t + b) / 2;
        }
        mu_tgt[i] = (int8_t)t;
    }
}
static void mu_apply(void)
{
    uint32_t i;
    for (i = 0; i < NMU; i++) {
        int32_t b = mu_base[i], t = mu_tgt[i], id = MU[i].id;
        int32_t v = PD[id].fmt == FM_LIST || id == L1_DIV ? (mu_amt >= 64u ? t : b) : b + (t - b) * (int32_t)mu_amt / 127;
        patch[id] = (int8_t)clampi(v, PD[id].lo, PD[id].hi);
    }
    prev_dirty = 1;
}
/* ---- the WOBBLE RECIPES (the LFO 1 view): LFO 1 and one matrix slot set for a known wobble */
static void wob_recipe(uint32_t r)
{
    static const int8_t R[4][10] = {             /* SHAPE DIV DEPTH DEST  FILTER RES  matrix: DEST AMT  DRIVE ON  FDRIVE */
        {0, 9, 55, D_CUT, FT_VOWEL, 70, D_RES, 20, 0, 30},     /* YOY: a vowel opening and closing, an eighth */
        {6, 6, 60, D_CUT, FT_LP24, 60, D_DRV, 30, 1, 40},      /* WUB: the classic, a quarter */
        {7, 11, 45, D_AP2, FT_LP12, 50, D_CUT, 35, 1, 50},     /* NEURO: stepped sixteenths on the shape, the filter after */
        {1, 7, 63, D_CUT, FT_VOWEL, 90, D_RES, 30, 0, 20}};    /* TALK: a slow vowel that speaks */
    const int8_t *q;
    uint32_t k, slot = 3u;
    if (!r || r > 4u) return;
    q = R[r - 1u];
    undo_push(); undo_id = 0xFFFFu;
    patch[L1_SHP] = q[0]; patch[L1_SYNC] = 1; patch[L1_DIV] = q[1]; patch[L1_DEP] = q[2]; patch[L1_DST] = q[3]; patch[L1_TRIG] = 1;
    patch[F_TYPE] = q[4]; patch[F_RES] = q[5]; patch[F_DRV] = q[9];
    if (patch[F_CUT] > 70) patch[F_CUT] = 45;   /* (a wobble needs room to open) */
    for (k = 0; k < 4u; k++) {                  /* (the first free matrix slot, or the one LFO 1 already drives) */
        uint32_t s = M1_SRC + k * 3u;
        if (!patch[s] || patch[s] == SR_LFO1) { slot = k; break; }
    }
    patch[M1_SRC + slot * 3u] = SR_LFO1; patch[M1_DST + slot * 3u] = q[6]; patch[M1_AMT + slot * 3u] = q[7];
    if (q[8] && !patch[DR_ON]) { patch[DR_ON] = 1; patch[DR_AMT] = 35; patch[DR_MIX] = 110; }
    prev_dirty = 1;
}
enum { MX_OFF, MX_XY, MX_AB };
static uint8_t mx_ready, mx_mode, ab_run;
static void load_preset(uint32_t bank, uint32_t k)
{
    int8_t p[NP_MAX];
    uint32_t i;
    if (bank && !up_valid(k)) { toast("Empty slot"); return; }
    undo_push();                                /* (a load can be undone too) */
    undo_id = 0xFFFFu;
    if (bank) {
        user_get(k, p);
        for (i = 0; i < 13u; i++) pname[i] = ustore[k].name[i];
        pname[13] = 0;
    } else
        preset_factory(k, p, pname);
    memcpy(patch, p, NP_MAX);
    mc_of_preset(bank, k, p);                   /* (1.2.14b: its MACROS 1 and 2) */
    if (!fx_flush) fx_flush = 1;                /* (the last sound's echoes and reverb do not play on under this one) */
    set.bank = (uint8_t)bank;
    set.idx = (uint8_t)k;
    set_dirty = 1;
    set_ms = fm1_ms;
    prev_dirty = 1;
    pdirty = 0;
    pend_on = 0;
    mx_ready = 0; mx_mode = MX_OFF; ab_run = 0;
    mu_amt = 0; wob_rcp = 0;
}
static void save_user(uint32_t k)
{
    upatch_t *u = &ustore[k];
    uint32_t i;
    u->magic = UP_MAGIC;
    for (i = 0; i < 14u; i++) u->name[i] = i < 13u ? pname[i] : 0;
    memcpy(u->p, patch, NP_STORE);
    u->sum = up_sum(u);
    if (uext.magic != UX_MAGIC || uext.sum != ux_sum()) {   /* (none yet: every slot's rest at its default) */
        uint32_t jj, ii;
        for (jj = 0; jj < NUSER; jj++) for (ii = 0; ii < NP_MAX - NP_STORE; ii++) uext.p[jj][ii] = NP_STORE + ii < NP ? PD[NP_STORE + ii].def : 0;
        uext.magic = UX_MAGIC;
    }
    memcpy(uext.p[k], patch + NP_STORE, NP_MAX - NP_STORE);
    uext.sum = ux_sum();
    mc_to_slot(k);                              /* (1.2.14b: and its MACROS 1 and 2) */
    tag_ok = 0;
    if (store_save() || perf_save()) { toast("Save failed"); return; }
    pdirty = 0;
    set.bank = 1;
    set.idx = (uint8_t)k;
    set_dirty = 1;
    toast("Saved");
}

/* ---- MORPH (SEL windows 3 and 4): X/Y between four sounds at the corners, A/B between two. The main loop writes
 * the blend into the patch (not the audio): a setting the same in every sound is left alone (an edit stays), a list
 * (an engine, a type, a destination) takes the nearest sound's. A sound: 0 the one playing when MORPH opened, then
 * the factory presets, then the user slots. MORPH X, Y, A/B are destinations too (an LFO walks the sound). */
#define MX_MAGIC 0x5Au                          /* (0x59 also marks the item ids renumbered in 0.10: older CC maps to globals go) */
#define MX_VAR 4u                               /* 0 .. 3: the sound playing, as it is / cutoff 1/4 res 3/4 / wobble full 1/8 / full 1/16 */
#define MX_NCODE (MX_VAR + NFACTORY + NUSER)
typedef char mx_codes_fit[MX_NCODE <= 255u ? 1 : -1];
static int8_t mx_snap[4][NP_MAX], ab_snap[2][NP_MAX], mx_now[NP_MAX];
static char mx_now_nm[14];
static uint8_t mx_x, mx_y = 127, ab_amt, mx_corner, mx_skip[(NP + 7u) / 8u], mx_last[3], mx_ex, mx_ey = 127, mx_ea;
static uint8_t ab_from, ab_to;
static uint32_t ab_t0, ab_dur;
static const char *const L_PARTS[6] = {"All", "Osc", "Filter", "Env", "Mod", "FX"};
static const char *const L_ABT[7] = {"Off", "1 Beat", "1 Bar", "2 Bars", "4 Bars", "8 Bars", "16 Bars"};
static const uint8_t ABT_BEATS[7] = {0, 1, 4, 8, 16, 32, 64};
static void mx_defaults(void)
{
    perf.mx_magic = MX_MAGIC;
    perf.mx_pre[0] = 0;                         /* the same sound at the four corners: as it is, darker and sharper, wobbling 1/8, 1/16 */
    perf.mx_pre[1] = 1;
    perf.mx_pre[2] = 2;
    perf.mx_pre[3] = 3;
    perf.ab_pre = 2;
    perf.ab_parts = 0;
    perf.ab_time = 3;
}
static int mx_code_ok(uint32_t c) { return c < MX_NCODE && (c < MX_VAR + NFACTORY || up_valid(c - MX_VAR - NFACTORY)); }
static uint32_t mx_code_step(uint32_t c, int32_t d)
{
    int32_t s = d > 0 ? 1 : -1, n = d > 0 ? d : -d;
    while (n--) {
        int32_t k = (int32_t)c;
        do k += s; while (k >= 0 && k < (int32_t)MX_NCODE && !mx_code_ok((uint32_t)k));
        if (k < 0 || k >= (int32_t)MX_NCODE) break;
        c = (uint32_t)k;
    }
    return c;
}
static const char *mx_name(uint32_t c)
{
    static const char *const VN[MX_VAR] = {"", "Now \xB7 CUT 1/4", "Now \xB7 WOB 1/8", "Now \xB7 WOB 1/16"};
    if (!c || !mx_code_ok(c)) return mx_now_nm;
    if (c < MX_VAR) return VN[c];
    if (c < MX_VAR + NFACTORY) return FACTORY[c - MX_VAR].name;
    return ustore[c - MX_VAR - NFACTORY].name;
}
static int mx_isdst(int32_t d);
static void mx_sound(uint32_t c, int8_t *p)
{
    char nm[14];
    if (c < MX_VAR || !mx_code_ok(c)) {         /* the sound playing, and its three variations */
        memcpy(p, mx_now, NP_MAX);
        if (c == 1u) { p[F_CUT] = 32; p[F_RES] = 95; }
        else if (c == 2u || c == 3u) {
            p[L1_SYNC] = 1; p[L1_DIV] = c == 2u ? 9 : 11; p[L1_DEP] = 63;
            if (!p[L1_DST] || IS_PITCH(p[L1_DST]) || mx_isdst(p[L1_DST])) p[L1_DST] = D_CUT;
        }
    } else if (c < MX_VAR + NFACTORY) preset_factory(c - MX_VAR, p, nm);
    else user_get(c - MX_VAR - NFACTORY, p);
}
static int mx_isdst(int32_t d) { return d == D_MORPHX || d == D_MORPHY || d == D_MORPH; }
static void mx_skipset(uint32_t a, uint32_t n) { for (; n; n--, a++) mx_skip[a >> 3] |= (uint8_t)(1u << (a & 7u)); }
static void mx_skipfrom(const int8_t *p)        /* what drives the morph is not morphed (its LFO, matrix slot...) */
{
    uint32_t k;
    for (k = 0; k < 2u; k++) if (mx_isdst(p[L1_DST + k * LFO_2])) mx_skipset(L1_SHP + k * LFO_2, LFO_2);
    for (k = 0; k < 4u; k++) if (mx_isdst(p[M1_DST + k * 3u])) mx_skipset(M1_SRC + k * 3u, 3);
    if (mx_isdst(p[ST_DST])) mx_skipset(ST_ON, ST_SMO - ST_ON + 1u);
    if (mx_isdst(p[ME_DST])) mx_skipset(ME_A, 4);
}
static void mx_reskip(void)
{
    uint32_t k;
    memset(mx_skip, 0, sizeof mx_skip);
    mx_skipset(P_STYLE, 1);
    mx_skipfrom(patch);
    for (k = 0; k < 4u; k++) mx_skipfrom(mx_snap[k]);
    mx_skipfrom(ab_snap[1]);
    mx_last[2] = MX_OFF;                        /* (worked out again) */
}
static void mx_load(void)                       /* the sound now becomes "NOW", the others are read */
{
    uint32_t k;
    if (perf.mx_magic != MX_MAGIC) mx_defaults();
    memcpy(mx_now, patch, NP_MAX);
    memcpy(mx_now_nm, pname, 14);
    for (k = 0; k < 4u; k++) mx_sound(perf.mx_pre[k], mx_snap[k]);
    memcpy(ab_snap[0], mx_now, NP_MAX);
    mx_sound(perf.ab_pre, ab_snap[1]);
    mx_ready = 1;
    mx_reskip();
}
static void mx_open(void)                       /* a MORPH window opens: a fresh "NOW" unless a morph is going on */
{
    if (mx_mode == MX_OFF) mx_ready = 0;
    if (!mx_ready) mx_load();
}
static uint32_t mx_part(uint32_t i)             /* A/B's PARTS: 1 OSC, 2 FILTER, 3 ENV, 4 MOD, 5 FX (6: ALL only) */
{
    if (i <= X_RESET || (i >= SM_SEL && i <= SM_SPEED) || (i >= SM_START && i <= SM_DIR)) return 1;
    if (i >= F_TYPE && i <= F_VEL) return 2;
    if (i >= AE_A && i <= ME_DST) return 3;
    if ((i >= L1_SHP && i <= M4_AMT) || (i >= ST_ON && i <= ST_SMO)) return 4;
    if (i >= V_MODE && i <= P_STYLE) return 6;
    return 5;
}
static int mx_moves(uint32_t i, int8_t (*s)[NP_MAX], uint32_t n, uint32_t parts)
{
    uint32_t k;
    if (mx_skip[i >> 3] & (1u << (i & 7u))) return 0;
    if (parts && mx_part(i) != parts) return 0;
    for (k = 1; k < n; k++) if (s[k][i] != s[0][i]) return 1;
    return 0;
}
static void mx_blend(int8_t (*s)[NP_MAX], const int32_t *w, uint32_t n, uint32_t parts)
{
    uint32_t i, k, big = 0, osc = 0;
    int32_t tot = 0;
    for (k = 0; k < n; k++) { tot += w[k]; if (w[k] > w[big]) big = k; }
    if (tot <= 0) return;
    for (i = 0; i < NP; i++) {
        int32_t v, a = 0;
        uint8_t f = PD[i].fmt;
        if (!mx_moves(i, s, n, parts)) continue;
        if (f == FM_LIST || f == FM_DEST || f == FM_DIV) v = s[big][i];
        else {
            for (k = 0; k < n; k++) a += w[k] * s[k][i];
            v = (a + (a < 0 ? -tot / 2 : tot / 2)) / tot;
        }
        if (patch[i] != v) { patch[i] = (int8_t)v; if (i <= N_LVL || i == S_WAVE || i == S_OCT) osc = 1; }
    }
    if (osc) prev_dirty = 1;
}
static void ab_go(void)                         /* PLAY in A/B: across, on the tempo */
{
    uint32_t b = ABT_BEATS[perf.ab_time % 7u];
    if (!b) { toast("K4: Set a time"); return; }
    mx_open();
    undo_mark(0xFFF1u);
    ab_from = ab_amt;
    ab_to = ab_amt < 64u ? 127u : 0u;
    ab_dur = b * 600000u / (ks_bpm10 ? ks_bpm10 : 1400u);
    ab_t0 = fm1_ms;
    ab_run = 1;
    mx_mode = MX_AB;
}
static void mx_tick(void)
{
    int32_t gx = gmod[D_MORPHX] >> 8, gy = gmod[D_MORPHY] >> 8, ga = gmod[D_MORPH] >> 8, w[4], x, y, a;
    if (ab_run) {
        uint32_t t = fm1_ms - ab_t0;
        if (t >= ab_dur) { t = ab_dur; ab_run = 0; }
        ab_amt = (uint8_t)((int32_t)ab_from + ((int32_t)ab_to - (int32_t)ab_from) * (int32_t)t / (int32_t)(ab_dur ? ab_dur : 1u));
    }
    if (ga && mx_mode != MX_AB) mx_mode = MX_AB;
    else if ((gx || gy) && mx_mode != MX_XY && !ab_run) mx_mode = MX_XY;
    if (mx_mode == MX_OFF) return;
    if (!mx_ready) mx_load();
    if (mx_mode == MX_XY) {
        x = clampi(mx_x + gx, 0, 127);
        y = clampi(mx_y + gy, 0, 127);
        if (mx_last[2] == MX_XY && x == mx_last[0] && y == mx_last[1]) return;
        w[0] = (127 - x) * y; w[1] = x * y; w[2] = (127 - x) * (127 - y); w[3] = x * (127 - y);
        mx_blend(mx_snap, w, 4, 0);
        mx_ex = (uint8_t)x; mx_ey = (uint8_t)y;
        mx_last[0] = (uint8_t)x; mx_last[1] = (uint8_t)y; mx_last[2] = MX_XY;
    } else {
        a = clampi(ab_amt + ga, 0, 127);
        if (mx_last[2] == MX_AB && a == mx_last[0]) return;
        w[0] = 127 - a; w[1] = a;
        mx_blend(ab_snap, w, 2, perf.ab_parts % 6u);
        mx_ea = (uint8_t)a;
        mx_last[0] = (uint8_t)a; mx_last[2] = MX_AB;
    }
}
static void mx_knob(uint32_t k, int32_t d)      /* K1..K4 in a MORPH window */
{
    if (win == 4u || win == 7u) {
        if (k == 0u || k == 1u) {
            mx_open();
            undo_mark(0xFFF0u);
            if (k == 0u) mx_x = (uint8_t)clampi(mx_x + d, 0, 127);
            else mx_y = (uint8_t)clampi(mx_y + d, 0, 127);
            mx_mode = MX_XY;
        } else if (k == 2u) mx_corner = (uint8_t)clampi(mx_corner + d, 0, 3);
        else {
            uint32_t c = mx_corner & 3u;
            perf.mx_pre[c] = (uint8_t)mx_code_step(perf.mx_pre[c], d);
            perf_touch();
            mx_sound(perf.mx_pre[c], mx_snap[c]);
            mx_reskip();
        }
        return;
    }
    if (k == 0u) {
        mx_open();
        undo_mark(0xFFF1u);
        ab_run = 0;
        ab_amt = (uint8_t)clampi(ab_amt + d, 0, 127);
        mx_mode = MX_AB;
    } else if (k == 1u) {
        perf.ab_pre = (uint8_t)mx_code_step(perf.ab_pre, d);
        perf_touch();
        mx_sound(perf.ab_pre, ab_snap[1]);
        mx_reskip();
    } else if (k == 2u) { perf.ab_parts = (uint8_t)clampi(perf.ab_parts + d, 0, 5); perf_touch(); mx_last[2] = MX_OFF; }
    else { perf.ab_time = (uint8_t)clampi(perf.ab_time + d, 0, 6); perf_touch(); }
}

/* ---- FX PADS (FX held, window 6): the 27 keys play effects, not notes. WHITE keys: the wobble (LFO 1) at once: its rate
 * 1 bar, 1/2, then 4 8 16 24 32 48 a bar; its depth OFF LOW MID FULL; its shape SINE TRI SQR S&H. BLACK keys: effects
 * for as long as the key is down: reverse, two stutters, pitch dive, tape stop, DJ filter low / high, pump, saturation, phaser, crush. */
enum { PB_REV, PB_ST2, PB_ST3, PB_DIVE, PB_TAPE, PB_DJLP, PB_DJHP, PB_PUMP, PB_SAT, PB_FRZ, PB_CRUSH, NPB };   /* (1.0.48: FREEZE where PHASER was) */
static const char *const PB_NAME[NPB] = {"Reverse", "Stutter 1/8", "Stutter 1/16", "Pitch Dive", "Tape Stop", "DJ Filter Low",
                                         "DJ Filter High", "Pump", "Saturate", "Freeze", "Bit Crush"};
static const char *const PB_SHORT[NPB] = {"Reverse", "St 1/8", "St 1/16", "Dive", "Tape", "DJ Low", "DJ High", "Pump", "Sat", "Freeze", "Crush"};
static const char *const PW_NAME[16] = {"1 Bar", "1/2", "4", "8", "16", "24", "32", "48", "Off", "Low", "Mid", "Full", "Sine", "Tri", "Sqr", "S&H"};
static const uint8_t PW_DIV[8] = {2, 3, 6, 9, 11, 12, 13, 14};      /* DIV: 1 bar, 1/2, 1/4, 1/8, 1/16, 1/16T, 1/32, 1/32T */
static const uint8_t PW_DEP[4] = {0, 16, 40, 63}, PW_SHP[4] = {0, 1, 4, 5};
static const uint8_t PK_WHITE[16] = {0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26};
#define PK_IS_WHITE(k) ((0x5ad5ad5u >> (k)) & 1u)
static const uint8_t PK_BLACK[NPB] = {1, 3, 5, 8, 10, 13, 15, 17, 20, 22, 25};
static uint16_t pad_mask, pad_ov;               /* the black pads down; those that changed the patch (to put back) */
static int8_t pad_sv[2][3];
static uint32_t pad_hot;                        /* the keys down now (the screen) */
static void pad_apply(void)
{
    static const uint8_t F[2][3] = {{DR_ON, DR_AMT, DR_MIX}, {CR_ON, CR_BITS, CR_MIX}}, EP[2] = {PB_SAT, PB_CRUSH};
    static const int8_t V[2][3] = {{1, 110, 127}, {1, 24, 127}};
    uint32_t m = pad_mask, k, j;
    int32_t st = 0;
    for (k = 1; k < 3u; k++) if (m >> (PB_REV + k) & 1u) st = (int32_t)k + 1;   /* (1.2.0b: 1/8 and 1/16; REVERSE and PITCH DIVE at the ends) */
    lfx_rev = (uint8_t)(m >> PB_REV & 1u);
    lfx_dive = (uint8_t)(m >> PB_DIVE & 1u);
    lfx_stut = (uint8_t)st;
    lfx_tape = m >> PB_TAPE & 1u ? 100u : 0u;
    lfx_flt = m >> PB_DJLP & 1u ? -55 : m >> PB_DJHP & 1u ? 55 : 0;
    lfx_pump = m >> PB_PUMP & 1u ? 100u : 0u;
    lfx_frz = (uint8_t)(m >> PB_FRZ & 1u);      /* FREEZE: the delay's last cycle held (it needs the delay on) */
    for (k = 0; k < 2u; k++) {                  /* the effects with a patch of their own: set while down, put back after */
        uint32_t on = m >> EP[k] & 1u, was = pad_ov >> k & 1u;
        if (on && !was) { for (j = 0; j < 3u; j++) { pad_sv[k][j] = patch[F[k][j]]; patch[F[k][j]] = V[k][j]; } pad_ov |= (uint16_t)(1u << k); }
        else if (!on && was) { for (j = 0; j < 3u; j++) patch[F[k][j]] = pad_sv[k][j]; pad_ov &= (uint16_t)~(1u << k); }
    }
}
static uint8_t pad_latch;                       /* (1.2.15b) LATCH: a black pad stays on when let go, off at its next press */
static void pad_key(uint32_t k, int down)
{
    uint32_t i;
    if (down) pad_hot |= 1u << k; else pad_hot &= ~(1u << k);
    for (i = 0; i < NPB; i++)
        if (PK_BLACK[i] == k) {
            if (down && i == PB_FRZ && !patch[DL_ON]) toast("Freeze: turn the delay on");
            if (pad_latch) { if (!down) return; pad_mask ^= (uint16_t)(1u << i); }   /* (LATCH: a press toggles it) */
            else if (down) pad_mask |= (uint16_t)(1u << i); else pad_mask &= (uint16_t)~(1u << i);
            pad_apply();
            return;
        }
    if (!down) return;
    for (i = 0; i < 16u; i++)
        if (PK_WHITE[i] == k) {
            undo_mark(0xFFF2u);
            if (i < 8u) { patch[L1_SYNC] = 1; patch[L1_DIV] = (int8_t)PW_DIV[i]; }
            else if (i < 12u) patch[L1_DEP] = (int8_t)PW_DEP[i - 8u];
            else patch[L1_SHP] = (int8_t)PW_SHP[i - 12u];
            return;
        }
}
/* FX PADS QUANTIZE (SELECT right in the pads, then K1): a key waits for the next division of the beat (the LFOs' clock, ks_beats) */
static const char *const L_PQ[9] = {"Off", "1 Bar", "1/2", "1/4", "1/8", "1/16", "1/24", "1/32", "1/64"};
static const uint32_t PQ_DIV[9] = {0, 4u << 24, 2u << 24, 1u << 24, 1u << 23, 1u << 22, (1u << 24) / 6u, 1u << 21, 1u << 20};
#define NPQ 8u
static struct { uint8_t k, down; uint32_t at, wait; } pq[NPQ];   /* the keys waiting: their beat when pressed, how long to wait */
static uint32_t pq_n;
static uint32_t pq_since(uint32_t at) { return (ks_beats + BEATS_WRAP - at) % BEATS_WRAP; }
static void pad_quant(uint32_t k, int down)
{
    uint32_t div = PQ_DIV[set.pquant % 9u], b = ks_beats, wait, i;
    if (!div || pq_n >= NPQ) { pad_key(k, down); return; }
    wait = div - b % div;
    for (i = 0; i < pq_n; i++)                  /* (a key let go before its press played: it lasts one division at least) */
        if (pq[i].k == k && pq[i].down) { uint32_t left = pq[i].wait - pq_since(pq[i].at); if (wait < left + div) wait = left + div; }
    pq[pq_n].k = (uint8_t)k; pq[pq_n].down = (uint8_t)down; pq[pq_n].at = b; pq[pq_n].wait = wait;
    pq_n++;
    if (down) pad_hot |= 1u << k;               /* (lit at once: it is coming) */
}
/* WOBBLE TAP (1.0.48): LFO held, a white key: LFO 1 on that division, at the next division of the FX PADS' QUANTIZE (1 BAR,
 * 1/4: the next bar, the next beat; OFF: at once) */
static const uint8_t WT_DIV[8] = {3, 6, 9, 11, 13, 8, 10, 12};   /* 1/2 1/4 1/8 1/16 1/32 1/4T 1/8T 1/16T (L_DIV) */
static struct { uint8_t on, div; uint32_t at, wait; } wtap;
static void wob_tap(uint32_t i)
{
    uint32_t q = PQ_DIV[set.pquant % 9u];
    char t[32], *p;
    wtap.on = 1; wtap.div = WT_DIV[i & 7u]; wtap.at = ks_beats; wtap.wait = q ? q - ks_beats % q : 0u;
    p = str_cat(str_cat(t, "Wob "), L_DIV[wtap.div]);
    if (q) str_cat(str_cat(p, " \xB7 next "), L_PQ[set.pquant % 9u]);
    toast(t);
}
static void pad_quant_tick(void)
{
    uint32_t i = 0, j;
    if (wtap.on && pq_since(wtap.at) >= wtap.wait) { wtap.on = 0; undo_mark(0xFFF2u); patch[L1_SYNC] = 1; patch[L1_DIV] = (int8_t)wtap.div; }
    while (i < pq_n) {
        if (pq_since(pq[i].at) >= pq[i].wait) {
            pad_key(pq[i].k, pq[i].down);
            for (j = i + 1u; j < pq_n; j++) pq[j - 1u] = pq[j];
            pq_n--;
        } else i++;
    }
}
static void pad_release_all(void) { pq_n = 0; pad_mask = 0; pad_hot = 0; pad_apply(); }
#include "ksub_steps.c"
/* ---- SAVE (the patch's name): the keys are a letter keyboard, as drawn: black A B C | D E | F G H | I J | K, white L M N O P Q R S
 * T U V W X Y Z and a space; a key writes its letter where the cursor is and moves on (K2 the place, K3 digits and signs) */
static uint32_t kb_down;                        /* the keys down (the SAVE screen lights them) */
static int save_view(void) { return page == PG_PRE && VIEWS[vidx()].lay == LY_SAVE && !win && !ask_on && !C3_ON; }
static void save_key(uint32_t k)
{
    static const char BL[11] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K'}, WH[16] = {'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', ' '};
    uint32_t i;
    char ch = 0;
    for (i = 0; i < 11u; i++) if (PK_BLACK[i] == k) ch = BL[i];
    for (i = 0; i < 16u; i++) if (PK_WHITE[i] == k) ch = WH[i];
    if (!ch) return;
    pname[save_pos % 13u] = ch;
    save_pos = (uint8_t)(save_pos < 12u ? save_pos + 1u : 12u);
    g_force = 1;
}

static void sq_name_key(uint32_t key)           /* the keys as on SAVE: black A..K, white L..Z and a space */
{
    static const char BL[11] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K'}, WH[16] = {'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', ' '};
    uint32_t i;
    char ch = 0;
    for (i = 0; i < 11u; i++) if (PK_BLACK[i] == key) ch = BL[i];
    for (i = 0; i < 16u; i++) if (PK_WHITE[i] == key) ch = WH[i];
    if (!ch) return;
    if (sq_nfresh) { for (i = 0; i < 10u; i++) sq_nbuf[i] = ' '; sq_npos = 0; sq_nfresh = 0; }
    sq_nbuf[sq_npos % 10u] = ch;
    sq_npos = (uint8_t)(sq_npos < 9u ? sq_npos + 1u : 9u);
    g_force = 1;
}

/* ---- items: a parameter of the patch, or one of the globals */
static int item_patch(uint32_t id) { return id < NP; }
static uint32_t rate_id(uint32_t id) { uint32_t o = id == I_L2RATE ? LFO_2 : 0u; return patch[L1_SYNC + o] ? L1_DIV + o : L1_RATE + o; }
static void item_range(uint32_t id, int32_t *lo, int32_t *hi)
{
    if (id == I_L1RATE || id == I_L2RATE) id = rate_id(id);
    if (item_patch(id)) {
        *lo = PD[id].lo; *hi = PD[id].hi;
        if (id == A_ENG || id == B_ENG) *hi = NENG - 1;   /* (the ones there are: ENG_ORDER, edit_item) */
        return;
    }
    *lo = 0;
    *hi = id == G_MIDICH ? 16 : id == G_BPM ? 2400 : id == G_CLOCK || id == G_QLFO || id == G_ASAVE || id == G_NORM || id == G_RS_GO || id == G_GRID || id == G_UI || id == G_ASK || id == G_ZOOM || id == G_MLEARN || id == G_MSTART || id == G_MPROG || id == G_SYNC || id == G_NEWSONG || id == G_CLEAR || id == G_L3_SYNC ? 1 : id == G_MMAP ? 16 : id == I_ABMIX ? 127 : id == G_BRI ? 3 : id == G_DEEP ? 4 : id == G_SQ_ON ? 2 : id == G_MCLK ? 3 : id == G_CLICK ? 2 : id == G_GR_PRE ? (int32_t)NGRP : id == G_ACCEL || id == G_CON || id == G_RS_LEN ? 2 : id == G_THEME ? (int32_t)NSTUDIO_THEMES - 1 : id == G_FONT ? (int32_t)NFONT - 1 : id == G_OCT ? 6 : 0;
    if (id >= G_GR_STYLE && id <= G_GR_LEN) {     /* GROOVE */
        static const uint8_t GL[11] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, GH[11] = {(uint8_t)NDKP, 10, 99, 3, 7, 11, 10, 10, 10, 2, 2};
        *lo = GL[id - G_GR_STYLE]; *hi = GH[id - G_GR_STYLE];
        return;
    }
    if (id == G_MUTATE) *hi = 127;
    if (id == G_MU_LOCK) *hi = 3;
    if (id == G_WOB_RCP) *hi = 4;
    if (id == G_ACCEL) *hi = 3;                 /* (OFF, ON, FAST, ULTRA) */
    if (id == G_BPM) *lo = 600;
    if (id == G_L3_RATE) *hi = set.l3[L3_SYNC] ? 15 : 127;
    if (id == G_L3_DEP) { *lo = -64; *hi = 63; }
    if (id == G_L3_SHP) { *lo = PD[L1_SHP].lo; *hi = PD[L1_SHP].hi; }
    if (id == G_L3_DST) *hi = ND - 1;
    if (id >= G_SQ_STEP && id <= G_AR_GATE) {
        static const int8_t LO[12] = {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1}, HI[12] = {15, 48, 4, SQ_NPAT - 1, 16, 5, 50, 1, 4, 5, 3, 10};
        *lo = LO[id - G_SQ_STEP]; *hi = HI[id - G_SQ_STEP];
        if (id == G_SQ_STEP) *hi = (int32_t)sq_len() - 1;
        if (id == G_SQ_LEN) *hi = SQ_MAX;
    }
    if (id == G_SQ_PROB) *hi = 100;
    if (id == G_SQ_COND) *hi = NSC - 1;
    if (id == G_SQ_LKP) *hi = NPKB - 1;
    if (id == G_SQ_LKV) { *lo = PD[PB_ID[sq_lkp % NPKB]].lo - 1; *hi = PD[PB_ID[sq_lkp % NPKB]].hi; }   /* (under the setting's range: OFF) */
    if (id == G_SQ_GATE) *hi = 15;
    if (id == G_SQ_PRESET) *hi = (int32_t)NSQP;
    if (id == G_SQ_COPY) { *lo = -1; *hi = 1; }   /* (a button: right COPY, left PASTE) */
    if (id == G_SQ_CHAIN) *hi = 1;
    if (id == G_SQ_CHPOS) *hi = SQ_NCH - 1;
    if (id == G_SQ_CHPAT) { *lo = -1; *hi = SQ_NPAT - 1; }   /* (-1: END, the CHAIN stops there and starts again) */
    if (id == G_DK_KSAT || id == G_DK_SNAP) { *lo = 0; *hi = 7; }
    if (id == G_DK_ECHO) { *lo = 0; *hi = 1; }
    if (id >= G_DK_LVL && id <= G_DK_SWING) {
        static const int16_t LO[16] = {0, -64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0};
        static const int16_t HI[16] = {127, 63, 127, 127, NDK - 1, DK_MAX - 1, 2, 15, NSC - 1, DK_NPAT - 1, NDKP, DK_MAX, DK_NKIT - 1, 127, 2, 50};
        *lo = LO[id - G_DK_LVL]; *hi = HI[id - G_DK_LVL];
        if (id == G_DK_STEP) *hi = (int32_t)dk_len() - 1;
    }
    if (id >= G_EQ_F && id <= G_EQ_Q) {
        static const int8_t LO[4] = {0, -12, 0, 0}, HI[4] = {47, 12, NEQT - 1, 7};
        *lo = LO[id - G_EQ_F]; *hi = HI[id - G_EQ_F];
    }
    if (id >= G_LV_FLT && id <= G_MC_AMT) {
        static const int8_t LO[12] = {-64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -64}, HI[12] = {63, 127, 5, 127, 3, 127, 127, 127, 127, 127, ND - 1, 63};
        *lo = LO[id - G_LV_FLT]; *hi = HI[id - G_LV_FLT];
    }
}
static uint32_t sq_type(uint32_t f) { return !(f & SF_ON) ? 0u : (f & SF_ACC) && (f & SF_SLIDE) ? 4u : (f & SF_SLIDE) ? 3u : (f & SF_ACC) ? 2u : 1u; }
static uint8_t lk_fmt_on, lk_fmt_id;            /* lk_text: item_text of a lock's value, not the patch's */
static int8_t lk_fmt_v;
static int32_t item_get(uint32_t id)
{
    if (id == I_L1RATE || id == I_L2RATE) id = rate_id(id);
    if (item_patch(id)) return lk_fmt_on && id == lk_fmt_id ? lk_fmt_v : patch[id];
    switch (id) {
    case G_MIDICH: return set.midich;
    case G_BPM: return set.bpm10;
    case G_CLOCK: return set.clock;
    case G_SYNC: return set.sync;
    case G_L3_RATE: return set.l3[set.l3[L3_SYNC] ? L3_DIV : L3_RATE];
    case G_L3_DEP: return set.l3[L3_DEP];
    case G_L3_SHP: return set.l3[L3_SHP];
    case G_L3_DST: return set.l3[L3_DST];
    case G_L3_SYNC: return set.l3[L3_SYNC];
    case G_OCT: return OCT + 3;
    case G_THEME: return set.theme < NSTUDIO_THEMES ? set.theme : 0;
    case G_FONT: return set.font;
    case G_GRID: return set.grid;
    case G_CLICK: return set.click;
    case G_ACCEL: return set.accel;
    case G_GR_PRE: return grp_cur;
    case G_UI: return set.ui;
    case G_ASK: return set.ask;
    case G_ZOOM: return set.zoom;
    case G_CON: return set.contrast;
    case G_NORM: return set.norm;
    case G_BRI: return set.bri;
    case G_QLFO: return set.qlfo;
    case G_ASAVE: return set.asave;
    case G_RS_GO: return rs_want ? 1 : 0;
    case G_MUTATE: return mu_amt;
    case G_MU_LOCK: return mu_lock;
    case G_WOB_RCP: return wob_rcp;
    case G_RS_LEN: return rs_secs;
    case G_DEEP: return set.deep;
    case G_MLEARN: return ml_state != 0;
    case G_MMAP: return (int32_t)cc_count();
    case G_MSTART: return set.mstart;
    case G_MPROG: return set.mprog;
    case G_MCLK: return set.mclk;
    case I_ABMIX: {                             /* A/B MIX: from the two levels (the louder one is the scale) */
        int32_t a = patch[A_LVL], b = patch[B_LVL];
        if (!a && !b) return 64;
        return a >= b ? b * 64 / a : 127 - a * 63 / b;
    }
    case G_SQ_STEP: return sq_cur_step;
    case G_SQ_NOTE: return *sq_np(perf.cur, sq_cur_step);
    case G_SQ_TYPE: return (int32_t)sq_type(*sq_fp(perf.cur, sq_cur_step));
    case G_SQ_PROB: return *sq_pp(perf.cur, sq_cur_step);
    case G_SQ_COND: return *sq_cp(perf.cur, sq_cur_step) & 15u;
    case G_SQ_LKP: return sq_lkp % NPKB;
    case G_SQ_LKV: { int32_t i = pl_find(PL_BASS | perf.cur % SQ_NPAT, sq_cur_step % SQ_MAX, sq_lkp % NPKB); return i >= 0 ? pl.l[i].v : PD[PB_ID[sq_lkp % NPKB]].lo - 1; }
    case G_SQ_GATE: return *sq_cp(perf.cur, sq_cur_step) >> 4;
    case G_SQ_COPY: return 0;
    case G_SQ_CHAIN: return sqy.ch_on ? 1 : 0;
    case G_SQ_CHPOS: return sq_chpos;
    case G_SQ_CHPAT: { uint32_t c = sqy.chain[sq_chpos % SQ_NCH]; return c < SQ_NPAT ? (int32_t)c : -1; }
    case G_SQ_PRESET: return sq_psel;
    case G_DK_KSAT: return dk.pad & 7u;
    case G_DK_SNAP: return dk.pad >> 3 & 7u;
    case G_DK_ECHO: return !(dk.pad & 0x40u);
    case G_DK_LVL: case G_DK_TUNE: case G_DK_DEC: case G_DK_TONE: return dk.prm[dk_trk % NDK][id - G_DK_LVL];
    case G_DK_TRK: return dk_trk;
    case G_DK_STEP: return dk_cur;
    case G_DK_HIT: { const dkpat_t *q = dk_pp(); uint32_t i = dk_cur % DK_MAX, t = dk_trk % NDK; return !(q->on[i] >> t & 1u) ? 0 : q->acc[i] >> t & 1u ? 2 : 1; }
    case G_DK_PROB: return 15 - (dk_pp()->pc[dk_trk % NDK][dk_cur % DK_MAX] >> 4);
    case G_DK_COND: return dk_pp()->pc[dk_trk % NDK][dk_cur % DK_MAX] & 15u;
    case G_DK_PAT: return dk.cur;
    case G_DK_PRE: return dk_psel;
    case G_DK_LEN: return (int32_t)dk_len();
    case G_DK_KIT: return dk.kit;
    case G_DK_VOL: return dk.vol;
    case G_DK_MODE: return dk.mode & 3u;
    case G_SQ_ON: return dk.mode & 4u ? 0 : dk.mode & 8u ? 2 : 1;   /* (1.0.51: 1 ON, the keys play over it; 2 ON, the keys transpose it) */
    case G_NEWSONG: return 0;
    case G_CLEAR: return 0;
    case G_DK_SWING: return dk_pp()->swing;
    case G_SQ_PAT: return perf.cur;
    case G_SQ_LEN: return sq_pat()->len;
    case G_SQ_RATE: return sq_pat()->rate;
    case G_SQ_SWING: return sq_pat()->swing;
    case G_GR_STYLE: case G_GR_DENS: case G_GR_VAR: case G_GR_FILL: return gr[id - G_GR_STYLE];
    case G_GR_SCALE: return set.scale % 8u;
    case G_GR_ROOT: return set.root % 12u;
    case G_GR_BDENS: case G_GR_BOCT: case G_GR_BSLIDE: case G_GR_KICK: return gr[id - G_GR_STYLE - 2u];
    case G_GR_LEN: return sq_len() <= 16u ? 0 : sq_len() <= 32u ? 1 : 2;
    case G_AR_ON: return perf.ar_on;
    case G_AR_MODE: return perf.ar_mode;
    case G_AR_RATE: return perf.ar_rate;
    case G_AR_OCT: return perf.ar_oct;
    case G_AR_GATE: return perf.ar_gate;
    case G_LV_FLT: return lfx_flt;
    case G_LV_PUMP: return lfx_pump;
    case G_LV_STUT: return lfx_stut;
    case G_LV_TAPE: return lfx_tape;
    case G_LV_PRATE: return lfx_prate;
    case G_LV_FRES: return lfx_fres;
    case G_MC1: case G_MC2: case G_MC3: case G_MC4: return mc_val[id - G_MC1];
    case G_MC_DST: return perf.mc_dst[(mc_pos >> 1) & 15u];
    case G_MC_AMT: return perf.mc_amt[(mc_pos >> 1) & 15u];
    case G_EQ_F: return perf.eq_f[eq_cur & 3u];
    case G_EQ_G: return perf.eq_g[eq_cur & 3u];
    case G_EQ_T: return perf.eq_t[eq_cur & 3u];
    case G_EQ_Q: return perf.eq_q[eq_cur & 3u];
    default: return 0;
    }
}
static void new_step(uint32_t which);
/* COPY / PASTE (1.0.53): COPY remembers the pattern; PASTE (turned twice) puts that pattern, as it is then, in the one
 * shown: its 64 steps, chances, conditions, note lengths, length, rate, swing, PARAMETER LOCKS and AUTOMATION */
static uint8_t sq_clip = 0xFF, sq_paste_arm;
static uint32_t sq_paste_ms;
static void sq_paste(void)
{
    uint32_t src = sq_clip % SQ_NPAT, dst = perf.cur % SQ_NPAT, i, n0, full = 0;
    if (sq_clip >= SQ_NPAT) { toast("Copy a pattern first"); return; }
    if (src == dst) { toast("Same pattern"); return; }
    if (!sq_paste_arm || fm1_ms - sq_paste_ms > 3000u) { sq_paste_arm = 1; sq_paste_ms = fm1_ms; g_force = 1; toast("Paste? Turn left again"); return; }
    sq_paste_arm = 0;
    sq_backup(0);                               /* (PRESET back to MY PATTERN puts it back) */
    for (i = 0; i < SQ_MAX; i++) { *sq_np(dst, i) = *sq_np(src, i); *sq_fp(dst, i) = *sq_fp(src, i); *sq_cp(dst, i) = *sq_cp(src, i); *sq_pp(dst, i) = *sq_pp(src, i); }
    sq_hd(dst)->len = sq_hd(src)->len; sq_hd(dst)->rate = sq_hd(src)->rate; sq_hd(dst)->swing = sq_hd(src)->swing;
    pl_drop(PL_BASS | dst, -1, -1, -1);
    pl_drop(PL_AUTO | dst, -1, -1, -1);
    n0 = pl.n <= PL_MAX ? pl.n : 0u;
    for (i = 0; i < n0; i++) {
        plk_t e = pl.l[i];
        if (e.pat != (PL_BASS | src) && e.pat != (PL_AUTO | src)) continue;
        if (pl.n >= PL_MAX) { full = 1; break; }
        e.pat = (uint8_t)((e.pat & ~(uint32_t)(SQ_NPAT - 1u)) | dst);
        pl.l[pl.n] = e;
        pl.n++;
    }
    pl_mark();
    sq_psel = 0;
    if (sq_cur_step >= sq_len()) sq_cur_step = 0;
    sq_mark_k(dst); perf_touch();
    { char t[24], *b = str_cat(t, "P"); b = fmt_u(b, src + 1u, 2); b = str_cat(b, full ? " pasted, locks full" : " pasted in P"); if (!full) fmt_u(b, dst + 1u, 2); toast(t); }
    g_force = 1;
}
static void notes_all_off(void);
static void item_set(uint32_t id, int32_t v)
{
    int32_t lo, hi;
    if (id == G_NEWSONG) { new_step(2u); return; }   /* (a button: turn it twice) */
    if (id == G_CLEAR) { clr_step(); return; }      /* (the same: turned twice, the pattern of the view erased) */
    if (id == I_L1RATE || id == I_L2RATE) id = rate_id(id);
    item_range(id, &lo, &hi);
    v = clampi(v, lo, hi);
    if (id >= G_GR_STYLE && id <= G_GR_LEN) {    /* GROOVE (1.2.0b): each turn makes the drums or the bass again, at once */
        switch (id) {
        case G_GR_STYLE: case G_GR_DENS: case G_GR_FILL: gr[id - G_GR_STYLE] = (uint8_t)v; gr_drums(); break;
        case G_GR_VAR: gr[2] = (uint8_t)v; gr_drums(); gr_bass(); break;   /* (VARIATION: the drums and the bass both) */
        case G_GR_SCALE: set.scale = (uint8_t)v; set_dirty = 1; set_ms = fm1_ms; gr_quantize(); toast(v ? "Keys locked to the scale" : "Keys free"); break;
        case G_GR_ROOT: { int32_t dlt = v - (int32_t)set.root; uint32_t k = perf.cur % SQ_NPAT, i;   /* (the line moves with its root) */
            set.root = (uint8_t)v; set_dirty = 1; set_ms = fm1_ms;
            for (i = 0; i < SQ_MAX; i++) *sq_np(k, i) = (uint8_t)clampi((int32_t)*sq_np(k, i) + dlt, 0, 48);
            gr_quantize(); sqx_touch(); break; }
        case G_GR_BDENS: case G_GR_BOCT: case G_GR_BSLIDE: case G_GR_KICK: gr[id - G_GR_STYLE - 2u] = (uint8_t)v; gr_bass(); break;
        case G_GR_LEN: item_set(G_SQ_LEN, 16 << v); item_set(G_DK_LEN, 16 << v); break;
        default: break;
        }
        g_force = 1;
        return;
    }
    if (item_patch(id)) {
        if (patch[id] != v) undo_mark(id);
        patch[id] = (int8_t)v;
        if (mu_amt) { uint32_t i; for (i = 0; i < NMU; i++) if (MU[i].id == id) mu_base[i] = mu_tgt[i] = (int8_t)v; }   /* (1.2.1b: turned by hand under MUTATE: kept, MUTATE leaves it) */
        if (aut_saved[id >> 3] >> (id & 7u) & 1u) aut_base[id] = (int8_t)v;   /* (an automated setting turned by hand: its own value now) */
        if (PD[id].fmt == FM_DEST && (v == D_DRAMT || v == D_DRMIX) && !patch[DR_ON]) { patch[DR_ON] = 1; toast("Saturation on"); }
        if (id < N_LVL || id == S_LVL || id == S_WAVE || id == S_OCT) prev_dirty = 1;
        return;
    }
    if (id >= G_EQ_F && id <= G_EQ_Q) {
        uint32_t k = eq_cur & 3u;
        if (id == G_EQ_F) perf.eq_f[k] = (uint8_t)v;
        else if (id == G_EQ_G) { perf.eq_g[k] = (int8_t)v; if (!perf.eq_t[k]) perf.eq_t[k] = EQ_BELL; }   /* (a gain on an OFF band: a bell) */
        else if (id == G_EQ_T) perf.eq_t[k] = (uint8_t)v;
        else perf.eq_q[k] = (uint8_t)v;
        eq_dirty = 1;
        perf_touch();
        return;
    }
    if (id >= G_LV_FLT && id <= G_MC_AMT) {
        switch (id) {
        case G_LV_FLT: lfx_flt = (int8_t)v; return;
        case G_LV_PUMP: lfx_pump = (uint8_t)v; return;
        case G_LV_STUT: lfx_stut = (uint8_t)v; return;
        case G_LV_TAPE: lfx_tape = (uint8_t)v; return;
        case G_LV_PRATE: lfx_prate = (uint8_t)v; return;
        case G_LV_FRES: lfx_fres = (uint8_t)v; return;
        case G_MC_DST: perf.mc_dst[(mc_pos >> 1) & 15u] = (uint8_t)v; perf_touch(); return;
        case G_MC_AMT: perf.mc_amt[(mc_pos >> 1) & 15u] = (int8_t)v; perf_touch(); return;
        default: {                              /* (a macro on an effect that is off: on, at its mix 0, from the first turn) */
            uint32_t k = id - G_MC1, j;
            if (v && !mc_val[k]) for (j = 0; j < 4u; j++) {
                uint32_t d = perf.mc_dst[k * 4u + j], on = d == D_RVMIX ? RV_ON : d == D_DLMIX ? DL_ON : d == D_CHMIX ? CH_ON : d == D_DRAMT ? DR_ON : 0u;
                if (on && perf.mc_amt[k * 4u + j] > 0 && !patch[on]) { patch[on] = 1; patch[on == DR_ON ? DR_AMT : on + (on == DL_ON ? 4u : 3u)] = 0; if (on == DR_ON) patch[DR_MIX] = 127; }
            }
            mc_val[k] = (uint8_t)v; return; }
        }
    }
    if (id == G_SQ_LKP) { sq_lkp = (uint8_t)v; return; }
    if (id == G_SQ_LKV) {                       /* the cursor's step: its lock on, changed, or OFF */
        uint32_t k = PL_BASS | perf.cur % SQ_NPAT, s = sq_cur_step % SQ_MAX, w = sq_lkp % NPKB;
        if (v < PD[PB_ID[w]].lo) { if (pl_find(k, s, w) >= 0) pl_drop(k, (int32_t)s, 0, (int32_t)w); }
        else pl_set(k, s, w, v);
        return;
    }
    if (id == G_SQ_PROB || id == G_SQ_COND || id == G_SQ_GATE) {
        uint32_t k = perf.cur % SQ_NPAT, i = sq_cur_step % SQ_MAX;
        uint8_t *c = sq_cp(k, i);
        if (id == G_SQ_PROB) *sq_pp(k, i) = (uint8_t)v;
        else if (id == G_SQ_COND) *c = (uint8_t)((*c & 0xF0u) | (uint32_t)v);
        else *c = (uint8_t)((*c & 15u) | (uint32_t)v << 4);
        sq_edited();
        sqx_touch();
        return;
    }
    if (id == G_SQ_COPY) {
        if (v > 0) { char t[20], *b; sq_clip = (uint8_t)(perf.cur % SQ_NPAT); sq_paste_arm = 0; b = str_cat(t, "P"); b = fmt_u(b, sq_clip + 1u, 2); str_cat(b, " copied"); toast(t); }
        else if (v < 0) sq_paste();
        g_force = 1;
        return;
    }
    if (id == G_SQ_CHAIN || id == G_SQ_CHPOS || id == G_SQ_CHPAT) {   /* the CHAIN (1.0.53) */
        if (id == G_SQ_CHPOS) { sq_chpos = (uint8_t)v; return; }
        if (id == G_SQ_CHAIN) {
            if (v && sqy.chain[0] >= SQ_NPAT) { sqy.chain[0] = perf.cur; sq_chpos = 0; }   /* (an empty CHAIN: it starts with the pattern shown) */
            if (v && !sqy.ch_on) { sq_k = perf.cur; sq_chi = 0xFF; }   /* (playing: the CHAIN's start after this pattern) */
            sqy.ch_on = (uint8_t)v;
        } else {
            uint32_t c = sq_chpos % SQ_NCH, i;
            if (v < 0) { for (i = c; i < SQ_NCH; i++) sqy.chain[i] = 0xFF; }   /* (END: the rest goes) */
            else {
                for (i = 0; i < c; i++) if (sqy.chain[i] >= SQ_NPAT) sqy.chain[i] = (uint8_t)v;   /* (no holes before it) */
                sqy.chain[c] = (uint8_t)v;
            }
        }
        sqy_mark(); perf_touch();
        g_force = 1;
        return;
    }
    if (id == G_SQ_ON) {                        /* the sequence on / off (the drums go on) */
        dk.mode = (uint8_t)(!v ? dk.mode | 4u : v == 1 ? dk.mode & 3u : (dk.mode & 3u) | 8u);
        dk_touch();
        return;
    }
    if (id == G_DK_KSAT || id == G_DK_SNAP || id == G_DK_ECHO) {   /* (three settings in dk.pad: bits 0-2, 3-5, 6 the echo OFF) */
        uint32_t p = dk.pad;
        p = id == G_DK_KSAT ? (p & ~7u) | (uint32_t)v : id == G_DK_SNAP ? (p & ~0x38u) | (uint32_t)v << 3 : v ? p & ~0x40u : p | 0x40u;
        dk.pad = (uint8_t)p;
        dk_touch();
        return;
    }
    if (id == G_SQ_PRESET) {                    /* the library: at once; back to 0 puts the pattern back as it was */
        if (!sq_psel && v) sq_backup(0);
        if (v) sq_load_preset((uint32_t)v);
        else { sq_backup(1); sqx_touch(); }
        sq_psel = (uint8_t)v;
        return;
    }
    if (id >= G_DK_LVL && id <= G_DK_SWING) {
        dkpat_t *q = dk_pp();
        uint32_t t = dk_trk % NDK, i = dk_cur % DK_MAX;
        switch (id) {
        case G_DK_TRK: dk_trk = (uint8_t)v; return;
        case G_DK_STEP: dk_cur = (uint8_t)v; return;
        case G_DK_HIT:
            q->on[i] = (uint8_t)((q->on[i] & ~(1u << t)) | (v ? 1u << t : 0u));
            q->acc[i] = (uint8_t)((q->acc[i] & ~(1u << t)) | (v == 2 ? 1u << t : 0u));
            dk_edited(); break;
        case G_DK_PROB: q->pc[t][i] = (uint8_t)((q->pc[t][i] & 15u) | (uint32_t)(15 - v) << 4); dk_edited(); break;
        case G_DK_COND: q->pc[t][i] = (uint8_t)((q->pc[t][i] & 0xF0u) | (uint32_t)v); dk_edited(); break;
        case G_DK_PAT: dk.cur = (uint8_t)v; dk_edited(); if (dk_cur >= dk_len()) dk_cur = 0; break;
        case G_DK_PRE:
            if (!dk_psel && v) { dk_bk.p = *q; dk_bk.k = dk.cur; dk_bk.ok = 1; }
            if (v) dk_load_preset((uint32_t)v);
            else if (dk_bk.ok && dk_bk.k == dk.cur) *q = dk_bk.p;
            dk_psel = (uint8_t)v;
            break;
        case G_DK_LEN: q->len = (uint8_t)v; if (dk_cur >= v) dk_cur = (uint8_t)(v - 1); if (dk_psel) dk_load_preset(dk_psel); else dk_edited(); break;   /* (a preset: played again at the new length) */
        case G_DK_KIT: dk.kit = (uint8_t)v; break;
        case G_DK_VOL: dk.vol = (uint8_t)v; break;
        case G_DK_MODE: dk.mode = (uint8_t)((dk.mode & 12u) | (uint32_t)v); break;
        case G_DK_SWING: q->swing = (uint8_t)v; break;
        default: dk.prm[t][id - G_DK_LVL] = (int8_t)v; break;
        }
        dk_touch();
        return;
    }
    if (id >= G_SQ_STEP && id <= G_AR_GATE) {
        seqpat_t *q = sq_pat();
        uint8_t *nf = sq_fp(perf.cur, sq_cur_step);
        switch (id) {
        case G_SQ_STEP: sq_cur_step = (uint8_t)v; return;
        case G_SQ_NOTE: *sq_np(perf.cur, sq_cur_step) = (uint8_t)v; if (!(*nf & SF_ON)) *nf = SF_ON; if (sq_cur_step >= 16u) sqx_mark(); sq_edited(); break;
        case G_SQ_TYPE: *nf = (uint8_t)(SQ_FL[v] | (*nf & 0xF8u)); if (sq_cur_step >= 16u) sqx_mark(); sq_edited(); break;
        case G_SQ_PAT: perf.cur = (uint8_t)v; sq_edited(); if (sq_cur_step >= sq_len()) sq_cur_step = 0; break;
        case G_SQ_LEN: q->len = (uint8_t)v; if (sq_cur_step >= v) sq_cur_step = (uint8_t)(v - 1); if (sq_psel) { sq_load_preset(sq_psel); q->len = (uint8_t)v; } else sq_edited(); break;   /* (a preset: rewritten at 16 / 32 / 64, the length kept: 1.0.61, it went back to 64) */
        case G_SQ_RATE: q->rate = (uint8_t)v; sq_edited(); break;
        case G_SQ_SWING: q->swing = (uint8_t)v; sq_edited(); break;
        case G_AR_ON: perf.ar_on = (uint8_t)v; break;
        case G_AR_MODE: perf.ar_mode = (uint8_t)v; break;
        case G_AR_RATE: perf.ar_rate = (uint8_t)v; break;
        case G_AR_OCT: perf.ar_oct = (uint8_t)v; break;
        case G_AR_GATE: perf.ar_gate = (uint8_t)v; break;
        }
        if (id <= G_SQ_SWING && id != G_SQ_PAT && perf.cur % SQ_NPAT >= SQ_NLO) sqy_mark();   /* (1.0.53: patterns 17..32 live in sqy, whole) */
        perf_touch();
        return;
    }
    switch (id) {
    case G_MIDICH: if (set.midich != (uint8_t)v) { notes_all_off(); ev_push(EV_PANIC, 0, 0); } set.midich = (uint8_t)v; break;   /* (1.2.10b: the notes in from the old channel would never hear their NOTE OFF) */
    case G_BPM: set.bpm10 = (uint16_t)v; ks_bpm10 = (uint32_t)v; break;
    case G_CLOCK: set.clock = (uint8_t)v; break;
    case G_SYNC: set.sync = (uint8_t)v; ks_sync = (uint8_t)v; break;
    case G_L3_RATE: set.l3[set.l3[L3_SYNC] ? L3_DIV : L3_RATE] = (int8_t)v; l3_push(); break;
    case G_L3_DEP: set.l3[L3_DEP] = (int8_t)v; l3_push(); break;
    case G_L3_SHP: set.l3[L3_SHP] = (int8_t)v; l3_push(); break;
    case G_L3_DST: set.l3[L3_DST] = (int8_t)v; l3_push(); break;
    case G_L3_SYNC: set.l3[L3_SYNC] = (int8_t)v; l3_push(); break;
    case G_OCT: set.oct = (uint8_t)(int8_t)(v - 3); break;
    case G_THEME: set.theme = (uint8_t)((uint32_t)v % NSTUDIO_THEMES); theme_set(set.theme); g_force = 1; break;
    case G_FONT: set.font = (uint8_t)v; font_set(set.font, set.zoom); g_force = 1; break;
    case G_GRID: set.grid = (uint8_t)v; ks_straight = set.grid; break;
    case G_CLICK: set.click = (uint8_t)v; break;
    case G_ACCEL: set.accel = (uint8_t)v; break;
    case G_GR_PRE: grp_cur = (uint8_t)v; if (v) grp_apply((uint32_t)v); g_force = 1; return;
    case G_UI: set.ui = (uint8_t)(v != 0); vcur[page] = 0; break;
    case G_ASK: set.ask = (uint8_t)v; break;
    case G_ZOOM: set.zoom = (uint8_t)v; font_set(set.font, set.zoom); g_force = 1; break;
    case G_NORM: set.norm = (uint8_t)v; ks_norm = (uint8_t)v; break;
    case G_QLFO: set.qlfo = (uint8_t)v; break;
    case G_ASAVE: set.asave = (uint8_t)v; break;
    case G_BRI: set.bri = (uint8_t)v; g_bri = (uint8_t)v; theme_set(set.theme); g_force = 1; break;
    case G_RS_LEN: rs_secs = (uint8_t)v; return;
    case G_MUTATE:
        if (!mu_amt && !v) return;              /* (nothing drawn: nothing to put back) */
        if (!mu_amt && v) { undo_push(); undo_id = 0xFFFFu; mu_draw(); }   /* (from 0: another sound to go to) */
        mu_amt = (uint8_t)v; mu_apply(); g_force = 1; return;
    case G_MU_LOCK: mu_lock = (uint8_t)v; if (mu_amt) { uint32_t i; for (i = 0; i < NMU; i++) if (MU[i].grp & mu_lock) mu_tgt[i] = mu_base[i]; mu_apply(); } return;
    case G_WOB_RCP: wob_rcp = (uint8_t)v; wob_recipe(v); g_force = 1; return;
    case G_RS_GO:                               /* RESAMPLE: the output for 2 .. 4 s into OSC C */
        if (v && !rs_want) { rs_desc.len = 0; rs_desc.name = "Resample"; rs_pos = 0; rs_n = 0; rs_acc = 0; rs_rec_on = 1; rs_want = (2u + rs_secs) * RS_RATE; toast("Recording the output"); }
        else if (!v && rs_want) { rs_desc.len = rs_pos; rs_want = 0; }
        return;
    case G_DEEP: set.deep = (uint8_t)v; ks_deep = (uint8_t)v; break;
    case G_CON: set.contrast = (uint8_t)v; lcd_contrast(v); theme_set(set.theme); g_force = 1; break;
    case G_MLEARN: ml_state = (uint8_t)v; toast(v ? "Learn: turn a knob" : "Learn off"); return;
    case G_MMAP: if (!v) { memset(perf.cc_num, 0xFF, sizeof perf.cc_num); perf_touch(); toast("CC map cleared"); } return;
    case G_MSTART: set.mstart = (uint8_t)v; break;
    case G_MPROG: set.mprog = (uint8_t)v; break;
    case G_MCLK: set.mclk = (uint8_t)v; break;
    case I_ABMIX: {                             /* the louder of A and B stays, the other follows the balance */
        int32_t a = patch[A_LVL], b = patch[B_LVL], l = a > b ? a : b;
        if (!l) l = 100;
        item_set(A_LVL, v <= 64 ? l : l * (127 - v) / 63);
        item_set(B_LVL, v >= 64 ? l : l * v / 64);
        return;
    }
    default: return;
    }
    set_dirty = 1;
    set_ms = fm1_ms;
}
static int osc_pk(uint32_t id, uint32_t *eng)   /* 1..4: the oscillator's P1..P3, and P4 (FOLD / RING) */
{
    uint32_t b = id >= B_ENG && id <= B_FINE ? OSC_B : 0u, k = id - b;
    if (id == A_P4 || id == B_P4) { *eng = (uint32_t)patch[id == A_P4 ? A_ENG : B_ENG]; return 4; }
    if (id > B_FINE || k < A_P1 || k > A_P3) return 0;
    *eng = (uint32_t)patch[A_ENG + b];
    return (int)(k - A_P1 + 1u);
}
static const char *item_name(uint32_t id)
{
    static char b[20];
    uint32_t e;
    int k = osc_pk(id, &e);
    if (k) { char *p = str_cat(b, id >= B_ENG && id != A_P4 ? "B " : "A "); str_cat(p, k == 4 ? ENG_P4[e % NENG] : ENG_P[e][k - 1]); return b; }
    if (id == I_L1RATE || id == I_L2RATE) return PD[rate_id(id)].name;
    if (item_patch(id)) return PD[id].name;
    switch (id) {
    case G_MIDICH: return "MIDI Channel";
    case G_BPM: return "Tempo";
    case G_CLOCK: return "Clock";
    case G_SYNC: return "Sync Out";
    case G_L3_RATE: return set.l3[L3_SYNC] ? "Division" : "Rate";   /* (the view says LFO 3) */
    case G_L3_DEP: return "Depth";
    case G_L3_SHP: return "Shape";
    case G_L3_DST: return "Dest";
    case G_L3_SYNC: return "Sync";
    case G_OCT: return "Keys Octave";
    case G_CPU: return "CPU Load";
    case G_THEME: return "Theme";
    case G_FONT: return "Font";
    case G_GRID: return "LFO Grid";
    case G_CLICK: return "Metronome";
    case G_ACCEL: return "Knob Accel";
    case G_GR_PRE: return "Groove Preset";
    case G_UI: return "UI Mode";
    case G_ASK: return "Ask at Start";
    case G_ZOOM: return "Loupe";
    case G_CON: return "Contrast";
    case G_NORM: return "Auto Level";
    case G_BRI: return "Brightness";
    case G_QLFO: return "LFO Held = LFO";
    case G_ASAVE: return "Autosave";
    case G_RS_GO: return "Bounce to Osc C";
    case G_MUTATE: return "Mutate";
    case G_MU_LOCK: return "Mutate Lock";
    case G_WOB_RCP: return "Wobble Recipe";
    case G_RS_LEN: return "Rec Length";
    case G_DEEP: return "Deep Bass";
    case G_RST: return "Last Stop";
    case G_MLEARN: return "MIDI Learn";
    case G_MMAP: return "CC Map";
    case G_MSTART: return "Start / Stop";
    case G_MPROG: return "Program Change";
    case G_MCLK: return "MIDI Out";
    case I_ABMIX: return "A / B Mix";
    case G_MIDIMON: return "MIDI In";
    case G_CLEAR: return "Clear Pattern";
    case G_SQ_STEP: return "Step";
    case G_SQ_NOTE: return "Note";
    case G_SQ_TYPE: return "Step Type";
    case G_SQ_PROB: return "Probability";
    case G_SQ_COND: return "Trig Condition";
    case G_SQ_LKP: return "P-Lock";
    case G_SQ_LKV: return "Lock Value";
    case G_SQ_PAT: return "Pattern";
    case G_SQ_COPY: return "Copy / Paste";
    case G_SQ_CHAIN: return "Chain";
    case G_SQ_CHPOS: return "Chain Place";
    case G_SQ_CHPAT: return "Chain Pattern";
    case G_SQ_LEN: return "Pattern Length";
    case G_SQ_GATE: return "Note Length";
    case G_SQ_PRESET: return "Preset";
    case G_DK_LVL: return "Level";
    case G_DK_TUNE: return "Tune";
    case G_DK_DEC: return "Decay";
    case G_DK_TONE: return "Tone";
    case G_DK_TRK: return "Instrument";
    case G_DK_STEP: return "Step";
    case G_DK_HIT: return "Hit";
    case G_DK_PROB: return "Probability";
    case G_DK_COND: return "Trig Condition";
    case G_DK_PAT: return "Pattern";
    case G_DK_PRE: return "Preset";
    case G_DK_LEN: return "Pattern Length";
    case G_DK_KIT: return "Kit";
    case G_DK_VOL: return "Drum Volume";
    case G_DK_MODE: return "Plays";
    case G_SQ_ON: return "Sequence";
    case G_NEWSONG: return "New Song";
    case G_DK_SWING: return "Swing";
    case G_DK_KSAT: return "Kick Drive";
    case G_DK_SNAP: return "Snare Snappy";
    case G_DK_ECHO: return "Dub Echo";
    case G_SQ_RATE: return "Rate";
    case G_SQ_SWING: return "Swing";
    case G_GR_STYLE: return "Drum Style";
    case G_GR_DENS: return "Drum Density";
    case G_GR_VAR: return "Variation";
    case G_GR_FILL: return "Fill";
    case G_GR_SCALE: return "Scale";
    case G_GR_ROOT: return "Root";
    case G_GR_BDENS: return "Bass Density";
    case G_GR_BOCT: return "Bass Octaves";
    case G_GR_BSLIDE: return "Bass Slides";
    case G_GR_KICK: return "Bass + Kick";
    case G_GR_LEN: return "Length (both)";
    case G_AR_ON: return "Arp";
    case G_AR_MODE: return "Mode";
    case G_AR_RATE: return "Rate";
    case G_AR_OCT: return "Octaves";
    case G_AR_GATE: return "Gate";
    case G_LV_FLT: return "DJ Filter";
    case G_LV_PUMP: return "Pump";
    case G_LV_STUT: return "Stutter";
    case G_LV_TAPE: return "Tape Stop";
    case G_LV_PRATE: return "Pump Rate";
    case G_LV_FRES: return "Filter Reso";
    case G_MC1: case G_MC2: case G_MC3: case G_MC4: { const char *n = mc_name(id - G_MC1); static const char *const MN[4] = {"Macro 1", "Macro 2", "Macro 3", "Macro 4"}; return n[0] == 'M' && n[2] == 0 ? MN[id - G_MC1] : n; }   /* (1.2.14b: its name: GROWL, SPACE...) */
    case G_MC_DST: return "Target";
    case G_MC_AMT: return "Amount";
    case G_EQ_F: return "Frequency";
    case G_EQ_G: return "Gain";
    case G_EQ_T: return "Shape";
    case G_EQ_Q: return "Width (Q)";
    default: return "";
    }
}
static const char *item_sname(uint32_t id)
{
    uint32_t e;
    int k = osc_pk(id, &e);
    if (k) return k == 4 ? ENG_P4[e % NENG] : ENG_P[e % NENG][k - 1];   /* (P4: its own table; 1.0.34, ENG_P[e][3] ran past the last engine) */
    switch (id) {                               /* (1.2.14b: short names for the small cells) */
    case G_CLEAR: return "Clear";
    case G_SQ_CHAIN: return "Chain";
    case G_SQ_CHPOS: return "Ch.Pos";
    case G_SQ_CHPAT: return "Ch.Pat";
    case G_SQ_LKP: return "P-Lock";
    case G_SQ_LKV: return "Lock V.";
    case G_MU_LOCK: return "M.Lock";
    case G_WOB_RCP: return "Recipe";
    case G_CLICK: return "Click";
    case G_GR_KICK: return "Kick";
    default: break;
    }
    if (id == I_L1RATE || id == I_L2RATE) return "Rate";
    if (item_patch(id)) return PD[id].sname;
    if (id >= G_GR_STYLE && id <= G_GR_LEN) { static const char *const GS[11] = {"Style", "Dens", "Var", "Fill", "Scale", "Root", "B.Dens", "Oct", "Slide", "Kick", "Steps"}; return GS[id - G_GR_STYLE]; }
    if (id == G_MUTATE) return "Mutate";
    if (id == G_MU_LOCK) return "Lock";
    if (id == G_WOB_RCP) return "Recipe";
    return id == G_MIDICH ? "MIDI" : id == G_BPM ? "BPM" : id == G_CLOCK ? "Clock" : id == G_OCT ? "Oct" : id == G_THEME ? "Theme" : id == G_FONT ? "Font" : id == G_GRID ? "Grid" : id == G_CLICK ? "Click" : id == G_ACCEL ? "Accel" : id == G_GR_PRE ? "Preset" : id == G_UI ? "UI" : id == G_ASK ? "Ask" : id == G_ZOOM ? "Loupe" : id == G_CON ? "Contrast" : id == G_NORM ? "Level" : id == G_BRI ? "Bright" : id == G_QLFO ? "LFO Held" : id == G_ASAVE ? "Autosave" : id == G_RS_GO ? "Bounce" : id == G_RS_LEN ? "Length" : id == G_DEEP ? "Deep" : id == G_MLEARN ? "Learn" : id == G_MMAP ? "CC Map" : id == I_ABMIX ? "A/B" : id == G_SQ_TYPE ? "Type" : id == G_SQ_PROB ? "Prob" : id == G_SQ_COND ? "Cond" : id == G_SQ_PAT ? "Pat" : id == G_SQ_LEN || id == G_DK_LEN ? "Steps" : id == G_SQ_GATE ? "Note Len" : id == G_DK_LVL ? "Lvl" : id == G_DK_DEC ? "Dec" : id == G_DK_TRK ? "Instr" : id == G_DK_PROB ? "Prob" : id == G_DK_COND ? "Cond" : id == G_DK_PAT ? "Pat" : id == G_DK_VOL ? "Vol" : id == G_AR_OCT ? "Oct" : item_name(id);
}
static const char *row_sname(const view_t *v, uint32_t id)   /* ... in a cell: HOME's rows come from four pages, so each says whose it is */
{
    if (v->lay == LY_PLAY) switch (id) {
    case S_LVL: return "Sub";
    case DR_AMT: return "Drive";
    case DL_MIX: return "Delay";
    case MS_VOL: return "Volume";
    }
    return item_sname(id);
}
static uint32_t ilog2q8(uint32_t x)             /* log2(x) in Q8, x >= 1 */
{
    uint32_t m = 31;
    while (!(x >> m)) m--;
    return (m << 8) | (m >= 8u ? (x >> (m - 8u)) & 255u : (x << (8u - m)) & 255u);
}
/* a destination's name: the oscillators' with their engine's words (A WAVE, B DETUNE...) */
static const char *dst_name(uint32_t d)
{
    static char nb[2][20];
    static uint32_t t;
    uint32_t o = d == D_BP1 || d == D_BP2 || d == D_BP3 ? OSC_B : 0u;
    int32_t k = d == D_AP1 || d == D_BP1 ? 0 : d == D_AP2 || d == D_BP2 ? 1 : d == D_AP3 || d == D_BP3 ? 2 : -1;
    if (k >= 0) {
        char *p = nb[t ^= 1u];
        str_cat(str_cat(p, o ? "B " : "A "), ENG_P[(uint32_t)patch[A_ENG + o] % NENG][k]);
        return p;
    }
    if (d == D_AP4 || d == D_BP4) {             /* (the 4th: FOLD, or RING on CS) */
        char *p = nb[t ^= 1u];
        str_cat(str_cat(p, d == D_BP4 ? "B " : "A "), ENG_P4[(uint32_t)patch[d == D_BP4 ? B_ENG : A_ENG] % NENG]);
        return p;
    }
    return d < ND ? L_DST[d] : "";
}
static int dst_on(uint32_t d)                   /* an oscillator that is off is not offered */
{
    if (d == D_ALVL || d == D_AP1 || d == D_AP2 || d == D_AP3 || d == D_AP4 || d == D_APIT) return patch[A_LVL] || patch[X_MODE] == 1;
    if (d == D_BLVL || d == D_BP1 || d == D_BP2 || d == D_BP3 || d == D_BP4 || d == D_BPIT) return patch[B_LVL] || patch[X_MODE];
    if (d == D_GATE) return patch[ST_ON];       /* an effect that is off is not offered either */
    if (d >= D_CRBITS && d <= D_CRMIX) return patch[CR_ON];
    if (d >= D_CHRATE && d <= D_CHMIX) return patch[CH_ON];
    if (d >= D_DLFB && d <= D_DLMIX) return patch[DL_ON];
    if (d >= D_RVSIZE && d <= D_RVMIX) return patch[RV_ON];
    if (d == D_CPAMT) return patch[CP_ON];
    if (d >= D_PHRATE && d <= D_PHMIX) return patch[PH_ON];
    return 1;
}
static int32_t dst_step(int32_t v, int32_t d)
{
    int32_t i, at = 0;
    for (i = 0; i < ND; i++) if (DST_ORDER[i] == v) at = i;
    while (d) {
        int32_t s = d > 0 ? 1 : -1;
        for (i = at + s; i >= 0 && i < ND && !dst_on(DST_ORDER[i]); i += s) {}
        if (i < 0 || i >= ND) break;
        at = i;
        d -= s;
    }
    return DST_ORDER[at];
}

static void item_text(uint32_t id, char *b)
{
    int32_t v = item_get(id);
    uint32_t e, rid = id == I_L1RATE || id == I_L2RATE ? rate_id(id) : id;
    int k = osc_pk(id, &e);
    *b = 0;
    if (k) {
        int32_t q = v * 258;
        if (e == E_ANALOG && k == 1) {
            static const char *const W[4] = {"Sine", "Tri", "Saw", "Square"};
            if ((v * 3) % 127 != 0) *b++ = '~';
            str_cat(b, W[(v * 3 + 63) / 127]);
        } else if (e == E_KICK && k == 1) { b = str_cat(b, "+"); b = fmt_u(b, (uint32_t)v * 48u / 127u, 0); str_cat(b, " st"); }   /* 808: PUNCH, DROP */
        else if (e == E_KICK && k == 2) { b = fmt_u(b, 5u + (uint32_t)(((uint64_t)q * q * 295u) >> 30), 0); str_cat(b, " ms"); }
        else if (e == E_CS && k == 1) {          /* CS WAVE: SAW, BOTH, PULSE (~ in between) */
            static const char *const W[3] = {"Saw", "Both", "Pulse"};
            str_cat(b, W[(v * 2 + 63) / 127]);
        } else if (e == E_CS && k == 2) {          /* CS DETUNE: the two channels apart, cents */
            uint32_t c = (uint32_t)(((uint64_t)q * q * 350u) >> 30);   /* (tenths: 0 .. 350) */
            b = fmt_u(b, c / 10u, 0); *b++ = '.'; b = fmt_u(b, c % 10u, 0); str_cat(b, " ct");
        }
        else if (e == E_WAVE && k == 2) str_cat(b, L_WT[q >> 12]);
        else if (e == E_FM && k == 2) {          /* FM RATIO: operator 2's, then 3's and 4's when the ALGO uses them */
            b = str_cat(b, L_RATIO[q >> 11]);
            if (patch[id >= B_ENG ? B_P4 : A_P4] >= 16) {
                const uint16_t *r = FM_R34[q >> 11];
                uint32_t j;
                for (j = 0; j < 2u; j++) { *b++ = ' '; b = fmt_u(b, r[j] >> 8, 0); if (r[j] & 255u) { *b++ = '.'; b = fmt_u(b, (r[j] & 255u) * 10u >> 8, 0); } }
            }
        } else if (e == E_FM && k == 4) str_cat(b, L_ALG[v >> 4]);
        else if (e == E_GROWL && k == 4) str_cat(b, L_GRT[v >> 4]);
        else if (e == E_ADD && k == 4) str_cat(b, L_ADR[v >> 4]);
        else if (e == E_GROWL && k == 2) {      /* VOWEL: U O A E I, and the glide between two */
            int32_t pos = q * 4, vi = pos >> 15, fr = pos & 32767;
            if (vi > 3) { vi = 3; fr = 32767; }
            *b++ = "UOAEI"[vi];
            if (fr > 28672) b[-1] = "UOAEI"[vi + 1];
            else if (fr > 4096) { *b++ = '>'; *b++ = "UOAEI"[vi + 1]; }
            *b = 0;
        } else if (e == E_ADD && k == 2) { b = fmt_u(b, 1u + (((uint32_t)q * 7u) >> 15), 0); str_cat(b, " Harm"); }
        else if (e == E_ADD && k == 3) {
            if (!v) str_cat(b, "All");
            else { b = str_cat(b, v < 64 ? "Odd " : "Even "); b = fmt_u(b, (uint32_t)(v < 64 ? v : v - 63) * 100u / 64u, 0); str_cat(b, "%"); }
        }
        else if (e == E_PHASE && k == 2) str_cat(b, L_PDT[(q * 6) >> 15]);
        else if (e == E_SYNC && k == 1) { uint32_t r = 10u + (uint32_t)v * 70u / 127u; b = str_cat(b, "x"); b = fmt_u(b, r / 10u, 0); *b++ = '.'; fmt_u(b, r % 10u, 0); }
        else { b = fmt_u(b, (uint32_t)v * 100u / 127u, 0); str_cat(b, "%"); }
        return;
    }
    if (!item_patch(rid)) {
        switch (id) {
        case G_MIDICH: if (v) fmt_u(b, (uint32_t)v, 2); else str_cat(b, "Omni"); break;
        case G_BPM: b = fmt_u(b, (uint32_t)v / 10u, 0); *b++ = '.'; b = fmt_u(b, (uint32_t)v % 10u, 0); str_cat(b, " BPM"); break;
        case G_CLOCK: str_cat(b, v ? "MIDI" : "Internal"); break;
        case G_SYNC: str_cat(b, v ? "PO / Volca (left)" : "Off"); break;
        case G_L3_RATE: lk_text(set.l3[L3_SYNC] ? L1_DIV : L1_RATE, v, b); break;   /* (shown as LFO 1's are) */
        case G_L3_DEP: lk_text(L1_DEP, v, b); break;
        case G_L3_SHP: lk_text(L1_SHP, v, b); break;
        case G_L3_DST: str_cat(b, dst_name((uint32_t)v)); break;
        case G_L3_SYNC: lk_text(L1_SYNC, v, b); break;
        case G_OCT: fmt_s(b, v - 3); break;
        case G_THEME: { static const char *const TN[NSTUDIO_THEMES] = {"Daylight", "Midnight", "Braun Amber", "Matcha Paper", "Acid Lab", "Crimson Tape"}; str_cat(b, TN[(uint32_t)v % NSTUDIO_THEMES]); break; }
        case G_GRID: str_cat(b, v ? "Straight" : "All (T, D)"); break;
        case G_CLICK: str_cat(b, v == 2 ? "While Playing" : v ? "While Recording" : "Off"); break;   /* (1.2.11b: the id was PRESETS ALL / FAVORITES, kept on K2 in the lists) */
        case G_ACCEL: str_cat(b, v == 3 ? "Ultra" : v == 2 ? "Fast" : v ? "On" : "Off"); break;
        case G_GR_PRE: str_cat(b, v ? GRP[(uint32_t)(v - 1) % NGRP].name : "- (turn)"); break;
        case G_UI: str_cat(b, v ? "Shift (3 columns)" : "Classic"); break;
        case G_ASK: str_cat(b, v ? "Yes" : "No"); break;
        case G_ZOOM: str_cat(b, v ? "On (big type)" : "Off"); break;
        case G_RS_GO: {
            char *q;
            if (rs_want) { q = str_cat(b, "Rec "); q = fmt_u(q, rs_pos * 10u / RS_RATE / 10u, 0); *q++ = '.'; q = fmt_u(q, rs_pos * 10u / RS_RATE % 10u, 0); str_cat(q, " s"); }
            else if (rs_desc.len) { q = str_cat(b, "Done "); q = fmt_u(q, rs_desc.len / RS_RATE, 0); str_cat(q, " s \xB7 Turn x2"); }
            else str_cat(b, "Turn x2");
            break;
        }
        case G_RS_LEN: { char *q = fmt_u(b, 2u + (uint32_t)v, 0); str_cat(q, " s"); break; }
        case G_MUTATE: if (!v) str_cat(b, "Off"); else { char *q = fmt_u(b, (uint32_t)v * 100u / 127u, 0); str_cat(q, " %"); } break;
        case G_MU_LOCK: { static const char *const L[4] = {"None", "Engines", "Filter", "Both"}; str_cat(b, L[v & 3]); break; }
        case G_WOB_RCP: { static const char *const L[5] = {"-", "Yoy", "Wub", "Neuro", "Talk"}; str_cat(b, L[(uint32_t)v % 5u]); break; }
        case G_QLFO: str_cat(b, v ? "LFO 2" : "LFO 1"); break;
        case G_ASAVE: str_cat(b, v ? "Every Minute" : "Off"); break;
        case G_BRI: str_cat(b, v == 3 ? "Max" : v == 2 ? "Bright" : v == 1 ? "Normal" : "Eco"); break;
        case G_NORM: str_cat(b, v ? "On (even level)" : "Off"); break;
        case G_DEEP: str_cat(b, v == 4 ? "Deep + Harmonics" : v == 3 ? "Sub Harmonics" : v == 2 ? "Max (+7 dB under 90 Hz)" : v ? "Deep (+4 dB)" : "Off"); break;
        case G_CON: str_cat(b, v == 2 ? "Max (deep black)" : v ? "High" : "Normal"); break;
        case G_RST: if (set.cr[15] && !rst_bad) { char *q = str_cat(b, "Crash "); hex8(q, cr_u32(set.cr)); } else str_cat(b, rst_why); break;   /* (1.2.3b: the last crash, kept) */
        case G_MLEARN: str_cat(b, ml_state == 1u ? "Turn a knob" : ml_state == 2u ? "Send a CC" : "Off"); break;
        case G_MMAP: if (v) { b = fmt_u(b, (uint32_t)v, 0); str_cat(b, v > 1 ? " CCs \xB7 Left: clear" : " CC \xB7 Left: clear"); } else str_cat(b, "Empty"); break;
        case G_MSTART: str_cat(b, v ? "Plays the Seq" : "Ignored"); break;
        case G_MPROG: str_cat(b, v ? "Loads a Preset" : "Ignored"); break;
        case G_MCLK: { static const char *const L[4] = {"Off", "Clock", "Keys", "Keys + Clock"}; str_cat(b, L[v & 3]); break; }   /* (1.2.4b: the keys too; CLOCK: the internal tempo) */
        case I_ABMIX:
            if (v == 64) { str_cat(b, "A = B"); break; }
            b = str_cat(b, "A "); b = fmt_u(b, (uint32_t)(v <= 64 ? 100 : (127 - v) * 100 / 63), 0);
            b = str_cat(b, "% B "); b = fmt_u(b, (uint32_t)(v >= 64 ? 100 : v * 100 / 64), 0); str_cat(b, "%"); break;
        case G_FONT: { static const char *const FN[NFONT] = {"Sans", "Outfit", "Tektur"}; str_cat(b, FN[(uint32_t)v % NFONT]); break; }
        case G_CPU:                             /* each core's share of a block, and the governor's step */
            b = str_cat(b, "C0 "); b = fmt_u(b, ks_load[0], 0); b = str_cat(b, "%");
            if (dual_on) { b = str_cat(b, " C1 "); b = fmt_u(b, ks_load[1], 0); b = str_cat(b, "%"); }
            if (ks_shed) { b = str_cat(b, " \xB7 -"); fmt_u(b, ks_shed, 0); }
            break;
        case G_MIDIMON: {                       /* the last channel message in (status, data 1, data 2, in hex), then the last system one (FA start, FB continue, FC stop...): what a sequencer sends when it stops */
            static const char HX[] = "0123456789ABCDEF";
            if (!mm_n && !mm_rn) { str_cat(b, "None yet"); break; }
            if (mm_n) { *b++ = HX[mm_st >> 4]; *b++ = HX[mm_st & 15u]; *b++ = ' '; *b++ = HX[mm_d1 >> 4]; *b++ = HX[mm_d1 & 15u]; *b++ = ' '; *b++ = HX[mm_d2 >> 4]; *b++ = HX[mm_d2 & 15u]; }
            if (mm_rn) { if (mm_n) { *b++ = ' '; *b++ = '\xB7'; *b++ = ' '; } *b++ = HX[mm_rt >> 4]; *b++ = HX[mm_rt & 15u]; }
            *b = 0;
            break;
        }
        case G_CLEAR: str_cat(b, clr_arm && fm1_ms - clr_ms <= 3000u ? "Again!" : "Turn x2"); break;
        case G_SQ_STEP: b = fmt_u(b, (uint32_t)v + 1u, 2); b = str_cat(b, "/"); fmt_u(b, sq_pat()->len, 2); break;
        case G_SQ_NOTE:
            if (!(*sq_fp(perf.cur, sq_cur_step) & SF_ON)) { str_cat(b, "Rest"); break; }
            b = str_cat(b, NOTE_N[v % 12]); fmt_u(b, 1u + (uint32_t)v / 12u, 0); break;
        case G_SQ_TYPE: str_cat(b, L_SQTYPE[v % 5]); break;
        case G_SQ_PROB: b = fmt_u(b, (uint32_t)v, 0); str_cat(b, "%"); break;
        case G_SQ_COND: case G_DK_COND: str_cat(b, SC_NAME[(uint32_t)v % NSC]); break;
        case G_SQ_LKP: str_cat(b, PLB_NAME[(uint32_t)v % NPKB]); break;
        case G_SQ_LKV: if (v < PD[PB_ID[sq_lkp % NPKB]].lo) str_cat(b, "Off"); else lk_text(PB_ID[sq_lkp % NPKB], v, b); break;
        case G_SQ_GATE: {
            static const char *const GN[16] = {"1/2 Step", "1/8 Step", "1/4 Step", "3/4 Step", "1 Step", "2 Steps", "3 Steps", "4 Steps",
                                               "6 Steps", "8 Steps", "12 Steps", "16 Steps", "24 Steps", "32 Steps", "64 Steps", "Hold (tie)"};
            str_cat(b, GN[(uint32_t)v & 15u]); break;
        }
        case G_SQ_PRESET: case G_DK_PRE:
            if (!v) { str_cat(b, "My Pattern"); break; }
            b = str_cat(b, id == G_SQ_PRESET ? SQP[(uint32_t)(v - 1) % NSQP].name : DKP[(uint32_t)(v - 1) % NDKP].name);
            b = str_cat(b, " \xB7 ");
            fmt_u(b, pre_size(id == G_SQ_PRESET ? sq_len() : dk_len()), 0);
            break;
        case G_DK_LVL: case G_DK_DEC: case G_DK_TONE: case G_DK_VOL: fmt_u(b, (uint32_t)v, 0); break;
        case G_DK_TUNE: if (v) fmt_s(b, v); else str_cat(b, "0"); break;
        case G_DK_TRK: str_cat(b, dk_tname((uint32_t)v)); break;
        case G_DK_STEP: b = fmt_u(b, (uint32_t)v + 1u, 2); b = str_cat(b, "/"); fmt_u(b, dk_len(), 2); break;
        case G_DK_HIT: str_cat(b, v == 2 ? "Accent" : v ? "On" : "Off"); break;
        case G_DK_PROB: b = fmt_u(b, DK_PROB[15 - (v & 15)], 0); str_cat(b, "%"); break;
        case G_DK_PAT: b = str_cat(b, "P"); fmt_u(b, (uint32_t)v + 1u, 0); break;
        case G_DK_LEN: b = fmt_u(b, (uint32_t)v, 0); str_cat(b, " Steps"); break;
        case G_DK_KIT: str_cat(b, dk_kname((uint32_t)v)); break;
        case G_DK_KSAT: case G_DK_SNAP: if (v) fmt_u(b, (uint32_t)v, 0); else str_cat(b, "Off"); break;
        case G_DK_ECHO: str_cat(b, v ? "On" : "Off"); break;
        case G_SQ_ON: str_cat(b, v == 2 ? "On \xB7 keys transpose" : v ? "On \xB7 keys play" : "Off (bass live)"); break;
        case G_NEWSONG: str_cat(b, new_arm == 2u ? "Turn again: erases all" : "Turn x2"); break;
        case G_DK_MODE: str_cat(b, v == 2 ? "Bass Only" : v ? "Drums Only" : "Bass + Drums"); break;
        case G_DK_SWING: if (v) { b = fmt_u(b, 50u + (uint32_t)v / 2u, 0); str_cat(b, "%"); } else str_cat(b, "Off"); break;
        case G_SQ_PAT: { const char *nm = sq_name((uint32_t)v); b = str_cat(b, "P"); b = fmt_u(b, (uint32_t)v + 1u, 2); if (nm[0]) { b = str_cat(b, " "); str_cat(b, nm); } break; }
        case G_SQ_LEN: b = fmt_u(b, (uint32_t)v, 0); str_cat(b, " Steps"); break;
        case G_SQ_COPY:
            if (sq_paste_arm && fm1_ms - sq_paste_ms <= 3000u) { str_cat(b, "Left again: paste"); break; }
            if (sq_clip < SQ_NPAT) { b = str_cat(b, "P"); b = fmt_u(b, sq_clip + 1u, 2); str_cat(b, " \xB7 Left: paste"); }   /* (right: COPY) */
            else str_cat(b, "Right: copy");
            break;
        case G_SQ_CHAIN: {                      /* OFF, or the CHAIN: 1 2 2 3 ... */
            uint32_t i;
            if (!v) { str_cat(b, sqy.chain[0] < SQ_NPAT ? "Off (kept)" : "Off"); break; }
            b = str_cat(b, "On");
            for (i = 0; i < SQ_NCH && sqy.chain[i] < SQ_NPAT && i < 8u; i++) { b = str_cat(b, i ? " " : " "); b = fmt_u(b, sqy.chain[i] + 1u, 0); }
            if (i == 8u && sqy.chain[8] < SQ_NPAT) str_cat(b, "..");
            break;
        }
        case G_SQ_CHPOS: b = fmt_u(b, (uint32_t)v + 1u, 0); str_cat(b, sq_chain_on() && sq_play && sq_chi == (uint8_t)v ? " / 16 \xB7 playing" : " / 16"); break;
        case G_SQ_CHPAT: if (v < 0) str_cat(b, "End"); else { b = str_cat(b, "P"); fmt_u(b, (uint32_t)v + 1u, 2); } break;
        case G_SQ_RATE: case G_AR_RATE: str_cat(b, L_SRATE[v % 6]); break;
        case G_SQ_SWING: if (v) { b = fmt_u(b, 50u + (uint32_t)v / 2u, 0); str_cat(b, "%"); } else str_cat(b, "Off"); break;
        case G_GR_STYLE: str_title(b, DKP[(uint32_t)(v - 1) % NDKP].name); break;
        case G_GR_FILL: { static const char *const FL[4] = {"Off", "Light", "Medium", "Big"}; str_cat(b, FL[v & 3]); break; }
        case G_GR_SCALE: { static const char *const SC[8] = {"Off (all notes)", "Minor", "Major", "Dorian", "Phrygian", "Min Penta", "Harm Minor", "Blues"}; str_cat(b, SC[v & 7]); break; }
        case G_GR_ROOT: { static const char *const NN[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; str_cat(b, NN[(uint32_t)v % 12u]); break; }
        case G_GR_KICK: { static const char *const KK[3] = {"Free", "On the Kicks", "Between Kicks"}; str_cat(b, KK[(uint32_t)v % 3u]); break; }
        case G_GR_LEN: str_cat(fmt_u(b, 16u << v, 0), " Steps"); break;
        case G_GR_DENS: case G_GR_VAR: case G_GR_BDENS: case G_GR_BOCT: case G_GR_BSLIDE: fmt_u(b, (uint32_t)v, 0); break;
        case G_AR_ON: str_cat(b, v ? "On" : "Off"); break;
        case G_AR_MODE: str_cat(b, L_ARMODE[v % 5]); break;
        case G_AR_OCT: fmt_u(b, (uint32_t)v + 1u, 0); break;
        case G_AR_GATE: b = fmt_u(b, (uint32_t)v * 10u, 0); str_cat(b, "%"); break;
        case G_LV_FLT:
            if (!v) { str_cat(b, "Off"); break; }
            b = str_cat(b, v < 0 ? "Low Pass " : "High Pass ");
            b = fmt_u(b, (uint32_t)(v < 0 ? -v : v) * 100u / 64u, 0); str_cat(b, "%"); break;
        case G_LV_STUT: { static const char *const ST[6] = {"Off", "1/4", "1/8", "1/16", "1/32", "1/64"}; str_cat(b, ST[v % 6]); break; }
        case G_LV_TAPE: if (!v) str_cat(b, "Off"); else if (v >= 127) str_cat(b, "Stop"); else { b = str_cat(b, "Slow "); b = fmt_u(b, (uint32_t)v * 100u / 127u, 0); str_cat(b, "%"); } break;
        case G_LV_PRATE: { static const char *const PR[4] = {"1/4", "1/8", "1/2", "1 Bar"}; str_cat(b, PR[v & 3]); break; }
        case G_LV_PUMP: case G_LV_FRES: case G_MC1: case G_MC2: case G_MC3: case G_MC4:
            if (id == G_LV_PUMP && !v) { str_cat(b, "Off"); break; }
            b = fmt_u(b, (uint32_t)v * 100u / 127u, 0); str_cat(b, "%"); break;
        case G_MC_DST: str_cat(b, v ? dst_name((uint32_t)v) : "-"); break;
        case G_MC_AMT: b = v ? fmt_s(b, v * 100 / 64) : fmt_u(b, 0, 0); str_cat(b, "%"); break;
        case G_EQ_F: { uint32_t h = KS_EQ_HZ[v % 48]; if (h < 1000u) { b = fmt_u(b, h, 0); str_cat(b, " Hz"); } else { b = fmt_u(b, h / 1000u, 0); *b++ = '.'; b = fmt_u(b, h / 100u % 10u, 0); str_cat(b, " kHz"); } break; }
        case G_EQ_G: b = v ? fmt_s(b, v) : fmt_u(b, 0, 0); str_cat(b, " dB"); break;
        case G_EQ_T: str_cat(b, L_EQT[v % NEQT]); break;
        case G_EQ_Q: { uint32_t q = KS_EQ_Q10[v & 7]; b = str_cat(b, "Q "); b = fmt_u(b, q / 10u, 0); *b++ = '.'; fmt_u(b, q % 10u, 0); break; }
        }
        return;
    }
    if (rid == SM_SPEED) {                      /* (turned left past 100 %: faster, up to 400 %) */
        b = fmt_u(b, (v >= 0 ? 256u - (uint32_t)v * 230u / 127u : 256u + (uint32_t)(-v) * 12u) * 100u / 256u, 0);
        str_cat(b, v > 0 ? "% (slower)" : v < 0 ? "% (faster)" : "%");
        return;
    }
    if (rid == SM_START || rid == SM_END) {     /* (where it starts, where it ends, in % of the sample) */
        b = fmt_u(b, rid == SM_START ? (uint32_t)v * 100u / 128u : 100u - (uint32_t)v * 100u / 128u, 0);
        str_cat(b, "%");
        return;
    }
    switch (PD[rid].fmt) {
    case FM_PCT: b = fmt_u(b, (uint32_t)v * 100u / 127u, 0); str_cat(b, "%"); break;
    case FM_BIP: b = v ? fmt_s(b, v * 100 / 64) : fmt_u(b, 0, 0); str_cat(b, "%"); break;
    case FM_LIST: case FM_DIV: str_cat(b, PD[rid].list[(rid == L1_DIV || rid == L2_DIV) && set.grid ? DIV_NEAR[v & 15] : v]); break;
    case FM_DEST: str_cat(b, dst_name((uint32_t)v)); break;
    case FM_INT: if (v) fmt_s(b, v); else fmt_u(b, 0, 0); break;
    case FM_SEMI: b = v && PD[rid].lo < 0 ? fmt_s(b, v) : fmt_u(b, (uint32_t)(v < 0 ? -v : v), 0); str_cat(b, " st"); break;
    case FM_CENT: b = v ? fmt_s(b, v) : fmt_u(b, 0, 0); str_cat(b, " ct"); break;
    case FM_TIME: {
        uint32_t t = rid == V_GLIDE ? KS_GLIDE_MS10[v] : KS_ENV_MS10[v];
        if (rid == V_GLIDE && !v) { str_cat(b, "Off"); break; }
        if (t < 100u) { b = fmt_u(b, t / 10u, 0); *b++ = '.'; b = fmt_u(b, t % 10u, 0); str_cat(b, " ms"); }
        else if (t < 10000u) { b = fmt_u(b, t / 10u, 0); str_cat(b, " ms"); }
        else { b = fmt_u(b, t / 10000u, 0); *b++ = '.'; b = fmt_u(b, t / 1000u % 10u, 0); str_cat(b, " s"); }
        break;
    }
    case FM_CUT: {
        uint32_t hz = KS_CUT_HZ[v * 2];
        if (hz < 1000u) { b = fmt_u(b, hz, 0); str_cat(b, " Hz"); }
        else { b = fmt_u(b, hz / 1000u, 0); *b++ = '.'; b = fmt_u(b, hz / 100u % 10u, 0); str_cat(b, " kHz"); }
        break;
    }
    case FM_LFOHZ: {
        uint32_t h = KS_LFO_HZ100[v];
        b = fmt_u(b, h / 100u, 0); *b++ = '.'; b = fmt_u(b, h % 100u, 2); str_cat(b, " Hz");
        break;
    }
    case FM_VOL: {
        int32_t db;
        if (!v) { str_cat(b, "-Inf"); break; }
        db = (int32_t)(ilog2q8((uint32_t)(v * v)) - ilog2q8(10000u)) * 771 / 65536;   /* 10 log10(v^2/100^2) */
        b = db ? fmt_s(b, db) : fmt_u(b, 0, 0);
        str_cat(b, " dB");
        break;
    }
    }
}
static uint32_t item_frac(uint32_t id)          /* 0..256 for the bars */
{
    int32_t lo, hi, v = item_get(id);
    item_range(id, &lo, &hi);
    return hi > lo ? (uint32_t)((v - lo) * 256 / (hi - lo)) : 0u;
}

/* ---- the picture of the sound (PLAY page, when nothing plays): two cycles of A + B + sub */
static void preview_make(void)
{
    osc_t oa, ob;
    oscp_t qa = {0}, qb = {0};
    int32_t a[16], bb[16], pk = 1, i, j, la = lvl15(patch[A_LVL]), lb = lvl15(patch[B_LVL]), ls = lvl15(patch[S_LVL]);
    int32_t w[224];
    uint32_t ps = 0;
    memset(&oa, 0, sizeof oa);
    memset(&ob, 0, sizeof ob);
    qa.eng = (uint8_t)patch[A_ENG]; qa.p1 = patch[A_P1] * 258; qa.p2 = patch[A_P2] * 258; qa.p3 = patch[A_P3] * 258;
    qb.eng = (uint8_t)patch[B_ENG]; qb.p1 = patch[B_P1] * 258; qb.p2 = patch[B_P2] * 258; qb.p3 = patch[B_P3] * 258;
    qa.inc = 0xFFFFFFFFu / 112u;
    qb.inc = qa.inc;
    for (i = 0; i < 224; i += 16) {
        osc_render(&oa, &qa, a, 0, 16);
        osc_render(&ob, &qb, bb, 0, 16);
        for (j = 0; j < 16; j++) {
            int32_t x = mul15(a[j], la) + mul15(patch[X_MODE] == 1 ? mul15(a[j], bb[j]) : bb[j], lb);
            ps += qa.inc >> (2 - patch[S_OCT]);
            x += mul15(sin32(ps), ls);
            w[i + j] = x;
            if ((x < 0 ? -x : x) > pk) pk = x < 0 ? -x : x;
            if (i + j < 112) { prev_a[i + j] = (int16_t)clip(a[j], 32767); prev_b[i + j] = (int16_t)clip(bb[j], 32767); }
        }
    }
    for (i = 0; i < 112; i++) {                 /* the sub, one cycle */
        uint32_t ph = (uint32_t)i * (0xFFFFFFFFu / 112u);
        prev_s[i] = (int16_t)(patch[S_WAVE] == 0 ? sin32(ph) : patch[S_WAVE] == 1 ? tri32(ph + 0x40000000u)
                              : (ph < (patch[S_WAVE] == 2 ? 0x80000000u : 0x40000000u) ? -30000 : 30000));
    }
    pk = (32000 << 12) / pk;                     /* (a gain, Q12: no 64-bit division) */
    for (i = 0; i < 224; i++) prev_wave[i] = (int16_t)((w[i] * pk) >> 12);
}

#include "ksub_draw.c"

/* ================================================================ the panel */
static void led(uint32_t id, uint32_t lvl) { if (id < 41u) led_want[id] = (uint8_t)lvl; }
#if defined(DINGHY_HOST) || defined(KAWA_WASM)
static void leds_flush(void) { host_leds(led_want); }
#else
static void leds_flush(void)
{
    uint32_t p, r;
    for (p = 0; p < FM1_NCOL; p++) {
        uint8_t on = 0, dim = 0;
        for (r = 1; r < 5u; r++) {
            int8_t id = FM1_KEYMAP[r][p];
            if (id < 0 || id > 40) continue;
            if (led_want[id] == 2u) on |= (uint8_t)(1u << r);
            else if (led_want[id] == 1u) dim |= (uint8_t)(1u << r);
        }
        fm1_led[p] = on;
        fm1_led_dim[p] = dim;
    }
}
#endif
static void ui_leds(void)
{
    uint32_t i, beat = ((ks_beats >> 24) & 1u) == 0u && ((ks_beats >> 21) & 7u) < 2u;
    for (i = 0; i < 41u; i++) led_want[i] = 0;
    if (new_arm && fm1_ms - new_ms > 3000u) { new_arm = 0; g_force = 1; }
    { uint32_t sw = win && win != 8u && win != 9u;   /* (a SEL window; the PIANO ROLL is SEQ's) */
      for (i = 0; i < NPAGE; i++) led(PAGE_BTN[i], i == page && !sw && !(i == PG_FILT && filt_zone()) && !(i == PG_PRE && vcur[PG_PRE] != ARP_VIEW) ? 2u : 1u);
      led(BTN_SEL, sw || filt_zone() ? 2u : 1u); }   /* (a SEL window or the filter: SEL lit, not the page under it; 1.0.54) */
    led(BTN_PLAY, sq_play ? (beat ? 2u : 1u) : hold ? 1u : 0u);
    led(BTN_REC, sq_rec ? 2u : beat ? 1u : 0u);
    led(BTN_SAVE, page == PG_PRE && vcur[PG_PRE] != ARP_VIEW && !win ? 2u : 0u);   /* (SAVE and the sounds' lists) */
    if (sb_view()) {                            /* SEQ BASS: the white keys light on its steps that play, on the page shown */
        uint32_t len = sq_len(), base = sq_cur_step / 16u * 16u;
        for (i = 0; i < 16u; i++) if (base + i < len && (*sq_fp(perf.cur % SQ_NPAT, base + i) & SF_ON)) led(KEY_LED(PK_WHITE[i]), 2u);
    }
    if (dk_view()) {                            /* DRUMS: the white keys light where the chosen instrument hits on the page shown (a landmark, as the dots on the screen) */
        const dkpat_t *q = dk_pp();
        uint32_t len = dk_len(), t = dk_trk % NDK, base = dk_cur / 16u * 16u;
        for (i = 0; i < 16u; i++) if (base + i < len && (q->on[base + i] >> t & 1u)) led(KEY_LED(PK_WHITE[i]), 2u);
    }
    for (i = 0; i < 27u; i++) if (fm1_in.notes & (1u << i)) led(KEY_LED(i), 2u);
    leds_flush();
}

static void notes_all_off(void)
{
    uint32_t n;
    for (n = 0; n < 128u; n++) if (latched[n] || phys[n]) { if (phys[n] && (set.mclk & 2u)) midi_send(0x80u | (set.midich ? set.midich - 1u : 0u), n, 0); ev_push(EV_OFF, n, 0); latched[n] = phys[n] = 0; }
}
static void panic_all(void)                     /* PANIC (REC held, OCT- + OCT+, MIDI CC 123): every note, the FX PADS and FX LIVE, and the
                                                 * delay, reverb, chorus and dub echo emptied (1.0.36: an old echo kept playing behind) */
{
    notes_all_off();
    ev_push(EV_PANIC, 0, 0);
    pad_release_all();
    lfx_flt = 0; lfx_pump = 0; lfx_stut = 0; lfx_tape = 0; lfx_rev = 0; lfx_dive = 0;
    fx_flush = 2;
    toast("All notes off");
}
static void key_down(uint32_t n, uint32_t vel)
{
    uint32_t i, any = 0;
    if (sq_rec || (win == 8u && !sq_play)) {    /* REC (or the PIANO ROLL, stopped: 1.0.59): the key goes to the step (stopped: the cursor's, then the next; playing: the one now) */
        uint32_t k = perf.cur % SQ_NPAT, c = sq_play ? sq_now_step() : sq_cur_step % SQ_MAX;
        uint8_t *f = sq_fp(k, c);
        *sq_np(k, c) = (uint8_t)clampi((int32_t)n - 24, 0, 48);   /* (the note as heard: the step plays 24 + this; 1.0.44: it was n - 48 - 12 OCT, an octave under what was played at OCT -1) */
        if (sq_play) {
            *f = SF_ON;
            *sq_cp(k, c) &= 15u;
            *sq_pp(k, c) = 100;
            rec_hold.on = 1; rec_hold.n = (uint8_t)n; rec_hold.step = (uint8_t)c; rec_hold.at = ks_beats;
        } else {
            if (!(*f & SF_ON)) *f = SF_ON;
            sq_cur_step = (uint8_t)((c + 1u) % sq_len());
        }
        sq_edited();
        sqx_touch();
    }
    if (hold) {                                 /* a new phrase on a latched one: the old notes go */
        for (i = 0; i < 128u; i++) any |= phys[i];
        if (!any) for (i = 0; i < 128u; i++) if (latched[i]) { latched[i] = 0; ev_push(EV_OFF, i, 0); }
    }
    phys[n] = 1;
    ev_push(EV_ON, n, vel);
    if (set.mclk & 2u) midi_send(0x90u | (set.midich ? set.midich - 1u : 0u), n, vel);   /* (1.2.4b: MIDI OUT KEYS: the keys to a DAW, on the MIDI channel, 1 if OMNI) */
}
static void key_up(uint32_t n)
{
    if (rec_hold.on && rec_hold.n == n) {       /* REC LIVE: the note as long as the key was held (the nearest length) */
        uint32_t k = perf.cur % SQ_NPAT, held = (ks_beats + BEATS_WRAP - rec_hold.at) % BEATS_WRAP, i, best = 0;
        uint64_t q24 = (uint64_t)held * STEP_PB[sq_pat()->rate % 6u], bd = ~0ull;
        for (i = 0; i < 15u; i++) { uint64_t d = SQ_GL[i] > q24 ? SQ_GL[i] - q24 : q24 - SQ_GL[i]; if (d < bd) { bd = d; best = i; } }
        *sq_cp(k, rec_hold.step) = (uint8_t)((*sq_cp(k, rec_hold.step) & 15u) | best << 4);
        rec_hold.on = 0;
        sqx_touch();
    }
    if (!phys[n]) return;
    phys[n] = 0;
    if (set.mclk & 2u) midi_send(0x80u | (set.midich ? set.midich - 1u : 0u), n, 0);
    if (hold) latched[n] = 1;
    else ev_push(EV_OFF, n, 0);
}

static uint32_t rate_like(uint32_t id) { return id == I_L1RATE || id == I_L2RATE ? rate_id(id) : id; }
static uint32_t turn_id = I_NONE;
static uint32_t fx_on_of(uint32_t id)           /* the ON of the effect this setting belongs to (0: none) */
{
    if (id > DR_ON && id <= DR_MIX) return DR_ON;
    if (id > CR_ON && id <= CR_MIX) return CR_ON;
    if (id > CH_ON && id <= CH_MIX) return CH_ON;
    if ((id > DL_ON && id <= DL_MIX) || id == DL_TYPE) return DL_ON;
    if ((id > RV_ON && id <= RV_MIX) || id == RV_TYPE) return RV_ON;
    if (id > ST_ON && id <= ST_SMO) return ST_ON;
    if (id > CP_ON && id <= CP_PRATE) return CP_ON;
    if (id > PH_ON && id <= PH_MIX) return PH_ON;
    return 0;
}
static void lk_text(uint32_t id, int32_t v, char *b) { lk_fmt_id = (uint8_t)id; lk_fmt_v = (int8_t)v; lk_fmt_on = 1; item_text(id, b); lk_fmt_on = 0; }
static void edit_item(uint32_t id, int32_t d)
{
    int32_t lo, hi, v = item_get(id), step = 1;
    uint32_t k;
    if (id == I_NONE || id == G_CPU || id == G_MIDIMON || id == G_RST) return;
    if (id == G_CLEAR && ml_state == 1u) return;   /* (a button that erases: never learnt) */
    if (ml_state == 1u && id != G_MLEARN && id != G_MMAP) { ml_id = (uint8_t)id; ml_state = 2; toast("Learn: send a CC"); }
    if (id == G_SQ_NOTE && set.scale && d) {   /* (a scale: the note goes from one of its notes to the next) */
        int32_t n = v, st = d > 0 ? 1 : -1, c = d > 0 ? d : -d;
        while (c--) { do n += st; while (n > 0 && n < 48 && !in_scale(24 + n)); }
        item_set(id, clampi(n, 0, 48));
        return;
    }
    if (id == G_SQ_LEN && d) {                  /* PATTERN LENGTH: 1..8 one by one, then 12 16 24 32 48 64 (1.0.61) */
        static const uint8_t SL[14] = {1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 24, 32, 48, 64};
        int32_t j;
        for (j = 0; j < 13 && SL[j] < v; j++) {}
        j = d > 0 ? (SL[j] > v ? j : j + 1) : j - 1;
        item_set(id, SL[clampi(j, 0, 13)]);
        return;
    }
    if (sq_rec && sq_play && !dk_view()) {      /* REC while it plays: a SEQ BASS setting turned is locked on the step now (the sound keeps its own) */
        uint32_t w, rid = rate_like(id);
        for (w = 0; w < NPKB && PB_ID[w] != rid; w++) {}
        if (w < NPKB) { sq_lock_at(sq_now_step(), w, d); return; }
    }
    k = fx_on_of(id);                           /* an effect (or STEP) that is off comes on when its setting goes up */
    if (k && !patch[k] && d > 0) {
        char t[24];
        uint32_t f;
        patch[k] = 1;
        for (f = 0; f < NFXV && FX_ON[f] != k; f++) {}
        str_cat(str_cat(t, k == PH_ON ? "Phaser" : k == CH_ON ? "Chorus" : k == CP_ON ? "Compressor" : f < NFXV ? FX_TITLE[f] : "Step FX"), " on");
        toast(t);
    }
    if ((item_patch(id) && PD[id].fmt == FM_DEST) || id == G_L3_DST) { item_set(id, dst_step(v, d)); dpop_id = (uint8_t)id; dpop_ms = fm1_ms | 1u; return; }
    if (item_patch(id) && PD[id].list == L_SRC) { item_set(id, v + d); dpop_id = (uint8_t)id; dpop_ms = fm1_ms | 1u; return; }   /* (a source: the list too) */
    if (set.grid && (rate_like(id) == L1_DIV || rate_like(id) == L2_DIV)) {   /* STRAIGHT: from round to round */
        int32_t i, at = 0;
        if (vpop_id != (uint8_t)id || !vpop_ms) { item_text(id, vpop_before); vpop_id = (uint8_t)id; }
        vpop_ms = fm1_ms | 1u;
        for (i = 0; i < 9; i++) if (DIV_STRAIGHT[i] == DIV_NEAR[v & 15]) at = i;
        item_set(id, DIV_STRAIGHT[clampi(at + d, 0, 8)]);
        return;
    }
    if (id != G_CPU && (vpop_id != (uint8_t)id || !vpop_ms)) { item_text(id, vpop_before); vpop_id = (uint8_t)id; }
    vpop_ms = fm1_ms | 1u;
    if (id == A_ENG || id == B_ENG) {           /* the engines, in their order (FOLD and VOCAL gone) */
        int32_t i, at = 0;
        for (i = 0; i < (int32_t)NENGO; i++) if (ENG_ORDER[i] == v) at = i;
        item_set(id, ENG_ORDER[clampi(at + d, 0, (int32_t)NENGO - 1)]);
        return;
    }
    if (id == SM_SEL) {                         /* SAMPLE: the samples in order, RESAMPLE (its value kept: 16) last */
        int32_t i, at = 0;
        static const int8_t ORD[29] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 16};
        for (i = 0; i < 29; i++) if (ORD[i] == v) at = i;
        item_set(id, ORD[clampi(at + d, 0, 28)]);
        return;
    }
    {                                           /* WAVETABLE: the table (WAVE's 2nd setting) one per click: the 8 tables sit 16 values apart */
        uint32_t e2;
        if (osc_pk(id, &e2) == 4 && (e2 == E_FM || e2 == E_GROWL || e2 == E_ADD)) {   /* (and FM's ALGO, GROWL's TYPE, ADDITIVE's REGISTER: one per click) */
            item_set(id, clampi((v >> 4) + (d > 0 ? 1 : d < 0 ? -1 : 0), 0, 7) * 16);
            return;
        }
        if (osc_pk(id, &e2) == 2 && e2 == E_WAVE) {
            int32_t t = clampi(((v * 258) >> 12) + (d > 0 ? 1 : d < 0 ? -1 : 0), 0, 7);
            item_set(id, (t * 4096 + 257) / 258);    /* (the first value of table t) */
            return;
        }
    }
    item_range(id, &lo, &hi);
    if (id != turn_id || fm1_ms - last_turn_ms > 150u) turn_start_ms = fm1_ms;   /* (a turn that goes on: ULTRA speeds it up) */
    if (set.accel && hi - lo > 24 && id == turn_id) {   /* ACCEL: the faster the turn, the bigger the step */
        uint32_t dt = fm1_ms - last_turn_ms, held = fm1_ms - turn_start_ms;
        step = dt < 20u ? 6 : dt < 40u ? 4 : dt < 70u ? 2 : 1;
        if (step > 1) {                         /* (turned slowly: always one by one, whatever the mode) */
            if (set.accel >= 2u) step *= 2;
            if (set.accel == 3u && held > 1000u) step *= 1 + (int32_t)((held - 1000u) / 400u > 3u ? 3u : (held - 1000u) / 400u);   /* (ULTRA: after a second, up to 4 times more) */
            if (hi - lo <= 64 && step > (set.accel == 3u ? 6 : 3)) step = set.accel == 3u ? 6 : 3;   /* (short ranges: never past a few) */
        }
        if (hi - lo > 300) step = step > 1 ? step * (hi - lo) / 128 : 10;   /* (the tempo, in tenths: slowly, one BPM a click) */
    }
    turn_id = id;
    last_turn_ms = fm1_ms;
    item_set(id, v + d * step);
}
static void ask_load(uint32_t bank, uint32_t k)   /* load at once (SAVE held: UNDO brings the sound back) */
{
    if (bank && !up_valid(k)) { toast("Empty slot"); return; }
    pre_cur[bank] = (uint8_t)k;
    load_preset(bank, k);
    toast(pname);
}
static void preset_step(int32_t d)              /* bank A then the user's saved patches of bank B, round */
{
    uint32_t n = NFACTORY + NUSER, at = pend_on ? (pend_bank ? NFACTORY + pend_k : pend_k) : (set.bank ? NFACTORY + set.idx : set.idx);
    uint32_t st = d < 0 ? n - 1u : 1u, cnt = (uint32_t)(d < 0 ? -d : d);
    int fo = set.browse && fav_any();          /* (FAVORITES: only those; a TAG: only those) */
    if (pre_tag && !pre_count(0) && !pre_count(1)) { toast("No sound with that tag"); return; }
    while (cnt--) {
        uint32_t tries = n, bk, k;              /* (one round at most: FAVORITES and a TAG may leave none; 1.0.35, it looped for ever) */
        for (;;) {
            at = (at + st) % n; bk = at >= NFACTORY; k = bk ? at - NFACTORY : at;
            if ((!bk || up_valid(k)) && (!fo || fav_is(bk, k)) && pre_match(bk, k)) break;
            if (!--tries) { toast("No sound: favorites + tag"); return; }
        }
    }
    if (pad_ov) pad_release_all();             /* (a pad's saturation or crush: put back before the sound goes, not onto the next) */
    ask_load(at >= NFACTORY, at >= NFACTORY ? at - NFACTORY : at);
    if (win == 4u || win == 5u || win == 7u) mx_open();   /* (a MORPH window: from this sound now) */
}
/* PRESETS on SEQ: the patterns kept (the slots with something in them), then the library's, round. A library pattern is
 * tried in an empty slot, so none of yours is ever written over; it leaves again when the knob goes on, and stays, as a
 * pattern of yours, once it is changed or another page is worked on */
static int sq_empty(uint32_t k) { uint32_t i; for (i = 0; i < SQ_MAX; i++) if (*sq_fp(k, i) & SF_ON) return 0; return 1; }
static int dk_empty(const dkpat_t *q) { uint32_t i; for (i = 0; i < DK_MAX; i++) if (q->on[i]) return 0; return 1; }
static int pat_empty(int dr, uint32_t k) { return dr ? dk_empty(&dk.pat[k]) : sq_empty(k); }
static uint32_t pat_room(int dr, uint32_t cur)  /* the slot shown if it is empty, else the first empty one (none: how many there are) */
{
    uint32_t k, np = dr ? DK_NPAT : SQ_NPAT;
    if (pat_empty(dr, cur)) return cur;
    for (k = 0; k < np && !pat_empty(dr, k); k++) {}
    return k;
}
static void pat_step(int dr, int32_t d)
{
    uint32_t np = dr ? DK_NPAT : SQ_NPAT, n = np + (dr ? NDKP : NSQP), cur = dr ? dk.cur % DK_NPAT : perf.cur % SQ_NPAT, sel = dr ? dk_psel : sq_psel;
    uint32_t pat = dr ? G_DK_PAT : G_SQ_PAT, pre = dr ? G_DK_PRE : G_SQ_PRESET, room = sel ? cur : pat_room(dr, cur), at = sel ? np + sel - 1u : cur;
    uint32_t st = d < 0 ? n - 1u : 1u, cnt = (uint32_t)(d < 0 ? -d : d), i, was = 0;   /* (was: the slot shown had a pattern under the library's) */
    char b[40], t[48];
    if (sel && dr) was = dk_bk.ok && dk_bk.k == cur && !dk_empty(&dk_bk.p);
    else if (sel && sq_bk.ok && sq_bk.k == cur) for (i = 0; i < SQ_MAX; i++) was |= sq_bk.fl[i] & SF_ON;
    while (cnt--) {
        uint32_t tries = n;
        do { if (!tries--) return; at = (at + st) % n; } while (at < np ? (sel && at == cur ? !was : pat_empty(dr, at)) : room == np);
    }
    if (at < np) {
        if (sel) item_set(pre, 0);              /* (the slot as it was) */
        item_set(pat, (int32_t)at);
        item_text(pat, b); toast(b);
    } else {
        if (room != cur) item_set(pat, (int32_t)room);
        item_set(pre, (int32_t)(at - np + 1u));
        str_cat(str_cat(t, "Library \xB7 "), dr ? DKP[at - np].name : SQP[at - np].name); toast(t);
    }
    g_force = 1;
}
static uint32_t pat_mark(int dr)                /* which pattern is shown, and what it holds */
{
    uint32_t h = dr ? dk.cur : perf.cur, i;
    const uint8_t *q = (const uint8_t *)dk_pp();
    if (dr) for (i = 0; i < sizeof(dkpat_t); i++) h = (h ^ q[i]) * 16777619u;
    else for (i = 0; i < SQ_MAX; i++) h = (h ^ *sq_np(perf.cur, i) ^ (uint32_t)*sq_fp(perf.cur, i) << 8 ^ (uint32_t)*sq_cp(perf.cur, i) << 16) * 16777619u;
    if (!dr) { const char *nm = sq_name(perf.cur); while (*nm) h = (h ^ (uint8_t)*nm++) * 16777619u; }   /* (named: kept) */
    return h | 1u;                              /* (0: none yet) */
}
static uint32_t groove_mark(void) { return pat_mark(0) * 31u ^ pat_mark(1); }
static void groove_step(int32_t d)              /* PRESETS on GROOVE: its presets, each over the last one; what was there, or was changed since, is kept (the next goes in empty slots) */
{
    static uint32_t mark;
    int32_t n = (int32_t)NGRP, v = grp_cur ? ((grp_cur - 1 + d) % n + n) % n + 1 : d > 0 ? 1 : n;
    if (!grp_cur || mark != groove_mark()) {
        uint32_t b = pat_room(0, perf.cur % SQ_NPAT), k = pat_room(1, dk.cur % DK_NPAT);
        if (b == SQ_NPAT || k == DK_NPAT) { toast(b == SQ_NPAT ? "No empty bass pattern" : "No empty drum pattern"); return; }
        item_set(G_SQ_PAT, (int32_t)b); item_set(G_DK_PAT, (int32_t)k);
    }
    item_set(G_GR_PRE, v);
    mark = groove_mark();
}
static void save_open(void)
{
    uint32_t i;
    if (set.bank) save_slot = set.idx;
    else for (save_slot = 0; save_slot < NUSER - 1u && up_valid(save_slot); save_slot++) {}
    for (i = 0; i < 13u && pname[i]; i++) {}
    for (; i < 13u; i++) pname[i] = ' ';        /* the name as 13 letters to edit */
    pname[13] = 0;
    save_pos = 0;
    page = PG_PRE;
    vcur[PG_PRE] = 2;
    cursor[PAGE_V0[PG_PRE] + 2u] = 0;           /* (the SLOT row first) */
}
static void init_sound(void)                    /* the INIT factory sound, an empty name, the first empty slot (undo: SAVE held + OCT-) */
{
    uint32_t k, i;
    char nm[14];
    for (k = 0; k < NFACTORY; k++) { int8_t pp[NP_MAX]; preset_factory(k, pp, nm); if (nm[0] == 'I' && nm[1] == 'N' && nm[2] == 'I' && nm[3] == 'T' && !nm[4]) break; }
    if (k >= NFACTORY) { toast("No INIT sound"); return; }
    load_preset(0, k);
    for (i = 0; i < 13u; i++) pname[i] = ' ';
    pname[13] = 0;
    save_pos = 0;
    for (save_slot = 0; save_slot < NUSER - 1u && up_valid(save_slot); save_slot++) {}
}
static void song_new(void)                      /* NEW SONG: the INIT sound, the drums, SEQ BASS, the locks and the automation empty; the EQ back flat; the saved patches, the macros and the settings stay */
{
    uint32_t k;
    ev_push(EV_SEQ, 0, 0);
    sq_rec = 0; rec_hold.on = 0; dk_hold = 0; aut_erasing = 0; aut_any = 0; aut_last = 0xFF;
    memset(aut_saved, 0, sizeof aut_saved);
    notes_all_off();
    init_sound();
    dk_defaults(); pl_defaults(); sqx_defaults(); eq_defaults(); eq_dirty = 1;
    sqy_defaults();
    for (k = 0; k < SQ_NPAT; k++) { memset(sq_hd(k), 0, sizeof(seqpat_t)); sq_hd(k)->len = 32; sq_hd(k)->rate = 3; }
    perf.cur = 0; sq_cur_step = 0; sq_psel = dk_psel = 0; sq_bk.ok = dk_bk.ok = 0;
    dk_cur = dk_trk = 0;
    sqx_mark(); sqy_mark(); dk_touch(); pl_mark(); perf_touch();
    toast("New Song");
    g_force = 1;
}
static void new_step(uint32_t which)            /* 1 NEW PRESET, 2 NEW SONG: the first turn asks, the second (within 3 s) does it */
{
    if (new_arm != which || fm1_ms - new_ms > 3000u) {
        new_arm = (uint8_t)which; new_ms = fm1_ms; g_force = 1;
        if (which == 2u) toast("New song? Turn again to erase all");
        return;
    }
    new_arm = 0;
    if (which == 2u) song_new();
    else { init_sound(); toast("New preset: type a name"); }
    g_force = 1;
}
static void name_trim(void) { int32_t i; for (i = 12; i >= 0 && pname[i] == ' '; i--) pname[i] = 0; }

static void first_view(uint32_t pg) { vcur[pg] = 0; if (pg == PG_PLAY) cursor[0] = 0;   /* (HOME: always CUTOFF on K1) */
    if (pg == PG_FILT) vcur[pg] = FILT_N; }   /* (SEQ: its first view; the filter is on SEL, 1.0.53) */
static int filt_zone(void) { return page == PG_FILT && !win && vcur[PG_FILT] < FILT_N; }   /* FILTER / COLOUR, FILTER MOD: SEL's */
static void view_next(void)                     /* the page's next view */
{
    if (page == PG_FILT) { vcur[PG_FILT] = (uint8_t)(vcur[PG_FILT] < FILT_N || vcur[PG_FILT] + 1u >= FILT_N + SEQ_N ? FILT_N : vcur[PG_FILT] + 1u); return; }   /* (SEQ: its views, round) */
    uint32_t nv = (uint32_t)(PAGE_V0[page + 1u] - PAGE_V0[page]);
    vcur[page] = (uint8_t)((vcur[page] + 1u) % nv);
}
static void win_go(uint32_t w)                  /* a window opens, on its first row */
{
    win = (uint8_t)w;
    if (win == 4u || win == 5u || win == 7u) mx_open();
    win_cur = 0;
    vpop_ms = 0; g_force = 1;
}
static uint32_t round_step(uint32_t at, int32_t d, uint32_t n) { return (uint32_t)(((int32_t)at + d % (int32_t)n + (int32_t)n) % (int32_t)n); }
/* the ALGO knob: the tabs of the top bar, either way, round. SHIFT: its six pages. SEL's tabs are the filter then its
 * windows; HOME's second one, the VISUAL, and SEQ's, the PIANO ROLL, are windows too */
static void view_step(int32_t d)
{
    static const uint8_t W[6] = {0, 7, 4, 1, 2, 5};
    uint32_t at;
    vpop_ms = 0; g_force = 1;
    if (C3_ON) {
        for (at = 5; at && C3_TAB[at] != page; at--) {}
        win = 0; page = C3_TAB[round_step(at, d, 6u)]; vcur[page] = 0;
        return;
    }
    if (page == PG_PLAY && (!win || win == 10u)) {
        at = round_step(win ? 1u : 0u, d, 2u);
        win = at ? 10u : 0u;
        first_view(PG_PLAY);
        return;
    }
    if (page == PG_PRE && !win) {               /* (SAVE PATCH, BANK A, B, round: the ARP is not one of them) */
        at = round_step(vcur[page], d, 3u);
        if (vcur[page] == 2u) name_trim();
        if (at == 2u) save_open(); else vcur[page] = (uint8_t)at;
        return;
    }
    if ((win && win != 3u && win != 8u) || filt_zone()) {
        for (at = 5; at && W[at] != win; at--) {}
        at = round_step(at, d, 6u);
        if (at) { win_go(W[at]); return; }
        win = 0; page = PG_FILT; vcur[PG_FILT] = 0;
        return;
    }
    if (page == PG_FILT) {
        at = win == 8u ? 1u : vcur[PG_FILT] > FILT_N ? vcur[PG_FILT] - FILT_N + 1u : 0u;
        at = round_step(at, d, SEQ_N + 1u);
        win = at == 1u ? 8u : 0u;
        vcur[PG_FILT] = (uint8_t)(FILT_N + (at > 1u ? at - 1u : 0u));
        return;
    }
    vcur[page] = (uint8_t)round_step(vcur[page], d, (uint32_t)(PAGE_V0[page + 1u] - PAGE_V0[page]));
}
static void on_button(uint32_t b)
{
    uint32_t i;
    dpop_ms = 0;                                /* (a button closes the destination list) */
    if (pend_on) {                              /* the question: SEL loads, any other button keeps the sound */
        pend_on = 0;
        if (b == BTN_SEL) { load_preset(pend_bank, pend_k); toast(pname); }
        else toast("Kept");
        return;
    }
    if (b == BTN_SEL && save_view()) {          /* SAVE: SEL loads the slot chosen (K1), and stays on SAVE with it (1.0.56) */
        char t[24];
        if (!up_valid(save_slot)) { toast("Empty slot"); return; }
        load_preset(1, save_slot);
        pre_cur[1] = save_slot;
        str_cat(str_cat(t, "Load "), pname);
        save_open();
        toast(t);
        g_force = 1;
        return;
    }
    if (b == BTN_SEQ && (win == 8u || win == 9u)) { win = 0; view_next(); g_force = 1; return; }   /* (PIANO ROLL: on to DRUMS) */
    if (b == BTN_SEQ && !win && page == PG_FILT && vidx() == V_SEQ) { win = 8; g_force = 1; return; }   /* (SEQ BASS: the PIANO ROLL next) */
    if ((win == 8u || win == 9u) && (b == BTN_SEL || b == BTN_SAVE)) {   /* (the roll: SAVE names the pattern, SEL back to SEQ BASS; the name: SAVE keeps it, SEL leaves it) */
        if (b == BTN_SAVE) { if (win == 8u) sq_name_open(); else sq_name_keep(); }
        else { win = win == 9u ? 8u : 0u; g_force = 1; }
        return;
    }
    for (i = 0; i < NPAGE; i++)
        if (PAGE_BTN[i] == b) {
            if (win && win != 3u) { win = 0; vpop_ms = 0; page = (uint8_t)i; first_view(i); if (i == PG_PRE) vcur[i] = ARP_VIEW; name_trim(); return; }   /* (a window open: back to that page) */
            if (page == i && i == PG_PRE) vcur[i] = ARP_VIEW;   /* (ARP: the ARPEGGIATOR only; the sounds are on SAVE, 1.0.60) */
            else if (page == i && i == PG_PLAY && !C3_ON) { win = 10; g_force = 1; }   /* (HOME again: the VISUAL) */
            else if (page == i && !C3_ON && !(i == PG_FILT && filt_zone())) view_next();   /* (SHIFT: the button again stays on its 3 columns) */
            else if (i == PG_FILT) { page = (uint8_t)i; first_view(i); }
            else { page = (uint8_t)i; first_view(i); if (i == PG_PRE) vcur[i] = ARP_VIEW; }   /* (another page: always its first view; the ARP button's: the ARPEGGIATOR, then PRESETS A, B; 1.0.45) */
            if (VIEWS[vidx()].lay == LY_SAVE) vcur[i]++;   /* (SAVE opens from SAVE only: on to the ARP) */
            name_trim();
            return;
        }
    switch (b) {
    case BTN_SEL:                               /* the windows: FX LIVE, MACROS, back (held: COMPARE) */
        if (set.ui || win == 5u || win == 10u || (!win && !filt_zone())) {   /* (1.0.53: FILTER / COLOUR first, FILTER MOD, then the windows; MORPH A/B: round to the filter; SHIFT: always the filter's 3 columns) */
            win = 0; page = PG_FILT; vcur[PG_FILT] = 0;
        } else if (!win && vcur[PG_FILT] + 1u < FILT_N) vcur[PG_FILT]++;
        else { static const uint8_t NEXTW[8] = {7, 2, 5, 7, 1, 0, 0, 4}; win_go(NEXTW[win % 8u]); }   /* PERFORM, MORPH X/Y, FX LIVE, MACROS, MORPH A/B (from the EQ view: PERFORM) */
        vpop_ms = 0;
        g_force = 1;
        break;
    case BTN_SAVE:                              /* (1.0.60) SAVE, then SELECT PATCH A, B, round; SAVE held on SAVE writes */
        if (page == PG_PRE && vcur[PG_PRE] == 2u) { name_trim(); vcur[PG_PRE] = 0; }
        else if (page == PG_PRE && vcur[PG_PRE] == 0u) vcur[PG_PRE] = 1;
        else save_open();
        g_force = 1;
        break;
    case BTN_PLAY:                              /* SEQ BASS: play / stop (held: HOLD, ui_input); in MORPH A/B: across */
        if (win == 5u) { ab_go(); break; }
        seq_play(!sq_play);
        toast(sq_play ? "SEQ stopped" : "SEQ playing");
        break;
    case BTN_REC: {                             /* SEQ view: step record; elsewhere TAP: the tempo from the last taps */
        if (vidx() == V_SEQ || vidx() == V_DRUM) {   /* REC: stopped, the keys write steps; playing, they record live */
            sq_rec ^= 1u;
            rec_hold.on = 0;
            toast(!sq_rec ? "REC off" : vidx() == V_DRUM ? (sq_play ? "REC live: black keys" : "REC: PLAY, then black keys")
                                                         : (sq_play ? "REC live: play the keys" : "REC: Keys write steps"));
            break;
        }
        uint32_t now = fm1_ms, d = now - tap_ms[0];
        if (d > 250u && d < 2000u) {
            uint32_t avg = tap_ms[1] && tap_ms[0] - tap_ms[1] < 2000u ? (d + (tap_ms[0] - tap_ms[1])) / 2u : d;
            item_set(G_BPM, (int32_t)(600000u / avg));
        }
        tap_ms[1] = tap_ms[0];
        tap_ms[0] = now;
        ev_push(EV_SYNC, 0, 0);
        toast("Tap");
        break;
    }
    case BTN_OCT_DOWN:
    case BTN_OCT_UP:
        if ((fm1_in.buttons & 3u) == 3u) { panic_all(); break; }
        if (sb_view()) {                        /* SEQ BASS: OCT- / OCT+ the page of 16 steps (1.0.60) */
            uint32_t len = sq_len(), np = (len + 15u) / 16u, pg = sq_cur_step / 16u;
            char t[40], *p;
            pg = b == BTN_OCT_UP ? (pg + 1u) % np : (pg + np - 1u) % np;
            sq_cur_step = (uint8_t)(pg * 16u + sq_cur_step % 16u);
            if (sq_cur_step >= len) sq_cur_step = (uint8_t)(len - 1u);
            p = fmt_u(str_cat(t, "Page "), pg + 1u, 0); p = str_cat(p, "/"); p = fmt_u(p, np, 0);
            if (b == BTN_OCT_DOWN) str_cat(p, " \xB7 Hold + black 10: clear");   /* (1.2.12b: the way to clear the pattern, said where it is done) */
            toast(t); g_force = 1;
            break;
        }
        if (dk_view()) {                        /* DRUMS: OCT- / OCT+ the page of 16 steps */
            uint32_t len = dk_len(), np = (len + 15u) / 16u, pg = dk_cur / 16u;
            char t[40], *p;
            pg = b == BTN_OCT_UP ? (pg + 1u) % np : (pg + np - 1u) % np;
            dk_cur = (uint8_t)(pg * 16u + dk_cur % 16u);
            if (dk_cur >= len) dk_cur = (uint8_t)(len - 1u);
            p = fmt_u(str_cat(t, "Page "), pg + 1u, 0); p = str_cat(p, "/"); p = fmt_u(p, np, 0);
            if (b == BTN_OCT_DOWN) str_cat(p, " \xB7 Hold + black 10: clear");   /* (1.2.12b: the way to clear the pattern, said where it is done) */
            toast(t);
            break;
        }
        if (b == BTN_OCT_UP && win == 6u) {          /* (1.2.15b) FX PADS: OCT+ the LATCH (off: every pad let go) */
            pad_latch = (uint8_t)!pad_latch;
            if (!pad_latch) { pad_mask = 0; pad_apply(); }
            toast(pad_latch ? "Pads latch on: a press toggles" : "Pads latch off"); g_force = 1; break;
        }
        item_set(G_OCT, OCT + 3 + (b == BTN_OCT_UP ? 1 : -1));
        {
            char t[12], *p = str_cat(t, "Octave ");
            if (OCT) fmt_s(p, OCT); else str_cat(p, "0");
            toast(t);
        }
        break;
    }
}

static void c3_edit(uint32_t id, int32_t d)
{
    edit_item(id, d);
}
static uint32_t enc_n;                          /* the turns so far */
static uint32_t ask_turn(uint32_t what)         /* a knob on a row that erases or records: 2 the first turn (ask), 0 still that turn, 1 turned again after a stop (do it) */
{
    static uint32_t last, t, n;
    uint32_t was = fm1_ms - t, same = enc_n == n + 1u;
    t = fm1_ms; n = enc_n; what |= vidx() << 16;
    if (last != what || was > 3000u || !same) { last = what; return 2; }   /* (another knob or another page in between: asked again) */
    if (was < 400u) return 0;
    last = 0;
    return 1;
}
static void on_enc(uint32_t e, int32_t d)
{
    const view_t *v = view();
    uint32_t vi = vidx();
    enc_n++;
    if (help_on) {
        if (e == ENC_SELECT) {
            const char *hl[HELP_MAX];
            uint32_t tot = help_total(help_lines(hl));
            int32_t maxs = tot > HELP_VIS ? (int32_t)(tot - HELP_VIS) : 0;
            help_scroll = (uint8_t)clampi((int32_t)help_scroll + d, 0, maxs);
            g_force = 1;
        }
        return;
    }
    if (e == ENC_PRESETS) {                     /* the next thing kept: a pattern on SEQ, a sound everywhere else */
        if (win == 9u || save_view() || dk_hold || sb_hold) return;   /* (a name being typed, a step held) */
        if (page == PG_FILT && (win == 8u || (!win && !filt_zone()))) {
            if (vi == V_GROOVE) groove_step(d); else pat_step(vi == V_DRUM, d);
        } else preset_step(d);
        return;
    }
    if (e == ENC_ALGORITHM) {                   /* the tabs (one only: nothing) */
        if (win == 6u || win == 9u || dk_hold || sb_hold || (!win && vi == V_ARP)) return;
        view_step(d);
        return;
    }
    if (sb_hold && sb_view() && e >= ENC_KNOB1 && e <= ENC_KNOB4) { sb_knob(e - ENC_KNOB1, d); g_force = 1; return; }   /* (SEQ BASS: a step held) */
    if (dk_view()) {                            /* DRUMS: a step held, its locks (K1-K4 LEVEL TUNE DECAY TONE, SELECT right: K1 RATCHET, K2 ECHO); REC playing: K1-K4 locked on the step now */
        if (dk_hold && e == ENC_SELECT) {       /* (the step stays: it was not a tap) */
            dk_lpg = (uint8_t)(d > 0); dk_hold_used = 1; g_force = 1;
            toast(dk_lpg ? "K1 Ratchet \xB7 K2 Echo" : "K1-K4: Level Tune Decay Tone");
            return;
        }
        if (dk_hold) { uint32_t w = e - ENC_KNOB1 + (dk_lpg ? 4u : 0u); if (w < NPKD) dk_lock_at(dk_hold - 1u, w, d); return; }
        if (sq_rec && sq_play && cursor[V_DRUM] < 4u && e >= ENC_KNOB1 && e <= ENC_KNOB4) { dk_lock_at(dk_now_step(), e - ENC_KNOB1, d); return; }
    }
    if (win == 9u) {                            /* PATTERN NAME: K1 / SELECT the place, K2 the letter */
        sq_nfresh = 0;
        if (e == ENC_KNOB1 || e == ENC_SELECT) sq_npos = (uint8_t)clampi(sq_npos + d, 0, 9);
        else if (e == ENC_KNOB2) {
            static const char CH[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-/.#";
            int32_t i, n = (int32_t)sizeof CH - 1;
            for (i = 0; i < n && CH[i] != sq_nbuf[sq_npos % 10u]; i++) {}
            sq_nbuf[sq_npos % 10u] = CH[((i + d) % n + n) % n];
        }
        g_force = 1;
        return;
    }
    if (win == 8u) {                            /* PIANO ROLL: K1 / SELECT the step, K2 the note, K3 its length, K4 its type */
        static const uint8_t RK[4] = {G_SQ_STEP, G_SQ_NOTE, G_SQ_GATE, G_SQ_TYPE};
        edit_item(e == ENC_SELECT ? G_SQ_STEP : RK[(e - ENC_KNOB1) & 3u], d);
        g_force = 1;
        return;
    }
    if (win == 3u) {                            /* the EQ: the band chosen (SELECT); K1 FREQ, K2 GAIN, K3 Q, K4 SHAPE */
        static const uint8_t EK[4] = {G_EQ_F, G_EQ_G, G_EQ_Q, G_EQ_T};
        if (e == ENC_SELECT) { eq_cur = (uint8_t)clampi(eq_cur + d, 0, 3); g_force = 1; }
        else if (e >= ENC_KNOB1 && e <= ENC_KNOB4) edit_item(EK[e - ENC_KNOB1], d);
        return;
    }
    if (win == 10u) {      /* (1.2.15b) VISUAL: K1-K4 as on HOME */
        if (e >= ENC_KNOB1 && e <= ENC_KNOB4) edit_item(VIEWS[0].it[e - ENC_KNOB1], d);
        return;
    }
    if (win) {                                  /* the SEL windows: SELECT a row, K1..K4 the four of its page */
        uint32_t k = e == ENC_SELECT ? 0u : e - ENC_KNOB1, at = (win_cur & ~3u) + k;
        g_force = 1;
        if (win == 6u) {                        /* FX PADS: K1 CUTOFF, K2 RESONANCE, K3 FILTER TYPE, K4 MORPH A/B; SELECT right: K1 the QUANTIZE */
            static const uint8_t PK[3] = {F_CUT, F_RES, F_TYPE};
            if (e == ENC_SELECT) { win_cur = d > 0 ? 4u : 0u; return; }
            if (at > 4u) return;
            win_cur = (uint8_t)at;
            if (at == 4u) { set.pquant = (uint8_t)clampi(set.pquant + d, 0, 8); set_dirty = 1; set_ms = fm1_ms; }
            else if (at == 3u) mx_knob(0, d);
            else edit_item(PK[at], d);
            return;
        }
        if (win == 7u) {                        /* PERFORM: K1..K4 the macros; SELECT on the morph's X, Y: K1 and K2 them */
            if (e == ENC_SELECT) { win_cur = (uint8_t)clampi(win_cur + d, 0, 5); return; }
            if (at > 5u) return;
            win_cur = (uint8_t)at;
            if (at < 4u) edit_item(G_MC1 + at, d); else mx_knob(at - 4u, d);
            return;
        }
        if (win == 5u) {                        /* MORPH A/B: the four */
            if (e == ENC_SELECT) win_cur = (uint8_t)clampi(win_cur + d, 0, 3);
            else { win_cur = (uint8_t)k; mx_knob(k, d); }
            return;
        }
        if (win == 4u) { mx_knob(e == ENC_SELECT ? 2u : k, d); return; }   /* MORPH X/Y: SELECT the corner (K3 too) */
        if (win == 1u) {
            if (e == ENC_SELECT) win_cur = (uint8_t)clampi(win_cur + d, 0, 5);
            else if (at < sizeof LV_IT) { win_cur = (uint8_t)at; edit_item(LV_IT[at], d); }
            return;
        }
        /* MACROS: SELECT one of the 16 targets; K1 what it moves, K2 how much, K3 the macro, K4 that macro turned */
        if (e == ENC_SELECT) mc_pos = (uint8_t)(clampi((mc_pos >> 1) + d, 0, 15) * 2);
        else if (k == 1u) edit_item(G_MC_AMT, d);
        else if (k == 2u) mc_pos = (uint8_t)(clampi((mc_pos >> 3) + (d > 0 ? 1 : -1), 0, 3) * 8);
        else if (k == 3u) edit_item(G_MC1 + (mc_pos >> 3 & 3u), d);
        else {                                  /* (every destination, the oscillators' with their engine's words) */
            int32_t i, was = 0, cur = perf.mc_dst[(mc_pos >> 1) & 15u];
            for (i = 0; i < ND; i++) if (DST_ORDER[i] == cur) was = i;
            item_set(G_MC_DST, DST_ORDER[clampi(was + d, 0, ND - 1)]);
            dpop_id = G_MC_DST; dpop_ms = fm1_ms | 1u;
            if (!perf.mc_amt[(mc_pos >> 1) & 15u] && perf.mc_dst[(mc_pos >> 1) & 15u]) item_set(G_MC_AMT, 32);
        }
        return;
    }
    if (C3_ON) {
        const col3_t *c = &COL3[page];
        uint32_t col = c3_col(), k = e - ENC_KNOB1;
        if (e == ENC_SELECT) { c3_cur = (uint8_t)clampi(c3_cur + d, 0, 11); return; }
        c3_cur = (uint8_t)(col * 4u + k);
        c3_edit(c->id[col][k], d);
        return;
    }
    if (v->lay == LY_PRESET) {
        uint32_t bank = vi - PAGE_V0[PG_PRE], n = bank ? NUSER : NFACTORY;
        if (e == ENC_SELECT || e == ENC_KNOB1) {   /* (with a TAG: from one of those to the next) */
            int32_t at = pre_cur[bank], st = d > 0 ? 1 : -1, c = d > 0 ? d : -d;
            while (c--) { int32_t q = at; do q += st; while (q >= 0 && q < (int32_t)n && !pre_match(bank, (uint32_t)q)); if (q < 0 || q >= (int32_t)n) break; at = q; }
            pre_cur[bank] = (uint8_t)at;
        }
        else if (e == ENC_KNOB2) { set.browse = (uint8_t)(d > 0); set_dirty = 1; set_ms = fm1_ms; toast(set.browse ? "Browse: favorites" : "Browse: all"); }
        else if (e == ENC_KNOB4) {              /* TAG: ALL SUB REESE GROWL WOBBLE PLUCK 808 DRONE */
            char t[24], *q;
            uint32_t k;
            pre_tag = (uint8_t)clampi(pre_tag + d, 0, NTAG);
            if (!pre_match(bank, pre_cur[bank])) for (k = 0; k < n; k++) if (pre_match(bank, k)) { pre_cur[bank] = (uint8_t)k; break; }
            q = str_cat(str_cat(t, "Cat "), L_TAG[pre_tag]); q = str_cat(q, " \xB7 "); fmt_u(q, pre_count(bank), 0);
            toast(t);
        }
        else ask_load(bank, pre_cur[bank]);
        return;
    }
    if (v->lay == LY_SAVE) {                    /* (K1..K4 the slot, the place, the letter, the style; SELECT past them: K1 NEW) */
        uint32_t r = (cursor[vi] & ~3u) + (e - ENC_KNOB1);
        if (e == ENC_SELECT) { cursor[vi] = (uint8_t)clampi((int32_t)cursor[vi] + d, 0, 4); return; }
        if (r > 4u) return;
        cursor[vi] = (uint8_t)r;
        if (r == 0u) save_slot = (uint8_t)clampi(save_slot + d, 0, NUSER - 1);
        else if (r == 1u) save_pos = (uint8_t)clampi(save_pos + d, 0, 12);
        else if (r == 2u) {
            static const char CH[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-/.#";
            int32_t i, n = (int32_t)sizeof CH - 1;
            for (i = 0; i < n && CH[i] != pname[save_pos]; i++) {}
            pname[save_pos] = CH[((i + d) % n + n) % n];
        } else if (r == 3u) patch[P_STYLE] = (int8_t)clampi(patch[P_STYLE] + d, 0, NSTYLE - 1);
        else {                                  /* (left: NEW PRESET, right: NEW SONG) */
            uint32_t w = d > 0 ? 2u : 1u, g = ask_turn(1000u + w);
            if (g) { new_arm = g == 1u ? (uint8_t)w : 0u; new_ms = fm1_ms; new_step(w); }
        }
        return;
    }
    if (e == ENC_SELECT) {
        if (v->n) cursor[vi] = (uint8_t)clampi(cursor[vi] + d, 0, v->n - 1);
        return;
    }
    {
        uint32_t id = vrow(v, e - ENC_KNOB1), g;
        if (id == I_NONE) return;
        cursor[vi] = (uint8_t)((cursor[vi] & ~3u) + (e - ENC_KNOB1));
        if (row_ask(id) && !(id == G_SQ_COPY && d > 0) && !(id == G_RS_GO && rs_want)) {   /* (a copy, a recording stopped: at once) */
            g = ask_turn(id);
            clr_ms = new_ms = sq_paste_ms = fm1_ms;
            if (!g) return;
            clr_arm = sq_paste_arm = g == 1u; new_arm = g == 1u ? 2u : 0u;   /* (each has its own question: asked now, or answered) */
            if (id == G_RS_GO && g == 2u) { toast("Record over Osc C? Turn again"); return; }
            if (id == G_RS_GO) d = 1;
        }
        edit_item(id, d);
    }
}

static int page_of_btn(uint32_t b) { uint32_t i; for (i = 0; i < NPAGE; i++) if (PAGE_BTN[i] == b) return (int)i; return -1; }
static int holdable(uint32_t b) { return (page_of_btn(b) >= 0 && b != BTN_ARP) || b == BTN_SAVE || b == BTN_SEL || b == BTN_PLAY || b == BTN_REC || b <= BTN_OCT_UP; }
static void hold_toggle(void)
{
    uint32_t i;
    hold ^= 1u;
    if (!hold) for (i = 0; i < 128u; i++) if (latched[i]) { latched[i] = 0; ev_push(EV_OFF, i, 0); }
    toast(hold ? "Hold on" : "Hold off");
}
#define HOLD_MS 2000u
static uint32_t hold_time(uint32_t b)           /* how long until the held action (0: none, only combos) */
{
    if (b == BTN_GLO) return 1000u;             /* (the help: sooner) */
    if (b <= BTN_OCT_UP) return 0u;             /* (SHIFT's columns, for as long as it is held; UNDO, REDO: SAVE held too) */
    if (b == BTN_LFO || b == BTN_ENV) return 0u;   /* (they wait for a knob: QUICK ASSIGN) */
    if (b == BTN_REC && sq_play) return 0u;     /* (playing: REC held records the knobs, or erases) */
    return HOLD_MS;
}
static const char *hold_label(uint32_t b)
{
    if (b == BTN_SAVE && PRE_BROWSING) { uint32_t bk = vcur[PG_PRE] ? 1u : 0u;
        return fav_is(bk, pre_cur[bk]) ? "Remove from favorites" : "Add to favorites"; }
    if (b == BTN_SAVE) return save_view() ? "Write the sound" : "Undo / Redo";
    if (b == BTN_SEL) return "Compare: the saved sound";
    if (b == BTN_FX) return win == 6u ? "Back" : "FX pads: the keys play effects";
    if (b == BTN_HOME) return set.ui ? "Classic mode" : "Shift mode";
    if (b == BTN_REC && sq_play) return "Automation: turn a knob \xB7 None: erase";
    if (b == BTN_REC) return "Panic: all notes off";
    if (b == BTN_GLO) return help_on ? "Close the help" : "Help: what does what here";   /* (1.2.14b; CLASSIC / SHIFT: GLO > UI MODE) */
    if (b == BTN_PLAY) return hold ? "Hold off" : "Hold: the keys stay on";
    if (b == BTN_LFO) return set.qlfo ? "Knob: LFO 2 \xB7 OCT-: 1 \xB7 OCT+: 3" : "Knob: LFO 1 \xB7 OCT-: 2 \xB7 OCT+: 3";
    if (b == BTN_ENV) return "Turn a knob: Mod Env on it";
    if (b == BTN_SEQ) return page == PG_FILT && !win && vidx() == V_DRUM ? "Random: new drums" : page == PG_FILT && !win && vidx() == V_GROOVE ? "Random: new groove" : "Random: new bass line";
    return "Random: the bass sound";
}

/* QUICK ASSIGN (as Pure SUB's drag and drop): an LFO (or the mod envelope) onto what this knob moves, the turn
 * sets how much. LFO held: the LFO of SYSTEM's LFO HELD (LFO 2 at first); with OCT- held too, the other one */
static uint32_t qa_lfo2(void) { return (fm1_in.buttons >> BTN_OCT_DOWN & 1u) ? !set.qlfo : set.qlfo; }
static int qa_lfo3(void) { return (fm1_in.buttons >> BTN_OCT_UP & 1u) != 0u; }   /* (LFO and OCT+ held: LFO 3) */
static void aut_turn(uint32_t e, int32_t d)     /* REC held, a knob: record what it sets on the step playing */
{
    const view_t *v = view();
    uint32_t id, k = PL_AUTO | perf.cur % SQ_NPAT, s = sq_now_step(), r;
    int32_t i, val, lo, hi;
    char b[24], nm[24];
    if (dk_view() && cursor[V_DRUM] < 4u && e >= ENC_KNOB1 && e <= ENC_KNOB4) { dk_lock_at(dk_now_step(), e - ENC_KNOB1, d); return; }   /* (DRUMS: the track's locks, on its first page) */
    id = vknob(v, e - ENC_KNOB1);
    if (win) id = I_NONE;
    else if (C3_ON) id = COL3[page].id[c3_col()][e - ENC_KNOB1];
    r = id == I_NONE ? I_NONE : rate_like(id);
    if (r == I_NONE || !item_patch(r)) { toast("Automation: a sound setting only"); return; }
    item_range(r, &lo, &hi);
    i = pl_find(k, s, r);
    val = clampi((i >= 0 ? pl.l[i].v : patch[r]) + d * (hi - lo > 64 ? 2 : 1), lo, hi);
    if (!pl_set(k, s, r, val)) return;
    aut_hold_base(r);
    patch[r] = (int8_t)val;                     /* (heard at once) */
    prev_dirty = 1;
    lk_text(r, val, b);
    str_cat(str_cat(nm, "Auto "), item_name(r));
    lk_toast(s, nm, b);
}
static void aut_play(void)                      /* the main loop: a new SEQ BASS step, its automation into the sound; REC held alone erases */
{
    uint32_t q, n, k = perf.cur % SQ_NPAT, st = sq_show;
    if (!sq_play) { if (aut_any) aut_restore(); aut_last = 0xFF; return; }
    if (st == 0xFF || st == aut_last) return;
    aut_last = (uint8_t)st;
    if (aut_erasing) {                          /* (REC held, nothing turned: this step's automation goes) */
        uint32_t before = pl.n;
        pl_drop(PL_AUTO | k, (int32_t)st, -1, -1);
        if (dk_view()) pl_drop(dk.cur % DK_NPAT, (int32_t)(dk_show == 0xFF ? 0u : dk_show), (int32_t)(dk_trk % NDK), -1);
        aut_erased += before - pl.n;
        toast("Erasing automation...");
        return;
    }
    n = pl.n <= PL_MAX ? pl.n : 0u;
    for (q = 0; q < n; q++) {
        const plk_t *e = &pl.l[q];
        if (e->pat == (PL_AUTO | k) && e->step == st && e->tp < NP) { aut_hold_base(e->tp); patch[e->tp] = e->v; prev_dirty = 1; }
    }
}
static void qa_dst(uint32_t src, int32_t dst, int32_t d);
static void quick_assign(uint32_t src, uint32_t id, int32_t d) { qa_dst(src, dest_of(id), d); }
static int32_t win_dest(uint32_t e)             /* the windows: what this knob moves, as a destination (-1: none) */
{
    if (win == 3u) return e == ENC_KNOB1 ? (int32_t)(D_EQ1F + (eq_cur & 3u)) : e == ENC_KNOB2 ? (int32_t)(D_EQ1G + (eq_cur & 3u)) : -1;
    if (win == 6u) return win_cur >= 4u ? -1 : e == ENC_KNOB1 ? D_CUT : e == ENC_KNOB2 ? D_RES : e == ENC_KNOB4 ? D_MORPH : -1;
    if (win == 4u || win == 5u) return e == ENC_KNOB1 ? D_MORPHX : e == ENC_KNOB2 ? D_MORPHY : -1;
    if (win == 7u) return win_cur < 4u ? -1 : e == ENC_KNOB1 ? D_MORPHX : e == ENC_KNOB2 ? D_MORPHY : -1;
    return -1;
}
static void qa_dst(uint32_t src, int32_t dst, int32_t d)
{
    uint32_t l2 = qa_lfo2(), o = src == BTN_LFO && l2 ? (uint32_t)LFO_2 : 0u;
    uint32_t pd = src == BTN_LFO ? L1_DST + o : ME_DST, pa = src == BTN_LFO ? L1_DEP + o : ME_AMT;
    char t[32], *p;
    if (dst < 0) { toast("Not a destination"); return; }
    if (src == BTN_LFO && qa_lfo3()) {         /* LFO 3: kept in the settings */
        if (set.l3[L3_DST] != dst) { set.l3[L3_DST] = (int8_t)dst; set.l3[L3_DEP] = 0; }
        set.l3[L3_DEP] = (int8_t)clampi(set.l3[L3_DEP] + d * 2, -64, 63);
        l3_push(); set_dirty = 1; set_ms = fm1_ms;
        p = str_cat(t, "LFO3 > "); p = str_cat(p, dst_name((uint32_t)dst)); *p++ = ' ';
        lk_text(L1_DEP, set.l3[L3_DEP], p);
        toast(t);
        return;
    }
    if (patch[pd] != dst) { undo_mark(pd); patch[pd] = (int8_t)dst; patch[pa] = 0; }
    undo_mark(pa);
    patch[pa] = (int8_t)clampi(patch[pa] + d * 2, -64, 63);
    if ((dst == D_DRAMT || dst == D_DRMIX) && !patch[DR_ON]) patch[DR_ON] = 1;
    p = str_cat(t, src == BTN_LFO ? (l2 ? "LFO2 > " : "LFO1 > ") : "Env > ");
    p = str_cat(p, dst_name((uint32_t)dst));
    *p++ = ' ';
    item_text(pa, p);
    toast(t);
}
/* RANDOM: the page's view shaken by about a quarter (lists move one time in five; switches and destinations stay) */
static void pat_random(void)                    /* SEQ held: a new pattern on SEQ BASS (GROOVE: the drums too; DRUMS: them), in the scale, as GROOVE makes them. Never over one of the user's: in an empty pattern, then over itself while it is not changed */
{
    static uint32_t mark[2];
    uint32_t v = page == PG_FILT && win != 8u ? vidx() : V_SEQ, dr, k, i;
    uint8_t g0[sizeof gr];
    char t[40], *p;
    for (dr = 0; dr < 2u; dr++) {               /* (both have a place before either is made) */
        uint32_t cur = dr ? dk.cur % DK_NPAT : perf.cur % SQ_NPAT;
        if (v == V_DRUM ? !dr : v != V_GROOVE && dr) continue;
        if (dr ? dk_psel : sq_psel) item_set(dr ? G_DK_PRE : G_SQ_PRESET, 0);   /* (a library pattern being tried leaves, as with PRESETS) */
        if (mark[dr] != pat_mark((int)dr) && pat_room((int)dr, cur) == (dr ? DK_NPAT : SQ_NPAT)) { toast(dr ? "No empty drum pattern" : "No empty bass pattern"); return; }
    }
    memcpy(g0, gr, sizeof g0);
    for (i = G_GR_STYLE; i <= G_GR_BSLIDE; i++) if (i != G_GR_SCALE && i != G_GR_ROOT) {
        int32_t lo, hi;
        item_range(i, &lo, &hi);
        if (i == G_GR_DENS || i == G_GR_BDENS) lo = 3;   /* (never next to nothing) */
        gr[i < G_GR_SCALE ? i - G_GR_STYLE : i - G_GR_STYLE - 2u] = (uint8_t)(lo + (int32_t)(ui_rnd() % (uint32_t)(hi - lo + 1)));
    }
    gr[7] = ui_rnd() & 1u ? 2u : 0u;            /* (KICK: free, or between them) */
    for (i = 2; i--;) {                         /* (the drums first: the bass goes around their kicks) */
        uint32_t cur = i ? dk.cur % DK_NPAT : perf.cur % SQ_NPAT;
        if (v == V_DRUM ? !i : v != V_GROOVE && i) continue;
        if (mark[i] != pat_mark((int)i)) {
            k = pat_room((int)i, cur);
            if (k != cur && i) { dk.pat[k].len = dk.pat[cur].len; item_set(G_DK_PAT, (int32_t)k); }
            else if (k != cur) { sq_hd(k)->len = sq_hd(cur)->len; sq_hd(k)->rate = sq_hd(cur)->rate; sq_hd(k)->swing = sq_hd(cur)->swing; item_set(G_SQ_PAT, (int32_t)k); }
        }
        if (i) gr_drums();
        else for (k = 0; k < 20u; k++) { gr_bass(); if (!sq_empty(perf.cur % SQ_NPAT)) break; gr[2] = (uint8_t)k; gr[4] = 9; }
        if (!i) { for (k = 0; k < 10u; k++) sqy.name[perf.cur % SQ_NPAT][k] = "RANDOM    "[k]; sqy_mark(); }
        mark[i] = pat_mark((int)i);
    }
    if (v != V_GROOVE) memcpy(gr, g0, sizeof g0);   /* (on GROOVE its rows show what made it) */
    p = str_cat(t, v == V_GROOVE ? "Random groove \xB7 P" : v == V_DRUM ? "Random drums \xB7 P" : "Random bass \xB7 P");
    fmt_u(p, (v == V_DRUM ? dk.cur : perf.cur) + 1u, 0);
    toast(t);
    g_force = 1;
}
static void randomize(void)                     /* EDIT held: the settings of its view, shaken */
{
    const view_t *v = &VIEWS[PAGE_V0[PG_BASS] + vcur[PG_BASS]];
    const uint8_t *it = v->it;
    uint32_t n = v->n, i;
    undo_push();
    undo_id = 0xFFFFu;
    for (i = 0; i < n; i++) {
        uint32_t id = it[i];
        int32_t lo, hi, r;
        if (id >= NP || PD[id].fmt == FM_DEST || PD[id].list == L_ONOFF || id == V_MODE || id == P_STYLE) continue;
        lo = PD[id].lo; hi = PD[id].hi;
        if (PD[id].fmt == FM_LIST || PD[id].fmt == FM_DIV) {
            if (ui_rnd() % 5u == 0u) patch[id] = (int8_t)(lo + (int32_t)(ui_rnd() % (uint32_t)(hi - lo + 1)));
            continue;
        }
        r = (hi - lo) / 4 + 1;
        patch[id] = (int8_t)clampi(patch[id] + (int32_t)(ui_rnd() % (uint32_t)(2 * r + 1)) - r, lo, hi);
    }
    pdirty = 1;
    prev_dirty = 1;
    toast("Random \xB7 SAVE + OCT- = Undo");
}
static void compare(int on)
{
    if (on) {
        int8_t p[NP_MAX];
        char nm[14];
        if (!pdirty) { toast("Unchanged"); return; }
        memcpy(cmp_buf, patch, NP_MAX);
        if (set.bank) user_get(set.idx, p);
        else preset_factory(set.idx, p, nm);
        memcpy(patch, p, NP_MAX);
        cmp_on = 1;
    } else if (cmp_on) {
        memcpy(patch, cmp_buf, NP_MAX);
        cmp_on = 0;
    }
    prev_dirty = 1;
}
static void favorite(void)                       /* the preset under the PRESETS cursor */
{
    uint32_t bk = vcur[PG_PRE] ? 1u : 0u, k = pre_cur[bk], i = fav_i(bk, k);
    if (i >= 160u || (bk && !up_valid(k))) { toast("Empty slot"); return; }
    *fav_b(i) ^= (uint8_t)(1u << (i & 7u));
    set_dirty = 1;
    set_ms = fm1_ms;
    toast(fav_is(bk, k) ? "* Favorite" : "Not a favorite");
}

static void ui_mode(uint32_t shift)             /* CLASSIC 0, SHIFT 1, kept */
{
    set.ui = (uint8_t)shift; set_dirty = 1; set_ms = fm1_ms;
    toast(shift ? "Shift mode" : "Classic mode");
    g_force = 1;
}
static void ask_done(uint32_t sel)
{
    ask_on = 0;
    if (first_run || set.askv < 2u) { if (set.askv < 10u) set.askv = 10; first_run = 0; }
    ui_mode(sel);
}
/* DIM: 2 minutes untouched, the screen goes to its lowest brightness; the next touch wakes it (a button or a knob only
 * wakes it, a key wakes it and plays) */
static uint32_t idle_ms;
static uint8_t dimmed;
static void dim_set(int on)
{
    if (dimmed == (uint8_t)on) return;
    dimmed = (uint8_t)on;
    g_bri = on ? 0u : set.bri;
    theme_set(set.theme);
    g_force = 1;
}
static void ui_input(void)
{
    uint32_t rel, pr = fm1_input_edges(&rel), b, k, now = fm1_in.notes, ne = fm1_input_note_edges();
    int32_t d;
    if (help_on && (pr || ne)) {                /* (1.2.14b) the HELP open: any button or key closes it, and does nothing else */
        help_on = 0; g_force = 1; pr = 0; prev_keys = now;
        return;
    } else if (ask_on) {                        /* the start's question: OCT- CLASSIC, OCT+ SHIFT, a knob turns, SEL says yes */
        for (b = 0; b < 7u; b++) if ((d = fm1_enc_take(b)) != 0) ask_sel = (uint8_t)(d > 0);
        if (pr & (1u << BTN_OCT_DOWN)) ask_done(0);
        else if (pr & (1u << BTN_OCT_UP)) ask_done(1);
        else if (pr & ~3u) ask_done(ask_sel);
        else if (fm1_ms - ask_ms > 20000u) ask_done(ask_sel);   /* (no answer: the one shown) */
        pr = 0;
    }
    if (pr || ne) { ui_stir(); idle_ms = fm1_ms; if (dimmed) { dim_set(0); pr = 0; } }   /* (the touch that wakes the screen does nothing else) */
    for (b = 0; b < 14u; b++) {
        if (!(pr & (1u << b))) continue;
        if (hb.b == BTN_SAVE && !PRE_BROWSING && b <= BTN_OCT_UP) {   /* SAVE held: OCT- UNDO, OCT+ REDO */
            ur_on = 1; hb.fired = 1;
            if (b == BTN_OCT_DOWN) undo(); else redo();
            continue;
        }
        if (hb.b == BTN_LFO && b == BTN_OCT_DOWN) {   /* LFO held, then OCT-: the knobs put the other LFO on (no octave) */
            toast(qa_lfo2() ? "LFO 2 on the knobs" : "LFO 1 on the knobs");
            continue;
        }
        if (b <= BTN_OCT_UP && (fm1_in.buttons & 3u) == 3u) {   /* OCT- + OCT+: PANIC, in CLASSIC too (1.0.36) */
            panic_all();
            if (hb.b <= BTN_OCT_UP) hb.used = 1;
            continue;
        }
        if (holdable(b) && hb.b == 0xFF && !pend_on) { hb.b = (uint8_t)b; hb.used = hb.fired = 0; hb.at = fm1_ms; hb.next = hold_time(b); }
        else if (!holdable(b) || pend_on) on_button(b);
    }
    if (hb.b != 0xFF) {                         /* a button held: its action when the bar is full */
        uint32_t held = (fm1_in.buttons >> hb.b) & 1u;
        if (held && !hb.used && hb.next && fm1_ms - hb.at >= hb.next) {
            if (hb.b == BTN_SAVE && PRE_BROWSING) { favorite(); hb.next = 0; }
            else if (hb.b == BTN_SAVE && save_view() && !hb.fired) { name_trim(); save_user(save_slot); vcur[PG_PRE] = 1; pre_cur[1] = save_slot; hb.next = 0; }   /* (SAVE held on SAVE: write; 1.0.60) */
            else if (hb.b == BTN_SAVE) { ur_on = 1; hb.next = 0; }   /* (then OCT- UNDO, OCT+ REDO) */
            else if (hb.b == BTN_SEL) { compare(1); hb.next = 0; }
            else if (hb.b == BTN_PLAY) { hold_toggle(); hb.next = 0; }
            else if (hb.b == BTN_FX) { win_go(win == 6u ? 0u : 6u); hb.next = 0; }
            else if (hb.b == BTN_HOME) {        /* HOME held: SHIFT or CLASSIC, always on PLAY */
                name_trim();
                win = 0; page = PG_PLAY; first_view(PG_PLAY); vpop_ms = 0; hb.next = 0;
                ui_mode(!set.ui);
            }
            else if (hb.b == BTN_REC) { panic_all(); hb.next = 0; }
            else if (hb.b == BTN_GLO) { help_on = (uint8_t)!help_on; help_scroll = 0; g_force = 1; hb.next = 0; }   /* (1.2.14b: the HELP of the page shown) */
            else if (hb.b == BTN_SEQ) { pat_random(); hb.next = 0; }
            else { randomize(); hb.next = 0; }
            hb.fired = 1;
        }
        if (hb.b == BTN_REC && held && sq_play && !hb.used && !aut_erasing && fm1_ms - hb.at >= HOLD_MS) { aut_erasing = 1; aut_erased = 0; aut_last = 0xFF; toast("Erasing automation..."); }   /* (REC held alone: erase as it passes) */
        if ((rel >> hb.b) & 1u || !held) {
            uint32_t bb = hb.b;
            hb.b = 0xFF;
            if (aut_erasing) {                  /* (let go: how much went) */
                char t[32], *p;
                aut_erasing = 0; hb.used = 1;
                if (aut_erased) { p = str_cat(t, "Automation erased \xB7 "); fmt_u(p, aut_erased, 0); toast(t); }
                else toast("No automation there");
            }
            if (bb == BTN_SAVE) ur_on = 0;
            if (cmp_on) compare(0);
            else if (!hb.used && !hb.fired && ((bb > BTN_OCT_UP && !hb.next) || fm1_ms - hb.at < 500u)) on_button(bb);   /* (let go after 0.5 s, before the bar is full: cancelled, as the popup says) */
        }
    }
    for (b = 0; b < 7u; b++) if ((d = fm1_enc_take(b)) != 0) {
        idle_ms = fm1_ms;
        if (dimmed) { dim_set(0); continue; }
        if (cmp_on) continue;                   /* (comparing: nothing changes) */
        if (hb.b <= BTN_OCT_UP && b >= ENC_KNOB1 && b <= ENC_KNOB4) hb.used = 1;   /* (SHIFT: no octave on release) */
        {
            int kn = b >= ENC_KNOB1 && b <= ENC_KNOB4;
            if (hb.b == BTN_REC && sq_play) { hb.used = 1; aut_erasing = 0; }
            if (hb.b == BTN_REC && sq_play && kn) { aut_turn(b, d); continue; }   /* AUTOMATION: recorded */
            if (kn && hb.b != 0xFF && page_of_btn(hb.b) >= 0 && fm1_ms - hb.at >= 500u) hb.used = 1;   /* (a knob turned: no RANDOM behind the hand's back) */
            if (hb.b != 0xFF && !kn) hb.used = 1;   /* (a button held to turn a knob: not a press too) */
        }
        if (hb.b != 0xFF && (hb.b == BTN_LFO || hb.b == BTN_ENV || ((hb.b == BTN_OCT_DOWN || hb.b == BTN_OCT_UP) && (fm1_in.buttons >> BTN_LFO & 1u))) && b >= ENC_KNOB1 && b <= ENC_KNOB4) {   /* (OCT- then LFO held: LFO 1 too) */
            const view_t *v = view();
            uint32_t id = vknob(v, b - ENC_KNOB1);
            hb.used = 1;
            if (win) { qa_dst(hb.b == BTN_ENV ? BTN_ENV : BTN_LFO, win_dest(b), d); continue; }   /* (the EQ, FX PADS, MORPH: their knobs too) */
            if (C3_ON) id = COL3[page].id[0][b - ENC_KNOB1];
            if (id != I_NONE) quick_assign(hb.b == BTN_ENV ? BTN_ENV : BTN_LFO, rate_like(id), d);
            else toast("Not a destination");
            continue;
        }
        on_enc(b, d);
    }
    for (k = 0; k < 27u; k++) {
        uint32_t m = 1u << k;
        if (win == 9u) {                        /* PATTERN NAME: the keys type it */
            if ((ne & m) || ((now & m) && !(prev_keys & m))) sq_name_key(k);
            else if (!(now & m) && (prev_keys & m) && phys[key_note[k]]) key_up(key_note[k]);
            continue;
        }
        if (save_view()) {                      /* SAVE: the keys type the name */
            if ((ne & m) || ((now & m) && !(prev_keys & m))) save_key(k);
            else if (!(now & m) && (prev_keys & m) && phys[key_note[k]]) key_up(key_note[k]);
            continue;
        }
        if (sb_view() && (PK_IS_WHITE(k) || (k == PK_BLACK[9] && (fm1_in.buttons >> BTN_OCT_DOWN & 1u)))) {   /* SEQ BASS: the white keys are its steps (1.0.60); OCT- held + black 10 clears it (1.2.11b) */
            if ((ne & m) || ((now & m) && !(prev_keys & m))) sb_key(k, 1);
            else if (!(now & m) && (prev_keys & m)) { sb_key(k, 0); if (phys[key_note[k]]) key_up(key_note[k]); }
            continue;
        }
        if (dk_view()) {                        /* DRUMS: the keys program the drums */
            if ((ne & m) || ((now & m) && !(prev_keys & m))) dk_key(k);
            else if (!(now & m) && (prev_keys & m)) {
                dk_key_up(k);
                if (phys[key_note[k]]) key_up(key_note[k]);   /* (a note held from another view: let go) */
            }
            continue;
        }
        if (hb.b == BTN_LFO && (fm1_in.buttons >> BTN_LFO & 1u) && !save_view()) {   /* WOBBLE TAP: LFO held, the first 8 white keys */
            if ((ne & m) || ((now & m) && !(prev_keys & m))) {
                uint32_t w;
                for (w = 0; w < 8u && PK_WHITE[w] != k; w++) {}
                if (w < 8u) { wob_tap(w); hb.used = 1; }
            } else if (!(now & m) && (prev_keys & m) && phys[key_note[k]]) key_up(key_note[k]);   /* (1.2.10b: a note held from before: let go) */
            continue;
        }
        if (win == 6u || (win == 7u && (fm1_in.buttons >> BTN_OCT_UP & 1u))) {   /* FX PADS (PERFORM: OCT+ held): a key is a pad */
            if (win == 7u && hb.b == BTN_OCT_UP) hb.used = 1;   /* (PERFORM: OCT+ held is the pads; in FX PADS, OCT+ is the LATCH: 1.2.15b) */
            if ((ne & m) || ((now & m) && !(prev_keys & m))) { if (win == 6u) pad_quant(k, 1); else pad_key(k, 1); }
            else if (!(now & m) && (prev_keys & m)) { if (win == 6u) pad_quant(k, 0); else pad_key(k, 0); if (phys[key_note[k]]) key_up(key_note[k]); }   /* (1.2.10b: a note held before the pads: let go) */
            continue;
        }
        if ((ne & m) || ((now & m) && !(prev_keys & m))) {
            int32_t n = clampi(53 + (int32_t)k + 12 * OCT, 0, 127);
            if (set.scale) n = clampi(scale_snap(n), 0, 127);   /* (GROOVE's SCALE: the keys keep to it, 1.2.0b) */
            if (prev_keys & m) key_up(key_note[k]);
            key_note[k] = (uint8_t)n;
            key_down((uint32_t)n, 100);
        } else if (!(now & m) && (prev_keys & m))
            key_up(key_note[k]);
    }
    if (sb_prev != 0xFFu && (!sb_view() || !sb_hold)) { sb_prev_set(0xFFu); sb_hold = 0; }   /* (1.2.10b: the view left with a step held: its preview stops) */
    prev_keys = now;
    kb_down = now;
}

/* ---- MIDI in: notes, CC (learnt ones first), bend, pressure, the clock, start / stop, program change */
static uint32_t clk_last, clk_per, clk_n;
static int midi_learnt(uint32_t cc, uint32_t v)  /* 1: a CC learnt (it moves its setting) */
{
    uint32_t k;
    if (perf.cc_magic != CC_MAGIC) return 0;
    if (ml_state == 2u) {                       /* (learning: this CC goes to the setting turned) */
        char t[24], *p;
        for (k = 0; k < 16u && perf.cc_num[k] != cc && perf.cc_num[k] != 0xFFu; k++) {}
        if (k == 16u) k = 15u;
        perf.cc_num[k] = (uint8_t)cc; perf.cc_id[k] = ml_id;
        ml_state = 0;
        perf_touch();
        p = str_cat(t, "CC "); p = fmt_u(p, cc, 0); p = str_cat(p, " > "); str_cat(p, item_name(ml_id));
        toast(t);
        return 1;
    }
    for (k = 0; k < 16u; k++)
        if (perf.cc_num[k] == cc) {
            int32_t lo, hi;
            item_range(perf.cc_id[k], &lo, &hi);
            item_set(perf.cc_id[k], lo + (int32_t)v * (hi - lo) / 127);
            return 1;
        }
    return 0;
}
static void midi_in(void)
{
    uint8_t st, d1, d2;
    while (midi_get(&st, &d1, &d2)) {
        uint32_t ty = st & 0xF0u, ch = (st & 15u) + 1u;
        if (st >= 0xF0u) { if (st != 0xF8) { mm_rt = st; mm_rn = 1; } }
        else { mm_st = st; mm_d1 = d1; mm_d2 = d2; mm_n = 1; }
        if (st == 0xF8) {                       /* the clock: its tempo, and the beat it is on */
            uint32_t t = fm1_ticks();
            if (set.clock && clk_last) {
                uint32_t p = t - clk_last;
                clk_per = clk_per ? clk_per + ((int32_t)(p - clk_per) >> 3) : p;
                if (clk_per) { uint32_t b = 600000000u / clk_per; if (b >= 300u && b <= 3000u) ks_bpm10 = b; }
                if (++clk_n % 24u == 0u) ev_push(EV_SYNC, 1, clk_n % 1152u);
            }
            clk_last = t;
            continue;
        }
        if (st == 0xFA) { clk_n = 0; ev_push(EV_SYNC, 0, 0); if (set.mstart) seq_play(1); continue; }
        if (st == 0xFB) { if (set.mstart) ev_push(EV_SEQ, 1, 0); continue; }   /* (continue: from where it is) */
        if (st == 0xFC) { if (set.mstart) seq_play(0); continue; }
        if (st >= 0xF0) continue;
        if (set.midich && ch != set.midich) continue;
        if (ty == 0x90 && d2) ev_push(EV_ON, d1, d2);
        else if (ty == 0x80 || ty == 0x90) ev_push(EV_OFF, d1, 0);
        else if (ty == 0xE0) ks_bend = (((int32_t)d2 << 7 | d1) - 8192) * 4;
        else if (ty == 0xD0) ks_press = d1 * 258;
        else if (ty == 0xC0) {                  /* program change: bank A, then the user's B */
            if (!set.mprog) continue;
            if (d1 < NFACTORY ? !set.bank && set.idx == d1 : set.bank && set.idx == d1 - NFACTORY) continue;   /* (the sound already loaded: kept as it is, with what was turned; a sequencer sends it at PLAY. 1.0.61) */
            if (d1 < NFACTORY) { load_preset(0, d1); toast(pname); }
            else if (up_valid(d1 - NFACTORY)) { load_preset(1, d1 - NFACTORY); toast(pname); }
        }
        else if (ty == 0xB0) {
            if (midi_learnt(d1, d2)) continue;
            switch (d1) {
            case 1: ks_wheel = d2 * 258; break;
            case 74: patch[F_CUT] = (int8_t)d2; pdirty = 1; break;
            case 71: patch[F_RES] = (int8_t)d2; pdirty = 1; break;
            case 123: notes_all_off(); ev_push(EV_PANIC, 0, 0); break;   /* (ALL NOTES OFF: the notes only, the effects and pads stay; 1.0.61. CC 76 / 77, the wobble, are MIDI LEARN only now: a sequencer's PLAY / STOP set them) */
            }
        }
    }
}

static void midi_clock_out(void)                /* CLOCK OUT (internal clock): 24 a beat, start and stop with the SEQ */
{
    static uint32_t last = 0xFFFFFFFFu;
    static uint8_t was;
    uint32_t now = (uint32_t)(((uint64_t)ks_beats * 24u) >> 24), n;
    if (!(set.mclk & 1u) || set.clock) { last = 0xFFFFFFFFu; return; }
    if (sq_play != was) { was = sq_play; midi_send(sq_play ? 0xFAu : 0xFCu, 0, 0); }
    if (last == 0xFFFFFFFFu) last = now;
    n = (now + 1152u - last) % 1152u;           /* (ks_beats: 48 beats round) */
    if (n > 8u) n = 1u;                         /* (the main loop was away: no burst) */
    while (n--) midi_send(0xF8u, 0, 0);
    last = now;
}
static void app_poll(void) { midi_in(); midi_clock_out(); }
static void link_service(void);                 /* (ksub_link.c: the backup with the web page) */

/* ================================================================ the main loop */
static uint32_t ui_frame_ms, prev_ms;
static uint32_t asave_ms;
static void autosave_tick(void)                 /* AUTOSAVE: once a minute, when the sound changed and nothing sounds (erasing stalls the sound) */
{
    if (!set.asave || ks_sounding || fm1_ms - asave_ms < 60000u) return;
    asave_ms = fm1_ms;
    if (work.magic == WK_MAGIC && work.bank == set.bank && work.idx == set.idx && !memcmp(work.p, patch, NP_MAX)) return;
    work.magic = WK_MAGIC; work.bank = set.bank; work.idx = set.idx;
    memcpy(work.name, pname, sizeof work.name);
    memcpy(work.p, patch, NP_MAX);
    work.sum = wk_sum();
    if (perf_save()) toast("Autosave failed");
    else perf_dirty = 0;
}
static void store_fixup(void)                   /* the store as read (or restored from a backup): the old layouts brought up, the broken parts reset */
{
    uint32_t i;
    ux_migrate();
    for (i = 0; i < NUSER; i++) if (!up_valid(i)) ustore[i].magic = 0;
    if (perf.magic != PF_MAGIC || perf.sum != perf_sum()) perf_defaults();
    if (sqx.magic != SX_MAGIC || sqx.sum != sqx_sum()) { sqx_defaults(); perf_touch(); }
    if (sqy.magic != SY_MAGIC || sqy.sum != sqy_sum()) { sqy_defaults(); perf_touch(); }   /* (1.0.53: a store from before: those sectors empty) */
    if (dk.magic != DK_MAGIC || dk.sum != dk_sum()) { dk_defaults(); perf_touch(); }
    if (pl.magic != PL_MAGIC || pl.sum != pl_sum() || pl.n > PL_MAX) { pl_defaults(); perf_touch(); }
    perf.ar_on = 0;                             /* (the ARP starts off: a key does what it says) */
    {                                           /* (1.2.0b: the old first macros, untouched, become GROWL WOBBLE DIRT SPACE) */
        static const uint8_t OD[16] = {D_CUT, D_RES, 0, 0, D_WOB, D_L1RATE, 0, 0, D_DRV, D_NOISE, D_DRAMT, 0, D_AP1, D_BP1, D_XMOD, 0};
        static const int8_t OA[16] = {44, 18, 0, 0, 48, 16, 0, 0, 60, 20, 40, 0, 40, 40, 30, 0};
        if (perf.mc_magic != MC_MAGIC || (!memcmp(perf.mc_dst, OD, 16) && !memcmp(perf.mc_amt, OA, 16))) mc_defaults();
    }
    if (perf.cc_magic == 0x43u) {               /* (learnt before 0.9.55: the ids past the patch moved up 4, for OSC C's START, END, DIRECTION) */
        for (i = 0; i < 16u; i++) if (perf.cc_id[i] >= 136u && perf.cc_id[i] < I_NONE - 4u) perf.cc_id[i] = (uint8_t)(perf.cc_id[i] + 4u);
        perf.cc_magic = CC_MAGIC;
        perf_touch();
    }
    if (perf.cc_magic != CC_MAGIC) { memset(perf.cc_num, 0xFF, sizeof perf.cc_num); perf.cc_magic = CC_MAGIC; }
    if (perf.eq_magic != 0x45u) eq_defaults();
    if (perf.mx_magic != MX_MAGIC) {
        if (perf.mx_magic != 0x59u) for (i = 0; i < 16u; i++) if (perf.cc_id[i] >= I_L1RATE) perf.cc_num[i] = 0xFF;
        mx_defaults();
        perf_touch();
    }
    eq_dirty = 1;
}
static void app_init(void)
{
    uint32_t i;
    int ok;
    ok = !settings_load(&set, sizeof set) && set.ver == SET_VER;
    if (!ok) {                                  /* (an older save, by its length: the fields it has, but its LANGUAGE byte; the rest as is) */
        static const uint8_t LEN[] = {78, 62, 60, 56, 51, 45, 44, 43, 42, 41, 40, 39, 38, 35, 34, 31, 30, 28, 26};
        uint8_t o[78], *t = (uint8_t *)&set;
        const uint32_t at = (uint32_t)(&set.sync - t);   /* (where the byte was) */
        for (i = 0; i < sizeof LEN && !ok; i++) {
            uint32_t n = LEN[i];
            if (settings_load(o, n) || o[0] != 6u) continue;
            memcpy(t, o, n < at ? n : at);
            if (n > at + 1u) memcpy(t + at, o + at + 1u, n - at - 1u);
            set.ver = SET_VER; set_dirty = 1; set_ms = fm1_ms; ok = 1;
        }
    }
    l3_push();
    first_run = !ok || set.askv < 2u;           /* (the very first start, or a save from before 0.9.17: the question once) */
    pre_old = ok && set.askv < 13u;             /* (a save from before 1.1.03: the factory sounds' old order) */
    font_old = ok && set.askv < 14u;            /* (a save from before 1.2.0b: nine fonts) */
    if (!ok) {
        set.grid = set.browse = 0; set.font = 0; set.theme = 0; set.pal = 0;   /* Daylight Studio + Sans */
        memset(set.fav, 0, sizeof set.fav); memset(set.fav2, 0, sizeof set.fav2); memset(set.fav3, 0, sizeof set.fav3);
        set.ver = SET_VER; set.midich = 0; set.clock = 0; set.oct = 0xFF; set.bpm10 = 1400; set.bank = 0; set.idx = 0; set.cores = 1; set.accel = 2; set.ui = 0; set.ask = 0; set.zoom = 0; set.mstart = 1; set.mprog = 1; set.mclk = 2; set.contrast = 1; set.norm = 1; set.deep = 1; set.bri = 3; set.qlfo = 1; set.eng8 = 0; set.asave = 1; set.askv = 19;
    }
    set.eng8 = set.eng8 ? 1u : 0u;
    set.qlfo = set.qlfo ? 1u : 0u;
    set.bri = set.bri < 4u ? set.bri : 3u;
    g_bri = set.bri;
    if (!set.askv) { set.ask = 0; set.askv = 1; set_dirty = 1; set_ms = fm1_ms; }
    if (set.askv == 3u) { set.qlfo = 1; set.askv = 4; set_dirty = 1; set_ms = fm1_ms; }   /* (0.9.44: LFO held puts LFO 2 on, once again) */
    if (set.askv == 2u) {                       /* (a save from before 0.9.31: LOUPE on, once; the RAD palettes two further, after SKY and BLAZE) */
        set.zoom = 1; set.askv = 4; set.qlfo = 1; set_dirty = 1; set_ms = fm1_ms;
        if (set.pal >= 11u && set.pal < 22u) set.pal = (uint8_t)(set.pal + 2u);
    }   /* (0.10: no more question at each start; SYSTEM > ASK brings it back) */
    if (set.askv == 4u) { set.askv = 5; set_dirty = 1; set_ms = fm1_ms; }   /* (0.9.56's OUTFIT step: folded into the next) */
    if (set.askv == 5u) { set.theme = 0; set.pal = 0; set.font = 2; set.zoom = 1; set.accel = 2; set.askv = 7; set_dirty = 1; set_ms = fm1_ms; }   /* (1.0.3: CLASSIC GLOW, FLUO GREEN, TEKTUR, LOUPE, once) */
    if (set.askv == 6u) { set.accel = 2; set.askv = 7; set_dirty = 1; set_ms = fm1_ms; }   /* (1.0.23: KNOB ACCEL FAST, once; new installs too) */
    set.norm = set.norm ? 1u : 0u; set.deep = set.deep < 5u ? set.deep : 1u;
    ks_norm = set.norm; ks_deep = set.deep;
    set.sync = set.sync ? 1u : 0u; ks_sync = set.sync;
    set.contrast = 2;                           /* no CONTRAST setting any more: always MAX (DEEP BLACK), the one look that shows right on the FM-1 */
    lcd_contrast(2);
    set.cores = set.cores ? 1u : 0u;
    if (set.theme >= NSTUDIO_THEMES) { set.theme = 0; set_dirty = 1; set_ms = fm1_ms; }
    theme_set(set.theme);
    font_set(set.font, set.zoom);
    set.grid = set.grid ? 1u : 0u;
    ks_straight = set.grid;
    set.bpm10 = (uint16_t)clampi(set.bpm10, 600, 2400);
    set.oct = 0xFF;                             /* (every session starts at octave -1; OCT- / OCT+ move it as before) */
    ks_bpm10 = set.bpm10;
    store_load();
    store_fixup();
    if (set.askv == 7u) {                       /* (1.0.24: 4 factory presets more, the CS ones: the user slots' favourites and MORPH codes follow, once) */
        int32_t i;
        for (i = 95; i >= 64; i--) {
            int32_t f = i - 4, on = f >= 60 && (set.fav[f >> 3] >> (f & 7) & 1u);
            set.fav[i >> 3] = (uint8_t)((set.fav[i >> 3] & ~(1u << (i & 7))) | (on ? 1u << (i & 7) : 0u));
        }
        for (i = 60; i < 64; i++) set.fav[i >> 3] &= (uint8_t)~(1u << (i & 7));   /* (the new ones: not favourites) */
        for (i = 0; i < 4; i++) if (perf.mx_pre[i] >= MX_VAR + 60u && perf.mx_pre[i] + 4u < MX_VAR + 96u) perf.mx_pre[i] = (uint8_t)(perf.mx_pre[i] + 4u);
        if (perf.ab_pre >= MX_VAR + 60u && perf.ab_pre + 4u < MX_VAR + 96u) perf.ab_pre = (uint8_t)(perf.ab_pre + 4u);
        perf_touch();
        set.askv = 8; set_dirty = 1; set_ms = fm1_ms;
    }
    if (set.askv == 8u) {                       /* (1.0.31: 16 factory presets more, after the 64: the user slots' favourites and MORPH codes move 16 on, once) */
        int32_t i;
        for (i = 127; i >= 64; i--) {
            int32_t f = i - 16, on = f >= 64 && (*fav_b((uint32_t)f) >> (f & 7) & 1u);
            uint8_t *b = fav_b((uint32_t)i);
            *b = (uint8_t)((*b & ~(1u << (i & 7))) | (on ? 1u << (i & 7) : 0u));
        }
        for (i = 0; i < 4; i++) if (perf.mx_pre[i] >= MX_VAR + 64u && perf.mx_pre[i] + 16u < MX_NCODE) perf.mx_pre[i] = (uint8_t)(perf.mx_pre[i] + 16u);
        if (perf.ab_pre >= MX_VAR + 64u && perf.ab_pre + 16u < MX_NCODE) perf.ab_pre = (uint8_t)(perf.ab_pre + 16u);
        perf_touch();
        set.askv = 9; set_dirty = 1; set_ms = fm1_ms;
    }
    if (set.askv == 9u) {                       /* (1.0.32: 16 more again, 96 factory presets: the same move, from 80) */
        int32_t i;
        for (i = 127; i >= 80; i--) {
            int32_t f = i - 16, on = f >= 80 && (*fav_b((uint32_t)f) >> (f & 7) & 1u);
            uint8_t *b = fav_b((uint32_t)i);
            *b = (uint8_t)((*b & ~(1u << (i & 7))) | (on ? 1u << (i & 7) : 0u));
        }
        for (i = 0; i < 4; i++) if (perf.mx_pre[i] >= MX_VAR + 80u && perf.mx_pre[i] + 16u < MX_NCODE) perf.mx_pre[i] = (uint8_t)(perf.mx_pre[i] + 16u);
        if (perf.ab_pre >= MX_VAR + 80u && perf.ab_pre + 16u < MX_NCODE) perf.ab_pre = (uint8_t)(perf.ab_pre + 16u);
        perf_touch();
        set.askv = 10; set_dirty = 1; set_ms = fm1_ms;
    }
    if (set.askv == 10u) {                      /* (1.0.49: the sound at start is HOOVER DNB, once, where it was the first preset) */
        uint32_t k;
        if (!set.bank && !set.idx) for (k = 0; k < NFACTORY; k++) if (str_eq(FACTORY[k].name, "HOOVER DNB")) { set.idx = (uint8_t)k; pre_idx_new = 1; break; }
        set.askv = 11; set_dirty = 1; set_ms = fm1_ms;
    }
    if (set.askv == 11u) {                      /* (1.0.50: a 97th factory preset: the user slots' favourites and MORPH codes move 1 on, once) */
        int32_t i;
        for (i = 128; i >= 96; i--) {
            int32_t f = i - 1, on = f >= 96 && (*fav_b((uint32_t)f) >> (f & 7) & 1u);
            uint8_t *b = fav_b((uint32_t)i);
            *b = (uint8_t)((*b & ~(1u << (i & 7))) | (on ? 1u << (i & 7) : 0u));
        }
        for (i = 0; i < 4; i++) if (perf.mx_pre[i] >= MX_VAR + 96u && perf.mx_pre[i] + 1u < MX_NCODE) perf.mx_pre[i] = (uint8_t)(perf.mx_pre[i] + 1u);
        if (perf.ab_pre >= MX_VAR + 96u && perf.ab_pre + 1u < MX_NCODE) perf.ab_pre = (uint8_t)(perf.ab_pre + 1u);
        perf_touch();
        set.askv = 12; set_dirty = 1; set_ms = fm1_ms;
    }
    if (set.askv == 12u) {                      /* (1.1.03: the factory sounds in a new order: the favourites, MORPH sounds, the sound chosen and the autosave follow, once) */
        static const uint8_t MV[97] = {16,24,40,48,49,5,10,1,11,80,31,84,89,93,50,32,34,33,12,35,17,0,41,18,2,19,20,28,81,6,39,70,69,15,59,61,92,90,42,26,91,29,96,30,60,43,94,21,8,55,88,9,72,75,7,51,86,25,44,45,53,52,46,95,23,54,65,66,67,68,4,58,13,36,82,62,38,85,73,22,3,77,76,78,71,27,57,47,56,63,87,64,79,74,83,37,14};   /* the new place of each old one */
        uint8_t was[13] = {0};
        uint32_t i;
        if (pre_old) {
            for (i = 0; i < 97u; i++) if (*fav_b(i) >> (i & 7u) & 1u) { was[i >> 3] |= (uint8_t)(1u << (i & 7u)); *fav_b(i) &= (uint8_t)~(1u << (i & 7u)); }
            for (i = 0; i < 97u; i++) if (was[i >> 3] >> (i & 7u) & 1u) *fav_b(MV[i]) |= (uint8_t)(1u << (MV[i] & 7u));
            for (i = 0; i < 4u; i++) if (perf.mx_pre[i] >= MX_VAR && perf.mx_pre[i] < MX_VAR + 97u) perf.mx_pre[i] = (uint8_t)(MX_VAR + MV[perf.mx_pre[i] - MX_VAR]);
            if (perf.ab_pre >= MX_VAR && perf.ab_pre < MX_VAR + 97u) perf.ab_pre = (uint8_t)(MX_VAR + MV[perf.ab_pre - MX_VAR]);
            if (!set.bank && !pre_idx_new && set.idx < 97u) set.idx = MV[set.idx];
            if (work.magic == WK_MAGIC && work.sum == wk_sum() && !work.bank && work.idx < 97u) { work.idx = MV[work.idx]; work.sum = wk_sum(); }
            perf_touch();
        }
        set.askv = 13; set_dirty = 1; set_ms = fm1_ms;
    }
    if (set.askv == 13u) {                      /* (1.2.0b: three fonts left, SANS OUTFIT TEKTUR: the font chosen goes to the nearest, once) */
        static const uint8_t FMAP[9] = {0, 0, 0, 0, 1, 2, 2, 2, 1};
        if (font_old) { set.font = FMAP[set.font % 9u]; font_set(set.font, set.zoom); }
        set.askv = 14; set_dirty = 1; set_ms = fm1_ms;
    }
    if (set.askv == 14u) {                      /* (1.2.1b: the SYNTH presets after the 97: the user slots' favourites and MORPH codes move on, once) */
        const int32_t nn = 121 - 97;             /* (the 121 of then: askv 18 below moves on from there) */
        int32_t i;
        for (i = 97 + (int32_t)NUSER - 1 + nn; i >= 97; i--) {
            int32_t f = i - nn, on = f >= 97 && (*fav_b((uint32_t)f) >> (f & 7) & 1u);
            uint8_t *b = fav_b((uint32_t)i);
            *b = (uint8_t)((*b & ~(1u << (i & 7))) | (on ? 1u << (i & 7) : 0u));
        }
        for (i = 0; i < 4; i++) if (perf.mx_pre[i] >= MX_VAR + 97u && perf.mx_pre[i] < MX_VAR + 97u + NUSER) perf.mx_pre[i] = (uint8_t)(perf.mx_pre[i] + nn);
        if (perf.ab_pre >= MX_VAR + 97u && perf.ab_pre < MX_VAR + 97u + NUSER) perf.ab_pre = (uint8_t)(perf.ab_pre + nn);
        perf_touch();
        set.askv = 15; set_dirty = 1; set_ms = fm1_ms;
    }
    if (set.askv == 15u) { set.mclk |= 2u; set.askv = 16; set_dirty = 1; set_ms = fm1_ms; }
    if (set.askv == 16u) { set.click = 1; set.askv = 17; set_dirty = 1; set_ms = fm1_ms; }   /* (1.2.11b: the METRONOME while recording, once) */
    if (set.askv == 17u) { set.zoom = 1; font_set(set.font, set.zoom); set.askv = 18; set_dirty = 1; set_ms = fm1_ms; }   /* (1.2.12b: the LOUPE on, once, for everyone: the hints and subtitles grow with it) */   /* (1.2.4b: MIDI OUT sends the keys, once) */
    if (set.askv == 18u) {                      /* (two factory presets more, after the 121: the user slots' favourites and MORPH codes move 2 on, once; the public 1.2.21b did it with the same number) */
        int32_t i;
        for (i = 121 + (int32_t)NUSER - 1 + 2; i >= 121; i--) {
            int32_t f = i - 2, on = f >= 121 && (*fav_b((uint32_t)f) >> (f & 7) & 1u);
            uint8_t *b = fav_b((uint32_t)i);
            *b = (uint8_t)((*b & ~(1u << (i & 7))) | (on ? 1u << (i & 7) : 0u));
        }
        for (i = 0; i < 4; i++) if (perf.mx_pre[i] >= MX_VAR + 121u && perf.mx_pre[i] < MX_VAR + 121u + NUSER) perf.mx_pre[i] = (uint8_t)(perf.mx_pre[i] + 2u);
        if (perf.ab_pre >= MX_VAR + 121u && perf.ab_pre < MX_VAR + 121u + NUSER) perf.ab_pre = (uint8_t)(perf.ab_pre + 2u);
        perf_touch();
        set.askv = 19; set_dirty = 1; set_ms = fm1_ms;
    }
    load_preset(set.bank, set.idx);
    if (set.asave && work.magic == WK_MAGIC && work.sum == wk_sum() && work.bank == set.bank && work.idx == set.idx) {   /* AUTOSAVE: the sound as it was left */
        int8_t p[NP_MAX];
        memcpy(p, work.p, NP_MAX);
        patch_sanitize(p);
        if (memcmp(p, patch, NP_MAX)) { memcpy(patch, p, NP_MAX); pdirty = 1; prev_dirty = 1; }
    }
    asave_ms = fm1_ms;
    if (set.bank && !up_valid(set.idx)) load_preset(0, 0);
    pre_cur[set.bank] = set.idx;
    set_dirty = 0;
    dual_on = 0;
    rst_read();
#if KS_DUAL
    if (set.cores) {                            /* the voices on core 1: unless the last try crashed */
        if (dual_mark[0] == DUAL_MAGIC && dual_mark[1] == ~DUAL_MAGIC && rst_bad) {
            set.cores = 0;                      /* (a crash or the watchdog within 10 s: one core from now, SYSTEM to try again) */
            set_dirty = 1;
            set_ms = fm1_ms;
            dual_why = DW_SAFE;
            toast("One core (safe)");
        } else {
            dual_mark[0] = DUAL_MAGIC;
            dual_mark[1] = ~DUAL_MAGIC;
            dual_ms = fm1_ms;
            dual_on = fm1_cpu1_start(core1_main) == 0;
            if (!dual_on) { dual_mark[0] = dual_mark[1] = 0; dual_why = DW_SILENT; toast("Core 1 silent: one core"); }
        }
    }
    if (!set.cores) dual_mark[0] = dual_mark[1] = 0;
#endif
    booted = 1;
    if (rst_bad) {                              /* straight to HOME; a stop that was not asked for: why, for 6 s (SYSTEM keeps it) */
        char b[40];
        str_cat(str_cat(b, "Last stop: "), rst_why);
        toast(b);
        toast_ms += 4600u;
    }
    if (first_run) { set.ui = 0; set_dirty = 1; set_ms = fm1_ms; first_run = 0; }   /* (1.2.1b: CLASSIC, no question) */
    if (set.ask) { ask_on = 1; ask_sel = set.ui; ask_ms = fm1_ms; }   /* ... and the question (the first start only, or ASK on): CLASSIC or SHIFT */
    g_force = 1;
}

static void app_step(void)
{
    ui_input();
    ks_click = (uint8_t)(set.click == 2u || (set.click == 1u && sq_rec));   /* (1.2.11b: the METRONOME) */
    if (win == 10u) g_force = 1;                /* (1.2.15b: the VISUAL moves every frame) */
    if (eq_dirty) eq_update();
    else {                                      /* an LFO on the EQ: the coefficients again (every 2 ms), and once more when it stops */
        static uint8_t eq_moved;
        static uint32_t eq_ms;
        uint32_t k, any = 0;
        for (k = 0; k < 8u; k++) any |= gmod[D_EQ1F + k] != 0;
        if ((any || eq_moved) && fm1_ms - eq_ms >= 2u && eq_coefs()) { eq_ms = fm1_ms; eq_moved = (uint8_t)any; }
    }
    mx_tick();
    if (rs_rec_on && !rs_want) {                /* RESAMPLE done: OSC C plays it */
        rs_rec_on = 0;
        undo_mark(0xFFF3u);
        patch[SM_SEL] = SM_RS;
        if (!patch[SM_LVL]) patch[SM_LVL] = 90;
        toast("Resampled \xB7 Osc C plays it");
    }
    {                                           /* the EQ view of the FX page is the EQ window; FX PADS let go of its keys on leaving */
        uint32_t on = page == PG_FX && vidx() == V_EQ && (!win || win == 3u) && !ask_on;
        if (on && !win) { win = 3; g_force = 1; }
        else if (!on && win == 3u) { win = 0; g_force = 1; }
        if (win != 6u && !(win == 7u && (fm1_in.buttons >> BTN_OCT_UP & 1u)) && (pad_mask || pad_ov || pad_hot)) pad_release_all();
    }
    if (toast_ms && (int32_t)(fm1_ms - toast_ms) > 1400) toast_ms = 0;
    if (pend_on && fm1_ms - pend_ms > 6000u) { pend_on = 0; toast("Kept"); }
    if (dpop_ms && (int32_t)(fm1_ms - dpop_ms) > 1500) dpop_ms = 0;
    if (vpop_ms && (int32_t)(fm1_ms - vpop_ms) > 1000) vpop_ms = 0;   /* (toast_ms can be 1 ms ahead: | 1) */
    if (prev_dirty && fm1_ms - prev_ms > 60u) { prev_dirty = 0; prev_ms = fm1_ms; preview_make(); }
    if (fm1_ms - ui_frame_ms >= 33u) {          /* ~30 frames a second, only what changed is sent */
        ui_frame_ms = fm1_ms;
        ui_leds();
        g_frame_send(draw_all);
    }
    if (sq_rec && !sq_play && vidx() != V_SEQ && vidx() != V_DRUM) { sq_rec = 0; rec_hold.on = 0; }
    if (sq_play && sq_chain_on() && perf.cur != sq_k % SQ_NPAT) {   /* (the CHAIN went on to its next pattern: the page shows it) */
        perf.cur = (uint8_t)(sq_k % SQ_NPAT); perf.sum = perf_sum();
        sq_psel = 0; sq_bk.ok = 0;
        if (sq_cur_step >= sq_len()) sq_cur_step = 0;
        g_force = 1;
    }
    aut_play();
    if (dk_hold && !dk_view()) dk_hold = 0;   /* (playing, REC goes on in every view: the knobs record locks) */
    if (perf_dirty && !sq_play && !ks_sounding && fm1_ms - perf_ms > 2000u) { perf_dirty = 0; if (perf_save()) toast("SEQ not saved"); }
    if (set_dirty && !ks_sounding && fm1_ms - set_ms > 2000u) {   /* (erasing stalls the sound: only when silent) */
        set_dirty = 0;
        settings_write();
    }
    link_service();
    autosave_tick();
    pad_quant_tick();
    if (!dimmed && fm1_ms - idle_ms > 120000u) dim_set(1);
#if KS_DUAL
    if (c1_failed) {                            /* core 1 stalled (no sound, frozen LFOs): one core, kept */
        c1_failed = 0;                          /* (this session only: the next start tries two cores again) */
        dual_mark[0] = dual_mark[1] = 0;
        toast("Core 1 too slow: 1 core");
    }
    if (dual_on && dual_mark[0] && fm1_ms - dual_ms > 10000u) dual_mark[0] = dual_mark[1] = 0;   /* 10 s on two cores: it holds */
#endif
}

static void app_main(void)
{
    app_init();
    for (;;) {
        platform_poll();
        app_step();
    }
}

#if defined(KAWA_WASM)
/* the emulator: what the knobs do on this page (their labels), the page, the user store */
WASM_EXPORT("ksub_load") void ksub_load(uint32_t bank, uint32_t k) { load_preset(bank, k); }
WASM_EXPORT("ksub_theme") uint32_t ksub_theme(int32_t t) { if (t >= 0 && t != item_get(G_THEME)) item_set(G_THEME, t); return (uint32_t)item_get(G_THEME); }   /* (-1: only read) */
/* a note from an FM-1 on USB outside the panel's 27 keys (its own octave is not 0): played as a panel key would be, with the octave and the scale set here */
WASM_EXPORT("ksub_note") void ksub_note(uint32_t n, uint32_t on)
{
    static uint8_t snd[128];                    /* the note it started, + 1 (the octave can move before it is let go) */
    n &= 127u;
    if (snd[n]) { key_up(snd[n] - 1u); snd[n] = 0; }
    if (on) {
        int32_t m = clampi((int32_t)n + 12 * OCT, 0, 127);
        if (set.scale) m = clampi(scale_snap(m), 0, 127);
        idle_ms = fm1_ms;
        if (dimmed) dim_set(0);
        key_down((uint32_t)m, 100);
        snd[n] = (uint8_t)(m + 1);
    }
}
WASM_EXPORT("ksub_nfactory") uint32_t ksub_nfactory(void) { return NFACTORY; }
WASM_EXPORT("ksub_page") uint32_t ksub_page(void) { return page; }
WASM_EXPORT("ksub_knob_label") const char *ksub_knob_label(uint32_t i)
{
    const view_t *v = view();
    if (i >= 4u) return "";
    if (v->lay == LY_PRESET && !win) return i == 0u ? "Scroll" : i == 1u ? "Favs" : i == 2u ? "Load" : "Cat";
    if (v->lay == LY_SAVE && !win) return cursor[vidx()] >= 4u ? (i ? "" : "New") : i == 0u ? "Slot" : i == 1u ? "Position" : i == 2u ? "Letter" : "Style";
    if (win == 3u) { static const char *const KE[4] = {"Freq", "Gain", "Q", "Shape"}; return KE[i]; }
    if (win == 6u) { static const char *const KP[4] = {"Cutoff", "Reso", "Type", "A/B"}; return win_cur >= 4u ? (i ? "" : "Quantize") : KP[i]; }
    if (win == 7u) return win_cur >= 4u ? (i == 0u ? "X" : i == 1u ? "Y" : "") : mc_name(i);
    if (win == 2u) { static const char *const KM[4] = {"Target", "Amount", "Macro", "Turn"}; return KM[i]; }
    if (win == 4u) { static const char *const KX[4] = {"X", "Y", "Corner", "Sound"}; return KX[i]; }
    if (win == 5u) { static const char *const KA[4] = {"Morph", "B", "Parts", "Time"}; return KA[i]; }
    if (win == 10u) return item_sname(VIEWS[0].it[i]);
    if (win == 1u) return (win_cur & ~3u) + i < sizeof LV_IT ? item_sname(LV_IT[(win_cur & ~3u) + i]) : "";
    if (win) return item_sname(G_MC1 + i);
    if (dk_hold && dk_view()) return i + dk_lpg * 4u < NPKD ? PLD_NAME[i + dk_lpg * 4u] : "";
    if (C3_ON) return item_sname(COL3[page].id[c3_col()][i]);
    return vrow(v, i) == I_NONE ? "" : row_sname(v, vrow(v, i));
}
WASM_EXPORT("ksub_store") uint8_t *ksub_store(void) { return w_store; }
WASM_EXPORT("ksub_store_size") uint32_t ksub_store_size(void) { return sizeof w_store; }
WASM_EXPORT("ksub_store_gen") uint32_t ksub_store_gen(void) { return w_store_gen; }
WASM_EXPORT("ksub_patch_name") const char *ksub_patch_name(void) { return pname; }
#endif
