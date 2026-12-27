/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB: what is kept in the flash: the user's sounds, the sound being made, the settings, the patterns; read and written.
 * Included by ksub_ui.c, where it stood. The layout of the sectors: STORE_LO in ksub.c. */
/* ---- what is kept */
#define NUSER 32u
typedef char fav_fit[NFACTORY + NUSER <= 160u ? 1 : -1];   /* (the favourites' bits, 0 .. 159) */
typedef struct {
    uint8_t magic, sum;
    char name[14];
    int8_t p[NP_STORE];
} upatch_t;                                     /* 128 B: 32 of them fill one 4 KiB sector of the store */
#define UP_MAGIC 0xB5u
static upatch_t ustore[NUSER];
#define UX_MAGIC 0x5Au                          /* (0x59: 20 a slot, before OTT / MONO BASS / SUB LOCK; 0x58: 16, before PLAY and SPEED) */
#define UX_AT 0x400u                            /* (in the 2nd sector, after SEQ BASS / ARP / MACROS) */
static struct {                                 /* the user slots' settings past NP_STORE (compressor, phaser, types) */
    uint8_t magic, sum;
    int8_t p[NUSER][NP_MAX - NP_STORE];
} uext;
typedef char ids_fit[G_CLEAR < I_NONE ? 1 : -1];
typedef char np_fits[NP <= I_L1RATE && NP <= NP_MAX ? 1 : -1];   /* (the patch's ids under the others') */
#define CC_MAGIC 0x44u                          /* (0x43: before 0.9.55, the ids past the patch 4 lower) */
#define MX2_AT 0x790u                           /* (1.2.14b: the slots' MACROS 1 and 2, after the slots' rest) */
static struct { uint8_t magic, sum; int8_t m[32][16]; } umc;   /* per user slot: macro 1 and 2's four targets, then their four amounts */
#define UMC_MAGIC 0x6Du
#define WK_AT 0xC00u                            /* (the 2nd sector, after the slots' rest: the sound being made, AUTOSAVE) */
static struct {
    uint8_t magic, sum, bank, idx;
    char name[14];
    int8_t p[NP_MAX];
} work;
#define WK_MAGIC 0x57u
typedef char work_fits[WK_AT >= UX_AT + sizeof uext && WK_AT + sizeof work <= 4096u ? 1 : -1];
static uint8_t wk_sum(void) { const uint8_t *b = (const uint8_t *)&work + 2; uint32_t i, x = 0x5Au; for (i = 2; i < sizeof work; i++) x = (x * 7u + *b++) & 0xFFu; return (uint8_t)x; }
typedef char perf_fits_before_uext[sizeof perf <= UX_AT ? 1 : -1];   /* (the 2nd sector: SEQ/ARP/MACROS, then the slots' rest) */
typedef char uext_fits[UX_AT + sizeof uext <= 4096u ? 1 : -1];
typedef char umc_fits[UX_AT + sizeof uext <= MX2_AT && MX2_AT + sizeof umc <= WK_AT ? 1 : -1];
static uint8_t ux_sum(void) { const uint8_t *b = (const uint8_t *)uext.p; uint32_t i, x = 0x77; for (i = 0; i < sizeof uext.p; i++) x = (x * 7u + b[i]) & 0xFFu; return (uint8_t)x; }
static void ux_migrate(void)                    /* a store saved with 16 or 20 a slot: spread out, the new ones at their default */
{
    static uint8_t old[NUSER * 20u];
    uint32_t i, x = 0x77, k, m = uext.magic == 0x58u ? 16u : uext.magic == 0x59u ? 20u : 0u, keep;
    if (!m) return;
    memcpy(old, uext.p, NUSER * m);
    for (i = 0; i < NUSER * m; i++) x = (x * 7u + old[i]) & 0xFFu;
    if (x != uext.sum) { uext.magic = 0; return; }
    keep = m == 16u ? 16u : SM_SPEED + 1u - NP_STORE;   /* (what that layout really held) */
    for (k = 0; k < NUSER; k++)
        for (i = 0; i < NP_MAX - NP_STORE; i++)
            uext.p[k][i] = i < keep ? (int8_t)old[k * m + i] : NP_STORE + i < NP ? PD[NP_STORE + i].def : 0;
    uext.magic = UX_MAGIC;
    uext.sum = ux_sum();
}
static struct {
    uint8_t ver, midich, clock, oct;            /* midich 0: omni; clock 0 internal, 1 MIDI */
    uint16_t bpm10;
    uint8_t bank, idx, cores;                   /* cores 1: both (the voices on core 1) */
    uint8_t theme, pal, font;                   /* the Studio colour theme; pal unused (kept so older saves load); the font */
    uint8_t grid;                               /* LFO GRID: 0 ALL, 1 STRAIGHT (round divisions only) */
    uint8_t browse, fav[12];                    /* PRESETS: 0 all, 1 favorites only; the favorites (A then B) */
    uint8_t accel;                              /* the knobs' acceleration: 0 OFF, 1 ON, 2 FAST (appended: older saves load) */
    uint8_t c3col;                              /* (SHIFT's colours until 1.2.20b: unused, kept so older saves load) */
    uint8_t ui, ask;                            /* UI MODE: 0 CLASSIC, 1 SHIFT; ask which at each start */
    uint8_t zoom;                               /* LOUPE: the rows' and values' type as big as they fit */
    uint8_t mstart, mprog, mclk;                /* MIDI: start/stop the SEQ, program change loads, the clock out */
    uint8_t contrast;                           /* CONTRAST: 0 NORMAL, 1 HIGH (black and white), 2 MAX (+ the panel's darker gamma) */
    uint8_t norm, deep, askv;                   /* AUTO LEVEL on, DEEP BASS (0 off, 1 deep, 2 max); askv: the start question was switched off once (0.10) */
    uint8_t bri;                                /* BRIGHTNESS: 0 ECO, 1 NORMAL, 2 BRIGHT, 3 MAX */
    uint8_t qlfo;                               /* QUICK ASSIGN (LFO held + a knob): 0 LFO 1, 1 LFO 2 */
    uint8_t eng8;                               /* ENGINES: 0 ESSENTIAL (the first four: ANALOG CS WAVE FM), 1 ALL (nine) */
    uint8_t asave;                              /* AUTOSAVE: the sound being made kept every minute (back at the next start) */
    uint8_t pquant;                             /* FX PADS: the keys wait for the next 0 OFF, 1 BAR, 1/2, 1/4, 1/8, 1/16, 1/24, 1/32, 1/64 */
    uint8_t lang;                               /* (LANGUAGE until 1.2.20b: unused, kept so older saves load) */
    uint8_t sync;                               /* SYNC OUT: 1 a pulse every eighth on the left (POCKET OPERATOR SY, VOLCA), the sound in mono on the right */
    int8_t l3[NL3];                             /* LFO 3: shape, sync, rate, division, depth, destination (whatever the patch: 1.0.17) */
    uint8_t fav2[4];                            /* the favourites 96 .. 127 (1.0.32: 96 factory presets, 32 user) */
    uint8_t fav3[4];                            /* the favourites 128 .. 159 (1.0.50: 97 factory presets) */
    uint8_t scale, root;                        /* GROOVE: the scale the keys and the bass keep to (0 OFF) and its root, C = 0 (1.2.0b) */
    uint8_t cr[16];                             /* the last crash, kept through a power off (1.2.3b): PC, RET, the last branch (LE), up time in 10 ms (LE16), vector, count */
    uint8_t click;                              /* (1.2.11b) METRONOME: 0 OFF, 1 while recording, 2 while playing */
} set = {6, 0, 0, 0xFF, 1400, 0, 0, 1, 0, 0, 0, 0, 0, {0}, 1, 0, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 3, 1, 0, 1, 0, 0, 0, {0, 1, 64, 9, 0, D_CUT}, {0}, {0}, 0, 0, {0}, 1};
static void l3_push(void) { uint32_t i; for (i = 0; i < NL3; i++) l3cfg[i] = set.l3[i]; }   /* (the settings to the audio) */
/* ---- the user store (one sector) */
static uint8_t sqx_dirty;
typedef char sqx_fits[sizeof sqx <= 4096u ? 1 : -1];
static uint8_t sqx_sum(void) { const uint8_t *b = (const uint8_t *)sqx.p; uint32_t i, x = 0x29; for (i = 0; i < sizeof sqx.p; i++) x = (x * 5u + b[i]) & 0xFFu; return (uint8_t)x; }
static void sqx_mark(void) { sqx.sum = sqx_sum(); sqx_dirty = 1; }   /* (the sum kept current: a backup taken any time loads back) */
/* 1.0.53: the patterns 17..32 and the CHAIN, the 7th and 8th sectors (sqy is 4 KiB and a bit) */
static uint8_t sqy_dirty;
typedef char sqy_fits[sizeof sqy <= 8192u ? 1 : -1];
static uint8_t sqy_sum(void) { const uint8_t *b = (const uint8_t *)&sqy; uint32_t i, x = 0x5A; for (i = 2; i < sizeof sqy; i++) x = (x * 5u + b[i]) & 0xFFu; return (uint8_t)x; }
static void sqy_mark(void) { sqy.sum = sqy_sum(); sqy_dirty = 1; }
static void sqy_defaults(void)                  /* the 16 more patterns empty (16 steps, 1/16), every step 100 %; the CHAIN off and empty */
{
    uint32_t k;
    memset(&sqy, 0, sizeof sqy);
    sqy.magic = SY_MAGIC;
    memset(sqy.chain, 0xFF, sizeof sqy.chain);
    for (k = 0; k < SQ_NPAT - SQ_NLO; k++) { sqy.p[k].h.len = 16; sqy.p[k].h.rate = 3; memset(sqy.p[k].prob, 100, SQ_MAX); }
    sqy_mark();
}
static void sq_mark_k(uint32_t k) { if (k % SQ_NPAT < SQ_NLO) sqx_mark(); else sqy_mark(); }   /* (where pattern k's steps past 16, chances and conditions live) */
static void sqx_defaults(void)                  /* steps 17..64 rests, every step 100 % and ALWAYS */
{
    memset(&sqx, 0, sizeof sqx);
    { uint32_t k; for (k = 0; k < SQ_NLO; k++) memset(sqx.p[k].prob, 100, SQ_MAX); }
    sqx.magic = SX_MAGIC;
    sqx_mark();
}
/* DRUMS: the 4th and 5th sectors (dk is 5 KiB) */
static uint8_t dk_dirty;
typedef char dk_fits[sizeof dk <= 8192u ? 1 : -1];
static uint8_t dk_sum(void) { const uint8_t *b = (const uint8_t *)&dk; uint32_t i, x = 0x3D; for (i = 2; i < sizeof dk; i++) x = (x * 5u + b[i]) & 0xFFu; return (uint8_t)x; }
static void dk_mark(void) { dk.sum = dk_sum(); dk_dirty = 1; }
static void dk_defaults(void)                   /* the patterns empty (PLAY plays SEQ BASS as before), the sounds in the middle */
{
    static const int8_t P0[NDK][4] = {{105, 0, 64, 40}, {95, 0, 56, 70}, {90, 0, 60, 50}, {80, 0, 60, 64}, {78, 0, 60, 64},
                                      {95, 0, 64, 64}, {85, 0, 64, 64}, {70, 0, 64, 64}};
    uint32_t k;
    memset(&dk, 0, sizeof dk);
    dk.magic = DK_MAGIC; dk.vol = 100;
    memcpy(dk.prm, P0, sizeof dk.prm);
    for (k = 0; k < DK_NPAT; k++) dk.pat[k].len = 32;
    dk_mark();
}
/* PARAMETER LOCKS: the 6th sector (pl is 2 KiB) */
static uint8_t pl_dirty;
typedef char pl_fits[sizeof pl <= 4096u ? 1 : -1];
static uint8_t pl_sum(void) { const uint8_t *b = (const uint8_t *)&pl; uint32_t i, x = 0x3E; for (i = 2; i < sizeof pl; i++) x = (x * 5u + b[i]) & 0xFFu; return (uint8_t)x; }
static void pl_mark(void) { pl.sum = pl_sum(); pl_dirty = 1; }
static void pl_defaults(void) { memset(&pl, 0, sizeof pl); pl.magic = PL_MAGIC; pl_mark(); }
#if defined(KAWA_WASM)
static uint8_t w_store[32768];
static uint32_t w_store_gen;
static void store_load(void) { memcpy(ustore, w_store, sizeof ustore); memcpy(&perf, w_store + 4096, sizeof perf); memcpy(&uext, w_store + 4096 + UX_AT, sizeof uext); memcpy(&umc, w_store + 4096 + MX2_AT, sizeof umc); memcpy(&work, w_store + 4096 + WK_AT, sizeof work); memcpy(&sqx, w_store + 8192, sizeof sqx); memcpy(&dk, w_store + 12288, sizeof dk); memcpy(&pl, w_store + 20480, sizeof pl); memcpy(&sqy, w_store + 24576, sizeof sqy); }
static int store_save(void) { memcpy(w_store, ustore, sizeof ustore); w_store_gen++; return 0; }
static int perf_save(void) { memcpy(w_store + 4096, &perf, sizeof perf); memcpy(w_store + 4096 + UX_AT, &uext, sizeof uext); memcpy(w_store + 4096 + MX2_AT, &umc, sizeof umc); memcpy(w_store + 4096 + WK_AT, &work, sizeof work); if (sqx_dirty) { memcpy(w_store + 8192, &sqx, sizeof sqx); sqx_dirty = 0; } if (dk_dirty) { memcpy(w_store + 12288, &dk, sizeof dk); dk_dirty = 0; } if (pl_dirty) { memcpy(w_store + 20480, &pl, sizeof pl); pl_dirty = 0; } if (sqy_dirty) { memcpy(w_store + 24576, &sqy, sizeof sqy); sqy_dirty = 0; } w_store_gen++; return 0; }
static int settings_write(void) { return settings_save(&set, sizeof set); }
#else
static void store_load(void)
{
    if (!flash_ok || st_read(STORE_LO, ustore, sizeof ustore)) memset(ustore, 0xFF, sizeof ustore);
    if (!flash_ok || st_read(STORE_LO + 0x1000u, &perf, sizeof perf)) memset(&perf, 0xFF, sizeof perf);
    if (!flash_ok || st_read(STORE_LO + 0x1000u + UX_AT, &uext, sizeof uext)) memset(&uext, 0xFF, sizeof uext);
    if (!flash_ok || st_read(STORE_LO + 0x1000u + MX2_AT, &umc, sizeof umc)) memset(&umc, 0xFF, sizeof umc);
    if (!flash_ok || st_read(STORE_LO + 0x1000u + WK_AT, &work, sizeof work)) memset(&work, 0xFF, sizeof work);
    if (!flash_ok || st_read(STORE_LO + 0x2000u, &sqx, sizeof sqx)) memset(&sqx, 0xFF, sizeof sqx);
    if (!flash_ok || st_read(STORE_LO + 0x3000u, &dk, sizeof dk)) memset(&dk, 0xFF, sizeof dk);
    if (!flash_ok || st_read(STORE_LO + 0x5000u, &pl, sizeof pl)) memset(&pl, 0xFF, sizeof pl);
    if (!flash_ok || st_read(STORE_LO + 0x6000u, &sqy, sizeof sqy)) memset(&sqy, 0xFF, sizeof sqy);
}
static int perf_save(void)                      /* the store's second sector: SEQ BASS, ARP, MACROS, the slots' rest */
{
    uint32_t took;
    int rc;
    if (!flash_ok) return -1;
    c1_pause();
    rc = fl_erase4k(STORE_LO + 0x1000u, &took);
    if (!rc) rc = fl_write(STORE_LO + 0x1000u, (const uint8_t *)&perf, sizeof perf);
    if (!rc) rc = fl_write(STORE_LO + 0x1000u + UX_AT, (const uint8_t *)&uext, sizeof uext);
    if (!rc && umc.magic == UMC_MAGIC) rc = fl_write(STORE_LO + 0x1000u + MX2_AT, (const uint8_t *)&umc, sizeof umc);
    if (!rc && work.magic == WK_MAGIC) rc = fl_write(STORE_LO + 0x1000u + WK_AT, (const uint8_t *)&work, sizeof work);
    if (!rc && sqx_dirty) {                     /* (the third sector: only when SEQ BASS's long part changed) */
        rc = fl_erase4k(STORE_LO + 0x2000u, &took);
        if (!rc) rc = fl_write(STORE_LO + 0x2000u, (const uint8_t *)&sqx, sizeof sqx);
        if (!rc) sqx_dirty = 0;
    }
    if (!rc && dk_dirty) {                      /* (DRUMS: the 4th and 5th sectors, when they changed) */
        rc = fl_erase4k(STORE_LO + 0x3000u, &took);
        if (!rc) rc = fl_erase4k(STORE_LO + 0x4000u, &took);
        if (!rc) rc = fl_write(STORE_LO + 0x3000u, (const uint8_t *)&dk, sizeof dk);
        if (!rc) dk_dirty = 0;
    }
    if (!rc && pl_dirty) {                      /* (PARAMETER LOCKS: the 6th sector) */
        rc = fl_erase4k(STORE_LO + 0x5000u, &took);
        if (!rc) rc = fl_write(STORE_LO + 0x5000u, (const uint8_t *)&pl, sizeof pl);
        if (!rc) pl_dirty = 0;
    }
    if (!rc && sqy_dirty) {                     /* (1.0.53: SEQ BASS 17..32 and the CHAIN, the 7th and 8th sectors) */
        rc = fl_erase4k(STORE_LO + 0x6000u, &took);
        if (!rc) rc = fl_erase4k(STORE_LO + 0x7000u, &took);
        if (!rc) rc = fl_write(STORE_LO + 0x6000u, (const uint8_t *)&sqy, sizeof sqy);
        if (!rc) sqy_dirty = 0;
    }
    c1_resume();
    return rc;
}
static int store_save(void)                     /* (core 1 waits in RAM while the flash is busy) */
{
    uint32_t took;
    int rc;
    if (!flash_ok) return -1;
    c1_pause();
    rc = fl_erase4k(STORE_LO, &took);
    if (!rc) rc = fl_write(STORE_LO, (const uint8_t *)ustore, sizeof ustore);
    c1_resume();
    return rc;
}
static int settings_write(void)
{
    int rc;
    c1_pause();
    rc = settings_save(&set, sizeof set);
    c1_resume();
    return rc;
}
#endif
