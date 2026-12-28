/* SPDX-License-Identifier: GPL-3.0-only */
/* Buoyage: the patterns as a whole: their names, the library loaded into one, GROOVE. Included by buoyage_ui.c, where it stood.
 * (The library itself: buoyage_patlib.c; one step at a time: buoyage_steps.c; what plays them: buoyage_dsp.c) */
/* the libraries: PRESET 0 is the pattern as it was before turning (MY PATTERN), kept until something is changed by hand */
static uint8_t sq_psel, dk_psel, dk_trk, dk_cur;
static uint8_t sq_chpos;                        /* the CHAIN's place being edited (1.0.53) */
/* PIANO ROLL (1.0.53, win 8: SEQ pressed again on SEQ BASS) and PATTERN NAME (win 9: SAVE in it) */
static char sq_nbuf[11];
static uint8_t sq_npos, sq_nfresh;              /* (fresh: the first letter typed replaces the whole name) */
static const char *sq_name(uint32_t k)          /* the pattern's name: its own, or the library's (P01..P08), or none */
{
    static char b[11];
    uint32_t i, n = 0;
    k %= SQ_NPAT;
    if (sqy.magic == SY_MAGIC)
        for (i = 0; i < 10u && sqy.name[k][i]; i++) { b[i] = sqy.name[k][i]; if (b[i] != ' ') n = i + 1u; }
    b[n] = 0;
    return n ? b : k < 8u ? SQ_DEF[k][0] : "";
}
static void sq_name_open(void)
{
    uint32_t i;
    const char *s = sq_name(perf.cur);
    for (i = 0; i < 10u; i++) sq_nbuf[i] = ' ';
    for (i = 0; i < 10u && s[i]; i++) sq_nbuf[i] = s[i];
    sq_nbuf[10] = 0; sq_npos = 0; sq_nfresh = 1; win = 9; g_force = 1;
}
static void sq_name_keep(void)
{
    uint32_t i, k = perf.cur % SQ_NPAT;
    for (i = 0; i < 10u; i++) sqy.name[k][i] = sq_nbuf[i];
    sqy_mark(); perf_touch();
    win = 8; g_force = 1;
    toast("Name saved");
}

