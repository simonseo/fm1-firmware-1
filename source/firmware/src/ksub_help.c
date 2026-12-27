/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB: the HELP: what each setting does, what each button, key and knob does on each page. Included by ksub_ui.c,
 * where it stood. A line must fit the screen: tests/run_knobs.sh checks them all. */
/* ---- HELP (1.2.14b): GLO held shows what each button, key and knob does on the page shown; SELECT scrolls, any button closes it */
static uint8_t help_on, help_scroll;
static uint32_t help_sel(void)                  /* the setting its knob edits once the HELP is closed (I_NONE: a list of sounds, a point to move) */
{
    const view_t *v = view();
    switch (win) {
    case 0u: break;
    case 1u: return LV_IT[win_cur % sizeof LV_IT];
    case 2u: return G_MC_DST;
    case 3u: return G_EQ_T;
    case 7u: return win_cur < 4u ? G_MC1 + win_cur : I_NONE;
    default: return I_NONE;
    }
    if (C3_ON) return COL3[page].id[c3_cur >> 2][c3_cur & 3u];
    return cursor[vidx()] < v->n ? v->it[cursor[vidx()]] : I_NONE;
}
#define HELP_MAX 36u
#define HELP_VIS 8u                             /* the lines the sheet shows at once */
static const char *item_name(uint32_t id);
static void item_text(uint32_t id, char *b);
static int32_t item_get(uint32_t id);
static uint32_t rate_id(uint32_t id);
#include "ksub_helptext.c"
static const char *dst_name(uint32_t d);
static void item_range(uint32_t id, int32_t *lo, int32_t *hi);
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
/* the SELECTED block: what the setting is, what the value it is on means, why it may not be heard, LFO and ENV held, what
 * moves it now. Written once, wrapped to the screen: each row is counted, copied (b, when it is row `want`) or drawn */
