/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB: Daylight Studio UI (6 pure-palette themes sharing one hardware-grade layout).
 * Every visual is drawn with integers only (no FPU), from the patch and what the voices say (ksub_dsp.c). */
enum { VZ_NONE, VZ_SCOPE, VZ_OSCA, VZ_OSCB, VZ_SUB, VZ_MIX, VZ_ENV0, VZ_ENV1, VZ_ENV2, VZ_FILT, VZ_LFO1, VZ_LFO2, VZ_STEP,
       VZ_SEQ, VZ_SMP, VZ_DRIVE, VZ_CRUSH, VZ_CHORUS, VZ_DELAY, VZ_REVERB, VZ_MASTER, VZ_COMP, VZ_PHASER, VZ_OTT, VZ_CPU, VZ_DRUM, VZ_ARP };
static const uint8_t VZ_OF[] = {VZ_SCOPE, VZ_MIX, VZ_OSCA, VZ_OSCB, VZ_SUB, VZ_SMP, VZ_ENV0, VZ_ENV2, VZ_FILT, VZ_SEQ, VZ_DRUM, VZ_DRUM, VZ_LFO1, VZ_LFO2, VZ_NONE, VZ_STEP, VZ_NONE, VZ_DRIVE, VZ_DELAY, VZ_COMP, VZ_NONE, VZ_MASTER, VZ_NONE, VZ_NONE, VZ_NONE, VZ_ARP, VZ_NONE, VZ_CPU, VZ_NONE};
typedef char vz_fits[sizeof VZ_OF == sizeof VIEWS / sizeof VIEWS[0] ? 1 : -1];
static const char *const PAGE_SHORT[NPAGE] = {"PLAY", "BASS", "ENV", "SEQ", "LFO", "FX", "PRE", "SYS"};
static int16_t live[224];

/* ---------------------------------------------------------------- small pieces */
static void draw_poly(int32_t x, int32_t y, int32_t w, int32_t h, const int16_t *pt, uint32_t n, uint16_t c)   /* Q15 points */
{
    uint32_t i;
    int32_t cy = y + h / 2, px = x, py = cy - (pt[0] * (h / 2 - 1)) / 32768;
    if (!g_vis(y - 1, h + 2)) return;
    for (i = 1; i < n; i++) {
        int32_t xx = x + (int32_t)(i * (uint32_t)(w - 1) / (n - 1u)), yy = cy - (pt[i] * (h / 2 - 1)) / 32768;
        g_line(px, py, xx, yy, c);
        g_line(px, py + 1, xx, yy + 1, g_mix(K_PANEL, c, 120));
        px = xx;
        py = yy;
    }
}
static void g_col(int32_t x, int32_t ytop, int32_t ybot, uint16_t fill, uint16_t edge)   /* a filled column with a lit top */
{
    if (ytop < ybot) g_rect(x, ytop, 1, ybot - ytop, fill);
    g_px(x, ytop, edge);
    g_px(x, ytop + 1, edge);
}
static int32_t dest_of(uint32_t id)             /* the destination that moves this parameter (-1: none) */
{
    switch (id) {
    case F_CUT: return D_CUT; case F_RES: return D_RES; case F_DRV: return D_DRV;
    case A_LVL: return D_ALVL; case A_P1: return D_AP1; case A_P2: return D_AP2; case A_P3: return D_AP3;
    case I_ABMIX: return D_ABMIX;
    case A_OCT: case A_SEMI: case A_FINE: return D_APIT;
    case B_LVL: return D_BLVL; case B_P1: return D_BP1; case B_P2: return D_BP2; case B_P3: return D_BP3;
    case B_OCT: case B_SEMI: case B_FINE: return D_BPIT;
    case X_AMT: return D_XMOD; case S_LVL: return D_SUB; case N_LVL: return D_NOISE; case N_COL: return D_NCOL;
    case L1_DEP: return D_WOB;
    case F_ENV: return D_FENV; case L2_DEP: return D_L2DEP; case L1_RATE: case L1_DIV: return D_L1RATE;
    case L2_RATE: case L2_DIV: return D_L2RATE; case ST_GATE: return D_GATE;
    case DR_AMT: return D_DRAMT; case DR_MIX: return D_DRMIX; case CR_BITS: return D_CRBITS; case CR_RATE: return D_CRRATE;
    case CR_MIX: return D_CRMIX; case CH_RATE: return D_CHRATE; case CH_DEP: return D_CHDEP; case CH_MIX: return D_CHMIX;
    case DL_FB: return D_DLFB; case DL_TONE: return D_DLTONE; case DL_MIX: return D_DLMIX; case RV_SIZE: return D_RVSIZE;
    case RV_DAMP: return D_RVDAMP; case RV_MIX: return D_RVMIX; case MS_GLUE: return D_GLUE; case MS_SUB: return D_SUBB;
    case MS_VOL: return D_VOL; case I_L1RATE: return D_L1RATE; case I_L2RATE: return D_L2RATE;
    case CP_AMT: return D_CPAMT; case PH_RATE: return D_PHRATE; case PH_DEP: return D_PHDEP; case PH_MIX: return D_PHMIX;
    case G_EQ_F: return (int32_t)(D_EQ1F + (eq_cur & 3u)); case G_EQ_G: return (int32_t)(D_EQ1G + (eq_cur & 3u));   /* (the band being set) */
    default: {                                  /* the others (1.0.16): one destination each */
        uint32_t k;
        for (k = 0; k < ND - D_N0; k++) if (GD_ID[k] == id) return (int32_t)(D_N0 + k);
        return -1;
    }
    }
}

/* ---------------------------------------------------------------- the visuals */
static void vis_env(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t k)
{
    static const uint8_t PA[3][4] = {{AE_A, AE_D, AE_S, AE_R}, {FE_A, FE_D, FE_S, FE_R}, {ME_A, ME_D, 0, ME_D}};
    int32_t a = patch[PA[k][0]], d = patch[PA[k][1]], s = k == 2u ? 0 : patch[PA[k][2]] * 258, r = patch[PA[k][3]];
    int32_t wa = 2 + a, wd = 2 + d, ws = k == 2u ? 0 : 40, wr = k == 2u ? 0 : 2 + r, tot = wa + wd + ws + wr, W = w - 10;
    int32_t x0 = x + 5, xa, xd, xs, xr, y0 = y + h - 4, H = h - 9, px, st = env_st_show[k], lv = env_lv_show[k];
    uint16_t fill = g_mix(K_PANEL, K_WAVE, 70);
    xa = x0 + wa * W / tot; xd = xa + wd * W / tot; xs = xd + ws * W / tot; xr = xs + wr * W / tot;
    if (!g_vis(y, h)) return;
    for (px = x0; px <= xr; px++) {
        int32_t l, t;
        if (px <= xa) l = xa > x0 ? 32767 * (px - x0) / (xa - x0) : 32767;
        else if (px <= xd) { t = 32767 - 32767 * (px - xa) / (xd - xa + 1); l = s + mul15(32767 - s, mul15(t, t)); }
        else if (px <= xs) l = s;
        else { t = 32767 - 32767 * (px - xs) / (xr - xs + 1); l = mul15(s, mul15(t, t)); }
        g_col(px, y0 - l * H / 32767, y0, fill, K_WAVE);
    }
    g_rect(x0, y0, W, 1, K_LINE);
    if (st) {                                   /* where the newest note is on it */
        int32_t dx;
        if (st == 1) dx = x0 + (xa - x0) * lv / 32767;
        else if (st == 2) dx = xa + (xd - xa) * (32767 - lv) / (32767 - s + 1);
        else if (st == 3) dx = xd + (xs - xd) / 2;
        else dx = xs + (xr - xs) * (s ? clampi(32767 - lv * 32767 / (s + 1), 0, 32767) : 32767 - lv) / 32767;
        dx = clampi(dx, x0, xr);
        g_rect(dx - 3, y0 - lv * H / 32767 - 3, 7, 7, K_LIME);
        g_rect(dx - 1, y0 - lv * H / 32767 - 1, 3, 3, K_INK);
    }
}
static void vis_filter(int32_t x, int32_t y, int32_t w, int32_t h)
{
    int32_t ic = patch[F_CUT] * 2, res = patch[F_RES], ft = patch[F_TYPE], px, W = w - 10, top = y + 3, H = h - 7;
    int32_t peak = res * 15 * 256 / 127, fc = KS_CUT_HZ[ic];
    uint16_t fill = g_mix(K_PANEL, K_WAVE, 70);
    if (!g_vis(y, h)) return;
    for (px = 0; px < W; px++) {
        int32_t i = px * 255 / (W - 1), o = (i - ic) * 256 / 26, ao = o < 0 ? -o : o, db = 0, b;   /* o: octaves Q8, db Q8 */
        b = ao < 154 ? peak - peak * ao / 154 : 0;   /* the resonance, over 0.6 octave */
        switch (ft) {
        case FT_LP24: db = o > 0 ? -24 * o : 0; db += b; break;
        case FT_LP12: db = o > 0 ? -12 * o : 0; db += b; break;
        case FT_DIODE: db = o > 0 ? -18 * o : 0; db += b; break;
        case FT_BP24: db = -24 * ao + b; break;
        case FT_HP: db = o < 0 ? 24 * o : 0; db += b; break;
        case FT_BP: db = -12 * ao + b; break;
        case FT_NOTCH: db = ao < 77 ? -36 * 256 + 36 * 256 * ao / 77 : 0; break;
        case FT_VOWEL: {                        /* the three formants of the vowel the cutoff points at */
            uint32_t vw = (uint32_t)q8to15(patch[F_CUT] * 256) * 4u, vi = vw >> 15, k;
            int32_t hz = KS_CUT_HZ[i];
            if (vi > 3u) vi = 3u;
            db = -18 * 256;
            for (k = 0; k < 3u; k++) {
                int32_t f = VOX_F[vi][k], d = hz > f ? hz - f : f - hz, bw = f / 4 + 60;
                int32_t pk = -18 * 256 + (18 * 256 + peak) * (bw - d) / bw - (int32_t)k * 6 * 256;
                if (d < bw && pk > db) db = pk;
            }
            break;
        }
        default: {                              /* COMB: peaks every cutoff Hz */
            db = (sin32((uint32_t)((uint32_t)KS_CUT_HZ[i] * (0xFFFFFFFFu / (uint32_t)(fc ? fc : 1))) + 0x40000000u) * (6 + res / 8)) >> 7;
            break;
        }
        }
        db = clampi(db, -36 * 256, 18 * 256);
        g_col(x + 5 + px, top + (18 * 256 - db) * H / (54 * 256), y + h - 4, fill, K_WAVE);
    }
    {
        int32_t xc = x + 5 + ic * (W - 1) / 255, xl = x + 5 + (cut_show >> 7) * (W - 1) / 255;
        g_rect(xc, top, 1, H, K_LINE);
        if (ks_sounding) { g_rect(xl - 3, top + 2, 7, 7, K_LIME); g_rect(xl - 1, top + 4, 3, 3, K_INK); }
    }
}
static void vis_lfo(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t k)
{
    int16_t pt[112];
    uint32_t i, ph = lfo_ph_show[k];
    lfo_t l;
    if (!g_vis(y, h)) return;
    memset(&l, 0, sizeof l);
    l.sh = 20000; l.sh0 = -12000;
    for (i = 0; i < 112u; i++) pt[i] = (int16_t)lfo_shape(&l, i * (0xFFFFFFFFu / 56u), (uint32_t)patch[L1_SHP + k * LFO_2]);
    g_rect(x + 4, y + h / 2, w - 8, 1, K_LINE);
    draw_poly(x + 4, y + 2, w - 8, h - 4, pt, 112, K_WAVE);
    {
        int32_t dx = x + 4 + (int32_t)((ph >> 24) * (uint32_t)(w - 9) / 510u), dy = y + h / 2 - (lfo[k].out * (h / 2 - 3)) / 32768;
        g_rect(dx - 3, dy - 3, 7, 7, K_LIME);
    }
}
static void vis_step(int32_t x, int32_t y, int32_t w, int32_t h)
{
    int32_t i, bw = (w - 8) / 16, x0 = x + 4 + (w - 8 - bw * 16) / 2, H = h - 8;
    if (!g_vis(y, h)) return;
    for (i = 0; i < 16; i++) {
        int32_t lv;
        char c = STEP_PAT[patch[ST_PAT] & 15][i];
        lv = patch[ST_PAT] == 15 ? (int32_t)(((uint32_t)i * 2654435761u) >> 28) : c <= '9' ? c - '0' : c - 'A' + 10;
        g_rect(x0 + i * bw + 1, y + 4, bw - 2, H, K_TRACK);
        g_rect(x0 + i * bw + 1, y + 4 + H - lv * H / 15, bw - 2, lv * H / 15,
               !patch[ST_ON] ? K_LINE : i == step_pos ? K_LIME : (i & 3) ? K_WAVE : g_mix(K_WAVE, K_WHITE, 90));
    }
}
static void vis_seq(int32_t x, int32_t y, int32_t w, int32_t h)   /* SEQ BASS: 16 steps as a little piano roll (the cursor's page of 16) */
{
    const seqpat_t *q = sq_pat();
    uint32_t k = perf.cur % SQ_NPAT;
    int32_t i, len = q->len >= 1u && q->len <= SQ_MAX ? q->len : 16, bw = (w - 8) / 16, x0 = x + 4 + (w - 8 - bw * 16) / 2, H = h - 11, top = y + 4;
    int32_t pg = sq_cur_step / 16, np = (len + 15) / 16;
    uint64_t lkd = 0;                           /* (the steps with a PARAMETER LOCK) */
    if (!g_vis(y, h)) return;
    uint64_t aud = 0;                           /* (... with AUTOMATION) */
    { uint32_t j, n = pl.n <= PL_MAX ? pl.n : 0u; for (j = 0; j < n; j++) if (pl.l[j].step < 64u) { if (pl.l[j].pat == (PL_BASS | k)) lkd |= 1ull << pl.l[j].step; else if (pl.l[j].pat == (PL_AUTO | k)) aud |= 1ull << pl.l[j].step; } }
    for (i = 0; i < 16; i++) {
        int32_t s = pg * 16 + i, bx = x0 + i * bw, f = *sq_fp(k, (uint32_t)s), nh;
        int on = sq_play && s == sq_show;
        g_rect(bx + 1, top, bw - 2, H, s >= len ? K_BG : on ? g_mix(K_TRACK, K_LIME, 40) : K_TRACK);
        if (s < len && (f & SF_ON)) {
            uint16_t c = on ? K_LIME : (f & SF_ACC) ? K_ORANGE : K_WAVE;
            nh = 4 + *sq_np(k, (uint32_t)s) * (H - 4) / 48;
            g_rect(bx + 1, top + H - nh, bw - 2, 3, c);
            g_rect(bx + 2, top + H - nh + 3, bw - 4, nh - 3, g_mix(K_TRACK, c, 45));
            if (f & SF_SLIDE) g_rect(bx + bw - 2, top + H - nh + 1, 3, 1, c);   /* (into the next) */
            if ((*sq_cp(k, (uint32_t)s) & 15u) || *sq_pp(k, (uint32_t)s) < 100u) g_rect(bx + bw / 2 - 1, top + H - nh - 4, 3, 2, K_WHITE);   /* (a chance or a condition: a dot above) */
            if (lkd >> s & 1u) { g_rect(bx + 1, top, bw - 2, 2, K_CYAN); g_rect(bx + 1, top + 2, 2, 3, K_CYAN); }   /* (locked: a corner at the top) */
            {                                   /* (a note longer than its step: a tail over the next ones, to the page's end) */
                uint32_t gi = *sq_cp(k, (uint32_t)s) >> 4, tail = gi == 15u ? (uint32_t)(16 - i) * (uint32_t)bw : (uint32_t)(((uint64_t)SQ_GL[gi] * (uint32_t)bw) >> 24);
                int32_t tw = (int32_t)tail - bw, room = (16 - i - 1) * bw;
                if (tw > 0) g_rect(bx + bw - 1, top + H - nh + 1, tw < room ? tw : room, 1, c);
            }
        }
        g_rect(bx + 1, top + H + 2, bw - 2, 3, s == sq_cur_step ? (sq_rec ? K_ORANGE : K_WHITE) : (i & 3) ? K_BG : K_LINE);
        if (aud >> s & 1u) g_rect(bx + 2, top + H - 2, bw - 4, 2, K_MOD);   /* (automated: a line at the foot) */
    }
    if (np > 1)                                 /* the pages, top right: this one white, the one playing lime */
        for (i = 0; i < np; i++)
            g_rect(x + w - 6 - (np - i) * 9, top + 1, 7, 3, i == pg ? K_WHITE : sq_play && sq_show != 0xFF && sq_show / 16 == i ? K_LIME : K_LINE);
}

/* DRUMS: the 8 tracks x the 16 steps of the cursor's page, each instrument its colour; the track chosen lit, the step
 * playing a column, the cursor underlined, the muted tracks grey, a dot where a chance or a condition is set */
static uint32_t isqrt32(uint32_t v) { uint32_t r = 0, b = 1u << 15; for (; b; b >>= 1) if ((r | b) * (r | b) <= v) r |= b; return r; }
static void dk_orb(int32_t cx, int32_t cy, int32_t r2, uint16_t col, uint32_t a)   /* a sphere: lit from the top left, a shadowed side, no gleam */
{
    int32_t dx, dy, e = (r2 + 3) / 2;
    uint16_t dark = g_mix(0x0000u, col, 60), lite = g_mix(col, 0xFFFFu, 28);
    if (r2 < 1 || !g_vis(cy - e, 2 * e + 1)) return;
    for (dy = -e; dy <= e; dy++)
        for (dx = -e; dx <= e; dx++) {
            int32_t d2 = 4 * (dx * dx + dy * dy), in = (r2 - 1) * (r2 - 1), out = (r2 + 1) * (r2 + 1), nx, ny, nz, dot;
            uint32_t al, z2, n2;
            uint16_t c;
            if (d2 >= out) continue;
            al = d2 <= in ? a : a * (uint32_t)(out - d2) / (uint32_t)(out - in);
            nx = dx * 512 / r2; ny = dy * 512 / r2;   /* (the surface's direction, 256 = 1) */
            n2 = (uint32_t)(nx * nx + ny * ny);
            z2 = n2 >= 65536u ? 0u : 65536u - n2;
            nz = (int32_t)isqrt32(z2);
            dot = (nx * -90 + ny * -128 + nz * 202) >> 8; if (dot < 0) dot = 0; if (dot > 256) dot = 256;
            c = dot < 170 ? g_mix(dark, col, (uint32_t)dot * 256u / 170u) : g_mix(col, lite, (uint32_t)(dot - 170) * 256u / 86u);
            g_pxa(cx + dx, cy + dy, c, al);
        }
}
static inline int hold_dot_cursor(int sel, int32_t s) { return sel && s == (int32_t)dk_cur; }
static void dk_dot(int32_t cx, int32_t cy, int32_t r2, uint16_t c, uint32_t a)   /* a soft round dot, radius r2 / 2 pixels (half pixels: 3 = 1.5) */
{
    int32_t dx, dy, e = (r2 + 3) / 2;
    for (dy = -e; dy <= e; dy++)
        for (dx = -e; dx <= e; dx++) {
            int32_t d2 = 4 * (dx * dx + dy * dy), in = (r2 - 1) * (r2 - 1), out = (r2 + 1) * (r2 + 1);
            if (d2 <= in) g_pxa(cx + dx, cy + dy, c, a);
            else if (d2 < out) g_pxa(cx + dx, cy + dy, c, a * (uint32_t)(out - d2) / (uint32_t)(out - in));
        }
}
static void vis_drum(int32_t x, int32_t y, int32_t w, int32_t h)
{
    const dkpat_t *q = dk_pp();
    int32_t len = (int32_t)dk_len(), pg = dk_cur / 16, np = (len + 15) / 16, bw = (w - 30) / 16, x0 = x + 26, rh = (h - 6) / (int32_t)NDK, t, i;
    uint8_t lkd[DK_MAX];                        /* (each step's tracks with a PARAMETER LOCK) */
    if (!g_vis(y, h)) return;
    memset(lkd, 0, sizeof lkd);
    { uint32_t j, n = pl.n <= PL_MAX ? pl.n : 0u; for (j = 0; j < n; j++) if (pl.l[j].pat == dk.cur % DK_NPAT && pl.l[j].step < DK_MAX) lkd[pl.l[j].step] |= (uint8_t)(1u << (pl.l[j].tp >> 4 & 7u)); }
    if (rh < 3) rh = 3;
    {                                           /* the step playing (a soft column) and the step held */
        int32_t ps = sq_play && dk_show != 0xFF && (int32_t)dk_show / 16 == pg ? (int32_t)dk_show % 16 : -1;
        int32_t hs = dk_hold && (int32_t)(dk_hold - 1u) / 16 == pg ? (int32_t)(dk_hold - 1u) % 16 : -1;
        if (ps >= 0) g_rect(x0 + ps * bw, y + 1, bw, h - 2, g_mix(K_BG, K_WHITE, 22));
        if (hs >= 0) g_rect(x0 + hs * bw, y + 1, bw, h - 2, g_mix(K_BG, K_WHITE, 50));
    }
    for (t = 0; t < (int32_t)NDK; t++) {
        int32_t ry = y + 3 + t * rh, cy = ry + rh / 2, mute = dk.mute >> t & 1u, sel = t == (int32_t)dk_trk;
        int32_t R = (bw < rh ? bw : rh) - 1;     /* (the dot's diameter, in pixels) */
        uint16_t col = mute ? g_mix(K_BG, K_GREY, 150) : K_LIME;   /* (every track the theme's accent) */
        if (!g_vis(ry, rh)) continue;
        if (sel) { g_rect(x + 2, ry, w - 4, rh, g_mix(K_BG, col, 26)); g_rect(x + 2, ry + 1, 2, rh - 2, col); }   /* (the track chosen: a tint, a bar at the left) */
        dk_dot(x + 13, cy, (sel ? R + 1 : R - 2) + 3, 0x0000u, 256);   /* (the track's mark: a bigger sphere when chosen, a thick black outline) */
        dk_orb(x + 13, cy, sel ? R + 1 : R - 2, col, 256);
        for (i = 0; i < 16; i++) {
            int32_t s = pg * 16 + i, cx = x0 + i * bw + bw / 2;
            uint32_t on = s < len && (q->on[s] >> t & 1u), acc = q->acc[s] >> t & 1u, now = sq_play && s == (int32_t)dk_show;
            if (s >= len) continue;
            if (!on) {                          /* (an empty step: a small dim dot, a bigger one on the beat) */
                dk_dot(cx, cy, (i & 3) ? 3 : 4, K_BG, 200);            /* (a socket: dark, a faint rim of the colour) */
                dk_dot(cx, cy, (i & 3) ? 2 : 3, now ? K_WHITE : col, now ? 150 : (i & 3) ? 70 : 120);
                if (hold_dot_cursor(sel, s)) dk_dot(cx, cy, 3, K_WHITE, 200);
                continue;
            }
            dk_dot(cx, cy, (acc ? R : R - 2) + 3, 0x0000u, 256);   /* (a thick black outline, then the sphere; an accent bigger and lighter) */
            dk_orb(cx, cy, acc ? R : R - 2, now ? K_WHITE : acc ? g_mix(col, 0xFFFFu, 60) : col, 256);
            if (q->pc[t][s] & 0xFFu) dk_dot(cx, cy, R / 2 > 2 ? R - 4 : 1, K_BG, 200);   /* (a chance or a condition: a hollow) */
            if (lkd[s] >> t & 1u) g_rect(cx + bw / 2 - 2, ry + 1, 2, 2, K_WHITE);   /* (locked: a white spark at the corner) */
            if (hold_dot_cursor(sel, s)) g_rect(cx - 2, ry + rh - 1, 5, 1, 0xFFFFu);
        }
    }
    for (i = 0; np > 1 && i < np; i++)          /* the pages, bottom right */
        g_rect(x + w - 6 - (np - i) * 9, y + h - 3, 7, 2, i == pg ? K_WHITE : sq_play && dk_show != 0xFF && dk_show / 16 == i ? K_LIME : K_LINE);
}

