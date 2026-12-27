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
    case X_MODE: return "X-Mod Type";
    case FE_A: return "Filter Attack";
    case FE_D: return "Filter Decay";
    case FE_S: return "Filter Sustain";
    case FE_R: return "Filter Release";
    case ST_ON: return "Step FX On / Off";
    case DR_ON: return "Drive On / Off";
    case DR_AMT: return "Drive Amount";
    case DR_TYPE: return "Drive Type";
    case DR_MIX: return "Drive Mix";
    case CR_ON: return "Crush On / Off";
    case CR_BITS: return "Crush Bits";
    case CR_RATE: return "Crush Rate";
    case CR_MIX: return "Crush Mix";
    case RV_ON: return "Reverb On / Off";
    case RV_MIX: return "Reverb Mix";
    case RV_SIZE: return "Reverb Size";
    case RV_TYPE: return "Reverb Type";
    case RV_DAMP: return "Reverb Damp";
    case DL_ON: return "Delay On / Off";
    case DL_MIX: return "Delay Mix";
    case DL_TIME: return "Delay Time";
    case DL_FB: return "Delay Feedback";
    case DL_TYPE: return "Delay Type";
    case DL_TONE: return "Delay Tone";
    case CH_ON: return "Chorus On / Off";
    case PH_ON: return "Phaser On / Off";
    case CP_ON: return "Compressor On / Off";
    case MS_VOL: return "Output Volume";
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
        px += g_text_w(T_XS, t + n - 1u);
        if (t[n - 1u] == ' ') { last = n; continue; }
        if ((px > 196 || n >= sizeof t - 2u) && last) {
            char w[64];
            uint32_t k;
            for (k = 0; k <= n - last; k++) w[k] = t[last + k];
            t[last - 1u] = 0;
            help_put(h, kind, t);
            for (k = 0; w[k]; k++) t[k] = w[k];
            t[k] = 0; n = k; last = 0; px = g_text_w(T_XS, t);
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
    else if (d == D_STDEP) s = "how far Step FX moves its own setting.";
    else if (d == D_MORPHX || d == D_MORPHY) s = "the point that blends four sounds, in SEL, Morph X/Y.";
    else if (d == D_MORPH) s = "the blend from one sound to another, in SEL, Morph A/B.";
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
    if (on && !patch[on]) return on == DR_ON ? "Not heard yet: Drive is off." : on == CR_ON ? "Not heard yet: Crush is off." : on == CH_ON ? "Not heard yet: Chorus is off." : on == DL_ON ? "Not heard yet: Delay is off."
                               : on == RV_ON ? "Not heard yet: Reverb is off." : on == CP_ON ? "Not heard yet: the Compressor is off." : on == PH_ON ? "Not heard yet: Phaser is off." : "Not heard yet: Step FX is off.";
    if (((id >= A_P1 && id <= A_FINE) || id == A_P4 || id == A_ENG) && help_zero(A_LVL) && (!patch[X_MODE] || patch[X_MODE] == 2)) return "Not heard yet: Osc A's Level is 0.";
    if (((id >= B_P1 && id <= B_FINE) || id == B_P4 || id == B_ENG) && help_zero(B_LVL) && patch[X_MODE] != 2) return "Not heard yet: Osc B's Level is 0.";
    if ((id == S_WAVE || id == S_OCT || id == S_ROUTE || id == S_LOCK) && help_zero(S_LVL)) return "Not heard yet: Sub Level is 0.";
    if (id == N_COL && help_zero(N_LVL)) return "Not heard yet: Noise Level is 0.";
    if (id == X_AMT && patch[X_MODE] < 2) return "Does nothing now: X-Mod Type must be X-Mod or Sync.";
    if (id >= FE_A && id <= FE_R && help_zero(F_ENV) && !mf) return "Not heard yet: Env Amount is 0.";
    if (((id >= SM_LVL && id <= SM_SPEED) || (id >= SM_START && id <= SM_DIR)) && !patch[SM_SEL]) return "Not heard yet: no Sample is chosen.";
    if (((id >= SM_SEL && id <= SM_SPEED && id != SM_LVL) || (id >= SM_START && id <= SM_DIR)) && patch[SM_SEL] && help_zero(SM_LVL)) return "Not heard yet: the sample's Level is 0.";
    if ((id == OT_LOW || id == OT_HIGH) && help_zero(OT_AMT)) return "Not heard yet: OTT Amount is 0.";
    if (id == DL_TONE && patch[DL_TYPE] == 2) return "Does nothing now: the Digital delay is always bright.";
    if (id == CP_PRATE && help_zero(CP_PUMP)) return "Not heard yet: Pump is 0.";
    if ((id == ST_DEP || id == ST_SMO) && !patch[ST_DST] && (id == ST_DEP || !patch[ST_GATE])) return "Does nothing yet: Step FX's Dest is Off.";
    if ((id == ME_A || id == ME_D || id == ME_AMT) && !patch[ME_DST]) return "Does nothing yet: its Dest is Off.";
    if ((id == ME_A || id == ME_D || id == ME_DST) && help_zero(ME_AMT)) return "Does nothing yet: its Amount is 0.";
    if (((id >= L1_SHP && id <= L1_SMO) || id == I_L1RATE) && !m1) { if (!patch[L1_DST]) return "Does nothing yet: LFO 1's Dest is Off."; if (help_zero(L1_DEP) && id != L1_DEP) return "Does nothing yet: LFO 1's Depth is 0."; }
    if (((id >= L2_SHP && id <= L2_SMO) || id == I_L2RATE) && !m2) { if (!patch[L2_DST]) return "Does nothing yet: LFO 2's Dest is Off."; if (help_zero(L2_DEP) && id != L2_DEP) return "Does nothing yet: LFO 2's Depth is 0."; }
    if (id >= G_L3_RATE && id <= G_L3_SYNC && !m3) { if (!set.l3[L3_DST]) return "Does nothing yet: LFO 3's Dest is Off."; if (!set.l3[L3_DEP] && id != G_L3_DEP) return "Does nothing yet: LFO 3's Depth is 0."; }
    if (id >= M1_SRC && id <= M4_AMT) {
        const int8_t *s = patch + M1_SRC + (id - M1_SRC) / 3u * 3u;
        uint32_t w = (id - M1_SRC) % 3u;
        if (w && !s[0]) return "Does nothing yet: this slot's Source is Off.";
        if (w != 1u && !s[1]) return "Does nothing yet: this slot's Dest is Off.";
        if (w != 2u && !s[2]) return "Does nothing yet: this slot's Amount is 0.";
        if (s[0] == SR_STEP && !patch[ST_ON]) return "Step FX is off: this slot stays at full and does not move.";
    }
    if (id == G_DK_ECHO && dk.kit % DK_NKIT != DK_DUB) return "Not heard now: the kit is not Dub Techno.";
    if (id >= G_AR_MODE && id <= G_AR_GATE && !perf.ar_on) return "Not heard yet: Arp is off.";
    if (id == G_BPM && set.clock) return "The tempo comes from MIDI now (GLO, Clock).";
    if (id == G_LV_PRATE && !lfx_pump) return "Not heard yet: Pump is 0.";
    if (id == G_LV_FRES && !lfx_flt) return "Not heard yet: DJ Filter is off.";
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
    case G_SQ_CHPAT: help_para(h, HK_VALUE, v < 0 ? "The chain ends here and starts again from the top." : "Turn left past the first one for End.", ""); return;
    case G_RST:
        w = has_word(rst_why, "Crash") || (set.cr[15] && !rst_bad) ? "a fault in the firmware. Please report it, with this number." : has_word(rst_why, "Watchdog") ? "it had too much to do. Use fewer notes or effects."
          : has_word(rst_why, "(power)") ? "the power dipped. Try another cable, port or a full battery." : "a normal start.";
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
    static const char *const BT[NPAGE] = {"HOME: Next tab", "EDIT: Next tab", "ENV: Next tab", "SEL: Next tab", "LFO: Next tab", "FX: Next tab", "SAVE: Next tab", "GLO: Next tab"};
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
            HL("Live Effects"); se = "SELECT: Scroll to more rows";
            for (i = 0; i < 4u; i++) if ((win_cur & ~3u) + i < sizeof LV_IT) id[i] = LV_IT[(win_cur & ~3u) + i];
            break;
        case 2u: HL("Macros"); KN("What the target moves", "How much", "Next macro", "Turn this macro"); se = "SELECT: Pick a target"; break;
        case 3u: HL("4-Band EQ"); KN("Frequency", "Gain", "Q (width)", "Shape"); se = "SELECT: Pick band 1-4"; bt = BT[PG_FX]; break;
        case 4u: HL("Morph X/Y"); KN("Move X", "Move Y", "Pick corner A-D", "That corner's sound"); se = "SELECT: Pick corner A-D"; break;
        case 5u: HL("Morph A/B"); KN("From A to B", "Sound B", "Parts that morph", "Time it takes"); break;
        case 6u:
            HL("FX Pads"); algo = 0; bt = 0;
            if (win_cur >= 4u) { KN("Quantize the pads", 0, 0, 0); se = "SELECT left: Back to Cutoff"; }
            else { KN("Cutoff", "Resonance", "Filter Type", "Morph A/B"); se = "SELECT right: Quantize"; }
            break;
        case 7u:
            HL("Perform");
            if (win_cur >= 4u) { KN("Morph X", "Morph Y", 0, 0); se = "SELECT left: The macros"; }
            else { for (i = 0; i < 4u; i++) id[i] = (uint8_t)(G_MC1 + i); se = "SELECT right: Morph X, Y"; }
            break;
        case 8u: HL("Piano Roll"); KN("Step", "Note", "Note Length", "Step Type"); se = "SELECT: Step"; bt = "SEQ: Next tab"; break;
        case 9u: HL("Pattern Name"); KN("Cursor", "Letter", 0, 0); se = "SELECT: Cursor"; algo = pre = 0; bt = 0; break;
        case 10u: HL("Visualizer"); for (i = 0; i < 4u; i++) id[i] = VIEWS[0].it[i]; bt = BT[PG_PLAY]; break;
        default: HL("Window"); algo = 0; bt = 0; break;
        }
    } else {
        static const char *const T[] = {"HOME \xB7 Play", "EDIT \xB7 Bass", "EDIT \xB7 Osc A", "EDIT \xB7 Osc B", "EDIT \xB7 Sub + Noise", "EDIT \xB7 Osc C Sample", "ENV \xB7 Amp", "ENV \xB7 Mod",
            "SEL \xB7 Filter", "SEQ \xB7 Bass", "SEQ \xB7 Drums", "SEQ \xB7 Groove", "LFO 1 \xB7 Wobble", "LFO 2 \xB7 Motion", "LFO 3 \xB7 Global", "LFO \xB7 Step FX", "LFO \xB7 Mod Matrix", "FX \xB7 Dirt", "FX \xB7 Space",
            "FX \xB7 Dynamics", "FX \xB7 EQ", "FX \xB7 Master", "Preset Bank A (factory)", "Preset Bank B (yours)", "Save Patch", "Arpeggiator", "GLO \xB7 Global Setup", "GLO \xB7 Advanced", "GLO \xB7 MIDI"};
        typedef char help_titles_fit[sizeof T / sizeof T[0] == sizeof VIEWS / sizeof VIEWS[0] ? 1 : -1];
        HL(T[vi]);
        (void)sizeof(help_titles_fit);
        if (C3_ON) { for (i = 0; i < 4u; i++) id[i] = COL3[page].id[c3_cur >> 2][i]; se = "SELECT: Move the highlight"; bt = 0; }
        else if (v->lay == LY_PRESET) { KN("Scroll", "Favorites only", "Load the sound", "Category"); se = "SELECT: Scroll"; }
        else if (v->lay == LY_SAVE) {
            pre = 0;
            if (cursor[vi] >= 4u) { HL("K1 left, twice: New preset"); HL("K1 right, twice: New song"); se = "SELECT left: Back to the slot"; }
            else { KN("Slot", "Place in the name", "Letter", "Kind of sound"); se = "SELECT: Down to new"; }
        } else {
            for (i = 0; i < 4u; i++) id[i] = (uint8_t)vrow(v, i);
            if (v->n > 4u) se = "SELECT: Scroll to more rows";
        }
        if (vi == V_SEQ || vi == V_DRUM || vi == V_GROOVE) bt = "SEQ: Next tab";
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
        if (win == 8u || (!win && (vi == V_SEQ || vi == V_DRUM))) { HL("PRESETS: Your patterns, then the"); HL("  library's (in an empty one)"); }
        else HL(!win && vi == V_GROOVE ? "PRESETS: Next groove" : "PRESETS: Next sound");
    }
    if (algo) HL("ALGO: Tabs, left or right");
    if (bt) HL(bt);
    if (!win && C3_ON) HL("OCT- / OCT+ held: Side columns");
    /* ---- what is held, the keys, the notes */
    if (win) switch (win) {
    case 1u: HL("Live only: Not saved with the sound"); break;
    case 2u: HL("Each macro moves up to 4 targets"); HL("Macros 1, 2: Saved with the sound"); HL("Macros 3, 4: The same for all"); break;
    case 3u: HL("LFO held + the knob: LFO on it"); HL("ENV held + the knob: Mod Env on it"); break;
    case 4u: HL("LFO held + the knob: LFO on X, Y"); HL("Blends 4 sounds as you play"); break;
    case 5u: HL("PLAY: Morph across, on the beat"); break;
    case 6u:
        HL("OCT+: Latch the pads");
        HL("FX held: Leave the pads");
        HL("White 1-8: Wobble speed");
        HL("White 9-12: Wobble depth");
        HL("White 13-16: Wobble shape");
        HL("Black 1: Reverse");
        HL("Black 2: Stutter 1/8");
        HL("Black 3: Stutter 1/16");
        HL("Black 4: Pitch dive");
        HL("Black 5: Tape stop");
        HL("Black 6: DJ filter low");
        HL("Black 7: DJ filter high");
        HL("Black 8: Pump");
        HL("Black 9: Saturate");
        HL("Black 10: Freeze");
        HL("Black 11: Bit crush");
        break;
    case 7u: HL("OCT+ held: The keys are FX pads"); break;
    case 8u:
        HL("PLAY: Start, stop");
        HL("REC: Record");
        HL("SAVE: Name the pattern");
        HL("SEL: Back to the bass page");
        HL("Keys, stopped: Write step by step");
        break;
    case 9u:
        HL("SAVE: Keep the name");
        HL("SEL: Cancel");
        HL("Black keys: A to K");
        HL("White keys: L to Z, space");
        return n;
    } else switch (vi) {
    case 0u:
        HL("HOME held: The bass page");
        HL("FX held: FX pads");
        HL("PLAY: Start, stop");
        HL("PLAY held: Hold the notes");
        HL("REC: Tap the tempo");
        HL("PRESETS keeps to Bank A's category");
        break;
    case 1u:
        HL("EDIT held: Random sound");
        HL("Mutate: A new sound close by");
        HL("Mutate Lock: Parts to leave alone");
        break;
    case 2u: case 3u:
        HL("9 engines: Analog, 808, CS, Wave,");
        HL("  FM, Growl, Additive, Phase, Sync");
        break;
    case 4u:
        HL("Sub Lock: Phase-lock sub to Osc A");
        HL("Sub Route: The filter, or direct");
        break;
    case 5u: HL("Bounce: Record 2-4 s of output"); break;
    case 6u: case 7u: HL("ENV held + any knob: Mod Env on it"); break;
    case 8u:
        HL("SEL held: Hear the saved sound");
        HL("9 types: LP 24, LP 12, Band, High,");
        HL("  Notch, Vowel, Comb, Diode, Band 24");
        break;
    case V_SEQ:
        HL("PLAY: Start, stop");
        HL("REC: Record");
        HL("SEQ held: Random pattern");
        HL("OCT- / OCT+: Page of 16 steps");
        HL("White keys: Steps on, off");
        HL("Step held + K1: Note");
        HL("Step held + K2: Note length");
        HL("Step held + K3: Condition");
        HL("Step held + K4: Velocity");
        HL("OCT- held + black 10: Clear it all");
        break;
    case V_DRUM:
        HL("PLAY: Start, stop");
        HL("REC: Record live");
        HL("SEQ held: Random pattern");
        HL("OCT- / OCT+: Page of 16 steps");
        HL("Black 1-8: Pick the instrument");
        HL("Black 9: Mute it");
        HL("Black 10: Clear its track");
        HL("White keys: Its steps on, off");
        HL("Step held + K1: Lock level");
        HL("Step held + K2: Lock tune");
        HL("Step held + K3: Lock decay");
        HL("Step held + K4: Lock tone");
        HL("Step held + SELECT right:");
        HL("  K1: Ratchet");
        HL("  K2: Echo");
        HL("OCT- held + black 1-8: Mute that one");
        HL("OCT- held + black 10: Clear it all");
        break;
    case V_GROOVE:
        HL("PLAY: Hear it");
        HL("SEQ held: Random pattern");
        HL("Groove Preset: Beat, bass + sound");
        HL("Scale: Keeps the keys in tune");
        break;
    case 12u: case 13u:
        HL(set.qlfo ? "LFO held + any knob: LFO 2 on it" : "LFO held + any knob: LFO 1 on it");
        HL(set.qlfo ? "  With OCT- too: LFO 1" : "  With OCT- too: LFO 2");
        HL("  With OCT+ too: LFO 3");
        HL("LFO held + white 1-8: Wobble tap");
        if (vi == 12u) HL("Wobble Recipe: A ready-made wobble");
        break;
    case 14u:
        HL("LFO, OCT+ held + any knob: LFO 3");
        HL("It stays on when the sound changes");
        break;
    case 17u: case 18u: case 19u: HL("FX held: FX pads"); break;
    case 21u: HL("FX held: FX pads"); HL("Mono Bass: Mono below 120 Hz"); break;
    case 22u: case 23u: HL("SAVE held: Favorite on, off"); break;
    case 24u:
        HL("SAVE held: Write to the slot");
        HL("SEL: Load the slot");
        HL("Black keys: A to K");
        HL("White keys: L to Z, space");
        break;
    case V_ARP: HL("PLAY held: Hold the notes"); break;
    case 27u: HL("Last Stop: Why it restarted"); break;
    case 28u: HL("MIDI Learn: Turn a knob, send a CC"); HL("CC 1 wheel, 74 Cutoff, 71 Resonance"); break;
    default: break;
    }
    HL("OCT- + OCT+: Panic (all notes off)");
    if (win || vi == V_SEQ || vi == V_DRUM) HL("SAVE held + OCT- / OCT+: Undo / redo");   /* (OCT held alone: the pages, the mutes) */
    else HL("OCT- / OCT+ held: Undo / redo");
#undef KN
#undef HL
    return n;
}