enum { HK_IS, HK_VALUE, HK_QUIET, HK_HOLD, HK_MOD };
typedef struct { uint32_t n, want; char *b; int draw; int32_t top; } hrow_t;
static void help_draw(int32_t row, const char *t, uint32_t kind);   /* (ksub_draw.c) */
static void help_put(hrow_t *h, uint32_t kind, const char *t)
{
    if (h->b && h->n == h->want) str_cat(h->b, t);
    if (h->draw) help_draw((int32_t)h->n - h->top, t, kind);
    h->n++;
}
static void help_para(hrow_t *h, uint32_t kind, const char *a, const char *s)   /* a, then s, cut between words into rows of 196 px */
{
    char t[64];
    uint32_t n = 0, last = 0;                   /* (the row so far, where its last word starts) */
    int32_t px = 0;                             /* (its width, a letter at a time: the whole row measured at each would cost) */
    const char *p = *a ? a : s;
    if (!*p) return;
    for (;;) {
        if (!*p && p != s && a) { a = 0; p = s; if (!*p) break; continue; }
        if (!*p) break;
        t[n++] = *p++; t[n] = 0;
        if (n == 1u && t[0] == ' ') { n = 0; continue; }
        px += g_text_w(&F_XS, t + n - 1u);
        if (t[n - 1u] == ' ') { last = n; continue; }
        if ((px > 196 || n >= sizeof t - 2u) && last) {
            char w[64];
            uint32_t k;
            for (k = 0; k <= n - last; k++) w[k] = t[last + k];
            t[last - 1u] = 0;
            help_put(h, kind, t);
            for (k = 0; w[k]; k++) t[k] = w[k];
            t[k] = 0; n = k; last = 0; px = g_text_w(&F_XS, t);
        }
    }
    while (n && t[n - 1u] == ' ') t[--n] = 0;
    if (n) help_put(h, kind, t);
}
static uint32_t help_knob(void)                 /* the knob the selected setting is on (0..3) */
{
    return win == 1u || win == 7u ? win_cur & 3u : win == 2u ? 0u : win == 3u ? 3u : (C3_ON ? c3_cur : cursor[vidx()]) & 3u;
}
static int help_side(void) { return !win && C3_ON && c3_cur >= 4u; }   /* (SHIFT: one of the outer columns, OCT held) */
static const char *help_kn(char *b)             /* ... as it is turned: K1, OCT- + K1 */
{
    char *p = b;
    if (help_side()) p = str_cat(p, c3_cur < 8u ? "OCT- + " : "OCT+ + ");
    *p++ = 'K'; *p++ = (char)('1' + help_knob()); *p = 0;
    return b;
}
static void help_dest(hrow_t *h, uint32_t d)    /* a target: its name, then what that setting is (its first sentence) */
{
    char n[28], t[200];
    const char *s = 0;
    uint32_t i;
    str_cat(str_cat(n, dst_name(d)), ": ");
    if (d == D_OFF) s = "nothing is moved. Turn right to pick a setting.";
    else if (d == D_PITCH) s = "the pitch of the whole sound. Back and forth is vibrato, once per note is a drop or a zap.";
    else if (d == D_AMP) s = "the volume of each note. Back and forth is a tremolo.";
    else if (d == D_APIT || d == D_BPIT) s = "how high or low this oscillator alone plays.";
    else if (d == D_WOB) s = "how far LFO 1 moves its setting. The wobble grows and shrinks.";
    else if (d == D_L2DEP) s = "how far LFO 2 moves its setting.";
    else if (d == D_L1RATE || d == D_L2RATE) s = "how fast that LFO goes round.";
    else if (d == D_OTAMT) s = "how hard OTT squashes the sound, to make it loud and up front.";
    else if (d == D_STDEP) s = "how far STEP FX moves its own setting.";
    else if (d == D_MORPHX || d == D_MORPHY) s = "the point that blends four sounds, in SEL, MORPH X/Y.";
    else if (d == D_MORPH) s = "the blend from one sound to another, in SEL, MORPH A/B.";
    else if (d >= D_EQ1F && d <= D_EQ4F) s = "the frequency this EQ band works on.";
    else if (d >= D_EQ1G && d <= D_EQ4G) s = "how far this EQ band is turned up or down.";
    if (s) { help_para(h, HK_VALUE, n, s); return; }
    for (i = 0; i <= I_ABMIX && !s; i++) if ((i < NP || i >= I_L1RATE) && dest_of(i) == (int32_t)d) s = help_item_desc(i);
    if (!s) return;
    for (i = 0; s[i] && i < sizeof t - 1u; i++) { t[i] = s[i]; if (s[i] == '.' && (!s[i + 1u] || s[i + 1u] == ' ')) { i++; break; } }
    t[i] = 0;
    if (t[0] >= 'A' && t[0] <= 'Z' && (t[1] == ' ' || (t[1] >= 'a' && t[1] <= 'z'))) t[0] = (char)(t[0] + 32);
    help_para(h, HK_VALUE, n, t);
}
static char *help_ms(char *p, uint32_t ms)      /* 214 ms, 1.7 s */
{
    if (ms < 1000u) return str_cat(fmt_u(p, ms, 0), " ms");
    p = fmt_u(p, ms / 1000u, 0); *p++ = '.'; return str_cat(fmt_u(p, ms / 100u % 10u, 0), " s");
}
static void help_div(hrow_t *h, uint32_t v, const char *what)   /* a division of the beat: how long it is now, and what D and T are */
{
    char t[64], *p;
    if (set.grid && what[0] == 'e') v = DIV_NEAR[v & 15u];   /* (an LFO, on LFO GRID STRAIGHT) */
    p = str_cat(t, L_DIV[v & 15u]); p = str_cat(p, ": "); p = str_cat(p, what);
    p = help_ms(p, 6000000u / (uint32_t)clampi((int32_t)ks_bpm10, 100, 9999) * 65536u / DIV_CPB[v & 15u] / 10u); str_cat(p, " at this tempo.");
    help_para(h, HK_VALUE, t, v == 4u || v == 7u ? " D is dotted: half as long again." : v == 5u || v == 8u || v == 10u || v == 12u || v == 14u ? " T is a triplet: three in the time of two." : "");
}
static int has_word(const char *s, const char *w) { for (; *s; s++) { uint32_t i = 0; while (w[i] && s[i] == w[i]) i++; if (!w[i]) return 1; } return 0; }
static uint32_t fx_on_of(uint32_t id);
static int help_zero(uint32_t id)               /* this level of the sound is 0, and nothing raises it (an LFO, the matrix, a macro) */
{
    int32_t d = dest_of(id);
    uint32_t i;
    if (patch[id]) return 0;
    if (d <= 0) return 1;
    for (i = 0; i < 4u; i++) if (patch[M1_SRC + i * 3u] && patch[M1_DST + i * 3u] == d && patch[M1_AMT + i * 3u]) return 0;
    for (i = 0; i < 16u; i++) if (mc_val[i >> 2] && perf.mc_dst[i] == d && perf.mc_amt[i]) return 0;
    return !((patch[L1_DST] == d && patch[L1_DEP]) || (patch[L2_DST] == d && patch[L2_DEP]) || (patch[ME_DST] == d && patch[ME_AMT])
             || (set.l3[L3_DST] == d && set.l3[L3_DEP]) || (patch[ST_ON] && patch[ST_DST] == d && patch[ST_DEP]));
}
static const char *help_quiet(uint32_t id)      /* why turning it changes nothing just now (0: it does) */
{
    uint32_t i, m1 = 0, m2 = 0, m3 = 0, mf = 0, on = id < NP ? fx_on_of(id) : 0u;
    for (i = 0; i < 4u; i++) if (patch[M1_DST + i * 3u] && patch[M1_AMT + i * 3u]) {
        int32_t s = patch[M1_SRC + i * 3u];
        m1 |= s == SR_LFO1; m2 |= s == SR_LFO2; m3 |= s == SR_LFO3; mf |= s == SR_FENV;
    }
    if (on && !patch[on]) return on == DR_ON ? "Not heard yet: DRIVE is off." : on == CR_ON ? "Not heard yet: CRUSH is off." : on == CH_ON ? "Not heard yet: CHORUS is off." : on == DL_ON ? "Not heard yet: DELAY is off."
                               : on == RV_ON ? "Not heard yet: REVERB is off." : on == CP_ON ? "Not heard yet: the COMPRESSOR is off." : on == PH_ON ? "Not heard yet: PHASER is off." : "Not heard yet: STEP FX is off.";
    if (((id >= A_P1 && id <= A_FINE) || id == A_P4 || id == A_ENG) && help_zero(A_LVL) && (!patch[X_MODE] || patch[X_MODE] == 2)) return "Not heard yet: Osc A's LEVEL is 0.";
    if (((id >= B_P1 && id <= B_FINE) || id == B_P4 || id == B_ENG) && help_zero(B_LVL) && patch[X_MODE] != 2) return "Not heard yet: Osc B's LEVEL is 0.";
    if ((id == S_WAVE || id == S_OCT || id == S_ROUTE || id == S_LOCK) && help_zero(S_LVL)) return "Not heard yet: SUB LEVEL is 0.";
    if (id == N_COL && help_zero(N_LVL)) return "Not heard yet: NOISE LEVEL is 0.";
    if (id == X_AMT && patch[X_MODE] < 2) return "Does nothing now: X-MOD TYPE must be X-MOD or SYNC.";
    if (id >= FE_A && id <= FE_R && help_zero(F_ENV) && !mf) return "Not heard yet: ENV AMOUNT is 0.";
    if (((id >= SM_LVL && id <= SM_SPEED) || (id >= SM_START && id <= SM_DIR)) && !patch[SM_SEL]) return "Not heard yet: no SAMPLE is chosen.";
    if (((id >= SM_SEL && id <= SM_SPEED && id != SM_LVL) || (id >= SM_START && id <= SM_DIR)) && patch[SM_SEL] && help_zero(SM_LVL)) return "Not heard yet: the sample's LEVEL is 0.";
    if ((id == OT_LOW || id == OT_HIGH) && help_zero(OT_AMT)) return "Not heard yet: OTT AMOUNT is 0.";
    if (id == DL_TONE && patch[DL_TYPE] == 2) return "Does nothing now: the DIGITAL delay is always bright.";
    if (id == CP_PRATE && help_zero(CP_PUMP)) return "Not heard yet: PUMP is 0.";
    if ((id == ST_DEP || id == ST_SMO) && !patch[ST_DST] && (id == ST_DEP || !patch[ST_GATE])) return "Does nothing yet: STEP FX's DEST is OFF.";
    if ((id == ME_A || id == ME_D || id == ME_AMT) && !patch[ME_DST]) return "Does nothing yet: its DEST is OFF.";
    if ((id == ME_A || id == ME_D || id == ME_DST) && help_zero(ME_AMT)) return "Does nothing yet: its AMOUNT is 0.";
    if (((id >= L1_SHP && id <= L1_SMO) || id == I_L1RATE) && !m1) { if (!patch[L1_DST]) return "Does nothing yet: LFO 1's DEST is OFF."; if (help_zero(L1_DEP) && id != L1_DEP) return "Does nothing yet: LFO 1's DEPTH is 0."; }
    if (((id >= L2_SHP && id <= L2_SMO) || id == I_L2RATE) && !m2) { if (!patch[L2_DST]) return "Does nothing yet: LFO 2's DEST is OFF."; if (help_zero(L2_DEP) && id != L2_DEP) return "Does nothing yet: LFO 2's DEPTH is 0."; }
    if (id >= G_L3_RATE && id <= G_L3_SYNC && !m3) { if (!set.l3[L3_DST]) return "Does nothing yet: LFO 3's DEST is OFF."; if (!set.l3[L3_DEP] && id != G_L3_DEP) return "Does nothing yet: LFO 3's DEPTH is 0."; }
    if (id >= M1_SRC && id <= M4_AMT) {
        const int8_t *s = patch + M1_SRC + (id - M1_SRC) / 3u * 3u;
        uint32_t w = (id - M1_SRC) % 3u;
        if (w && !s[0]) return "Does nothing yet: this slot's SOURCE is OFF.";
        if (w != 1u && !s[1]) return "Does nothing yet: this slot's DEST is OFF.";
        if (w != 2u && !s[2]) return "Does nothing yet: this slot's AMOUNT is 0.";
        if (s[0] == SR_STEP && !patch[ST_ON]) return "STEP FX is off: this slot stays at full and does not move.";
    }
    if (id == G_DK_ECHO && dk.kit % DK_NKIT != DK_DUB) return "Not heard now: the kit is not DUB TECHNO.";
    if (id >= G_AR_MODE && id <= G_AR_GATE && !perf.ar_on) return "Not heard yet: ARP is off.";
    if (id == G_BPM && set.clock) return "The tempo comes from MIDI now (GLO, CLOCK).";
    if (id == G_LV_PRATE && !lfx_pump) return "Not heard yet: PUMP is 0.";
    if (id == G_LV_FRES && !lfx_flt) return "Not heard yet: DJ FILTER is off.";
    return 0;
}
static void help_value(hrow_t *h, uint32_t id)  /* what the value it is on means: in words, or worked out from the rest */
{
    int32_t v = item_get(id);
    char val[48], t[64], *p;
    const char *w;
    uint32_t i, n;
    if ((id < NP && PD[id].fmt == FM_DEST) || id == G_L3_DST || id == G_MC_DST) { help_dest(h, (uint32_t)v); return; }
    switch (id) {
    case I_L1RATE: case I_L2RATE: id = rate_id(id); break;
    case G_L3_RATE: id = set.l3[L3_SYNC] ? L1_DIV : L1_RATE; break;
    }
    if (id == L1_DIV || id == L2_DIV) { help_div(h, (uint32_t)v, "each round takes "); return; }
    if (id == DL_TIME) { help_div(h, (uint32_t)v, "an echo every "); return; }
    switch (id) {
    case G_BPM:
        p = str_cat(t, "One beat lasts "); p = help_ms(p, 600000u / (uint32_t)(v | !v)); p = str_cat(p, ", one bar "); p = help_ms(p, 2400000u / (uint32_t)(v | !v)); str_cat(p, ".");
        help_para(h, HK_VALUE, t, ""); return;
    case G_SQ_PAT: case G_DK_PAT:               /* (what is in it) */
        for (n = i = 0; i < (id == G_SQ_PAT ? sq_len() : dk_len()); i++) n += id == G_SQ_PAT ? *sq_fp(perf.cur, i) & SF_ON : dk_pp()->on[i] != 0;
        if (!n) { help_para(h, HK_VALUE, "This one is empty.", ""); return; }
        p = fmt_u(str_cat(t, "This one has "), n, 0); str_cat(p, id == G_SQ_PAT ? n == 1u ? " note." : " notes." : n == 1u ? " step with a drum on it." : " steps with a drum on them.");
        help_para(h, HK_VALUE, t, ""); return;
    case G_GR_PRE:
        if (!v) { help_para(h, HK_VALUE, "Turn right to pick one.", ""); return; }
        {
            const grp_t *g = &GRP[(uint32_t)(v - 1) % NGRP];
            p = str_cat(t, g->style); p = str_cat(p, " drums, "); p = fmt_u(p, g->bpm10 / 10u, 0); str_cat(p, " BPM, with the sound ");
            str_cat(str_cat(val, g->sound), ".");
            help_para(h, HK_VALUE, t, val);
        }
        return;
    case G_SQ_CHPAT: help_para(h, HK_VALUE, v < 0 ? "The chain ends here and starts again from the top." : "Turn left past the first one for END.", ""); return;
    case G_RST:
        w = has_word(rst_why, "CRASH") || (set.cr[15] && !rst_bad) ? "a fault in the firmware. Please report it, with this number." : has_word(rst_why, "WATCHDOG") ? "it had too much to do. Use fewer notes or effects."
          : has_word(rst_why, "LOW") ? "the power dipped. Try another cable, port or a full battery." : "a normal start.";
        help_para(h, HK_VALUE, "Now: ", w); return;
    case G_MC1: case G_MC2: case G_MC3: case G_MC4:   /* (what it turns, a row each) */
        for (i = 0; i < 4u; i++) {
            uint32_t q = (id - G_MC1) * 4u + i;
            if (!perf.mc_dst[q] || !perf.mc_amt[q] || perf.mc_dst[q] >= ND) continue;
            p = str_cat(t, "It turns "); p = str_cat(p, dst_name(perf.mc_dst[q])); str_cat(p, perf.mc_amt[q] < 0 ? " down." : " up.");
            help_para(h, HK_VALUE, t, "");
        }
        break;
    }
    w = help_val(id, v);
    if (!w && (id == A_SEMI || id == B_SEMI || id == SM_TUNE)) { w = HV_SEMI[clampi((v < 0 ? -v : v) - 1, 0, 11)]; str_cat(str_cat(t, w), v < 0 ? " lower." : " higher."); w = t; }
    if (!w) return;
    item_text(id, val);
    for (n = 0; val[n]; n++) {}
    if (id == G_MLEARN || n > 14u) str_cat(val, "Now: "); else str_cat(val + n, ": ");
    help_para(h, HK_VALUE, val, w);
}
static void help_mod(hrow_t *h, const char *src, int32_t dst, int32_t d, int32_t amt)
{
    char t[40], *p;
    if (!amt || (dst != d && !(dst == D_PITCH && IS_PITCH(d)))) return;   /* (PITCH moves both oscillators) */
    p = str_cat(str_cat(t, src), " moves it now: "); str_cat(fmt_s(p, amt * 100 / 64), "%");
    help_para(h, HK_MOD, t, "");
}
static void help_block(hrow_t *h, uint32_t id)
{
    static const char *const LN[3] = {"LFO 1", "LFO 2", "LFO 3"}, *const MN[4] = {"Matrix 1", "Matrix 2", "Matrix 3", "Matrix 4"};
    const char *q;
    char kn[12], t[48];
    int32_t d = dest_of(id);
    uint32_t k;
    help_para(h, HK_IS, help_item_desc(id), "");
    help_kn(kn);
    if (row_ask(id)) {
        str_cat(str_cat(t, kn), id == G_SQ_COPY ? " right: copy." : ": turn, stop, then turn again.");
        help_para(h, HK_VALUE, t, "");
        if (id == G_SQ_COPY) { str_cat(str_cat(t, kn), " left, twice: paste."); help_para(h, HK_VALUE, t, ""); }
        return;
    }
    help_value(h, id);
    if (id >= M1_SRC && id <= M4_AMT) {         /* (the slot, read out as a sentence) */
        const int8_t *s = patch + M1_SRC + (id - M1_SRC) / 3u * 3u;
        if (s[0] && s[1] && s[2]) {
            char u[72], *p = str_cat(u, "This slot: ");
            p = str_cat(p, L_SRC[clampi(s[0], 0, NSRC - 1)]); p = str_cat(p, " moves "); p = str_cat(p, dst_name((uint32_t)s[1])); str_cat(p, ".");
            help_para(h, HK_MOD, u, "");
        }
    }
    q = help_quiet(id);
    if (q) help_para(h, HK_QUIET, q, "");
    if (d < 0) return;
    if (!help_side()) {                         /* (OCT held picks another LFO: not from a side column) */
        str_cat(str_cat(str_cat(t, "Hold LFO + turn "), kn), set.qlfo ? ": LFO 2 " : ": LFO 1 "); help_para(h, HK_HOLD, t, "turns it up and down for you.");
        str_cat(str_cat(str_cat(t, "Hold ENV + turn "), kn), ": "); help_para(h, HK_HOLD, t, "it moves once on every note.");
    }
    help_mod(h, LN[0], patch[L1_DST], d, patch[L1_DEP]);
    help_mod(h, LN[1], patch[L2_DST], d, patch[L2_DEP]);
    help_mod(h, LN[2], set.l3[L3_DST], d, set.l3[L3_DEP]);
    help_mod(h, "Mod env", patch[ME_DST], d, patch[ME_AMT]);
    if (d == D_CUT) help_mod(h, "Filter env", D_CUT, d, patch[F_ENV]);
    if (patch[ST_ON]) help_mod(h, "Step FX", patch[ST_DST], d, patch[ST_DEP]);
    for (k = 0; k < 4u; k++) if (patch[M1_SRC + k * 3u]) help_mod(h, MN[k], patch[M1_DST + k * 3u], d, patch[M1_AMT + k * 3u]);
}
static uint32_t help_sel_rows(uint32_t id, uint32_t want, char *b) { hrow_t h = {0, want, b, 0, 0}; help_block(&h, id); return h.n; }
static uint32_t help_total(uint32_t n)          /* the sheet's rows: the SELECTED block and its title, "Page controls", the page's lines */
{
    uint32_t sel = help_sel();
    return (sel != I_NONE ? 1u + help_sel_rows(sel, 0, 0) : 0u) + (n > 1u ? n - 1u : 0u) + 1u;
}
/* the lines for where we are; returns how many (the title first). One control to a line, always in this order: K1 to K4
 * (the settings they are on now), SELECT, PRESETS, ALGO, the page's button, then what is held, the keys and the notes.
 * Only OCT- and OCT+ share a line, and only as the two ways of one thing */
static uint32_t help_lines(const char **l)
{
    static char kl[4][40];
    static const char *const BT[NPAGE] = {"HOME: NEXT TAB", "EDIT: NEXT TAB", "ENV: NEXT TAB", "SEL: NEXT TAB", "LFO: NEXT TAB", "FX: NEXT TAB", "SAVE: NEXT TAB", "GLO: NEXT TAB"};
    const view_t *v = view();
    uint32_t n = 0, vi = vidx(), i;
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