/* ---- the oscillators, each engine its own picture */
static void vis_wt(const int8_t *o, int32_t x, int32_t y, int32_t w, int32_t h)   /* WAVE: the 8 frames in depth, the one read lit */
{
    uint32_t tb = ((uint32_t)o[3] * 258u) >> 12, pos = (uint32_t)o[2] * 7u * 256u / 127u, f, i;
    int32_t fw = w * 62 / 100, fh = h * 52 / 100, dx = (w - 8 - fw) / 7, dy = (h - 8 - fh) / 7;
    char t[24], *p;
    if (tb > 7u) tb = 7u;
    for (f = 8; f-- > 0;) {                     /* back to front */
        const int16_t *wv = KS_WT + ((tb * 8u + f) << 8);
        int32_t ox = x + 4 + (int32_t)f * dx, oy = y + 4 + (int32_t)(7u - f) * dy, px = 0, py = 0, near = (int32_t)(pos >> 8) == (int32_t)f || ((pos + 128u) >> 8) == f;
        uint16_t c = near ? g_mix(K_LINE, K_WAVE, 140) : K_LINE;
        for (i = 0; i <= 32u; i++) {
            int32_t xx = ox + (int32_t)i * fw / 32, yy = oy + fh / 2 - wv[(i * 8u) & 255u] * (fh / 2 - 1) / 32768;
            if (i) g_line(px, py, xx, yy, c);
            px = xx; py = yy;
        }
    }
    {                                           /* the frame read now: between two, where it is */
        uint32_t f0 = pos >> 8, fk = pos & 255u, f1 = f0 < 7u ? f0 + 1u : 7u;
        const int16_t *a = KS_WT + ((tb * 8u + f0) << 8), *b = KS_WT + ((tb * 8u + f1) << 8);
        int32_t ox = x + 4 + (int32_t)(pos * (uint32_t)dx >> 8), oy = y + 4 + (int32_t)((7u * 256u - pos) * (uint32_t)dy >> 8), px = 0, py = 0;
        for (i = 0; i <= 48u; i++) {
            uint32_t ix = (i * 256u / 48u) & 255u;
            int32_t v = a[ix] + (((b[ix] - a[ix]) * (int32_t)fk) >> 8);
            int32_t xx = ox + (int32_t)i * fw / 48, yy = oy + fh / 2 - v * (fh / 2 - 1) / 32768;
            if (i) { g_line(px, py, xx, yy, K_WAVE); g_line(px, py + 1, xx, yy + 1, g_mix(K_BG, K_WAVE, 120)); }
            px = xx; py = yy;
        }
    }
    p = str_cat(t, L_WT[tb]);
    p = str_cat(p, " \xB7 ");
    p = fmt_u(p, (uint32_t)o[2] * 100u / 127u, 0);
    str_cat(p, "%");
    if (h >= 34) g_text_r(T_XS, x + w - 4, y + h - 11, t, K_GREY);
}
static void vis_fm4(const int8_t *o, uint32_t al, int32_t x, int32_t y, int32_t w, int32_t h)   /* FM, 4 operators: the ALGO drawn,
                                                 * the heard ones on the right, each modulator one column further left */
{
    uint32_t a = FM_ALG[al], to[5], dep[5], j, c, nc[4] = {0, 0, 0, 0}, row[5], rk = (uint32_t)(o[3] * 258) >> 11 & 15u;
    int32_t bx[5], byy[5], bw, bh, top = y + 12;
    char t[20];
    to[1] = 0; to[2] = a >> 6 & 1u; to[4] = a & 7u;   /* (bits: 1, 2, 3 = the operators it modulates) */
    to[3] = (a >> 3 & 1u) | (a >> 4 & 1u) << 1;
    for (j = 1; j <= 4u; j++) {                  /* the depth: 0 heard, else one more than the deepest it modulates */
        uint32_t d = 0, m = to[j], b;
        for (b = 0; b < 3u; b++) if (m >> b & 1u) { uint32_t e = dep[b + 1] + 1u; if (e > d) d = e; }
        dep[j] = d; row[j] = nc[d]++;
    }
    for (c = 0; c < 4u && nc[c]; c++) {}
    if (c == 1u) { c = 4; for (j = 1; j <= 4u; j++) { dep[j] = j - 1u; row[j] = 0; nc[j - 1u] = 1; } }   /* (all heard: side by side) */
    bw = (w - 8) / (int32_t)c - 10; if (bw > 44) bw = 44;
    for (j = 1; j <= 4u; j++) {
        int32_t rh = (y + h - 2 - top) / (int32_t)nc[dep[j]];
        bh = rh - 3 > 16 ? 16 : rh - 3;
        bx[j] = x + w - 6 - bw - (int32_t)dep[j] * (bw + 10);
        byy[j] = top + (int32_t)row[j] * rh + (rh - bh) / 2;
    }
    for (j = 2; j <= 4u; j++) {                  /* the modulations: right to the operator modulated */
        uint32_t b;
        for (b = 0; b < 3u; b++) if (to[j] >> b & 1u) g_line(bx[j] + bw, byy[j] + bh / 2, bx[b + 1], byy[b + 1] + bh / 2, g_mix(K_LINE, K_CYAN, 120 + o[2]));
    }
    for (j = 1; j <= 4u; j++) {
        uint16_t col = to[j] ? K_CYAN : K_WAVE;
        char *p = t;
        *p++ = (char)('0' + j); *p++ = ' '; *p++ = 'x'; *p = 0;
        if (j == 1u) str_cat(p, "1");
        else if (j == 2u) str_cat(p, L_RATIO[rk]);
        else { uint32_t r = FM_R34[rk][j - 3u]; p = fmt_u(p, r >> 8, 0); if (r & 255u) { *p++ = '.'; fmt_u(p, (r & 255u) * 10u >> 8, 0); } }
        g_box(bx[j], byy[j], bw, bh, K_PANEL, col);
        g_text_c(T_XS, bx[j] + bw / 2, byy[j] + bh / 2 - 4, t, col);
        if (!to[j]) g_rect(bx[j] + bw, byy[j] + bh / 2, x + w - 2 - bx[j] - bw, 1, K_WAVE);   /* heard: out */
    }
    if (o[4]) { uint16_t cf = g_mix(K_LINE, K_MOD, 100 + o[4]); g_rect(bx[4] + 2, byy[4] - 2, bw - 4, 1, cf); g_rect(bx[4] + 2, byy[4] - 2, 1, 2, cf); g_rect(bx[4] + bw - 3, byy[4] - 2, 1, 2, cf); }
    str_cat(str_cat(t, "ALGO "), L_ALG[al]);
    g_text(T_XS, x + 4, y + 3, t, K_GREY);
}
static void vis_fm(const int8_t *o, uint32_t k, int32_t x, int32_t y, int32_t w, int32_t h)   /* FM: the two operators */
{
    int32_t bw = w * 30 / 100, bh = h > 46 ? 22 : h - 16, by = y + (h - bh) / 2 + (h > 46 ? 4 : 2), mx = x + 8, cx = x + w - bw - 26;
    int32_t th = 1 + o[2] / 32, fbk = o[4], i;
    char t[16];
    uint32_t al = (uint32_t)patch[k ? B_P4 : A_P4] >> 4 & 7u;
    if (al) { vis_fm4(o, al, x, y, w, h); return; }
    if (bh < 12) bh = 12;
    g_box(mx, by, bw, bh, K_PANEL, K_CYAN);     /* the modulator, its ratio */
    str_cat(str_cat(t, "MOD x"), L_RATIO[(o[3] * 258) >> 11 & 15]);
    g_text_c(T_XS, mx + bw / 2, by + bh / 2 - 4, t, K_CYAN);
    g_box(cx, by, bw, bh, K_PANEL, K_WAVE);     /* the carrier */
    g_text_c(T_XS, cx + bw / 2, by + bh / 2 - 4, "CARRIER", K_WAVE);
    for (i = 0; i < th; i++) g_rect(mx + bw, by + bh / 2 - th / 2 + i, cx - mx - bw - 4, 1, g_mix(K_LINE, K_CYAN, 120 + o[2]));   /* the index */
    g_rect(cx - 6, by + bh / 2 - 3, 2, 7, K_CYAN); g_rect(cx - 4, by + bh / 2 - 2, 2, 5, K_CYAN); g_rect(cx - 2, by + bh / 2 - 1, 2, 3, K_CYAN);
    str_cat(fmt_u(str_cat(t, "INDEX "), (uint32_t)o[2] * 100u / 127u, 0), "%");
    if (h > 46) g_text_c(T_XS, (mx + bw + cx) / 2, by + bh / 2 + 5, t, K_GREY);
    if (fbk && by - 6 > y) {                    /* the feedback: out of the modulator, back into it */
        uint16_t c = g_mix(K_LINE, K_MOD, 100 + fbk);
        g_rect(mx + bw / 2, by - 6, bw / 2 + 6, 1, c); g_rect(mx + bw + 6, by - 6, 1, bh / 2 + 6, c);
        g_rect(mx + bw / 2, by - 6, 1, 6, c);
        if (h > 46) g_text(T_XS, mx, y + 3, "FEEDBACK", K_MOD);
    }
    g_rect(cx + bw, by + bh / 2, x + w - 4 - cx - bw, 1, K_WAVE);   /* out */
    if (patch[X_MODE] == 2 && !k) g_text_r(T_XS, x + w - 4, y + 3, "+ B X-MOD", K_ORANGE);
}
static void vis_growl(const int8_t *o, uint32_t al, int32_t x, int32_t y, int32_t w, int32_t h)   /* GROWL: the three formants of the vowel now */
{
    const growl_t *gt = &GR_TYPE[al];
    int32_t pos = o[3] * 258 * 4, vi = pos >> 15, fr = pos & 32767, wd = 3 + ((127 - o[4]) >> 4), j, i, px = 0, py = 0;
    int32_t xc[3], W = w - 8, H = h - 16, by = y + h - 4;
    char t[20];
    if (vi > 3) { vi = 3; fr = 32767; }
    for (j = 0; j < 3; j++) {                   /* (where each sits: 100 Hz .. 4 kHz, on a square-root scale) */
        int32_t hz = GR_VOW[vi][j] + (((GR_VOW[vi + 1][j] - GR_VOW[vi][j]) * fr) >> 15), r = 0;
        hz = (hz * gt->shift) >> 7;
        while ((r + 1) * (r + 1) <= hz) r++;
        xc[j] = x + 4 + (r - 10) * W / 54;
    }
    for (i = 0; i <= W; i += 2) {
        int32_t xx = x + 4 + i, v = 0;
        for (j = 0; j < 3; j++) { int32_t d = (xx - xc[j]) * 16 / wd; v += (j ? (j == 1 ? 700 : 420) : 1000) * 256 / (256 + d * d); }
        v = by - v * H / 1100;
        if (v < y + 12) v = y + 12;
        if (i) g_line(px, py, xx, v, K_WAVE);
        g_rect(xx, v + 1, 2, by - v, g_mix(K_BG, K_WAVE, 50));
        px = xx; py = v;
    }
    for (j = 0; j < 3; j++) g_rect(xc[j], y + 12, 1, 3, K_CYAN);
    { char *p = t; *p++ = "UOAEI"[vi + (fr > 16384)]; *p = 0; g_text_r(T_M, x + w - 6, y + 3, t, K_WAVE); }
    str_cat(str_cat(t, "TYPE "), L_GRT[al]);
    g_text(T_XS, x + 4, y + 3, t, K_GREY);
}
static void vis_add(const int8_t *o, uint32_t reg, int32_t x, int32_t y, int32_t w, int32_t h)   /* ADDITIVE: the 16 partials as drawbars */
{
    int32_t a[25], k, bw = (w - 10) / 16, H = h - 16, mx = 1;
    char t[20];
    add_amps(o[2] * 258, o[3] * 258, o[4] * 258, reg, (int32_t *)a);
    for (k = 1; k <= 16; k++) if (a[k] > mx) mx = a[k];
    for (k = 1; k <= 16; k++) {
        int32_t bh = a[k] * H / mx, bx = x + 5 + (k - 1) * bw;
        uint16_t c = k == 1 ? K_ORANGE : k & 1 ? K_CYAN : K_WAVE;
        g_rect(bx, y + h - 4 - H, bw - 1, H, g_mix(K_BG, K_LINE, 60));
        if (bh) g_rect(bx, y + h - 4 - bh, bw - 1, bh, c);
    }
    str_cat(str_cat(t, "REGISTER "), L_ADR[reg]);
    g_text(T_XS, x + 4, y + 3, t, K_GREY);
}
static void vis_kick(const int8_t *o, int32_t x, int32_t y, int32_t w, int32_t h)   /* 808: the pitch falling from PUNCH to the note over DROP */
{
    char t[24], *p;
    int32_t i, px = 0, py = 0, tau = 5 + (int32_t)(((int64_t)(o[3] * 258) * (o[3] * 258) * 295) >> 30), top = y + 4 + (h - 8) * (127 - o[2]) / 127;
    uint32_t e = 1u << 15;                     /* (the drop, Q15, over 400 ms across the width) */
    if (!g_vis(y, h)) return;
    for (i = 0; i <= w - 8; i++) {
        int32_t xx = x + 4 + i, yy = y + h - 5 - (int32_t)(((int64_t)(y + h - 5 - top) * e) >> 15);
        if (i) g_line(px, py, xx, yy, K_WAVE);
        px = xx; py = yy;
        e -= (uint32_t)(((uint64_t)e * (uint32_t)(400 * 32768 / (w - 8))) / (uint32_t)(tau * 32768 + 1)) ;
    }
    if (h < 40) return;
    p = str_cat(t, "+"); p = fmt_u(p, (uint32_t)o[2] * 48u / 127u, 0); p = str_cat(p, " ST \xB7 "); p = fmt_u(p, (uint32_t)tau, 0); str_cat(p, " ms");
    g_text(T_XS, x + 4, y + 3, t, K_GREY);
    if (o[4]) { str_cat(fmt_u(str_cat(t, "DRIVE "), (uint32_t)o[4] * 100u / 127u, 0), "%"); g_text_r(T_XS, x + w - 4, y + 3, t, K_LIME); }
}
static void vis_cs(const int8_t *o, const int16_t *wv, int32_t x, int32_t y, int32_t w, int32_t h)   /* CS: the two channels' wave, their gap, the motion */
{
    char t[24], *p;
    uint32_t c = (uint32_t)(((uint64_t)((uint32_t)o[3] * 258u) * ((uint32_t)o[3] * 258u) * 350u) >> 30);
    draw_poly(x + 3, y + 2, w - 6, h - 4, wv, 112, K_WAVE);
    if (h < 40) return;
    p = str_cat(t, "I + II  ");
    p = fmt_u(p, c / 10u, 0); *p++ = '.'; p = fmt_u(p, c % 10u, 0); str_cat(p, " CT");
    g_text(T_XS, x + 4, y + 3, t, K_GREY);
    str_cat(fmt_u(str_cat(t, "MOTION "), (uint32_t)o[4] * 100u / 127u, 0), "%");
    g_text_r(T_XS, x + w - 4, y + 3, t, o[4] > 64 ? K_LIME : K_GREY);
}
static void vis_analog(const int8_t *o, const int16_t *wv, int32_t x, int32_t y, int32_t w, int32_t h)   /* ANALOG: the wave, its place on the scale */
{
    static const char *const W[4] = {"SIN", "TRI", "SAW", "SQR"};
    int32_t sh = h >= 44 ? 12 : 0, i, mk = x + 8 + o[2] * (w - 16) / 127;
    draw_poly(x + 3, y + 2, w - 6, h - 4 - sh, wv, 112, K_WAVE);
    if (!sh) return;
    g_rect(x + 8, y + h - 9, w - 16, 1, K_LINE);
    for (i = 0; i < 4; i++) {
        int32_t tx = x + 8 + i * (w - 16) / 3;
        g_rect(tx, y + h - 11, 1, 5, K_LINE);
        g_text_c(T_XS, tx + (i == 0 ? 8 : i == 3 ? -8 : 0), y + h - 20, W[i], K_GREY);
    }
    g_rect(mk - 1, y + h - 13, 3, 9, K_LIME);
}
static void vis_smp(int32_t x, int32_t y, int32_t w, int32_t h)   /* OSC C: the sample's shape, where the newest note is in it */
{
    const ks_smp_t *sm;
    int32_t W = w - 8, cy = y + h / 2, H = h / 2 - 3, i;
    uint32_t at, lp;
    if (!patch[SM_SEL]) { g_text_c(T_XS, x + w / 2, cy - 4, "OFF \xB7 TURN SAMPLE", K_GREY); return; }
    if (patch[SM_SEL] == SM_RS && !rs_desc.len) { g_text_c(T_XS, x + w / 2, cy - 4, rs_want ? "RECORDING THE OUTPUT..." : "EMPTY \xB7 RESAMPLE: TURN +", rs_want ? K_LIME : K_GREY); return; }
    sm = sm_desc(patch[SM_SEL]);
    lp = patch[SM_MODE] == 1 ? (sm->loop < sm->len ? sm->loop : 0u) : patch[SM_MODE] == 2 ? sm->len : sm->loop;
    {
        uint32_t s0 = (uint32_t)patch[SM_START] * sm->len >> 7, e0 = sm->len - ((uint32_t)patch[SM_END] * sm->len >> 7);
        for (i = 0; i < W; i++) {               /* its peaks, column by column (the looped part brighter; START / END: what is cut, dim) */
            uint32_t a = (uint32_t)i * sm->len / (uint32_t)W, b = (uint32_t)(i + 1) * sm->len / (uint32_t)W, j;
            int32_t pk = 0;
            uint16_t c = lp < sm->len && a >= lp ? K_WAVE : g_mix(K_LINE, K_WAVE, 170);
            for (j = a; j < b; j += 4u) { int32_t v = KS_MULAW[sm == &rs_desc ? rs_buf[j] : KS_SMP_DATA[sm->off + j]]; if (v < 0) v = -v; if (v > pk) pk = v; }
            if (a < s0 || a >= e0) c = g_mix(K_PANEL, K_LINE, 120);
            g_rect(x + 4 + i, cy - pk * H / 32768, 1, 1 + 2 * (pk * H / 32768), c);
        }
        if (s0) g_rect(x + 4 + (int32_t)(s0 * (uint32_t)W / sm->len), y + 2, 1, h - 4, K_ORANGE);   /* (the cuts) */
        if (e0 < sm->len) g_rect(x + 4 + (int32_t)(e0 * (uint32_t)W / sm->len) - 1, y + 2, 1, h - 4, K_ORANGE);
    }
    if (ks_sounding) {                          /* (the newest note) */
        at = (sm_show >> 16) % sm->len;
        g_rect(x + 4 + (int32_t)(at * (uint32_t)W / sm->len), y + 2, 2, h - 4, K_LIME);
    }
}
static void vis_osc(uint32_t k, int32_t x, int32_t y, int32_t w, int32_t h)
{
    const int8_t *o = patch + k * OSC_B;
    switch ((uint32_t)o[0] % NENG) {
    case E_WAVE: vis_wt(o, x, y, w, h); break;
    case E_FM: vis_fm(o, k, x, y, w, h); break;
    case E_CS: vis_cs(o, k ? prev_b : prev_a, x, y, w, h); break;
    case E_KICK: vis_kick(o, x, y, w, h); break;
    case E_GROWL: vis_growl(o, (uint32_t)patch[k ? B_P4 : A_P4] >> 4 & 7u, x, y, w, h); break;
    case E_ADD: vis_add(o, (uint32_t)patch[k ? B_P4 : A_P4] >> 4 & 7u, x, y, w, h); break;
    case E_ANALOG: vis_analog(o, k ? prev_b : prev_a, x, y, w, h); break;
    default: draw_poly(x + 3, y + 2, w - 6, h - 4, k ? prev_b : prev_a, 112, K_WAVE); break;
    }
}
static void vis_fx(uint32_t kind, int32_t x, int32_t y, int32_t w, int32_t h)
{
    int32_t px, W = w - 10, x0 = x + 5, cy = y + h / 2, H2 = h / 2 - 3;
    uint16_t fill = g_mix(K_PANEL, K_WAVE, 70);
    if (!g_vis(y, h)) return;
    switch (kind) {
    case VZ_DRIVE: {                            /* the transfer curve: in -> out */
        int32_t g = 256 + patch[DR_AMT] * patch[DR_AMT] * 3 / 4;
        g_line(x0, cy + H2, x0 + W, cy - H2, K_LINE);
        for (px = 0; px < W; px++) {
            int32_t in = (px * 65534 / (W - 1)) - 32767, o = (int32_t)(((int64_t)in * g) >> 8);
            switch (patch[DR_TYPE]) {
            case 0: o = sat15(o); break;
            case 1: o = sat15(o + (int32_t)(((int64_t)o * o) >> 17)); break;
            case 2: o = clip(o, 26000) * 5 / 4; break;
            default: o = lfold(o); break;
            }
            g_px(x0 + px, cy - o * H2 / 32768, K_WAVE);
            g_px(x0 + px, cy - o * H2 / 32768 + 1, K_WAVE);
        }
        break;
    }
    case VZ_CRUSH: {                            /* one cycle, held and stepped */
        int32_t bits = 16 - ((patch[CR_BITS] * 14) >> 7), hold = 1 + ((patch[CR_RATE] * 31) >> 7), lv = 1 << (bits > 5 ? 5 : bits - 1);
        for (px = 0; px < W; px++) {
            int32_t q = px - px % (hold > 1 ? hold : 1), s = sin32((uint32_t)q * (0xFFFFFFFFu / (uint32_t)W));
            s = (s * lv / 32768) * 32767 / lv;
            g_col(x0 + px, cy - s * H2 / 32768, cy, fill, K_WAVE);
        }
        break;
    }
    case VZ_CHORUS: {                           /* left and right, sliding against each other */
        uint32_t t = fm1_ms * (uint32_t)(1 + patch[CH_RATE]) * 40000u;
        int32_t dep = patch[CH_DEP] * 40;
        for (px = 0; px < W; px++) {
            uint32_t ph = (uint32_t)px * (0xFFFFFFFFu / (uint32_t)W) * 2u;
            g_px(x0 + px, cy - sin32(ph + (uint32_t)((sin32(t) * dep) >> 4)) * H2 / 32768, K_WAVE);
            g_px(x0 + px, cy - sin32(ph - (uint32_t)((sin32(t) * dep) >> 4)) * H2 / 32768, K_CYAN);
        }
        break;
    }
    case VZ_DELAY: {                            /* the repeats: spacing by the time, height by the feedback; each type its look */
        int32_t sp = 6 + (patch[DL_TIME] - 3) * 3, a = 32767, k = 0, ty = patch[DL_TYPE] & 3;
        for (px = x0; px < x0 + W && a > 600; px += sp, k++) {
            int32_t hh = a * (h - 8) / 32767, jx = ty == 1 ? (int32_t)((((uint32_t)k * 2654435761u) >> 30) & 3u) - 1 : 0;   /* (TAPE: a wobble) */
            uint16_t c = k == 0 ? K_WHITE : ty == 2 ? K_WAVE : ty == 3 ? g_mix(K_WAVE, K_BG, (uint32_t)(k * 22 > 160 ? 160 : k * 22)) : (k & 1) ? K_WAVE : K_CYAN;
            g_rect(px + jx, y + h - 4 - hh, ty == 1 ? 5 : 4, hh, c);
            if (ty == 1 && k) g_rect(px + jx - 1, y + h - 4 - hh, 1, hh, g_mix(K_BG, c, 90));
            a = k == 0 ? a * 3 / 4 : mul15(a, patch[DL_FB] * (ty == 3 ? 270 : 250));
            if (ty == 2 && k) a = a * 31 / 32 + 0;
        }
        g_text_r(T_XS, x + w - 4, y + 3, L_DLT[ty], K_GREY);
        break;
    }
    case VZ_REVERB: {                           /* the tail: ROOM early spikes and short, HALL long, PLATE dense, SPRING wobbling */
        static const int16_t DK[4] = {120, 0, -20, 40};
        int32_t ty = patch[RV_TYPE] & 3, a = 32767, dec = clampi(32767 - (127 - patch[RV_SIZE]) * 6 - 40 - DK[ty] * 2, 28000, 32760);
        for (px = 0; px < W; px++) {
            uint32_t hsh = (uint32_t)px * 2654435761u;
            int32_t r = (int32_t)((hsh >> 24) & 255u) * a >> 8;
            if (ty == 2) r = (r + a) >> 1;      /* (dense) */
            if (ty == 3) r = mul15(r, 16384 + (sin32((uint32_t)px * 0x0A000000u) >> 1));
            if (ty == 0 && px < W / 6 && (hsh >> 29) == 0u) r = a;   /* (early reflections) */
            g_col(x0 + px, y + h - 4 - r * (h - 8) / 32767, y + h - 4, fill, ty == 2 ? K_WHITE : K_WAVE);
            a = mul15(a, dec);
        }
        g_text_r(T_XS, x + w - 4, y + 3, L_RVT[ty], K_GREY);
        break;
    }
    case VZ_COMP: {                             /* the curve in -> out (the knee, the ratio), the gain taken now, the PUMP */
        int32_t amt = patch[CP_AMT], thr = 32767 - amt * 200, r = 2 + amt / 16, gw = h - 8, gx = x0, gy = y + 4;
        int32_t gr = 32767 - clampi(meter_cp, 0, 32767);
        g_rect(gx, gy + gw, gw, 1, K_LINE); g_rect(gx, gy, 1, gw, K_LINE);
        g_line(gx, gy + gw, gx + gw, gy, K_LINE);
        for (px = 0; px < gw; px++) {
            int32_t in = px * 32767 / (gw - 1), o2 = in > thr ? thr + (in - thr) / r : in;
            o2 = (int32_t)(((int64_t)o2 * (32768 + amt * 150)) >> 15);
            if (o2 > 32767) o2 = 32767;
            g_px(gx + px, gy + gw - o2 * gw / 32768, K_WAVE);
            g_px(gx + px, gy + gw - o2 * gw / 32768 + 1, g_mix(K_BG, K_WAVE, 120));
        }
        g_text(T_XS, gx + gw + 8, y + 4, "GAIN TAKEN", K_GREY);
        g_bar(gx + gw + 8, y + 15, W - gw - 10, 5, (uint32_t)(gr >> 6) > 256u ? 256u : (uint32_t)(gr >> 6), K_ORANGE);
        if (patch[CP_PUMP] && h > 32) {         /* one turn of the PUMP */
            int32_t pw = W - gw - 10, px0 = gx + gw + 8, ppy = 0;
            for (px = 0; px < pw; px++) {
                int32_t g = pump_gain((uint32_t)(px * (0x1000000 / pw)) << ((patch[CP_PRATE] & 3) == 3 ? 2 : (patch[CP_PRATE] & 3) == 2 ? 1 : 0), 0u, patch[CP_PUMP]);
                int32_t yy = y + h - 4 - g * (h - 30) / 32768;
                if (px) g_line(px0 + px - 1, ppy, px0 + px, yy, K_CYAN);
                ppy = yy;
            }
            g_text(T_XS, px0, y + 24, "PUMP", K_CYAN);
        }
        break;
    }
    case VZ_PHASER: {                           /* the notches, where the LFO has them now */
        int32_t lfo = (tri32(fx.phph) + 32768) >> 1, n1 = 10 + mul15(lfo, patch[PH_DEP] * 160) * (W - 40) / 32768, py0 = 0;
        for (px = 0; px < W; px++) {
            int32_t d1 = px - n1, d2 = px - n1 * 2 - 12, g, yy;
            d1 = d1 < 0 ? -d1 : d1; d2 = d2 < 0 ? -d2 : d2;
            g = 32767 - (d1 < 16 ? (16 - d1) * 1800 : 0) - (d2 < 22 ? (22 - d2) * 1300 : 0);
            g = mul15(clampi(g, 2000, 32767), 16384 + patch[PH_MIX] * 129) + (32767 - (16384 + patch[PH_MIX] * 129));
            yy = y + h - 4 - clampi(g, 0, 32767) * (h - 8) / 32768;
            if (px) g_line(x0 + px - 1, py0, x0 + px, yy, K_WAVE);
            py0 = yy;
        }
        break;
    }
    case VZ_OTT: {                              /* MULTIBAND: each band's gain now, up (lime) or down (orange) from x1 */
        static const char *const BN[3] = {"LOW", "MID", "HIGH"};
        int32_t k, bw = (W - 16) / 3;
        for (k = 0; k < 3; k++) {
            int32_t bx = x0 + 4 + k * (bw + 4), g = patch[OT_AMT] ? ott_show[k] : 4096, mid = cy, hh = (g - 4096) * H2 / 8192;
            g_rect(bx, mid, bw, 1, K_LINE);
            if (hh > 0) g_rect(bx + 2, mid - hh, bw - 4, hh, K_WAVE); else if (hh < 0) g_rect(bx + 2, mid, bw - 4, -hh, K_ORANGE);
            g_text_c(T_XS, bx + bw / 2, y + h - 12, BN[k], K_GREY);
        }
        break;
    }
    case VZ_MASTER: {                           /* the output's peak and what the glue takes */
        int32_t pk = clampi(meter_pk, 0, 32767), gr = 32767 - clampi(meter_gr, 0, 32767), bw = W - 30;
        g_text(T_XS, x0, y + 6, "OUT", K_GREY);
        g_bar(x0 + 28, y + 7, bw, 6, (uint32_t)(pk >> 7), pk > 30000 ? K_ORANGE : K_WAVE);
        g_text(T_XS, x0, y + h - 14, "GLUE", K_GREY);
        g_bar(x0 + 28, y + h - 13, bw, 6, (uint32_t)(gr >> 6), K_CYAN);
        break;
    }
    case VZ_ARP: {                              /* (1.2.1b) ARP: how many octaves it repeats over, the notes held (small: the rows show under it) */
        char t[24], *q;
        uint32_t i, n = ar_n < 16u ? ar_n : 16u, oct = perf.ar_oct % 4u + 1u;
        int32_t ty = y + (h - T_XS->h) / 2, tx;
        q = str_cat(t, "OCT x"); q = fmt_u(q, oct, 0); *q = 0;
        g_text(T_XS, x0, ty, t, perf.ar_on ? K_WAVE : K_GREY);
        tx = x0 + g_text_w(T_XS, t) + 10;
        for (i = 0; i < oct; i++) g_rect(tx + (int32_t)i * 6, ty + T_XS->h - 3 - (int32_t)i * 3, 4, 3 + (int32_t)i * 3, perf.ar_on ? K_WAVE : K_GREY);
        tx += 30;
        if (!n) g_text(T_XS, tx, ty, perf.ar_on ? "HOLD KEYS" : "ARP OFF", K_GREY);
        for (i = 0; i < n; i++) {               /* the notes held, in the order played */
            uint32_t nt = ar_held[i];
            q = str_cat(t, NOTE_N[nt % 12u]); q = fmt_u(q, nt / 12u ? nt / 12u - 1u : 0u, 0); *q = 0;
            if (tx + g_text_w(T_XS, t) > x + w - 4) { g_text(T_XS, tx, ty, "..", K_GREY); break; }
            g_text(T_XS, tx, ty, t, K_WHITE);
            tx += g_text_w(T_XS, t) + 6;
        }
        break;
    }
    default:                                     /* CPU: the block's share */
        g_text(T_XS, x0, y + h / 2 - 7, "C0", K_GREY);
        g_bar(x0 + 20, y + h / 2 - 6, W - 20, 6, ks_load[0] * 256u / 100u, ks_load[0] > 70u ? K_ORANGE : K_WAVE);
        break;
    }
}
static void draw_visual(uint32_t kind, int32_t x, int32_t y, int32_t w, int32_t h, int box)
{
    if (!kind || !g_vis(y, h)) return;
    if (box) g_box(x, y, w, h, K_PANEL, K_LINE);
    switch (kind) {
    case VZ_SCOPE:
        if (ks_sounding) {                      /* the last ~20 ms of sound, from a rising zero crossing */
            uint32_t sw = scope_w - 512u, k, at = 0;
            for (k = 1; k < 288u; k++) if (scope[(sw + k - 1u) & 511u] < 0 && scope[(sw + k) & 511u] >= 0) { at = k; break; }
            for (k = 0; k < 224u; k++) live[k] = scope[(sw + at + k) & 511u];
            draw_poly(x + 3, y + 2, w - 6, h - 4, live, 224, K_WAVE);
        } else
            draw_poly(x + 3, y + 2, w - 6, h - 4, prev_wave, 224, K_WAVE);
        break;
    case VZ_OSCA: vis_osc(0, x, y, w, h); break;
    case VZ_SMP: vis_smp(x, y, w, h); break;
    case VZ_OSCB: vis_osc(1, x, y, w, h); break;
    case VZ_SUB: draw_poly(x + 3, y + 2, w - 6, h - 4, prev_s, 112, K_WAVE); break;
    case VZ_MIX: draw_poly(x + 3, y + 2, w - 6, h - 4, prev_wave, 224, K_WAVE); break;
    case VZ_ENV0: case VZ_ENV1: case VZ_ENV2: vis_env(x, y, w, h, kind - VZ_ENV0); break;
    case VZ_FILT: vis_filter(x, y, w, h); break;
    case VZ_LFO1: case VZ_LFO2: vis_lfo(x, y, w, h, kind - VZ_LFO1); break;
    case VZ_STEP: vis_step(x, y, w, h); break;
    case VZ_SEQ: vis_seq(x, y, w, h); break;
    case VZ_DRUM: vis_drum(x, y, w, h); break;
    default: vis_fx(kind, x, y, w, h); break;
    }
}