static struct { uint8_t note[SQ_MAX], fl[SQ_MAX], cond[SQ_MAX], prob[SQ_MAX], len, rate, swing, k, ok; } sq_bk;
static struct { dkpat_t p; uint8_t k, ok; } dk_bk;
static void sq_edited(void) { sq_psel = 0; sq_bk.ok = 0; }
static void dk_edited(void) { dk_psel = 0; dk_bk.ok = 0; }
static void sq_backup(int restore)
{
    uint32_t k = perf.cur % SQ_NPAT, i;
    seqpat_t *q = sq_hd(k);
    if (restore && (!sq_bk.ok || sq_bk.k != k)) return;
    for (i = 0; i < SQ_MAX; i++) {
        if (restore) { *sq_np(k, i) = sq_bk.note[i]; *sq_fp(k, i) = sq_bk.fl[i]; *sq_cp(k, i) = sq_bk.cond[i]; *sq_pp(k, i) = sq_bk.prob[i]; }
        else { sq_bk.note[i] = *sq_np(k, i); sq_bk.fl[i] = *sq_fp(k, i); sq_bk.cond[i] = *sq_cp(k, i); sq_bk.prob[i] = *sq_pp(k, i); }
    }
    if (restore) { q->len = sq_bk.len; q->rate = sq_bk.rate; q->swing = sq_bk.swing; }
    else { sq_bk.len = q->len; sq_bk.rate = q->rate; sq_bk.swing = q->swing; sq_bk.k = (uint8_t)k; sq_bk.ok = 1; }
}
static uint32_t sq_gl_near(uint32_t g, uint32_t m)   /* a note length index, m times as long */
{
    uint32_t i, best = 0;
    uint64_t want = (uint64_t)SQ_GL[g] * m, bd = ~0ull;
    if (g == 15u) return 15u;
    for (i = 0; i < 15u; i++) { uint64_t d = SQ_GL[i] > want ? SQ_GL[i] - want : want - SQ_GL[i]; if (d < bd) { bd = d; best = i; } }
    return best;
}
static uint32_t pre_size(uint32_t l) { return l <= 16u ? 16u : l <= 32u ? 32u : 64u; }   /* (a library pattern: as long as the pattern it goes in) */
static void sq_load_preset(uint32_t sel)        /* 1.. : SQP[sel - 1], at the pattern's length: 32 the riff and its fill, 64 twice that, 16 the riff alone */
{
    uint32_t pi = (sel - 1u) % NSQP, size = pre_size(sq_len()), m = size / 16u, k = perf.cur % SQ_NPAT, i, seg, root = 12;
    uint8_t n[16], f[16], g[16];
    sq_parse(SQP[pi].t, n, f, g);
    for (i = 0; i < 16u; i++) if (f[i] & SF_ON) { root = n[i]; break; }
    for (i = 0; i < SQ_MAX; i++) { *sq_np(k, i) = (uint8_t)root; *sq_fp(k, i) = 0; *sq_cp(k, i) = 0; *sq_pp(k, i) = 100; }
    if (SQP[pi].stretch) {
        for (i = 0; i < 16u; i++)
            if (f[i] & SF_ON) { *sq_np(k, i * m) = n[i]; *sq_fp(k, i * m) = f[i]; *sq_cp(k, i * m) = (uint8_t)(sq_gl_near(g[i], m) << 4); }
    } else {
        for (seg = 0; seg < m; seg++)
            for (i = 0; i < 16u; i++) {
                uint32_t at = seg * 16u + i;
                *sq_np(k, at) = (uint8_t)clampi(n[i] + (m == 4u && seg == 2u ? 5 : 0), 0, 48);
                *sq_fp(k, at) = f[i];
                *sq_cp(k, at) = (uint8_t)(g[i] << 4);
            }
        if (m > 1u) {                           /* the fill: the root, its fifth, the octave, the fifth */
            static const uint8_t UP[4] = {0, 7, 12, 7}, FL[4] = {SF_ON | SF_ACC, SF_ON, SF_ON | SF_SLIDE, SF_ON};
            for (i = 0; i < 4u; i++) { uint32_t at = size - 4u + i; *sq_np(k, at) = (uint8_t)clampi((int32_t)(root + UP[i]), 0, 48); *sq_fp(k, at) = FL[i]; *sq_cp(k, at) = 0; }
        }
    }
    sq_hd(k)->len = (uint8_t)size;
    sq_hd(k)->rate = 3;
    if (sq_cur_step >= size) sq_cur_step = 0;
    sqx_touch();
}
static void dk_load_preset(uint32_t sel)        /* 1.. : DKP[sel - 1], at the pattern's length (as SEQ BASS) */
{
    uint32_t pi = (sel - 1u) % NDKP, size = pre_size(dk_len()), m = size / 16u, t, i, seg;
    dkpat_t *q = &dk.pat[dk.cur % DK_NPAT];
    const char *c = DKP[pi].t;
    memset(q->on, 0, sizeof q->on); memset(q->acc, 0, sizeof q->acc); memset(q->pc, 0, sizeof q->pc);
    for (t = 0; t < NDK; t++) {
        for (i = 0; i < 16u && *c && *c != '|'; i++, c++)
            if (*c != '.')
                for (seg = 0; seg < m; seg++) {
                    uint32_t at = seg * 16u + i;
                    q->on[at] |= (uint8_t)(1u << t);
                    if (*c == 'X') q->acc[at] |= (uint8_t)(1u << t);
                    if (*c == '?') q->pc[t][at] = 9u << 4;   /* (DK_PROB[9]: 50 %) */
                }
        while (*c && *c != '|') c++;
        if (*c == '|') c++;
    }
    if (m > 1u) {                               /* the fill: four snares (ACOUSTIC: three toms), the last one accented; 64: a cymbal to start */
        for (i = size - 4u; i < size; i++) {
            t = dk.kit % DK_NKIT == DK_ACOU && i < size - 1u ? DK_TOM : DK_SNARE;
            q->on[i] |= (uint8_t)(1u << t); q->pc[t][i] = 0;
        }
        q->acc[size - 1u] |= 1u << DK_SNARE;
        if (m == 4u) { q->on[0] |= 1u << DK_CYM; q->acc[0] |= 1u << DK_CYM; }
    }
    q->len = (uint8_t)size;
    if (dk_cur >= size) dk_cur = 0;
    dk_touch();
}
/* ---- GROOVE (1.2.0b): the drums and the bass line made from a few settings; the scale the keys keep to */
static const uint16_t SCALE_MASK[8] = {0xFFFu, 0x5ADu, 0xAB5u, 0x6ADu, 0x5ABu, 0x4A9u, 0x9ADu, 0x4E9u};   /* OFF, MINOR, MAJOR, DORIAN, PHRYGIAN, MIN PENTA, HARM MINOR, BLUES (bit = semitone) */
static uint8_t gr[8] = {1, 5, 0, 0, 6, 3, 2, 2};   /* STYLE DENS VARIATION FILL, then the bass's DENSITY OCTAVES SLIDES KICK (the scale and root: in set) */
static uint32_t gr_seed;
static uint32_t gr_rnd(void) { gr_seed ^= gr_seed << 13; gr_seed ^= gr_seed >> 17; gr_seed ^= gr_seed << 5; return gr_seed; }
static int gr_chance(uint32_t pct) { return (gr_rnd() >> 8) % 100u < pct; }
static int in_scale(int32_t n) { return (SCALE_MASK[set.scale % 8u] >> (uint32_t)((n - (int32_t)set.root + 120) % 12)) & 1; }
static int32_t scale_snap(int32_t n) { int32_t i; for (i = 0; i < 12 && !in_scale(n - i); i++) {} return n - (i < 12 ? i : 0); }
static void gr_bass(void);
static void gr_drums(void);
static void gr_quantize(void);
static void load_preset(uint32_t bank, uint32_t k);
/* GROOVE PRESETS (1.2.15b): a whole start in one turn: the drums' style and kit, the bass line's shape, the scale, the
 * tempo and a sound that suits it */