/* ---------------------------------------------------------------- the titles */
static const char *view_title(uint32_t vi, char *t, char *sub)   /* (t: 48 bytes, sub: 96; 1.2.3b: 32 and 64 were overrun by DRUMS, kit + instrument + page + the hint) */
{
    const view_t *v = &VIEWS[vi];
    char *p;
    *sub = 0;
    switch (v->lay) {
    case LY_PLAY:
        p = str_cat(sub, L_STYLE[clampi(patch[P_STYLE], 0, NSTYLE - 1)]);
        p = str_cat(p, " \xB7 ");
        p = eng_str(p, patch);
        p = str_cat(p, set.bank ? " \xB7 B" : " \xB7 A");
        fmt_u(p, (uint32_t)set.idx + 1u, 2);
        return pname;
    case LY_PRESET:
        p = str_cat(sub, vi == PAGE_V0[PG_PRE] ? "FACTORY \xB7 " : "USER \xB7 ");
        p = fmt_u(p, vi == PAGE_V0[PG_PRE] ? NFACTORY : NUSER, 0);
        p = str_cat(p, " \xB7 CAT ");
        str_cat(p, L_TAG[pre_tag]);
        return "SELECT PATCH";
    case LY_SAVE: str_cat(sub, "HOLD SAVE: WRITE \xB7 SEL: LOAD THIS SLOT"); return pname;
    case LY_SYS:
        if (vi == PAGE_V0[PG_SYS] + 1u) { str_cat(sub, rst_info[0] ? rst_info : "CPU \xB7 LAST STOP \xB7 KNOBS \xB7 NEW SONG"); return "ADVANCED"; }   /* (1.2.3b: a crash's details, kept) */
        if (vi != PAGE_V0[PG_SYS]) { str_cat(sub, "LEARN \xB7 CHANNEL \xB7 CLOCK \xB7 START / STOP \xB7 PROGRAM"); return "MIDI"; }
        str_cat(sub, APP_VER " \xB7 STUDIO"); return "DEVICE SETUP";
    case LY_LFO: {
        uint32_t k = vi - PAGE_V0[PG_LFO];
        const int8_t *q = patch + k * LFO_2;
        p = str_cat(t, k ? "LFO 2 \xB7 " : "LFO 1 \xB7 ");   /* (1.0.38: the number big, WOBBLE / MOTION in the small header) */
        item_text(k ? I_L2RATE : I_L1RATE, p);
        p = str_cat(sub, L_SHAPE[q[L1_SHP]]);
        p = str_cat(p, " \xB7 ");
        p = str_cat(p, dst_name((uint32_t)q[L1_DST]));
        *p++ = ' ';
        item_text(L1_DEP + k * LFO_2, p);
        return t;
    }
    case LY_STEP:
        p = str_cat(t, "STEP ");
        str_cat(p, L_SPAT[patch[ST_PAT] & 15]);
        p = str_cat(sub, L_SRATE[clampi(patch[ST_RATE], 0, 5)]);
        p = str_cat(p, " \xB7 GATE ");
        item_text(ST_GATE, p); p += str_len(p);
        p = str_cat(p, " \xB7 ");
        str_cat(p, patch[ST_ON] ? dst_name((uint32_t)patch[ST_DST]) : "OFF");
        return t;
    default: break;
    }
    if (vi == V_SEQ) {                          /* the pattern; playing or not, REC, its rate */
        p = str_cat(sub, sq_play ? "PLAYING" : "PLAY = START");
        if (sq_rec) p = str_cat(p, " \xB7 REC");
        p = str_cat(p, " \xB7 ");
        p = str_cat(p, L_SRATE[sq_pat()->rate % 6u]);
        str_cat(p, sq_play ? (sq_rec ? " \xB7 KEYS RECORD" : dk.mode & 8u ? " \xB7 KEYS TRANSPOSE" : " \xB7 KEYS PLAY") : sq_rec ? " \xB7 KEYS WRITE" : " \xB7 REC = WRITE");   /* (1.1.02: as SEQUENCE says; it said TRANSPOSE always) */
        item_text(G_SQ_PAT, t);
        return t;
    }
    if (vi == V_DRUM) {                         /* the pattern, the kit, the instrument, the page; what the keys do */
        p = str_cat(t, "DRUMS P");
        p = fmt_u(p, dk.cur + 1u, 0);
        if (dk_psel) { p = str_cat(p, " "); str_cat(p, DKP[(dk_psel - 1u) % NDKP].name); }   /* (1.1.02: the preset loaded; it read 1/3 of it, from when each had three lengths) */
        p = str_cat(str_cat(sub, dk_kname(dk.kit)), " \xB7 ");
        p = str_cat(p, dk_tname(dk_trk));
        if (dk_len() > 16u) { p = str_cat(p, " \xB7 PAGE "); p = fmt_u(p, dk_cur / 16u + 1u, 0); p = str_cat(p, "/"); p = fmt_u(p, (dk_len() + 15u) / 16u, 0); }
        if (sq_rec) str_cat(p, sq_play ? " \xB7 REC LIVE" : " \xB7 REC");
        else if (sq_play) str_cat(p, " \xB7 PLAYING");
        return t;
    }
    if (vi == V_ARP) {
        p = str_cat(sub, L_SRATE[perf.ar_rate % 6u]);
        p = str_cat(p, " \xB7 ");
        p = fmt_u(p, perf.ar_oct + 1u, 0);
        str_cat(p, perf.ar_oct ? " OCTAVES \xB7 PLAY HELD = HOLD" : " OCTAVE \xB7 PLAY HELD = HOLD");
        p = str_cat(t, "ARP ");
        str_cat(p, perf.ar_on ? L_ARMODE[perf.ar_mode % 5u] : "OFF");
        return t;
    }
    if (page == PG_BASS && vi - PAGE_V0[PG_BASS] - 1u < 2u) { uint32_t e = (uint32_t)patch[vi == PAGE_V0[PG_BASS] + 1u ? A_ENG : B_ENG] % NENG; str_cat(sub, ENG_SUB[e]); return ENG_TITLE[e]; }
    if (page == PG_BASS && vi == V_SMP) {       /* OSC C: the sample, how it plays */
        if (!patch[SM_SEL]) { str_cat(sub, "18 SOUNDS \xB7 9 TEXTURES \xB7 RESAMPLE"); return "NO SAMPLE"; }
        if (patch[SM_SEL] == SM_RS && !rs_desc.len) { str_cat(sub, "THE OUTPUT, 2 .. 4 s, INTO OSC C"); return "RESAMPLE"; }
        {
            const ks_smp_t *sm = sm_desc(patch[SM_SEL]);
            int keys = patch[SM_KEY] == 1 || (patch[SM_KEY] == 0 && sm->keys);
            int loops = patch[SM_MODE] == 1 || (patch[SM_MODE] == 0 && sm->loop < sm->len);
            p = str_cat(sub, sm->keys ? "SOUND" : "TEXTURE");
            p = str_cat(p, loops ? " \xB7 LOOP" : " \xB7 ONCE");
            if (patch[SM_DIR]) p = str_cat(p, patch[SM_DIR] == 1 ? " \xB7 REVERSE" : " \xB7 PING-PONG");
            if (patch[SM_SPEED]) p = str_cat(p, patch[SM_SPEED] > 0 ? " \xB7 SLOW" : " \xB7 FAST");
            str_cat(p, keys ? " \xB7 FROM THE KEYS" : " \xB7 FIXED PITCH");
            return sm->name;
        }
    }
    if (page == PG_BASS && vi == PAGE_V0[PG_BASS] + 3u) { str_cat(sub, patch[S_LOCK] ? "LOW END \xB7 LOCKED ON OSC A" : "LOW END CHARACTER"); return "SUB / NOISE"; }
    if (page == PG_BASS) { str_cat(sub, "TWO ENGINES, ONE BASS"); return patch[X_MODE] == 0 ? "A + B" : patch[X_MODE] == 1 ? "A x B  RING" : "B > A  X-MOD"; }
    if (page == PG_ENV) {
        if (vi == PAGE_V0[PG_ENV] + 1u) str_cat(sub, dst_name((uint32_t)patch[ME_DST]));
        return vi == PAGE_V0[PG_ENV] ? "ADSR CONTROL" : "PITCH / MOD";   /* (1.2.0b: the filter's envelope is on SEL's FILTER) */
    }
    if (vi == V_GROOVE) {                       /* GROOVE: the style, the scale, what PLAY does */
        static const char *const NN[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
        p = str_cat(sub, DKP[(gr[0] - 1u) % NDKP].name);
        p = str_cat(p, " \xB7 ");
        if (set.scale) { p = str_cat(p, NN[set.root % 12u]); p = str_cat(p, set.scale == 2u ? " MAJOR" : set.scale == 5u ? " PENTA" : set.scale == 7u ? " BLUES" : " MINOR"); }
        else p = str_cat(p, "ALL NOTES");
        str_cat(p, sq_play ? " \xB7 PLAYING" : " \xB7 PLAY = START");
        return "GROOVE";
    }
    if (page == PG_FILT) { str_cat(sub, FT_SUB[patch[F_TYPE]]); return FT_TITLE[patch[F_TYPE]]; }
    if (page == PG_LFO && vi == PAGE_V0[PG_LFO] + 2u) {   /* LFO 3: its shape, where it goes, how much */
        char *q = str_cat(sub, L_SHAPE[clampi(set.l3[L3_SHP], 0, 8)]);
        q = str_cat(q, " \xB7 "); q = str_cat(q, dst_name((uint32_t)set.l3[L3_DST])); *q++ = ' ';
        lk_text(L1_DEP, set.l3[L3_DEP], q);
        return "LFO 3";
    }
    if (page == PG_LFO) { str_cat(sub, "4 SLOTS \xB7 SOURCE > DEST"); return "ROUTING"; }
    {
        uint32_t f = vi - PAGE_V0[PG_FX];
        p = sub;
        if (f >= NFXV) f = 0;
        if (f == 0u) { p = str_cat(p, "SAT "); p = str_cat(p, L_DRT[patch[DR_TYPE] & 3]); p = str_cat(p, " + CRUSH"); }   /* (1.2.0b: DIRT, SPACE, DYNAMICS, EQ, MASTER) */
        if (f == 1u) { p = str_cat(p, "VERB + DELAY "); p = str_cat(p, L_DIV[patch[DL_TIME] & 15]); }
        if (f == 2u) { p = str_cat(p, "COMP + OTT"); if (patch[CP_PUMP]) { p = str_cat(p, " \xB7 PUMP "); p = str_cat(p, L_PRATE[patch[CP_PRATE] & 3]); } }
        if (f == 4u) { p = str_cat(p, "MONO BASS "); p = str_cat(p, L_MONO[(uint32_t)patch[MB_MONO] % 7u]); }
        if (p != sub) p = str_cat(p, " \xB7 ");
        str_cat(p, f == 0u ? (patch[DR_ON] || patch[CR_ON] ? "ON" : "OFF") : f == 1u ? (patch[RV_ON] || patch[DL_ON] || patch[CH_ON] || patch[PH_ON] ? "ON" : "OFF")
                 : f == 2u ? (patch[CP_ON] || patch[OT_AMT] ? "ON" : "OFF") : f == 3u ? "EQ" : "ALWAYS ON");
        return FX_TITLE[f];
    }
}

/* ---------------------------------------------------------------- SHIFT mode: three columns
 * Main (knobs alone) at the left, OCT- held in the middle, OCT+ held at the right; inactive columns are muted. */
static void ds_topbar(const char *grp, const char *const *tabs, int32_t ntabs, int32_t active);
static void ds_subtitle(const char *title, const char *status, const char *pg_str);
static void ds_pie_cell(int32_t x, int32_t y, int32_t w, int32_t h, const char *knum, const char *label, const char *val, uint32_t frac, int active);
static void ds_modal_sheet(int32_t y, int32_t h, const char *title, const char *meta, const char *footer, uint16_t acc_c);

static void draw_c3(void)
{
    static const char *const T_C3[] = {"Play", "Edit", "Env", "Filter", "LFO", "FX"};
    const col3_t *c = &COL3[page];
    uint32_t act = c3_col(), k;
    int32_t tab_i = page < 6u ? (int32_t)page : 0;
    char t[24], b[24];
    ds_topbar("SHIFT", T_C3, 6, tab_i);
    if (g_vis(25, 16)) {
        static const char *const CH[3] = {"Main", "OCT-", "OCT+"};
        for (k = 0; k < 3u; k++) {
            int32_t cx = 42 + (int32_t)k * 78;
            g_text_c(T_XS, cx, 29, CH[k], k == act ? K_LIME : K_GREY);
            if (k == act) g_rect(cx - 18, 39, 36, 2, K_LIME);
        }
    }
    for (k = 0; k < 12u; k++) {
        uint32_t col = k >> 2, r = k & 3u, id = c->id[col][r];
        int32_t x = 6 + (int32_t)col * 77, y = 44 + (int32_t)r * 48;
        int on = k == c3_cur;
        if (!g_vis(y, 44)) continue;
        g_rect(x, y, 73, 44, on ? K_SURF2 : K_PANEL);
        if (on) g_rect(x, y, 2, 44, K_LIME);
        if (c->ini[col][r]) str_cat(t, c->ini[col][r]);
        else str_cat(t, item_sname(id));
        g_clip(x + 3, y, x + 50, y + 44);
        g_text(T_XS, x + 5, y + 5, t, col == act ? K_LIME : K_GREY);
        item_text(id, b);
        g_text(g_fit(T_M, b, 43), x + 5, y + 20, b, col == act ? K_WHITE : K_GREY);
        g_clip(0, 0, 240, 240);
        g_pie(x + 60, y + 26, 8, item_frac(id), K_TRACK, col == act ? K_LIME : K_GREY);
    }
}
/* ---------------------------------------------------------------- the SEL windows: FX LIVE, MACROS, MORPH X/Y, MORPH A/B, PERFORM */
static const char *const T_SEL[]  = {"Filter", "Perform", "Morph X/Y", "Live Effects", "Macros", "Morph A/B"};   /* the top bar's tabs */
static const char *const T_SEQ[]  = {"Bass Sequencer", "Piano Roll", "Drum Sequencer", "Groove Generator"};
static const char *const T_FX[]   = {"Distortion", "Space Effects", "Dynamics", "4-Band Equalizer", "Master Output"};
static const char *const T_HOME[] = {"Play", "Visualizer"};
static void ds_sel_topbar(int32_t active)
{
    ds_topbar("SEL", T_SEL, 6, active);
}
static void win_head(const char *ti, const char *sub)
{
    ds_sel_topbar(win == 7u ? 1 : win == 4u ? 2 : win == 1u ? 3 : win == 2u ? 4 : 5);
    ds_subtitle(ti, sub, "");
}
static void win_row(int32_t y, uint32_t id, int sel, int on, int bip)
{
    char b[24];
    if (!g_vis(y, 21)) return;
    g_rect(6, y, 228, 21, sel || on ? K_SURF2 : K_PANEL);
    if (sel || on) g_rect(6, y, 2, 21, K_LIME);
    g_text(T_S, 14, y + 6, item_name(id), K_WHITE);
    g_rect(102, y + 8, 86, 5, K_TRACK);
    if (bip) {
        int32_t fx = 102 + (int32_t)(86u * item_frac(id) >> 8);
        g_rect(fx < 145 ? fx : 145, y + 8, fx < 145 ? 145 - fx : fx - 145, 5, K_LIME);
        g_rect(144, y + 6, 2, 9, K_LIME);
    } else if (item_frac(id)) {
        g_rect(102, y + 8, (int32_t)(86u * item_frac(id) >> 8), 5, K_LIME);
    }
    item_text(id, b);
    g_text_r(T_XS, 226, y + 7, b, sel || on ? K_LIME : K_GREY);
}
/* MORPH X/Y: the pad (A B on top, C D below), the dot (where the LFO took it; the knobs' place in grey), each sound's share */
static void mx_dot(int32_t x, int32_t y, int32_t r, uint16_t c) { g_rect(x - r + 1, y - r, 2 * r - 1, 2 * r + 1, c); g_rect(x - r, y - r + 1, 2 * r + 1, 2 * r - 1, c); }
static void draw_mxy(void)
{
    static const char *const CN[4] = {"A", "B", "C", "D"};
    const int32_t px = 6, py = 44, pw = 134, ph = 140;
    int32_t k, ex = mx_mode == MX_XY ? mx_ex : mx_x, ey = mx_mode == MX_XY ? mx_ey : mx_y, w[4];
    char t[40], *p;
    w[0] = (127 - ex) * ey; w[1] = ex * ey; w[2] = (127 - ex) * (127 - ey); w[3] = ex * (127 - ey);
    p = str_cat(t, "X "); p = fmt_u(p, (uint32_t)ex * 100u / 127u, 0); p = str_cat(p, " \xB7 Y "); p = fmt_u(p, (uint32_t)ey * 100u / 127u, 0);
    if (ex != mx_x || ey != mx_y) str_cat(p, " \xB7 Mod");
    win_head("4-Corner", t);
    if (g_vis(py, ph)) {
        int32_t dx = px + 8 + ex * (pw - 16) / 127, dy = py + 8 + (127 - ey) * (ph - 16) / 127;
        g_rect(px, py, pw, ph, K_PANEL);
        g_rect(px + pw / 2, py + 2, 1, ph - 4, K_LINE);
        g_rect(px + 2, py + ph / 2, pw - 4, 1, K_LINE);
        g_text(T_M, px + 6, py + 4, CN[0], K_WHITE);
        g_text_r(T_M, px + pw - 6, py + 4, CN[1], K_WHITE);
        g_text(T_M, px + 6, py + ph - 16, CN[2], K_WHITE);
        g_text_r(T_M, px + pw - 6, py + ph - 16, CN[3], K_WHITE);
        if (ex != mx_x || ey != mx_y) mx_dot(px + 8 + mx_x * (pw - 16) / 127, py + 8 + (127 - mx_y) * (ph - 16) / 127, 2, K_GREY);
        mx_dot(dx, dy, 5, K_LIME);
    }
    for (k = 0; k < 4; k++) {                   /* 4 corner cards with mini pie sectors */
        int32_t x = 144, y = 44 + k * 36;
        int act = mx_corner == k;
        const char *nm = mx_name(perf.mx_pre[k]);
        if (!g_vis(y, 32)) continue;
        g_rect(x, y, 90, 32, act ? K_SURF2 : K_PANEL);
        if (act) g_rect(x, y, 2, 32, K_LIME);
        p = str_cat(t, CN[k]); *p++ = ' '; p = fmt_u(p, (uint32_t)w[k] * 100u / 16129u, 0); str_cat(p, "%");
        g_text(T_XS, x + 6, y + 5, t, act ? K_LIME : K_WHITE);
        g_clip(x + 6, y + 16, x + 64, y + 30);
        g_text(T_XS, x + 6, y + 17, nm, K_GREY);
        g_clip(0, 0, 240, 240);
        g_pie(x + 78, y + 16, 8, (uint32_t)w[k] * 256u / 16129u, K_TRACK, K_LIME);
    }
    if (g_vis(190, 44)) {
        const char *nm = mx_name(perf.mx_pre[mx_corner & 3u]);
        g_rect(6, 190, 228, 44, K_SURF2);
        g_rect(6, 190, 2, 44, K_LIME);
        p = str_cat(t, "Corner "); p = str_cat(p, CN[mx_corner & 3u]); p = str_cat(p, " \xB7 ");
        str_cat(p, perf.mx_pre[mx_corner & 3u] ? nm : "Now (opened with)");
        g_text(g_fit(T_XS, t, 214), 14, 198, t, K_LIME);
        g_text(T_XS, 14, 216, "K1 X \xB7 K2 Y \xB7 K3 Corner \xB7 K4 Sound", K_GREY);
    }
}
static const char *mx_label(uint32_t id, char *t)   /* a setting with its section: DELAY TIME, AMP ATTACK */
{
    const char *g = id >= DR_ON && id <= DR_MIX ? "SAT" : id >= CR_ON && id <= CR_MIX ? "CRUSH" : id >= CH_ON && id <= CH_MIX ? "CHORUS" :
                    (id >= DL_ON && id <= DL_MIX) || id == DL_TYPE ? "DELAY" : (id >= RV_ON && id <= RV_MIX) || id == RV_TYPE ? "VERB" :
                    id >= CP_ON && id <= CP_PRATE ? "COMP" : id >= PH_ON && id <= PH_MIX ? "PHASER" : id >= ST_ON && id <= ST_SMO ? "STEP" :
                    id >= L1_SHP && id < L2_SHP ? "LFO1" : id >= L2_SHP && id < M1_SRC ? "LFO2" : id >= F_TYPE && id <= F_VEL ? "FILT" :
                    id >= AE_A && id <= AE_R ? "AMP" : id >= FE_A && id <= FE_R ? "F.ENV" : id >= ME_A && id <= ME_DST ? "M.ENV" :
                    (id >= SM_SEL && id <= SM_SPEED) || (id >= SM_START && id <= SM_DIR) ? "SMP" : 0;
    const char *n = item_name(id);
    char *p = t;
    if (n[0] >= '0' && n[0] <= '9' && n[2] == ' ') n += 3;   /* (01 ATTACK) */
    if (g) { p = str_cat(p, g); *p++ = ' '; }
    str_cat(p, n[0] == 'E' && n[1] == 'F' ? "ON" : n);
    return t;
}
/* MORPH A/B: Daylight Studio — flat stone cards, cobalt-to-violet morph bar */
static void draw_mab(void)
{
    int32_t k, a = mx_mode == MX_AB ? mx_ea : ab_amt, n = 0, top[5], sc[5];
    uint32_t i, parts = perf.ab_parts % 6u;
    char t[48], *p;
    ds_sel_topbar(5);
    p = fmt_u(t, (uint32_t)a * 100u / 127u, 0); p = str_cat(p, "% \xB7 "); p = str_cat(p, L_PARTS[parts]);
    p = str_cat(p, " \xB7 "); str_cat(p, L_ABT[perf.ab_time % 7u]);
    ds_subtitle("Morph A/B", t, 0);
    if (g_vis(44, 42)) {
        const char *nb = mx_name(perf.ab_pre);
        g_rect(6, 44, 228, 42, K_PANEL);
        g_text(T_XS, 12, 48, "A \xB7 NOW", K_LIME);
        g_text_r(T_XS, 228, 48, "B \xB7 K2", K_MOD);
        g_text(g_fit(T_S, mx_now_nm, 102), 12, 58, mx_now_nm, K_WHITE);
        g_text_r(g_fit(T_S, nb, 102), 228, 58, nb, K_WHITE);
        for (k = 0; k < 214; k++) g_rect(12 + k, 76, 1, 4, g_mix(K_LIME, K_MOD, (uint32_t)k * 256u / 214u));
        g_rect(11 + a * 214 / 127 - 1, 73, 3, 10, K_WHITE);
    }
    for (i = 0; i < NP; i++) {                  /* the five that move the most */
        int32_t d;
        if (!mx_moves(i, ab_snap, 2, parts)) continue;
        d = ab_snap[1][i] - ab_snap[0][i];
        d = (d < 0 ? -d : d) * 256 / (PD[i].hi - PD[i].lo ? PD[i].hi - PD[i].lo : 1);
        if (PD[i].fmt == FM_LIST || PD[i].fmt == FM_DEST || PD[i].fmt == FM_DIV) d = 300;
        {
            int32_t m = n < 5 ? n : 5, j;
            for (k = 0; k < m && d <= sc[k]; k++) {}
            if (k < 5) { for (j = (m < 5 ? m : 4); j > k; j--) { top[j] = top[j - 1]; sc[j] = sc[j - 1]; } top[k] = (int32_t)i; sc[k] = d; }
        }
        n++;
    }
    if (g_vis(90, 12)) {
        p = str_cat(t, "What moves ("); p = fmt_u(p, (uint32_t)n, 0); str_cat(p, ")");
        g_text(T_XS, 8, 91, n ? t : "Nothing moves: B matches A", K_GREY);
    }
    for (k = 0; k < 5 && k < n; k++) {
        int32_t y = 104 + k * 18, id = top[k], lo = PD[id].lo, w = PD[id].hi - lo ? PD[id].hi - lo : 1;
        int32_t fa = (ab_snap[0][id] - lo) * 140 / w, fb = (ab_snap[1][id] - lo) * 140 / w, fc = (patch[id] - lo) * 140 / w;
        if (!g_vis(y, 12)) continue;
        mx_label((uint32_t)id, t);
        g_text(g_fit(T_XS, t, 80), 8, y, t, K_WHITE);
        g_rect(90, y + 3, 140, 4, K_TRACK);
        g_rect(90 + (fa < fb ? fa : fb), y + 3, (fa < fb ? fb - fa : fa - fb) + 1, 4, g_mix(K_LIME, K_MOD, 128));
        g_rect(90 + fa, y + 1, 1, 8, K_LIME);
        g_rect(90 + fb, y + 1, 1, 8, K_MOD);
        g_rect(90 + fc - 1, y, 3, 10, K_WHITE);
    }
    if (g_vis(196, 38)) {
        g_rect(6, 196, 228, 38, K_SURF2);
        g_rect(6, 196, 2, 38, K_LIME);
        for (k = 0; k < 4; k++) {               /* the four: SELECT's one marked */
            static const char *const KL[4] = {"K1 Morph", "K2 B", "K3 Parts", "K4 Time"};
            static const int16_t KX[4] = {14, 76, 116, 176};
            int on = win_cur == (uint32_t)k;
            g_text(T_XS, KX[k], 201, KL[k], on ? K_LIME : K_GREY);
            if (on) g_rect(KX[k], 211, g_text_w(T_XS, KL[k]), 2, K_LIME);
        }
        if (ab_run) str_cat(t, "Going...");
        else if (!ABT_BEATS[perf.ab_time % 7u]) str_cat(t, "K4: Pick a time, then PLAY");
        else { p = str_cat(t, "PLAY: To "); p = str_cat(p, a < 64 ? "B" : "A"); p = str_cat(p, " in "); str_cat(p, L_ABT[perf.ab_time % 7u]); }
        g_text(T_S, 14, 218, t, ab_run ? K_LIME : K_WHITE);
    }
}
/* FX PADS: the white keys (the wobble: rate, depth, shape) above, the black ones (effects held) below */
static void draw_pads(void)
{
    static const char *const T_PADS[] = {"Effects Pads"}, *const PN[5] = {"K1 Cutoff", "K2 Reso", "K3 Type", "K4 Morph", "K1 Quantize"};
    uint32_t k, j, cur_rate = 99, cur_dep = 99, cur_shp = 99;
    int32_t bd = 99, i;
    char t[64], b[16], *p;
    ds_topbar("FX", T_PADS, 1, 0);
    p = str_cat(t, pad_latch ? "Latch \xB7 " : "");   /* the last one turned */
    p = str_cat(p, PN[win_cur % 5u]); *p++ = ' ';
    if (win_cur < 3u) { static const uint8_t PK[3] = {F_CUT, F_RES, F_TYPE}; item_text(PK[win_cur], b); str_cat(p, b); }
    else if (win_cur == 3u) str_cat(fmt_u(p, (uint32_t)ab_amt * 100u / 127u, 0), "%");
    else str_cat(p, L_PQ[set.pquant % 9u]);
    ds_subtitle("Keys = FX", t, "");
    for (k = 0; k < 8u; k++) if (patch[L1_SYNC] && patch[L1_DIV] == (int8_t)PW_DIV[k]) cur_rate = k;
    for (k = 0; k < 4u; k++) {
        int32_t d = patch[L1_DEP] - PW_DEP[k]; d = d < 0 ? -d : d;
        if (d < bd) { bd = d; cur_dep = 8u + k; }
        if (patch[L1_SHP] == (int8_t)PW_SHP[k]) cur_shp = 12u + k;
    }
    if (g_vis(44, 12)) g_text(T_XS, 8, 44, "White keys \xB7 Wobble rate", K_GREY);
    for (k = 0; k < 16u; k++) {
        int32_t x = 6 + (int32_t)(k & 7u) * 29, y = k < 8u ? 55 : 93;
        int on = k == cur_rate || k == cur_dep || k == cur_shp, hot = (pad_hot >> PK_WHITE[k]) & 1u;
        if (k == 8u && g_vis(82, 11)) g_text(T_XS, 8, 82, "Depth (4) \xB7 Shape (4)", K_GREY);
        if (!g_vis(y, 22)) continue;
        g_rect(x, y, 27, 22, (hot || on) ? K_LIME : K_PANEL);
        g_text_c(T_XS, x + 13, y + 7, PW_NAME[k], (hot || on) ? K_INK : K_WHITE);
    }
    if (g_vis(121, 11)) g_text(T_XS, 8, 121, "Black keys \xB7 Hold for FX", K_ORANGE);
    for (j = 0; j < (uint32_t)NPB; j++) {
        int32_t x = 6 + (int32_t)(j % 4u) * 58, y = 133 + (int32_t)(j / 4u) * 34;
        int hot = (pad_mask >> j) & 1u;
        i = (int32_t)j;
        if (!g_vis(y, 30)) continue;
        g_rect(x, y, 54, 30, hot ? K_LIME : K_SURF2);
        g_text_c(T_XS, x + 27, y + 5, PB_SHORT[j], hot ? K_INK : K_WHITE);
        g_text_c(T_XS, x + 27, y + 17, i == PB_REV || i == PB_DIVE ? "Live" : i < 4 ? "Stut" : i < 8 ? "Live" : "Brst", hot ? K_INK : K_GREY);
    }
}
/* PERFORM (SEL): 2x2 macro pies + XY pad + wobble/FX pills */
static void draw_perf(void)
{
    static const char *const PBS[NPB] = {"RV", "S8", "S16", "DV", "TP", "LP", "HP", "PM", "ST", "FZ", "CR"};
    uint32_t k, padl = (fm1_in.buttons >> BTN_OCT_UP) & 1u, cur = 99;
    char t[48], b[24], *p;
    int32_t ex = mx_mode == MX_XY ? mx_ex : mx_x, ey = mx_mode == MX_XY ? mx_ey : mx_y;
    p = str_cat(t, "Wob "); item_text(I_L1RATE, b); p = str_cat(p, b);
    p = str_cat(p, " \xB7 X "); p = fmt_u(p, (uint32_t)ex * 100u / 127u, 0);
    p = str_cat(p, " \xB7 Y "); fmt_u(p, (uint32_t)ey * 100u / 127u, 0);
    win_head(pname, t);
    for (k = 0; k < 4u; k++) {
        int32_t x = 6 + (int32_t)(k & 1u) * 76, y = 43 + (int32_t)(k >> 1) * 45;
        int on = win_cur == k;
        if (!g_vis(y, 41)) continue;
        g_rect(x, y, 72, 41, on ? K_SURF2 : K_PANEL);
        if (on) g_rect(x, y, 2, 41, K_LIME);
        p = t;
        if (win_cur < 4u) { p = str_cat(p, "K"); *p++ = (char)('1' + k); *p++ = ' '; }
        str_cat(p, mc_name(k));
        g_clip(x + 4, y, x + 48, y + 41);
        g_text(T_XS, x + 5, y + 6, t, on ? K_LIME : K_GREY);
        item_text(G_MC1 + k, b);
        g_text(g_fit(T_M, b, 43), x + 5, y + 21, b, K_WHITE);
        g_clip(0, 0, 240, 240);
        g_pie(x + 59, y + 24, 9, item_frac(G_MC1 + k), K_TRACK, K_LIME);
    }
    if (g_vis(43, 86)) {
        int32_t px = 158, py = 43, pw = 76, ph = 86;
        int32_t dx = px + 6 + ex * (pw - 12) / 127, dy = py + 6 + (127 - ey) * (ph - 12) / 127;
        g_rect(px, py, pw, ph, K_PANEL);
        g_rect(px + pw / 2, py + 2, 1, ph - 4, K_LINE);
        g_rect(px + 2, py + ph / 2, pw - 4, 1, K_LINE);
        g_text(T_XS, px + 4, py + 4, "A", K_GREY); g_text_r(T_XS, px + pw - 4, py + 4, "B", K_GREY);
        g_text(T_XS, px + 4, py + ph - 12, "C", K_GREY); g_text_r(T_XS, px + pw - 4, py + ph - 12, "D", K_GREY);
        mx_dot(dx, dy, 4, K_LIME);
    }
    for (k = 0; k < 8u; k++) if (patch[L1_SYNC] && patch[L1_DIV] == (int8_t)PW_DIV[k]) cur = k;
    if (g_vis(136, 11)) g_text(T_XS, 8, 136, padl ? "OCT+ held: keys are pads" : "Hold OCT+: keys are pads", padl ? K_LIME : K_GREY);
    for (k = 0; k < 8u; k++) {
        int32_t x = 6 + (int32_t)k * 29, y = 148;
        int on = k == cur, hot = padl && ((pad_hot >> PK_WHITE[k]) & 1u);
        if (!g_vis(y, 22)) continue;
        g_rect(x, y, 27, 22, (on || hot) ? K_LIME : K_PANEL);
        g_text_c(T_XS, x + 13, y + 7, PW_NAME[k], (on || hot) ? K_INK : K_WHITE);
    }
    for (k = 0; k < (uint32_t)NPB; k++) {
        int32_t x = 6 + (int32_t)k * 21, y = 175;
        int hot = (pad_mask >> k) & 1u;
        if (!g_vis(y, 22)) continue;
        g_rect(x, y, 19, 22, hot ? K_LIME : K_SURF2);
        g_text_c(T_XS, x + 9, y + 7, PBS[k], hot ? K_INK : K_WHITE);
    }
    for (k = 0; k < 2u; k++) {                  /* the morph's X and Y: K1 and K2 once SELECT is on them */
        int32_t x = 6 + (int32_t)k * 117;
        int on = win_cur == 4u + k;
        if (!g_vis(204, 28)) continue;
        g_rect(x, 204, 111, 28, on ? K_SURF2 : K_PANEL);
        if (on) g_rect(x, 204, 2, 28, K_LIME);
        g_text(T_XS, x + 8, 214, win_cur < 4u ? (k ? "Morph Y" : "Morph X") : k ? "K2 Morph Y" : "K1 Morph X", on ? K_LIME : K_GREY);
        str_cat(fmt_u(b, (uint32_t)(k ? ey : ex) * 100u / 127u, 0), "%");
        g_text_r(T_S, x + 104, 213, b, K_WHITE);
    }
}

/* ---------------------------------------------------------------- PIANO ROLL (1.0.53): SEQ BASS as notes on a keyboard
 * the cursor's page of 16 steps across, 16 semitones up (they follow the cursor's note), each note as long as it lasts */
static int roll_black(uint32_t n) { uint32_t m = n % 12u; return m == 1u || m == 3u || m == 6u || m == 8u || m == 10u; }
static int32_t roll_lo = 10;
static void draw_roll(void)
{
    enum { X0 = 30, CW = 13, Y0 = 44, RH = 9, NR = 16 };
    uint32_t k = perf.cur % SQ_NPAT, len = sq_len(), cs = sq_cur_step % SQ_MAX, pg = cs / 16u, np = (len + 15u) / 16u, s, i;
    int32_t cn = *sq_np(k, cs), lo, r, gh = NR * RH, ps = sq_play && sq_show != 0xFF && sq_show / 16u == pg ? (int32_t)(sq_show % 16u) : -1;
    int cur_on = (*sq_fp(k, cs) & SF_ON) != 0;
    uint64_t lkd = 0, aud = 0;
    char t[40], b[24], *p;
    uint16_t hi = sq_rec ? K_ORANGE : K_WHITE;
    {                                           /* the view: the page's notes and the cursor's, centred when they fit, else the cursor kept in */
        static uint32_t was = 0xFFFF;
        int32_t mn = cn, mx = cn;
        uint32_t j;
        for (j = pg * 16u; j < pg * 16u + 16u && j < len; j++) if (*sq_fp(k, j) & SF_ON) { int32_t n = *sq_np(k, j); if (n < mn) mn = n; if (n > mx) mx = n; }
        if (was != (k << 8 | pg)) { was = k << 8 | pg; roll_lo = mx - mn < NR ? (mn + mx + 1) / 2 - NR / 2 : cn - NR / 2; }
        if (cn < roll_lo + 1) roll_lo = cn - 1;
        if (cn > roll_lo + NR - 2) roll_lo = cn - NR + 2;
        roll_lo = clampi(roll_lo, 0, 49 - NR);
    }
    lo = roll_lo;
    { uint32_t j, n = pl.n <= PL_MAX ? pl.n : 0u; for (j = 0; j < n; j++) if (pl.l[j].step < 64u) { if (pl.l[j].pat == (PL_BASS | k)) lkd |= 1ull << pl.l[j].step; else if (pl.l[j].pat == (PL_AUTO | k)) aud |= 1ull << pl.l[j].step; } }
    {
        char pstr[8] = "";
        ds_topbar("SEQ", T_SEQ, 4, 1);
        p = str_cat(b, "P"); p = fmt_u(p, k + 1u, 2);
        if (sq_name(k)[0]) { *p++ = ' '; str_cat(p, sq_name(k)); }
        p = str_cat(t, L_SRATE[sq_pat()->rate % 6u]);
        str_cat(p, sq_rec ? " \xB7 REC" : sq_play ? " \xB7 Playing" : "");
        if (np > 1u) { p = fmt_u(pstr, pg + 1u, 0); *p++ = '/'; fmt_u(p, np, 0); }
        ds_subtitle(b, t, pstr);
    }
    if (g_vis(Y0, gh + 2)) {
        for (r = 0; r < NR; r++) {              /* the rows: a keyboard on the left, the lanes (black keys darker) */
            int32_t n = lo + NR - 1 - r, y = Y0 + r * RH, blk = roll_black(24u + (uint32_t)n), cur = n == cn;
            uint16_t lane = blk ? g_mix(K_BG, K_PANEL, 120) : g_mix(K_BG, K_PANEL, 230);
            if (cur) lane = g_mix(lane, hi, 34);
            g_rect(X0, y, CW * 16, RH, lane);
            if ((n % 12) == 0) g_rect(X0, y + RH - 1, CW * 16, 1, g_mix(K_BG, K_LINE, 200));   /* (each C: a line under it) */
            {                                   /* the keyboard: ivory keys, black keys over them, the cursor's note lit */
                uint16_t ivory = g_mix(K_PANEL, K_WHITE, 190);
                g_rect(2, y, 25, RH, cur && !blk ? hi : ivory);
                if (!blk && (n % 12 == 0 || n % 12 == 5)) g_rect(2, y + RH - 1, 25, 1, g_mix(ivory, K_BG, 120));   /* (B|C and E|F: two white keys meet) */
                if (blk) { g_rect(2, y + 1, 15, RH - 2, cur ? hi : g_mix(K_BG, 0x0000u, 140)); g_rect(16, y + 2, 1, RH - 4, g_mix(K_BG, K_WHITE, 40)); g_rect(17, y + RH / 2, 10, 1, g_mix(ivory, K_BG, 120)); }
                if ((n % 12) == 0) { p = str_cat(t, NOTE_N[0]); fmt_u(p, 1u + (uint32_t)n / 12u, 0); g_text_r(T_XS, 26, y + (RH - T_XS->h) / 2, t, cur ? K_BG : g_mix(K_BG, ivory, 70)); }
                g_rect(27, y, 2, RH, g_mix(K_BG, 0x0000u, 100));   /* (a shadow at the keys' edge) */
            }
        }
        for (i = 0; i < 16u; i++) {             /* the columns: beats brighter, past the pattern's end shaded, the step playing lit */
            int32_t x = X0 + (int32_t)i * CW;
            s = pg * 16u + i;
            if (s >= len) { for (r = 0; r < NR; r++) g_rect(x, Y0 + r * RH, CW, RH - 1, g_mix(K_BG, K_PANEL, 40)); continue; }
            if ((int32_t)i == ps) for (r = 0; r < NR; r++) g_rect(x, Y0 + r * RH, CW, RH - 1, g_mix(g_mix(K_BG, K_PANEL, 200), K_LIME, 46));
            if (s == cs) for (r = 0; r < NR; r++) g_rect(x, Y0 + r * RH, CW, RH - 1, g_mix(g_mix(K_BG, K_PANEL, 200), hi, 26));
            g_rect(x, Y0, 1, gh, (i & 3u) ? g_mix(K_BG, K_LINE, 60) : g_mix(K_BG, K_LINE, 200));
        }
        for (i = 0; i < 16u; i++) {             /* the notes: rounded, as long as they last, accents warm, the one playing lit */
            int32_t x = X0 + (int32_t)i * CW, n, y, w, yo;
            uint32_t f, gi;
            uint16_t c;
            s = pg * 16u + i;
            if (s >= len) break;
            f = *sq_fp(k, s);
            if (!(f & SF_ON)) continue;
            n = *sq_np(k, s);
            gi = *sq_cp(k, s) >> 4;
            if (gi == 15u) {                    /* HOLD: to the next note */
                uint32_t j = s + 1u;
                while (j < len && !(*sq_fp(k, j) & SF_ON)) j++;
                w = (int32_t)(j - s) * CW;
            } else w = (int32_t)(((uint64_t)SQ_GL[gi] * CW) >> 24);
            if (w < CW - 4) w = CW - 4;            /* (a short note: still a little pill) */
            if (x + w > X0 + CW * 16) w = X0 + CW * 16 - x;
            c = (int32_t)i == ps ? K_LIME : (f & SF_ACC) ? K_ORANGE : K_WAVE;
            if (n < lo || n > lo + NR - 1) {    /* (out of view: a mark at the edge, toward it) */
                yo = n < lo ? Y0 + gh - 3 : Y0 + 1;
                g_rect(x + CW / 2 - 2, yo, 5, 2, c);
                continue;
            }
            y = Y0 + (lo + NR - 1 - n) * RH;
            g_box(x + 1, y + 1, w - 1, RH - 2, g_mix(K_BG, c, 190), c);
            g_rect(x + 2, y + 2, w - 3 > 0 ? w - 3 : 1, 1, g_mix(c, 0xFFFFu, 110));
            if ((*sq_cp(k, s) & 15u) || *sq_pp(k, s) < 100u) g_rect(x + 3, y + 4, 2, 2, K_WHITE);   /* (a chance or a condition) */
            if (lkd >> s & 1u) g_rect(x + 1, y, 3, 2, K_CYAN);   /* (a PARAMETER LOCK) */
            if (f & SF_SLIDE) {                 /* (a slide: a line into the next note) */
                uint32_t j = s + 1u;
                if (j < len && (*sq_fp(k, j) & SF_ON) && j / 16u == pg) {
                    int32_t n2 = clampi(*sq_np(k, j), lo, lo + NR - 1), y2 = Y0 + (lo + NR - 1 - n2) * RH + RH / 2;
                    g_line(x + w - 1, y + RH / 2 - 1, X0 + (int32_t)(j % 16u) * CW + 1, y2 - 1, c);
                }
            }
            if (aud >> s & 1u) g_rect(x + 2, Y0 + gh - 2, CW - 3, 2, K_MOD);   /* (automated) */
        }
        {                                       /* the cursor: a frame on its step and note (a rest: dotted) */
            int32_t x = X0 + (int32_t)(cs % 16u) * CW, y = Y0 + (lo + NR - 1 - cn) * RH;
            if (cn >= lo && cn <= lo + NR - 1) {
                if (cur_on) { g_rect(x, y, CW, 1, hi); g_rect(x, y + RH - 1, CW, 1, hi); g_rect(x, y, 1, RH, hi); g_rect(x + CW - 1, y, 1, RH, hi); }
                else for (r = 0; r < CW; r += 3) { g_rect(x + r, y, 2, 1, hi); g_rect(x + r, y + RH - 1, 2, 1, hi); }
            }
            g_rect(x + 2, Y0 + gh + 1, CW - 3, 2, hi);
        }
        if (ps >= 0) g_rect(X0 + ps * CW, Y0, 2, gh, K_LIME);   /* (the playhead) */
    }
    {                                           /* the four knobs, flat Daylight Studio cells */
        static const uint8_t RK[4] = {G_SQ_STEP, G_SQ_NOTE, G_SQ_GATE, G_SQ_TYPE};
        static const char *const KL[4] = {"K1 STEP", "K2 NOTE", "K3 LEN", "K4 TYPE"};
        for (i = 0; i < 4u; i++) {
            int32_t x = 6 + (int32_t)i * 58, y = 194;
            int act = i == 1u && cur_on;
            if (!g_vis(y, 30)) break;
            g_rect(x, y, 54, 30, act ? K_SURF2 : K_PANEL);
            if (act) g_rect(x, y, 2, 30, K_LIME);
            g_text(T_XS, x + 5, y + 4, KL[i], act ? K_LIME : K_GREY);
            item_text(RK[i], b);
            g_text(g_fit(T_S, b, 46), x + 5, y + 15, b, i == 1u && !cur_on ? K_GREY : K_WHITE);
        }
    }
    if (g_vis(226, 14)) g_text_c(T_XS, 120, 228, sq_rec ? "Keys write \xB7 REC: Stop" : sq_play ? "REC: Live \xB7 SAVE: Name \xB7 SEQ: Drums" : "Keys write notes \xB7 SAVE: Name \xB7 SEQ: Drums", K_GREY);
    if (win == 9u && g_vis(24, 216)) {          /* TIER 3 MODAL SHEET: PATTERN NAME (10-char fixed-pitch grid) */
        char pos[10], subh[40];
        int32_t j;
        p = str_cat(t, "Pattern P"); p = fmt_u(p, k + 1u, 2); str_cat(p, " \xB7 Name");
        p = fmt_u(pos, (uint32_t)(sq_npos % 10u) + 1u, 0); str_cat(p, " / 10");
        ds_modal_sheet(58, 126, t, pos, "SAVE: Confirm \xB7 SEL: Cancel", K_LIME);
        for (j = 0; j < 10; j++) {
            int32_t cx = 21 + j * 20;
            int act = j == (int32_t)(sq_npos % 10u);
            char ch[2] = {sq_nbuf[j] ? sq_nbuf[j] : ' ', 0};
            if (!g_vis(96, 24)) continue;
            g_rect(cx, 96, 18, 24, act ? K_SURF2 : K_PANEL);
            if (act) g_rect(cx, 118, 18, 2, K_LIME);
            g_text_c(T_M, cx + 9, 102, ch, act ? K_LIME : K_WHITE);
        }
        if (g_vis(134, 14)) {
            char cur_ch = sq_nbuf[sq_npos % 10u] && sq_nbuf[sq_npos % 10u] != ' ' ? sq_nbuf[sq_npos % 10u] : '_';
            p = str_cat(subh, "K1 Place ("); p = fmt_u(p, (uint32_t)(sq_npos % 10u) + 1u, 0);
            p = str_cat(p, "/10) \xB7 K2 Letter ("); *p++ = cur_ch; *p++ = ')'; *p = 0;
            g_text(T_XS, 21, 134, subh, K_GREY);
        }
    }
}
static void draw_win(void)
{
    static const char *const KN[4] = {"K1", "K2", "K3", "K4"};
    uint32_t k;
    char t[48], b[24], *p;
    if (win == 1u) {
        p = str_cat(t, "Pump "); item_text(LV_IT[4], b); p = str_cat(p, b);
        p = str_cat(p, " \xB7 Res "); item_text(LV_IT[5], b); p = str_cat(p, b);
        str_cat(p, " \xB7 Temp");
        ds_sel_topbar(3);
        ds_subtitle("Live FX", t, win_cur < 4u ? "1/2" : "2/2");
        const uint32_t p0 = win_cur & ~3u;      /* (the page SELECT is on; K1-K4 turn it) */
        for (k = p0; k < p0 + 4u && k < sizeof LV_IT; k++) {
            uint32_t id = LV_IT[k];
            win_row(44 + (int32_t)(k - p0) * 24, id, win_cur == k, item_get(id) != 0, id == G_LV_FLT);
        }
        for (k = p0; k < p0 + 4u && k < sizeof LV_IT; k++) {
            int32_t col = (int32_t)(k & 1u), row = (int32_t)(k >> 1 & 1u);
            item_text(LV_IT[k], b);
            ds_pie_cell(6 + col * 117, 146 + row * 47, 111, 41, KN[k & 3u], item_sname(LV_IT[k]), b, item_frac(LV_IT[k]), win_cur == k);
        }
        return;
    }
    if (win == 6u) { draw_pads(); return; }
    if (win == 7u) { draw_perf(); return; }
    if (win == 4u) { draw_mxy(); return; }
    if (win == 5u) { draw_mab(); return; }
    /* win == 2: MACROS EDITOR (4 underline tabs + 4 target rows + K1-K4 on the target chosen) */
    {
        uint32_t cur_m = (mc_pos >> 3) & 3u, cur_t = (mc_pos >> 1) & 3u;
        ds_sel_topbar(4);
        if (g_vis(27, 17)) {
            g_rect(6, 27, 228, 17, K_PANEL);
            for (k = 0; k < 4u; k++) {
                int32_t x = 6 + (int32_t)k * 57, on = k == cur_m;
                p = str_cat(t, "M"); *p++ = (char)('1' + k); *p++ = ' ';
                { const char *nm = mc_name(k); int32_t j; for (j = 0; j < 5 && nm[j]; j++) *p++ = nm[j]; *p = 0; }
                if (on) { g_rect(x, 27, 57, 17, K_SURF2); g_rect(x + 6, 42, 45, 2, K_LIME); }
                g_text_c(T_XS, x + 28, 32, t, on ? K_WHITE : K_GREY);
            }
        }
        for (k = 0; k < 4u; k++) {
            uint32_t q = cur_m * 4u + k, d = perf.mc_dst[q];
            int32_t y = 48 + (int32_t)k * 23, a = perf.mc_amt[q];
            int act = k == cur_t;
            char n[2] = {(char)('1' + k), 0};
            if (!g_vis(y, 20)) continue;
            g_rect(6, y, 228, 20, act ? K_SURF2 : K_PANEL);
            if (act) g_rect(6, y, 2, 20, K_LIME);
            g_text(T_XS, 13, y + 6, n, K_GREY);
            g_text(T_S, 26, y + 5, d ? dst_name(d) : "Off", K_WHITE);
            p = a ? fmt_s(b, a * 100 / 64) : fmt_u(b, 0, 0); str_cat(p, "%");
            g_text_r(T_S, 226, y + 5, b, act ? K_LIME : K_GREY);
        }
        for (k = 0; k < 4u; k++) {
            int32_t col = (int32_t)(k & 1u), row = (int32_t)(k >> 1);
            static const char *const ML[4] = {"Target", "Amount", "Macro", "Turn"};
            const uint32_t q = cur_m * 4u + cur_t, id = G_MC1 + cur_m;
            uint32_t fr = 0;
            if (k == 0u) { str_cat(b, perf.mc_dst[q] ? dst_name(perf.mc_dst[q]) : "Off"); b[23] = 0; }
            else if (k == 1u) { int32_t a = perf.mc_amt[q]; p = a ? fmt_s(b, a * 100 / 64) : fmt_u(b, 0, 0); str_cat(p, "%"); fr = (uint32_t)(a + 64) * 256u / 127u; }
            else if (k == 2u) { p = str_cat(b, "M"); *p++ = (char)('1' + cur_m); *p = 0; fr = cur_m * 256u / 3u; }
            else { item_text(id, b); fr = item_frac(id); }
            ds_pie_cell(6 + col * 117, 146 + row * 47, 111, 41, KN[k], ML[k], b, fr, 0);
        }
    }
}

/* ---------------------------------------------------------------- the EQ (FX held): Daylight Studio curve + 4 bands */
static void draw_eq(void)
{
    static const uint16_t BWO[8] = {320, 230, 174, 139, 101, 72, 48, 29};
    static const char *const KN[4] = {"K1", "K2", "K3", "K4"};
    static const char *const KL[4] = {"Freq", "Gain", "Q", "Shape"};
    static const uint8_t ID[4] = {G_EQ_F, G_EQ_G, G_EQ_Q, G_EQ_T};
    const int32_t gx = 6, gy = 48, gw = 228, gh = 92, mid = gy + gh / 2;
    const uint32_t c = eq_cur & 3u, f = perf.eq_f[c] % 48u, t = perf.eq_t[c] % NEQT;
    uint32_t k;
    int32_t x, py = 0, fx = gx + (int32_t)(f * (uint32_t)(gw - 1) / 47u);
    char b[24];
    ds_topbar("FX", T_FX, 5, 3);
    if (g_vis(27, 17)) {                        /* 4-band underline tabs */
        g_rect(6, 27, 228, 17, K_PANEL);
        for (k = 0; k < 4u; k++) {
            int32_t x0 = 6 + (int32_t)k * 57, on = k == c;
            char tab[12], *p = tab;
            *p++ = (char)('1' + k); *p++ = ' '; str_cat(p, L_EQS[perf.eq_t[k] % NEQT]);
            if (on) { g_rect(x0, 27, 57, 17, K_SURF2); g_rect(x0 + 8, 42, 41, 2, K_LIME); }
            g_text_c(T_XS, x0 + 28, 32, tab, on ? K_WHITE : K_GREY);
        }
    }
    if (g_vis(gy, gh)) {
        static const uint16_t GRID[3] = {100, 1000, 10000};
        static const char *const GL[3] = {"100", "1k", "10k"};
        g_rect(gx, gy, gw, gh, K_PANEL);
        if (t) {                                /* Q band shading */
            int32_t half = (int32_t)BWO[perf.eq_q[c] & 7u] * (gw - 1) / 981 / 2;
            int32_t l = clampi(fx - half, gx, gx + gw - 1), r = clampi(fx + half, gx, gx + gw - 1);
            g_rect(l, gy, r - l + 1, gh, K_WAVEFILL);
        }
        for (k = 0; k < 3u; k++) {
            int32_t lx = gx + (int32_t)((uint32_t)(ilog2q8(GRID[k]) - ilog2q8(20)) * (uint32_t)(gw - 1) / (uint32_t)(ilog2q8(18000) - ilog2q8(20)));
            g_rect(lx, gy, 1, gh, K_LINE);
            g_text(T_XS, lx + 3, gy + gh - 11, GL[k], K_GREY);
        }
        g_rect(gx, mid, gw, 1, K_LINE);
        g_text(T_XS, gx + 4, gy + 4, "+12", K_GREY);
        g_text(T_XS, gx + 4, gy + gh - 11, "-12", K_GREY);
        for (x = 0; x < gw; x++) {
            uint32_t fi = (uint32_t)x * 111u * 256u / (uint32_t)(gw - 1), i0 = fi >> 8, i1 = i0 < 111u ? i0 + 1u : 111u;
            int32_t db = eq_curve[i0] + (((eq_curve[i1] - eq_curve[i0]) * (int32_t)(fi & 255u)) >> 8);
            int32_t y = clampi(mid - db * (gh / 2 - 6) / (16 * 14), gy + 2, gy + gh - 3);
            if (x) { g_line(gx + x - 1, py, gx + x, y, K_WAVE); g_line(gx + x - 1, py + 1, gx + x, y + 1, K_WAVE); }
            py = y;
        }
        for (k = 0; k < 4u; k++) {
            uint32_t fk = perf.eq_f[k] % 48u, ci = fk * 111u / 47u;
            int32_t bx = gx + (int32_t)(fk * (uint32_t)(gw - 1) / 47u);
            int32_t by = clampi(mid - eq_curve[ci] * (gh / 2 - 6) / (16 * 14), gy + 6, gy + gh - 7);
            if (k == c) mx_dot(bx, by, 4, K_LIME);
            else g_rect(bx - 2, by - 2, 4, 4, perf.eq_t[k] ? K_GREY : K_LINE);
        }
        {
            uint32_t sv = eq_cur;
            char lbl[24], *p;
            eq_cur = (uint8_t)c;
            item_text(G_EQ_F, lbl); p = lbl + str_len(lbl);
            if (t == EQ_LOSH || t == EQ_BELL || t == EQ_HISH) { p = str_cat(p, " \xB7 "); item_text(G_EQ_G, p); }
            g_text(T_XS, 40, gy + 4, lbl, K_LIME);
            eq_cur = (uint8_t)sv;
        }
    }
    for (k = 0; k < 4u; k++) {
        uint32_t sv = eq_cur, fr;
        int32_t col = (int32_t)(k & 1u), row = (int32_t)(k >> 1);
        eq_cur = (uint8_t)c;
        item_text(ID[k], b);
        fr = k == 0u ? f * 256u / 47u : k == 1u ? (uint32_t)(perf.eq_g[c] + 12) * 256u / 24u :
             k == 2u ? (uint32_t)(perf.eq_q[c] & 7u) * 256u / 7u : t * 256u / (NEQT - 1u);
        ds_pie_cell(6 + col * 117, 146 + row * 47, 111, 41, KN[k], KL[k], b, fr, k == 0u);
        eq_cur = (uint8_t)sv;
    }
}

/* the start's question: CLASSIC or SHIFT, what each is */
static void draw_ask(void)
{
    static const char *const TX[2][4] = {
        {"CLASSIC", "PAGES OF LISTS, LIKE A SYNTH", "SELECT: SCROLL  ALGO: TABS", "K1-K4: THE 4 ROWS MARKED"},
        {"SHIFT", "12 SETTINGS A PAGE, 3 COLUMNS", "KNOBS: LEFT  HOLD OCT-: MIDDLE", "HOLD OCT+: RIGHT  TAP: OCTAVE"}};
    uint32_t k;
    if (rst_bad) { char t[40]; str_cat(str_cat(t, "LAST STOP: "), rst_why); g_text_c(T_XS, 120, 22, t, K_ORANGE); }
    else g_text_c(T_XS, 120, 22, "HOW DO YOU WANT TO PLAY?", K_GREY);
    for (k = 0; k < 2u; k++) {
        int32_t y = 36 + (int32_t)k * 84;
        int on = k == ask_sel;
        if (!g_vis(y, 78)) continue;
        g_box(8, y, 224, 78, on ? K_LIMED : K_PANEL, on ? K_LIME : K_LINE);
        g_text(T_B, 16, y + 6, TX[k][0], on ? K_LIME : K_WHITE);
        g_text_r(T_XS, 224, y + 10, k ? "OCT+" : "OCT-", on ? K_LIME : K_GREY);
        g_text(T_XS, 16, y + 30, TX[k][1], K_WHITE);
        g_text(T_XS, 16, y + 44, TX[k][2], K_GREY);
        g_text(T_XS, 16, y + 58, TX[k][3], K_GREY);
    }
    g_text_c(T_XS, 120, 210, "OCT- / OCT+ CHOOSE  \xB7  SEL: OK", K_WHITE);
    g_text_c(T_XS, 120, 225, "LATER: SYSTEM > UI MODE", K_GREY);
}



static void draw_logo_pic(void)             /* the start-screen picture (216 x 216, 16 greys), the current band */
{
    uint16_t lut[16];
    int32_t y, x, y1 = g_y0 + (int32_t)BAND_H, rev = 999;
    uint32_t a = fm1_ms - splash_t0, an = a < 1400u, tint = 0, br = 256;
    if (an) {                                   /* (1.1.03) the start: a lime line sweeps down and reveals the logo, green fading to white */
        rev = (int32_t)(a * 250u / 900u) - 6;
        tint = a < 900u ? 256u : (1400u - a) * 256u / 500u;
        br = a < 900u ? 120u + a * 136u / 900u : 256u;
    }
    for (x = 0; x < 16; x++) lut[x] = g_mix(0x0000u, g_mix(0xFFFFu, RGB(166, 255, 40), tint), (uint32_t)x * 17u * br >> 8);
    g_rect(0, g_y0, 240, (int32_t)BAND_H, 0x0000u);                   /* (black, whatever the palette) */
    for (y = g_y0; y < y1 && y < (int32_t)KS_LOGO_N; y++) {
        if (y > rev) break;
        if (an && y > rev - 3) { g_rect(0, y, 240, 1, RGB(166, 255, 40)); continue; }   /* (the scan line) */
        const uint8_t *row = KS_LOGO + KS_LOGO_ROW[y];   /* (the black packed: 0x00 then how many black bytes) */
        uint16_t *d = &g_buf[(uint32_t)(y - g_y0) * 240u + 12u];
        for (x = 0; x < (int32_t)KS_LOGO_N / 2;) {
            uint32_t v = *row++, n = 1;
            if (!v) n = *row++;
            for (; n && x < (int32_t)KS_LOGO_N / 2; n--, x++) { d[2 * x] = lut[v >> 4]; d[2 * x + 1] = lut[v & 15u]; }
        }
    }
}
/* SAVE: the keyboard the keys are, as on the FM-1: the 16 white keys (L .. Z, a space) with their letters at the foot, the
 * 11 black ones (A .. K) with theirs on top; theme-aware K_KEYW / K_KEYB / K_KEYBI */
static void draw_save_kbd(void)
{
    static const char BL[11] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K'}, WH[16] = {'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', '_'};
    const int32_t kx = 6, ky = 176, kw = 14, kh = 58;
    int32_t i;
    char t[2] = {0, 0};
    if (!g_vis(ky, kh)) return;
    for (i = 0; i < 16; i++) {                  /* the white keys */
        int on = kb_down >> PK_WHITE[i] & 1u;
        g_rect(kx + i * kw, ky, kw - 1, kh, K_LINE);
        g_rect(kx + i * kw + 1, ky + 1, kw - 3, kh - 2, on ? K_LIME : K_KEYW);
        t[0] = WH[i];
        g_text_c(T_XS, kx + i * kw + kw / 2, ky + kh - 12, t, on ? K_INK : K_WHITE);
    }
    for (i = 0; i < 11; i++) {                  /* the black ones, between the white keys before and after them */
        int32_t b = PK_BLACK[i], w = 0, bx;
        int on = kb_down >> b & 1u;
        while (w < 16 && PK_WHITE[w] != b - 1) w++;
        bx = kx + (w + 1) * kw - 6;
        g_rect(bx, ky, 11, 32, on ? K_LIME : K_KEYB);
        t[0] = BL[i];
        g_text_c(T_XS, bx + 5, ky + 12, t, on ? K_INK : K_KEYBI);
    }
}
/* ---- VISUAL (1.2.15b): HOME's third screen: an abstract shape the sound bends. Three rings drawn from the output: the
 * outer one follows the wave, the middle one the same a beat later, the inner one turns the other way; the whole swells
 * with the level and breathes on the beat. Worked out once a frame (the first band), drawn in every band. */
#define VS_N 48
static int16_t vs_x[3][VS_N + 1], vs_y[3][VS_N + 1];
static int32_t vs_lvl, vs_r[VS_N];
static void vis_frame(void)
{
    int32_t pk = 0, i, j, s0 = 0, beat;
    uint32_t sw = scope_w - 256u, rot = fm1_ms * 120000u;
    int64_t ss = 0;
    for (i = 0; i < 256; i++) { int32_t v = scope[(sw + (uint32_t)i) & 511u]; ss += (int64_t)v * v; if (v > pk) pk = v; if (-v > pk) pk = -v; }
    s0 = (int32_t)isqrt32((uint32_t)(ss / 256));
    vs_lvl += (s0 - vs_lvl) / 3;
    beat = sq_play ? (int32_t)(32767u - ((ks_beats & 0xFFFFFFu) >> 9)) : 0;   /* (1 at each beat, falling) */
    for (i = 0; i < VS_N; i++) {                /* each point: the wave there, smoothed in time */
        int32_t v = scope[(sw + (uint32_t)(i * 5)) & 511u] + scope[(sw + (uint32_t)(i * 5 + 2)) & 511u];
        vs_r[i] += (v / 2 - vs_r[i]) / 2;
    }
    for (j = 0; j < 3; j++) {
        int32_t base = (j == 0 ? 58 : j == 1 ? 40 : 24) + (vs_lvl >> (j == 2 ? 10 : 9)) + (beat >> (12 + j));
        uint32_t ph = j == 2 ? (uint32_t)(-(int32_t)rot) * 2u : rot + (uint32_t)j * 0x2AAAAAAAu;
        for (i = 0; i <= VS_N; i++) {
            int32_t k = i % VS_N, d = vs_r[(k + j * 7) % VS_N] >> (j == 0 ? 8 : 9), r = base + d;
            uint32_t a = ph + (uint32_t)k * (0xFFFFFFFFu / VS_N);
            if (r < 4) r = 4;
            vs_x[j][i] = (int16_t)(120 + ((r * sin32(a + 0x40000000u)) >> 15));
            vs_y[j][i] = (int16_t)(122 + ((r * sin32(a)) >> 15));
        }
    }
}
/* ================================================================ DAYLIGHT STUDIO DESIGN SYSTEM
 * Unified across all 6 Studio color themes (Daylight, Midnight, Braun Amber, Matcha Paper, Acid Lab, Crimson Tape):
 *  - Scoped Top Bar (y=0..23): Active button group left | Spelled-out auto-scrolling sub-page tabs w/ 2px underline & edge fades | Lightning + 2-digit battery right
 *  - Strict 3-Slot Subtitle Strip (y=25..42): Entity title left | Live status middle | Page indicator (1/N) right
 *  - Option A Paged 2x2 Tactile Pie Deck (y=146..234, 111x41px cards, r=11px pie sectors, 2px left accent bar)
 *  - Unified 3-Tier Modals & Overlays: Tier 1 Top Status Strip | Tier 2 Bottom Docked Toast | Tier 3 Centered Modal Sheet */

static void ds_batt(void)
{
    uint32_t v = batt_pct > 99u ? 99u : batt_pct;
    uint16_t ic = v <= 20u ? K_WARN : K_LIME;
    char s[4];
    if (!g_vis(0, 24)) return;
    /* Crisp pixel lightning bolt at x=210..216, y=6..17 */
    g_rect(213, 6, 2, 2, ic);
    g_rect(212, 8, 2, 2, ic);
    g_rect(211, 10, 5, 2, ic);
    g_rect(213, 12, 2, 2, ic);
    g_rect(212, 14, 2, 2, ic);
    g_rect(211, 16, 2, 2, ic);
    s[0] = (char)('0' + v / 10u);
    s[1] = (char)('0' + v % 10u);
    s[2] = 0;
    g_text_r(T_XS, 234, 8, s, K_WHITE);
}

static void ds_topbar(const char *grp, const char *const *tabs, int32_t ntabs, int32_t active)
{
    int32_t widths[8], xs[8], i, total = 0, scroll = 0;
    const int32_t vx0 = 42, vx1 = 205, vw = vx1 - vx0, gap = 12;
    if (!g_vis(0, 24)) return;
    g_rect(0, 0, 240, 23, K_BG);
    g_rect(0, 23, 240, 1, K_LINE);
    g_text(T_XS, 7, 8, grp, K_LIME);
    if (ntabs > 8) ntabs = 8;
    for (i = 0; i < ntabs; i++) {
        widths[i] = g_text_w(T_XS, tabs[i]);
        xs[i] = total;
        total += widths[i] + gap;
    }
    if (total > 0) total -= gap;
    if (active >= 0 && active < ntabs && total > vw) {
        int32_t center = xs[active] + widths[active] / 2;
        scroll = center - vw / 2;
        if (scroll < 0) scroll = 0;
        if (scroll > total - vw) scroll = total - vw;
    }
    g_clip(vx0, 0, vx1, 24);
    for (i = 0; i < ntabs; i++) {
        int32_t tx = vx0 + xs[i] - scroll;
        g_text(T_XS, tx, 8, tabs[i], i == active ? K_WHITE : K_GREY);
        if (i == active) g_rect(tx, 21, widths[i], 2, K_LIME);
    }
    if (scroll > 2) g_fade_x(vx0, 0, 18, 23, K_BG, 0);
    if (total - scroll > vw + 2) g_fade_x(vx1 - 18, 0, 18, 23, K_BG, 1);
    g_clip(0, 0, 240, 240);
    ds_batt();
}

static void ds_page_topbar(uint32_t vi)
{
    static const char *const T_EDIT[] = {"Bass", "Oscillator A", "Oscillator B", "Sub & Noise", "Sampler"};
    static const char *const T_ENV[]  = {"Amplitude Envelope", "Modulation Envelope"};
    static const char *const T_LFO[]  = {"Low Freq Osc 1", "Low Freq Osc 2", "Global LFO 3", "Step Effects", "Modulation Matrix"};
    static const char *const T_SAVE[] = {"Preset Bank A", "Preset Bank B", "Save Patch"};
    static const char *const T_ARP[]  = {"Arpeggiator"};
    static const char *const T_GLO[]  = {"Device Setup", "Advanced", "MIDI"};
    if (page == PG_PLAY) ds_topbar("HOME", T_HOME, 2, 0);
    else if (page == PG_BASS) ds_topbar("EDIT", T_EDIT, 5, (int32_t)(vi - PAGE_V0[PG_BASS]));
    else if (page == PG_ENV) ds_topbar("ENV", T_ENV, 2, (int32_t)(vi - PAGE_V0[PG_ENV]));
    else if (page == PG_FILT) {
        if (vi == PAGE_V0[PG_FILT]) ds_topbar("SEL", T_SEL, 6, 0);
        else if (vi == V_SEQ) ds_topbar("SEQ", T_SEQ, 4, 0);
        else if (vi == V_DRUM) ds_topbar("SEQ", T_SEQ, 4, 2);
        else ds_topbar("SEQ", T_SEQ, 4, 3);
    } else if (page == PG_LFO) ds_topbar("LFO", T_LFO, 5, (int32_t)(vi - PAGE_V0[PG_LFO]));
    else if (page == PG_FX) ds_topbar("FX", T_FX, 5, (int32_t)(vi - PAGE_V0[PG_FX]));
    else if (vi == V_ARP) ds_topbar("ARP", T_ARP, 1, 0);   /* (its own button, its own page) */
    else if (page == PG_PRE) ds_topbar("SAVE", T_SAVE, 3, (int32_t)(vi - PAGE_V0[PG_PRE]));
    else ds_topbar("GLO", T_GLO, 3, (int32_t)(vi - PAGE_V0[PG_SYS]));
}

/* the subtitle's text too long for its room: it waits, slides to its end, waits, starts again (from the start on another
 * page or title; a value that changes in the status does not restart it). Worked out once a frame, in the first band. */
static int32_t ds_slide(const char *title, int32_t over)
{
    static uint32_t key, t0;
    static int32_t off;
    if (g_y0 == 0) {
        uint32_t k = vidx() | (uint32_t)win << 8, t;
        for (; *title; title++) k = (k ^ (uint8_t)*title) * 16777619u;
        if (k != key) { key = k; t0 = fm1_ms; }
        t = over > 0 ? (fm1_ms - t0) % (2700u + (uint32_t)over * 33u) : 0u;   /* (1.5 s, 30 pixels a second, 1.2 s) */
        off = t < 1500u ? 0 : (int32_t)((t - 1500u) / 33u);
        if (off > over) off = over;
    }
    return over > 0 ? off : 0;
}
static void ds_subtitle(const char *title, const char *status, const char *pg_str)
{
    int32_t tw = g_text_w(T_M, title), sw = status && status[0] ? g_text_w(T_XS, status) : 0, max_x = 233, x0 = 7, over, off;
    if (!g_vis(25, 18)) return;
    if (pg_str && pg_str[0]) {
        g_text_r(T_XS, 233, 30, pg_str, K_LIME);
        max_x = 229 - g_text_w(T_XS, pg_str);
    }
    if (sw && 7 + tw + 8 + sw > max_x && max_x - (7 + tw + 8) >= 60) {   /* the title stays, the status slides beside it */
        g_text(T_M, 7, 29, title, K_WHITE);
        x0 = 7 + tw + 8;
        over = x0 + sw - max_x;
    } else over = 7 + tw + (sw ? 8 + sw : 0) - max_x;   /* (a long title: both slide) */
    off = ds_slide(title, over);
    g_clip(x0, 25, max_x, 43);
    if (x0 == 7) g_text(T_M, 7 - off, 29, title, K_WHITE);
    if (sw) g_text(T_XS, 7 + tw + 8 - off, 30, status, K_GREY);
    if (off > 0) g_fade_x(x0, 25, 10, 18, K_BG, 0);
    if (over > off) g_fade_x(max_x - 10, 25, 10, 18, K_BG, 1);
    g_clip(0, 0, 240, 240);
}

static void ds_pie_cell(int32_t x, int32_t y, int32_t w, int32_t h, const char *knum, const char *label, const char *val, uint32_t frac, int active)
{
    int32_t lx = x + 7, pie_x = x + w - 15, max_tx = pie_x - 13;
    const ks_font_t *vf;
    if (!g_vis(y, h)) return;
    g_rect(x, y, w, h, active ? K_SURF2 : K_PANEL);
    if (active) g_rect(x, y, 2, h, K_LIME);
    g_clip(x + 3, y, max_tx, y + h);
    if (knum && knum[0]) {
        g_text(T_XS, lx, y + 6, knum, active ? K_LIME : K_GREY);
        lx += g_text_w(T_XS, knum) + 4;
    }
    g_text(T_XS, lx, y + 6, label, K_GREY);
    vf = g_fit(T_B, val, max_tx - (x + 7));
    g_text(vf, x + 7, y + h - vf->h - 6, val, K_WHITE);
    g_clip(0, 0, 240, 240);
    g_pie(pie_x, y + h / 2, 11, frac, K_TRACK, K_LIME);
}

static void ds_pie_deck(const view_t *v, uint32_t vi, int32_t y0, int32_t h, uint32_t start)
{
    static const char *const KN[4] = {"K1", "K2", "K3", "K4"};
    const int32_t cw = 111, ch = (h - 6) / 2;
    uint32_t i, c = cursor[vi];
    for (i = 0; i < 4u; i++) {
        uint32_t idx = start + i;
        int32_t col = (int32_t)(i & 1u), row = (int32_t)(i >> 1);
        int32_t x = 6 + col * (cw + 6), y = y0 + row * (ch + 6);
        char val[32];
        if (dk_hold && vi == V_DRUM) {          /* (a step held: its own values, SELECT the other two) */
            uint32_t w = i + dk_lpg * 4u;
            int32_t lv;
            if (w >= NPKD) continue;
            lv = dk_lock_get(dk_hold - 1u, w);
            dk_lock_text(w, lv, val);
            ds_pie_cell(x, y, cw, ch, KN[i], PLD_NAME[w], val, (uint32_t)(lv - DLK_LO[w]) * 256u / (uint32_t)(DLK_HI[w] - DLK_LO[w]), 0);
            continue;
        }
        if (idx >= v->n) continue;
        item_text(v->it[idx], val);
        ds_pie_cell(x, y, cw, ch, idx / 4u == c / 4u ? KN[i] : "", row_sname(v, v->it[idx]), val, item_frac(v->it[idx]), idx == c);
    }
}

static void ds_top_banner(const char *txt, uint16_t bg_c)
{
    if (!g_vis(0, 24)) return;
    g_rect(0, 0, 240, 24, bg_c);
    g_text_c(g_fit(T_XS, txt, 230), 120, 8, txt, K_INK);
}

static void ds_bottom_toast(const char *kicker, uint16_t acc_c)
{
    if (!g_vis(146, 88)) return;
    g_rect(6, 146, 228, 88, K_SURF2);
    g_rect(6, 146, 228, 1, K_LINE);
    g_rect(6, 233, 228, 1, K_LINE);
    g_rect(233, 146, 1, 88, K_LINE);
    g_rect(6, 146, 2, 88, acc_c);
    g_text(T_XS, 16, 155, kicker, acc_c);
}

static void ds_modal_sheet(int32_t y, int32_t h, const char *title, const char *meta, const char *footer, uint16_t acc_c)
{
    if (g_vis(24, 216)) g_dim_rect(0, 24, 240, 216, K_BG, 190u);
    if (!g_vis(y, h + 4)) return;
    /* Subtle elevation shadow */
    g_dim_rect(15, y + 3, 216, h, K_DARK ? 0x0000u : K_WHITE, K_DARK ? 115u : 32u);
    /* Card body + 1px border */
    g_rect(12, y, 216, h, K_BG);
    g_rect(12, y, 216, 1, K_LINE);
    g_rect(12, y + h - 1, 216, 1, K_LINE);
    g_rect(12, y, 1, h, K_LINE);
    g_rect(227, y, 1, h, K_LINE);
    /* 24px Header strip + 2px left accent bar */
    g_rect(13, y + 1, 214, 23, K_PANEL);
    g_rect(12, y, 2, 24, acc_c);
    g_rect(13, y + 24, 214, 1, K_LINE);
    g_text(T_XS, 21, y + 9, title, acc_c);
    if (meta && meta[0]) g_text_r(T_XS, 220, y + 9, meta, K_GREY);
    /* 20px Footer bar */
    if (footer && footer[0]) {
        g_rect(13, y + h - 20, 214, 19, K_PANEL);
        g_rect(13, y + h - 21, 214, 1, K_LINE);
        g_text_c(g_fit(T_XS, footer, 208), 120, y + h - 14, footer, K_GREY);
    }
}

static void ds_presets_view(uint32_t bank)
{
    uint32_t c = pre_cur[bank], n = bank ? NUSER : NFACTORY, top, i, m = 0, ci = 0, k;
    uint8_t lst[NFACTORY > NUSER ? NFACTORY : NUSER];
    char p1[16], p3[8], *q;
    for (k = 0; k < n; k++) if (pre_match(bank, k)) { if (k == c) ci = m; lst[m++] = (uint8_t)k; }
    /* Dedicated Category row */
    if (g_vis(44, 18)) {
        char ct[28];
        g_rect(6, 44, 228, 18, K_PANEL);
        str_cat(str_cat(ct, "Category \xB7 "), L_TAG[pre_tag]);
        g_text(T_XS, 13, 49, ct, K_WHITE);
        g_text_r(T_XS, 226, 49, "K4: Category", K_GREY);
    }
    /* 3 rich 2-line patch rows at y=65..140 */
    if (!m) {
        if (g_vis(78, 24)) g_text_c(T_S, 120, 86, "No sound in category", K_GREY);
    } else {
        uint32_t vis = m < 3u ? m : 3u;
        top = ci >= 1u ? ci - 1u : 0u;
        if (top + vis > m) top = m - vis;
        for (i = 0; i < vis; i++) {
            int32_t y = 65 + (int32_t)i * 26;
            char idb[8];
            const char *nm;
            k = lst[top + i];
            if (!g_vis(y, 23)) continue;
            nm = bank ? (up_valid(k) ? ustore[k].name : "- EMPTY -") : FACTORY[k].name;
            g_rect(6, y, 228, 23, k == c ? K_SURF2 : K_PANEL);
            if (k == c) g_rect(6, y, 2, 23, K_LIME);
            q = fmt_u(idb, k + 1u, 2);
            if (fav_is(bank, k)) *q++ = '*';
            *q = 0;
            g_text(T_XS, 13, y + 8, idb, k == c ? K_LIME : K_GREY);
            g_clip(32, y, 160, y + 23);
            g_text(T_S, 32, y + 7, nm, K_WHITE);
            g_clip(0, 0, 240, 240);
            if (!bank || up_valid(k)) {
                int8_t pp[NP_MAX];
                char nb[14], e[32];
                if (bank) user_get(k, pp); else preset_factory(k, pp, nb);
                eng_str(e, pp);
                g_text_r(T_XS, 226, y + 3, L_STYLE[clampi(pp[P_STYLE], 0, NSTYLE - 1)], K_LIME);
                g_text_r(T_XS, 226, y + 13, e, K_GREY);
            }
        }
    }
    /* K1-K4 Preset Deck */
    q = fmt_u(p1, c + 1u, 2); *q++ = '/'; fmt_u(q, n, 0);
    q = p3; *q++ = bank ? 'B' : 'A'; fmt_u(q, c + 1u, 2);
    ds_pie_cell(6,   146, 111, 41, "K1", "Scroll", p1, n > 1u ? c * 256u / (n - 1u) : 0u, 1);
    ds_pie_cell(123, 146, 111, 41, "K2", "Favs",   set.browse ? "On" : "Off", set.browse ? 256u : 0u, 0);
    ds_pie_cell(6,   193, 111, 41, "K3", "Load",   p3, n > 1u ? c * 256u / (n - 1u) : 0u, 0);
    ds_pie_cell(123, 193, 111, 41, "K4", "Cat",    L_TAG[pre_tag], (uint32_t)pre_tag * 256u / (NTAG ? NTAG : 1u), 0);
}

static void ds_save_view(uint32_t vi)
{
    static const char *const KN[5] = {"K1", "K2", "K3", "K4", "K1"};
    const char *lab[5] = {up_valid(save_slot) ? "Slot (SEL load)" : "Slot", "Place", "Letter", "Style", "New"};
    char v1[24], v2[8], v3[4], *q;
    const char *val[5];
    int32_t i, cx = 7;
    /* Active character underline under subtitle title */
    for (i = 0; i < (int32_t)save_pos; i++) { char ch[2] = {pname[i], 0}; cx += g_text_w(T_M, ch); }
    if (g_vis(41, 2)) { char ch[2] = {pname[save_pos] ? pname[save_pos] : ' ', 0}; g_rect(cx, 41, g_text_w(T_M, ch), 2, K_LIME); }
    q = str_cat(v1, "B"); q = fmt_u(q, save_slot + 1u, 2); q = str_cat(q, " \xB7 ");
    str_cat(q, up_valid(save_slot) ? ustore[save_slot].name : "Empty");
    q = fmt_u(v2, save_pos + 1u, 0); str_cat(q, " / 13");
    v3[0] = pname[save_pos] && pname[save_pos] != ' ' ? pname[save_pos] : '_'; v3[1] = 0;
    val[0] = v1; val[1] = v2; val[2] = v3;
    val[3] = L_STYLE[clampi(patch[P_STYLE], 0, NSTYLE - 1)];
    val[4] = new_arm == 1u ? "< Preset: again" : new_arm == 2u ? "Song: again >" : "<Preset Song>";
    for (i = 0; i < 5; i++) {
        int32_t y = 50 + i * 24;
        int act = (uint32_t)i == cursor[vi] % 5u;
        if (!g_vis(y, 21)) continue;
        g_rect(6, y, 228, 21, act ? K_SURF2 : K_PANEL);
        if (act) g_rect(6, y, 2, 21, K_LIME);
        g_text(T_S, 13, y + 6, lab[i], K_WHITE);
        if ((uint32_t)i / 4u == cursor[vi] % 5u / 4u) g_text(T_XS, 102, y + 7, KN[i], K_LIME);
        g_text_r(T_S, 226, y + 6, val[i], act ? K_LIME : K_WHITE);
    }
}

static void ds_matrix_slots(uint32_t vi)
{
    uint32_t i, c = cursor[vi], cur_slot = c < 4u ? c : (c - 4u) / 2u;   /* (the rows: 4 amounts, then a SRC, DST pair a slot) */
    for (i = 0; i < 4u; i++) {
        int32_t y = 44 + (int32_t)i * 23;
        char num[2] = {(char)('1' + i), 0}, rt[40], amt[12], *p;
        int act = i == cur_slot;
        if (!g_vis(y, 20)) continue;
        g_rect(6, y, 228, 20, act ? K_SURF2 : K_PANEL);
        if (act) g_rect(6, y, 2, 20, K_LIME);
        g_text(T_XS, 12, y + 6, num, K_GREY);
        p = str_cat(rt, L_SRC[clampi(patch[M1_SRC + i * 3u], 0, NSRC - 1)]);
        p = str_cat(p, " > ");
        str_cat(p, patch[M1_DST + i * 3u] ? dst_name((uint32_t)patch[M1_DST + i * 3u]) : "Off");
        g_clip(24, y, 182, y + 20);
        g_text(T_S, 25, y + 5, rt, K_WHITE);
        g_clip(0, 0, 240, 240);
        item_text(M1_AMT + i * 3u, amt);
        g_text_r(T_S, 226, y + 5, amt, act ? K_LIME : K_GREY);
    }
}

static void ds_view(const view_t *v, uint32_t vi)
{
    char tbuf[48], sub[96], pg[12] = "";
    const char *title = view_title(vi, tbuf, sub);
    uint32_t vz = VZ_OF[vi], c = cursor[vi];
    ds_page_topbar(vi);

    if (v->lay == LY_PRESET) {
        ds_subtitle(vi == PAGE_V0[PG_PRE] ? "Bank A" : "Bank B", sub, "");
        ds_presets_view(vi - PAGE_V0[PG_PRE]);
        return;
    }
    if (v->lay == LY_SAVE) {
        ds_subtitle(pname, "Hold SAVE to write", "");
        ds_save_view(vi);
        return;
    }
    if (vi == V_MATRIX) {                            /* MOD MATRIX: 4 routing rows + paged 2x2 pie deck */
        uint32_t npg = (v->n + 3u) / 4u, cur_pg = c / 4u;
        if (npg > 1u) { char *p = fmt_u(pg, cur_pg + 1u, 0); *p++ = '/'; fmt_u(p, npg, 0); }
        ds_subtitle("Routing", "4 slots \xB7 Src > Dst", pg);
        ds_matrix_slots(vi);
        ds_pie_deck(v, vi, 146, 88, cur_pg * 4u);
        return;
    }
    if (vz != VZ_NONE) {                        /* Hero visual (y=44..140) + Option A paged 2x2 pie deck (y=146..234) */
        uint32_t npg = (v->n + 3u) / 4u, cur_pg = c / 4u;
        if (npg > 1u) { char *p = fmt_u(pg, cur_pg + 1u, 0); *p++ = '/'; fmt_u(p, npg, 0); }
        ds_subtitle(title, sub, pg);
        if (g_vis(44, 96)) {
            g_rect(6, 44, 228, 96, K_PANEL);
            draw_visual(vz, 6, 44, 228, 96, 0);
        }
        ds_pie_deck(v, vi, 146, 88, cur_pg * 4u);
    } else {                                    /* List-only page: 2x4 (8 pie blocks per page) */
        uint32_t npg = (v->n + 7u) / 8u, cur_pg = c / 8u;
        if (npg > 1u) { char *p = fmt_u(pg, cur_pg + 1u, 0); *p++ = '/'; fmt_u(p, npg, 0); }
        ds_subtitle(title, sub, pg);
        ds_pie_deck(v, vi, 46, 88, cur_pg * 8u);
        if (cur_pg * 8u + 4u < v->n) ds_pie_deck(v, vi, 140, 88, cur_pg * 8u + 4u);   /* (K1-K4 marked on the four with the cursor) */
    }
}

static void draw_visual_scr(void)
{
    int32_t i, j, r;
    if (g_y0 == 0) vis_frame();
    ds_topbar("HOME", T_HOME, 2, 1);
    ds_subtitle(pname, L_STYLE[clampi(patch[P_STYLE], 0, NSTYLE - 1)], "");
    if (g_vis(44, 168)) g_rect(6, 44, 228, 168, K_PANEL);
    g_clip(6, 44, 234, 212);
    for (r = 66; r > 0; r -= 22)
        for (i = 0; i < 64; i++) { uint32_t a = (uint32_t)i * (0xFFFFFFFFu / 64u); g_pxa(120 + ((r * sin32(a + 0x40000000u)) >> 15), 128 + ((r * sin32(a)) >> 15), K_LINE, 160); }
    for (i = 0; i < VS_N; i += 2) g_line(vs_x[2][i], vs_y[2][i] + 6, vs_x[0][i], vs_y[0][i] + 6, K_LINE);
    for (j = 2; j >= 0; j--) {
        uint16_t c = j == 0 ? K_LIME : j == 1 ? K_WHITE : K_GREY;
        for (i = 0; i < VS_N; i++) {
            g_line(vs_x[j][i], vs_y[j][i] + 6, vs_x[j][i + 1], vs_y[j][i + 1] + 6, c);
            g_line(vs_x[j][i] + 1, vs_y[j][i] + 6, vs_x[j][i + 1] + 1, vs_y[j][i + 1] + 6, c);
        }
    }
    g_clip(0, 0, 240, 240);
    if (g_vis(216, 18)) {
        g_rect(6, 216, 228, 18, K_SURF2);
        g_text_c(T_XS, 120, 221, "K1-K4 as on HOME \xB7 HOME: Back", K_GREY);
    }
}

static void draw_all(void)
{
    const view_t *v = view();
    uint32_t vi = vidx();
    g_rect(0, g_y0, 240, (int32_t)BAND_H, K_BG);
    if (ask_on && !splash_until) { draw_ask(); return; }
    if (win == 3u) draw_eq();
    else if (win == 8u || win == 9u) draw_roll();
    else if (win == 10u) draw_visual_scr();
    else if (win) draw_win();
    else if (C3_ON) draw_c3();
    else ds_view(v, vi);
    if (VIEWS[vidx()].lay == LY_SAVE && !win && !ask_on && !C3_ON && !splash_until) draw_save_kbd();

    /* ---- TIER 3: DESTINATION / SOURCE PICKER (dpop_ms) ---- */
    if (dpop_ms && g_vis(24, 216)) {
        static const char *const GR[] = {"", "Filter", "Filter", "Pitch", "Osc A", "Osc A", "Osc B", "Osc B", "Osc A", "Osc B",
                                         "Mix", "Filter", "Amp", "Mix", "Mix", "Mod", "Osc A", "Osc B", "Osc A", "Osc B", "Mix",
                                         "Filter", "Mod", "Mod", "Mod", "Step", "Sat", "Sat", "Crush", "Crush", "Crush", "Chorus",
                                         "Chorus", "Chorus", "Delay", "Delay", "Delay", "Reverb", "Reverb", "Reverb", "Master",
                                         "Master", "Master", "Comp", "Phaser", "Phaser", "Phaser", "Morph", "Morph", "Morph"};
        uint8_t ls[ND];
        int src = dpop_id < NP && PD[dpop_id].list == L_SRC, mc = dpop_id == G_MC_DST;
        int32_t n = 0, at = 0, i, cur = mc ? perf.mc_dst[(mc_pos >> 1) & 15u] : item_get(dpop_id), top, vis = 9;
        char hd[28], pos[12], *p;
        if (src) for (i = 0; i < NSRC; i++) { if (i == cur) at = n; ls[n++] = (uint8_t)i; }
        else
            for (i = 0; i < ND; i++)
                if (mc || dst_on(DST_ORDER[i]) || DST_ORDER[i] == cur) { if (DST_ORDER[i] == cur) at = n; ls[n++] = DST_ORDER[i]; }
        if (mc) { p = str_cat(hd, "Macro "); *p++ = (char)('1' + ((mc_pos >> 3) & 3u)); *p = 0; str_cat(p, " \xB7 Target"); }
        else if (src) { p = str_cat(hd, "Matrix "); *p++ = (char)('1' + (dpop_id - M1_SRC) / 3); *p = 0; str_cat(p, " \xB7 Source"); }
        else {
            p = str_cat(hd, dpop_id == ME_DST ? "Mod Env" : dpop_id == ST_DST ? "Step FX" : dpop_id == L2_DST ? "LFO 2" :
                            dpop_id == L1_DST ? "LFO 1" : "Matrix");
            str_cat(p, " \xB7 Destination");
        }
        p = fmt_u(pos, (uint32_t)at + 1u, 0); *p++ = '/'; fmt_u(p, (uint32_t)n, 0);
        ds_modal_sheet(28, 204, hd, pos, "Turn: Choose \xB7 Any button: Close", K_LIME);
        if (vis > n) vis = n;
        top = at - vis / 2;
        if (top < 0) top = 0;
        if (top + vis > n) top = n - vis;
        for (i = 0; i < vis; i++) {
            int32_t k = top + i, y = 58 + i * 16;
            int act = k == at;
            if (!g_vis(y - 2, 16)) continue;
            if (act) { g_rect(16, y - 2, 202, 15, K_SURF2); g_rect(16, y - 2, 2, 15, K_LIME); }
            g_clip(22, y - 2, 168, y + 14);
            g_text(T_XS, 22, y + 1, src ? L_SRC[ls[k]] : ls[k] ? dst_name(ls[k]) : "Off", act ? K_LIME : K_WHITE);
            g_clip(0, 0, 240, 240);
            if (!src) g_text_r(T_XS, 214, y + 1, GR[ls[k] < sizeof GR / sizeof GR[0] ? ls[k] : 0], K_GREY);
        }
        if (n > vis && g_vis(58, 148)) {
            int32_t th = 148 * vis / n, ty;
            if (th < 18) th = 18;
            ty = 58 + (148 - th) * top / (n - vis);
            g_rect(221, 58, 3, 148, K_TRACK);
            g_rect(221, ty, 3, th, K_LIME);
        }
    }

    /* ---- TIER 3: UNSAVED PATCH PROMPT (pend_on) ---- */
    if (pend_on && g_vis(24, 216)) {
        char idb[20], e[32], nb[14], *p;
        int8_t pp[NP_MAX];
        const char *nm = pend_bank ? ustore[pend_k].name : FACTORY[pend_k].name;
        if (pend_bank) user_get(pend_k, pp); else preset_factory(pend_k, pp, nb);
        ds_modal_sheet(60, 126, "Discard Edits & Load?", "", "SEL: Load \xB7 PRESETS: Next \xB7 Any: Keep", K_ORANGE);
        if (g_vis(92, 62)) {
            g_rect(20, 92, 200, 62, K_PANEL);
            g_rect(20, 92, 2, 62, K_LIME);
            p = str_cat(idb, pend_bank ? "Incoming \xB7 B" : "Incoming \xB7 A");
            fmt_u(p, pend_k + 1u, 2);
            g_text(T_XS, 28, 99, idb, K_LIME);
            g_text_r(T_XS, 212, 99, L_STYLE[clampi(pp[P_STYLE], 0, NSTYLE - 1)], K_GREY);
            g_text(g_fit(T_B, nm, 184), 28, 113, nm, K_WHITE);
            eng_str(e, pp);
            g_text(T_XS, 28, 136, e, K_GREY);
        }
    }

    /* ---- TIER 3: FONT PICKER (G_FONT) & TIER 2: VALUE CHANGE TOAST (vpop_ms) ---- */
    if (vpop_ms && vpop_id == G_FONT) {
        if (!dpop_ms && !pend_on && !win && g_vis(24, 216)) {
            static const char *const FN[NFONT] = {"Sans   Aa 123", "OUTFIT  AA 123", "TEKTUR  AA 123"};
            int32_t cur = (int32_t)(set.font % NFONT), i;
            char pos[8];
            pos[0] = (char)('1' + cur); pos[1] = '/'; pos[2] = '3'; pos[3] = 0;
            ds_modal_sheet(56, 134, "Display Font", pos, "Turn: Choose \xB7 Any button: Close", K_LIME);
            for (i = 0; i < (int32_t)NFONT; i++) {
                int32_t y = 90 + i * 24;
                if (!g_vis(y - 3, 22)) continue;
                if (i == cur) { g_rect(18, y - 3, 204, 21, K_SURF2); g_rect(18, y - 3, 2, 21, K_LIME); }
                g_text_c(FAMS[i][1], 120, y + 3, FN[i], i == cur ? K_WHITE : K_GREY);
            }
        }
    } else if (vpop_ms && !dpop_ms && !pend_on && !win && g_vis(146, 88)) {
        char now[32], hdr[40], was[40];
        str_cat(str_cat(hdr, vpop_pre), item_name(vpop_id));
        item_text(vpop_id, now);
        ds_bottom_toast(hdr, K_LIME);
        g_text(g_fit(T_L, now, 152), 16, 174, now, K_WHITE);
        if (!str_eq(now, vpop_before)) {
            str_cat(str_cat(was, "Was "), vpop_before);
            g_text(T_XS, 16, 208, was, K_GREY);
        }
        g_pie(202, 190, 22, item_frac(vpop_id), K_TRACK, K_LIME);
    }

    /* ---- TIER 1: A/B COMPARE TOP STATUS STRIP (cmp_on) ---- */
    if (cmp_on) ds_top_banner("A/B \xB7 Saved sound \xB7 Release SEL", K_ORANGE);

    /* ---- TIER 2: BUTTON HOLD PROGRESS TOAST (hb) ---- */
    if (hb.b != 0xFF && (hb.b > BTN_OCT_UP || hb.next) && !hb.used && !hb.fired && fm1_ms - hb.at > 180u && g_vis(146, 88)) {
        uint32_t el = fm1_ms - hb.at, fr = hb.next ? (el >= hb.next ? 256u : el * 256u / hb.next) : 0u;
        ds_bottom_toast(hb.next ? "Holding button" : "Modifier held", hb.next ? K_LIME : K_MOD);
        g_text(g_fit(T_M, hold_label(hb.b), 208), 16, 174, hold_label(hb.b), K_WHITE);
        if (hb.next) {
            g_rect(16, 200, 208, 9, K_TRACK);
            if (fr) g_rect(16, 200, (int32_t)(208u * fr >> 8), 9, K_LIME);
            g_text(T_XS, 16, 217, "Hold to confirm \xB7 Release to cancel", K_GREY);
        } else {
            g_text(T_XS, 16, 206, "Waiting for a knob...", K_GREY);
        }
    }

    /* ---- TIER 2: UNDO / REDO BOTTOM TOAST (ur_on) ---- */
    if (ur_on && g_vis(146, 88)) {
        char ub[16], rb[16];
        fmt_u(str_cat(ub, "Undo "), undo_n, 0);
        fmt_u(str_cat(rb, "Redo "), redo_n, 0);
        ds_bottom_toast("SAVE held \xB7 Undo / Redo", K_LIME);
        g_rect(16, 172, 100, 32, K_PANEL);
        if (undo_n) g_rect(16, 172, 2, 32, K_LIME);
        g_text(T_XS, 23, 176, "OCT-", undo_n ? K_LIME : K_GREY);
        g_text(T_M, 23, 188, ub, undo_n ? K_WHITE : K_GREY);
        g_rect(124, 172, 100, 32, K_PANEL);
        if (redo_n) g_rect(124, 172, 2, 32, K_LIME);
        g_text(T_XS, 131, 176, "OCT+", redo_n ? K_LIME : K_GREY);
        g_text(T_M, 131, 188, rb, redo_n ? K_WHITE : K_GREY);
        g_text(T_XS, 16, 213, "Release SAVE when done", K_GREY);
    }

    /* ---- SPLASH SCREEN ---- */
    if (splash_until) {
        char b[40], *p;
        draw_logo_pic();
        p = str_cat(b, pname);
        p = str_cat(p, " \xB7 ");
        eng_str(p, patch);
        if (g_vis(218, 22) && fm1_ms - splash_t0 >= 1000u) {
            if (rst_bad && rst_why[0] == 'C' && rst_info[0]) { str_cat(str_cat(b, "LAST STOP: "), rst_why); g_text_c(T_XS, 120, 220, b, RGB(255, 150, 60)); g_text(T_XS, 4, 232, rst_info, RGB(255, 150, 60)); }
            else {
            g_text_c(T_XS, 120, 220, b, RGB(255, 255, 255));
            if (rst_bad) { str_cat(str_cat(b, "LAST STOP: "), rst_why); g_text_c(T_XS, 120, 231, b, RGB(255, 150, 60)); }
            else g_text_c(T_XS, 120, 231, dual_on ? "TWO CORES \xB7 PRESS ANY BUTTON OR KEY" : dual_why == DW_SILENT ? "CORE 1 SILENT \xB7 ONE CORE" : dual_why == DW_SAFE ? "ONE CORE (SAFE) \xB7 PRESS A KEY" : "PRESS ANY BUTTON OR KEY", RGB(150, 150, 150));
            g_text(T_XS, 4, 232, "BETA", RGB(88, 93, 95));
            }
            g_text_r(T_XS, 238, 232, "V" APP_VER, RGB(88, 93, 95));
        }
    }

    /* ---- TIER 3: SCROLLABLE HELP MODAL SHEET (help_on) ---- */
    if (help_on && g_vis(24, 216)) {
        const char *l[HELP_MAX];
        uint32_t n = help_lines(l), total, vis = 9u, s, i;
        char hdr[32], pos[16], sel_sec[64], sel_val[32], *p;
        uint32_t sel = help_sel();
        int has_sel = sel != I_NONE;
        total = (has_sel ? 3u : 0u) + (n > 1u ? n - 1u : 0u) + 1u;
        s = total > vis && help_scroll > total - vis ? total - vis : (total <= vis ? 0u : help_scroll);
        str_cat(str_cat(hdr, "Help \xB7 "), l[0]);
        p = fmt_u(pos, s + 1u, 0); *p++ = '-'; p = fmt_u(p, s + vis < total ? s + vis : total, 0); *p++ = '/'; fmt_u(p, total, 0);
        ds_modal_sheet(28, 204, hdr, pos, "SELECT: Scroll \xB7 Any button: Close", K_LIME);
        if (has_sel) {
            item_text(sel, sel_val);
            p = str_cat(sel_sec, "Selected \xB7 "); p = str_cat(p, item_name(sel));
            p = str_cat(p, " ("); p = str_cat(p, sel_val); str_cat(p, ")");
        }
        for (i = 0; i < vis && s + i < total; i++) {
            uint32_t idx = s + i;
            int32_t y = 58 + (int32_t)i * 16;
            if (!g_vis(y - 2, 16)) continue;
            g_clip(16, y - 2, 218, y + 14);
            if (has_sel && idx == 0u) {
                g_rect(16, y - 2, 202, 15, K_SURF2); g_rect(16, y - 2, 2, 15, K_LIME);
                g_text(g_fit(T_XS, sel_sec, 194), 22, y + 1, sel_sec, K_LIME);
            } else if (has_sel && idx == 1u) {
                const char *desc = help_item_desc(sel);
                g_text(g_fit(T_XS, desc, 196), 20, y + 1, desc, K_WHITE);
            } else if (has_sel && idx == 2u) {
                char hint[48], kn[12], *p = kn;     /* the knob it is on */
                if (C3_ON && c3_cur >= 4u) p = str_cat(p, c3_cur < 8u ? "OCT- + " : "OCT+ + ");
                *p++ = 'K'; *p++ = (char)('1' + ((C3_ON ? c3_cur : cursor[vidx()]) & 3u)); *p = 0;
                p = str_cat(hint, kn);
                if (row_ask(sel)) str_cat(p, ": turn, stop, then turn again.");
                else if (dest_of(sel) >= 0 && !(C3_ON && c3_cur >= 4u)) str_cat(str_cat(str_cat(p, ": edit \xB7 LFO/ENV + "), kn), ": mod");
                else str_cat(p, " changes it.");
                g_text(g_fit(T_XS, hint, 196), 20, y + 1, hint, K_GREY);
            } else {
                uint32_t li = idx - (has_sel ? 3u : 0u);
                if (li == 0u) {
                    g_rect(16, y - 2, 202, 15, K_SURF2); g_rect(16, y - 2, 2, 15, K_LIME);
                    g_text(T_XS, 22, y + 1, "Page controls", K_LIME);
                } else if (li < n) {
                    g_text(g_fit(T_XS, l[li], 196), 20, y + 1, l[li], K_WHITE);
                }
            }
            g_clip(0, 0, 240, 240);
        }
        if (total > vis && g_vis(58, 148)) {
            int32_t th = (int32_t)(148u * vis / total), ty;
            if (th < 20) th = 20;
            ty = 58 + (int32_t)((148 - th) * (int32_t)s / (int32_t)(total - vis));
            g_rect(221, 58, 3, 148, K_TRACK);
            g_rect(221, ty, 3, th, K_LIME);
        }
    }

    /* ---- TRANSIENT TOAST ---- */
    if (toast_ms && g_vis(196, 24)) {
        int32_t tw = g_text_w(T_S, toast_txt) + 24;
        tw = tw < 160 ? 160 : tw > 228 ? 228 : tw;
        g_rect(120 - tw / 2, 196, tw, 24, K_SURF2);
        g_rect(120 - tw / 2, 196, 2, 24, K_LIME);
        g_rect(120 - tw / 2, 196, tw, 1, K_LINE);
        g_rect(120 - tw / 2, 219, tw, 1, K_LINE);
        g_text_c(g_fit(T_S, toast_txt, tw - 12), 120, 203, toast_txt, K_WHITE);
    }
}

/* ---------------------------------------------------------------- the update screen (ota.c's ota_show hook): the name,
 * the step and a rounded loading bar on black (the start picture until 1.0, which did not show), drawn straight to
 * the LCD (no g_frame_send: that polls USB and could re-enter the flash write this runs during). Real hardware only:
 * on KAWA_WASM / DINGHY_HOST, platform.c never includes ota.c or lcd.c (no OTA, no LCD SPI), so nothing here is built
 * (or called) there either. */
#if !defined(DINGHY_HOST)
static uint8_t ota_step_g;
static int32_t ota_code_g;
static void draw_ota_pic(void)                  /* (1.0.1: text and a bar only, no picture: the start picture did not show during installs) */
{
    g_rect(0, g_y0, 240, (int32_t)BAND_H, 0x0000u);
    if (g_vis(70, 40)) {
        g_text_c(T_L, 120, 72, "K-WASUB", RGB(255, 255, 255));
        g_text_c(T_XS, 120, 100, "UPDATE \xB7 DO NOT UNPLUG", RGB(150, 150, 150));
    }
    if (g_vis(120, 50)) {
        if (ota_step_g < 9u) {
            static const char *const OL[6] = {"", "READING THE PACKAGE", "CHECKING IT", "STAGING THE LOADER", "CONFIRMING", "RESTARTING"};
            int32_t w = 192 * (int32_t)ota_step_g / 5;
            g_text_c(T_XS, 120, 126, OL[ota_step_g < 6u ? ota_step_g : 0], RGB(200, 200, 200));
            g_rect(20, 142, 200, 14, RGB(40, 40, 40));
            if (w > 0) g_rect(24, 145, w, 8, RGB(255, 255, 255));
        } else
            g_text_c(T_S, 120, 136, ota_code_g == 1 ? "DRY RUN OK" : "FAILED", RGB(255, 255, 255));
    }
}
static void ota_push(void (*draw)(void))    /* like g_frame_send, but no polling and no diff-skip: a few redraws only, glitch-free */
{
    uint32_t b, i;
    for (b = 0; b < NBAND; b++) {
        g_y0 = (int32_t)(b * BAND_H);
        draw();
        for (i = 0; i < 240u * BAND_H; i++) { uint16_t c = g_buf[i]; g_txb[i] = (uint16_t)(c >> 8 | c << 8); }
        lcd_blit(0, (uint32_t)g_y0, 240, BAND_H, g_txb);
        lcd_sync();                 /* g_txb is reused right away: wait for this band's transfer, unlike the ping-pong main loop */
    }
}
static void ota_show(uint32_t step, int32_t code)
{
#if !defined(KAWA_WASM)
    if (recovery_active) return;
#endif
    ota_step_g = (uint8_t)step; ota_code_g = code;
    ota_push(draw_ota_pic);
}
#endif