typedef struct { const char *name, *style, *sound; uint8_t dens, var, fill, kit, scale, root, bdens, boct, bslide, kick; uint16_t bpm10; } grp_t;
static const grp_t GRP[] = {
    {"DNB ROLLER", "DNB", "ROLLING REESE", 6, 3, 1, 1, 1, 9, 7, 4, 3, 2, 1740},
    {"NEURO", "DNB", "NEURO STAB", 7, 8, 2, 1, 4, 5, 6, 5, 2, 2, 1740},
    {"JUNGLE", "JUNGLE", "AMEN SUB", 7, 6, 2, 0, 1, 2, 4, 3, 2, 0, 1700},
    {"DUBSTEP HALF", "DUBSTEP", "WOBBLE 01", 5, 1, 1, 0, 4, 4, 4, 3, 5, 1, 1400},
    {"TRAP 808", "TRAP", "TRAP 808", 5, 2, 1, 0, 6, 1, 3, 2, 8, 1, 1400},
    {"DUB TECHNO", "DUB TECHNO", "DUB STAB", 5, 2, 0, 2, 1, 2, 3, 2, 1, 2, 1200},
    {"DUB SKANK", "DUB", "DUB SKANK", 4, 1, 0, 2, 1, 7, 6, 3, 1, 1, 1300},
    {"TECHNO DRIVE", "TECHNO", "TECHNO ROLLER", 6, 4, 1, 1, 4, 9, 7, 2, 1, 2, 1300},
    {"HOUSE PLUCK", "HOUSE", "PLUCK HOUSE", 6, 2, 1, 1, 1, 5, 6, 3, 2, 2, 1240},
    {"UK GARAGE", "UK GARAGE", "REESE CLASSIC", 6, 5, 1, 1, 1, 7, 5, 4, 4, 0, 1340},
    {"MINIMAL", "MINIMAL", "MINIMAL CLICK", 4, 3, 0, 1, 1, 9, 4, 2, 1, 2, 1250},
    {"ELECTRO ACID", "ELECTRO", "ACID SQUELCH", 6, 3, 1, 0, 3, 4, 6, 3, 3, 0, 1260},
};
#define NGRP (sizeof GRP / sizeof GRP[0])
static uint8_t grp_cur;
static void grp_apply(uint32_t v)
{
    const grp_t *g = &GRP[(v - 1u) % NGRP];
    uint32_t k;
    for (k = 0; k < NDKP && !str_eq(DKP[k].name, g->style); k++) {}
    gr[0] = (uint8_t)(k < NDKP ? k + 1u : 1u); gr[1] = g->dens; gr[2] = g->var; gr[3] = g->fill;
    gr[4] = g->bdens; gr[5] = g->boct; gr[6] = g->bslide; gr[7] = g->kick;
    dk.kit = g->kit; set.scale = g->scale; set.root = g->root; set.bpm10 = g->bpm10; ks_bpm10 = g->bpm10; set_dirty = 1; set_ms = fm1_ms;
    gr_drums(); gr_bass(); gr_quantize();
    for (k = 0; k < NFACTORY && !str_eq(FACTORY[k].name, g->sound); k++) {}
    if (k < NFACTORY) load_preset(0, k);
    toast(g->name);
}
static void gr_drums(void)                     /* the style's rhythm, thinned or filled by DENSITY, varied by VARIATION, a FILL at the end */
{
    dkpat_t *q = &dk.pat[dk.cur % DK_NPAT];
    uint32_t i, t, len, dn = gr[1], fill = gr[3];
    dk_load_preset(gr[0]);
    len = dk_len();
    gr_seed = 0x9E3779B9u ^ (uint32_t)gr[2] * 2654435761u ^ (uint32_t)gr[0] * 40503u;
    for (i = 0; i < len; i++)
        for (t = DK_CLAP; t < NDK; t++) {      /* (the kick and the snare stay as the style has them) */
            uint8_t bit = (uint8_t)(1u << t);
            if ((q->on[i] & bit) && dn < 5u && gr_chance((5u - dn) * 18u)) { q->on[i] &= (uint8_t)~bit; q->acc[i] &= (uint8_t)~bit; }
            else if (!(q->on[i] & bit) && dn > 5u && (t == DK_CH || (t == DK_OH && i % 4u == 2u)) && gr_chance((dn - 5u) * (t == DK_CH ? 14u : 6u))) q->on[i] |= bit;
            else if (gr[2] && (q->on[i] & bit) && t != DK_CH && gr_chance(10u)) { uint32_t j = (i + 1u) % len; if (!(q->on[j] & bit)) { q->on[i] &= (uint8_t)~bit; q->on[j] |= bit; } }
        }
    for (i = 0; i < len; i++) { q->on[i] &= (uint8_t)~(1u << DK_PERC); q->acc[i] &= (uint8_t)~(1u << DK_PERC); }   /* (1.2.19b: no PERC in GROOVE: the cowbell) */
    if (fill) {                                /* LIGHT: snares on the last 2 steps, MEDIUM: 4, BIG: 4 with toms and a cymbal on the 1 */
        uint32_t n = fill == 1u ? 2u : 4u;
        for (i = len - n; i < len; i++) { q->on[i] |= 1u << DK_SNARE; q->pc[DK_SNARE][i] = 0; if (fill == 3u && i % 2u) q->on[i] |= 1u << DK_TOM; }
        q->acc[len - 1u] |= 1u << DK_SNARE;
        if (fill == 3u) { q->on[0] |= 1u << DK_CYM; q->acc[0] |= 1u << DK_CYM; }
    }
    dk_psel = 0; dk_edited(); dk_touch();
}
static void gr_bass(void)                      /* a bass line in the scale, on or between the kicks, its octaves and slides */
{
    uint32_t k = perf.cur % SQ_NPAT, len = sq_len(), i, kick, pct;
    const dkpat_t *d = &dk.pat[dk.cur % DK_NPAT];
    uint32_t dlen = dk_len();
    int32_t deg[12], nd = 0, j;
    for (j = 0; j < 12; j++) if ((SCALE_MASK[set.scale % 8u] >> j) & 1u) deg[nd++] = j;
    gr_seed = 0x85EBCA6Bu ^ (uint32_t)gr[2] * 2246822519u ^ (uint32_t)gr[4] * 977u;
    for (i = 0; i < len; i++) {
        uint8_t *f = sq_fp(k, i);
        int32_t n;
        uint32_t r = gr_rnd() >> 8;
        kick = (d->on[i % dlen] >> DK_KICK) & 1u;
        pct = gr[4] * 9u + (i % 4u == 0u ? 15u : i % 2u ? 0u : 6u);
        if (gr[7] == 1u) pct = kick ? 95u : pct / 4u;            /* ON KICK */
        else if (gr[7] == 2u) pct = kick ? 0u : pct + 10u;        /* OFF KICK: the rolling basses */
        *sq_pp(k, i) = 100; *sq_cp(k, i) = 4u << 4;              /* (1 STEP) */
        if (r % 100u >= pct) { *f = 0; continue; }
        r = gr_rnd() >> 8;
        j = r % 100u < 60u ? 0 : r % 100u < 75u ? (nd > 4 ? 4 : nd - 1) : r % 100u < 87u ? (nd > 2 ? 2 : 0) : nd - 1;   /* the root mostly, its fifth, its third, its seventh */
        if (set.scale == 0u) j = r % 100u < 70u ? 0 : -1;        /* (no scale: the root, or its fifth) */
        n = 12 + (int32_t)set.root + (j < 0 ? 7 : deg[j]);
        if (gr_chance(gr[5] * 8u)) n += 12;
        *sq_np(k, i) = (uint8_t)clampi(n, 0, 48);
        *f = (uint8_t)(SF_ON | (i % 4u == 0u && gr_chance(40u) ? SF_ACC : 0u) | (gr_chance(gr[6] * 8u) ? SF_SLIDE : 0u));
    }
    sq_psel = 0; sqx_touch(); sq_edited();
}
static void gr_quantize(void)                  /* the bass pattern's notes kept in the scale (SCALE or ROOT turned) */
{
    uint32_t k = perf.cur % SQ_NPAT, i;
    if (!set.scale) return;
    for (i = 0; i < SQ_MAX; i++) *sq_np(k, i) = (uint8_t)clampi(scale_snap(24 + *sq_np(k, i)) - 24, 0, 48);
    sqx_touch();
}
static void seq_play(int on)
{
    ev_push(EV_SEQ, on ? 1u : 0u, set.clock ? 0u : 1u);
    if (!on) sq_rec = 0;
}
