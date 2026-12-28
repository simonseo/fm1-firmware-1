/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB's knobs, tested on the browser build's firmware with the panel driven as hands would (tests/run_knobs.sh):
 *   K1..K4    each turns the row it is marked on, on every page, scrolled or not
 *   SELECT    scrolls: no value changes, the view stays
 *   ALGO      the tabs, both ways, the same round as the page's button: no value changes
 *   the holds how long each takes, and what it does; SEQ's RANDOM never goes over a pattern of the user's
 *   PRESETS   the next sound, or on SEQ the next pattern: one of the user's is never written over
 *   the rows that erase or record: one long spin never does it (a turn, a stop, a turn again)
 *   the help and hint lines fit the screen in every font; the help has one control to a line, K1 to K4 first, in order
 *   settings saved with the LANGUAGE byte (until 1.2.21b) load, each one in its place
 *   the start is HOME, with the reason of an unwanted stop
 *   the favourites and MORPH sounds of an older firmware still point at the same sounds, with factory sounds added
 * Prints each failure; exits 1 if there is any. */
#include "../firmware/src/ksub.c"
#include <stdio.h>

static int bad;
#define CK(ok, ...) do { if (!(ok)) { bad++; printf("BAD  "); printf(__VA_ARGS__); puts(""); } } while (0)
#define NVIEW ((int)(sizeof VIEWS / sizeof VIEWS[0]))

/* ---- the panel */
static void ms(uint32_t n) { uint32_t t = fm1_ms; while (fm1_ms - t < n) { ksub_audio(); ksub_step(); } }
static void tap(uint32_t b) { ksub_button(b, 1); ms(60); ksub_button(b, 0); ms(60); }
static void turn(uint32_t e, int32_t d) { ksub_turn(e, d); ms(40); }
static void go(uint32_t vi)                     /* a view, by its number */
{
    uint32_t pg = 0;
    while (pg + 1u < NPAGE && PAGE_V0[pg + 1u] <= vi) pg++;
    page = (uint8_t)pg; vcur[pg] = (uint8_t)(vi - PAGE_V0[pg]); win = 0;
}
static int where(void) { return win == 3u ? page * 100 + 50 : win ? 1000 + win : page * 100 + vcur[page] * 2 + (C3_ON ? 1 : 0); }
static void to_win(uint32_t w) { int i; for (i = 0; i < 9 && win != w; i++) turn(ENC_ALGORITHM, 1); CK(win == w, "ALGO does not reach window %u", w); }

/* ---- what may not change by itself */
static uint32_t hash(const void *p, uint32_t n, uint32_t h) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
static uint32_t song(void) { return hash(pname, 12, hash(&dk, sizeof dk, hash(&perf, sizeof perf, 2166136261u))); }
static uint32_t vals(void)
{
    uint32_t h = hash(patch, NP_MAX, song()), i;
    h = hash(&set, sizeof set, h); h = hash(&pl, sizeof pl, h);
    h = hash(&mx_x, 1, h); h = hash(&mx_y, 1, h); h = hash(&ab_amt, 1, h);
    for (i = 0; i < sizeof LV_IT; i++) { int32_t v = item_get(LV_IT[i]); h = hash(&v, sizeof v, h); }
    return h;
}
static uint32_t locks(void) { return hash(&pl, sizeof pl, 1); }
static char nm[14];
static void name_note(void) { memcpy(nm, pname, sizeof nm); }
static int name_same(void) { return str_eq(nm, pname); }

/* ---- K1..K4 on every row of every view */
static void ask_row(uint32_t vi, uint32_t q)    /* a row that erases, pastes or records */
{
    uint32_t id = VIEWS[vi].it[q], k = ENC_KNOB1 + (q & 3u), s0;
    int32_t d = id == G_SQ_COPY ? -1 : 1, z;
    if (id == G_SQ_COPY) sq_clip = 5;
    if (id == G_CLEAR) { sq_fp(perf.cur % SQ_NPAT, 0)[0] |= SF_ON; dk_pp()->on[0] |= 1u; }   /* (something to erase) */
    s0 = song();
    for (z = 0; z < 25; z++) turn(k, d);
    CK(!rs_want && song() == s0, "%s (view %u): one long spin does it", item_name(id), vi);
    CK(cursor[vi] == q && (clr_arm || new_arm || sq_paste_arm || id == G_RS_GO), "%s (view %u): does not ask", item_name(id), vi);
    ms(3200); turn(k, d);
    CK(!rs_want && song() == s0, "%s (view %u): done by a turn 3 s later", item_name(id), vi);
    ms(600); turn(ENC_KNOB1 + ((q + 1u) & 3u), 1);
    s0 = song(); turn(k, d);
    CK(!rs_want && song() == s0, "%s (view %u): done after another knob", item_name(id), vi);
    ms(600); turn(k, d);
    CK(rs_want || song() != s0, "%s (view %u): not done when turned again", item_name(id), vi);
    if (rs_want) { turn(k, -1); CK(!rs_want, "BOUNCE does not stop at once"); }
    ms(3200);
}
static void test_rows(void)
{
    uint32_t vi, q, n = 0;
    for (vi = 0; vi < (uint32_t)NVIEW; vi++) {
        const view_t *v = &VIEWS[vi];
        for (q = 0; q < v->n; q++) {
            uint32_t id = v->it[q], k = q & 3u, e = ENC_KNOB1 + k;
            int32_t was;
            go(vi); cursor[vi] = (uint8_t)(q & ~3u); n++;
            if (v->lay == LY_SAVE || v->lay == LY_PRESET) { CK(vrow(v, k) == I_NONE, "view %u: a list with rows", vi); continue; }
            CK(vrow(v, k) == id && str_eq(ksub_knob_label(k), row_sname(v, id)), "view %u row %u: K%u is on something else", vi, q, k + 1u);
            if (row_ask(id)) { ask_row(vi, q); continue; }
            if (id == G_CPU || id == G_RST || id == G_MIDIMON || id == G_MLEARN || id == G_MMAP) continue;   /* (shown, or a mode) */
            was = item_get(id);
            turn(e, 3); if (item_get(id) == was) turn(e, -3);
            CK(cursor[vi] / 4u == q / 4u, "view %u row %u: the page scrolled", vi, q);
            if (item_get(id) == was) printf("     (view %u, %s: does not move from %d here)\n", vi, item_name(id), was);
        }
        cursor[vi] = 0;
    }
    printf("rows      %u\n", n);
}

/* ---- the tabs: the page's button and ALGO go the same round; SELECT and PRESETS stay in the view. In SHIFT the six
 * 3-column pages are one round of ALGO's, each page's button opens its own and stays there; the others are as in CLASSIC */
static void test_tabs(void)
{
    static const struct { uint32_t b; const char *n; int tabs; } P[] = {
        {BTN_EDIT, "EDIT", 5}, {BTN_ENV, "ENV", 2}, {BTN_LFO, "LFO", 5}, {BTN_FX, "FX", 5},
        {BTN_GLO, "GLO", 3}, {BTN_SEQ, "SEQ", 4}, {BTN_SAVE, "SAVE", 3}, {BTN_SEL, "SEL", 6}, {BTN_HOME, "HOME", 2}};
    static const struct { uint32_t b, pg; } S[6] = {{BTN_HOME, PG_PLAY}, {BTN_FX, PG_FX}, {BTN_SEL, PG_FILT}, {BTN_ENV, PG_ENV}, {BTN_LFO, PG_LFO}, {BTN_EDIT, PG_BASS}};
    int ui, i, k;
    for (ui = 0; ui < 2; ui++) for (i = 0; i < 9; i++) {
        int n = P[i].tabs, a[8];
        if (ui && P[i].b != BTN_GLO && P[i].b != BTN_SEQ && P[i].b != BTN_SAVE) continue;
        set.ui = (uint8_t)ui;
        tap(BTN_EDIT); tap(BTN_HOME);
        if (P[i].b == BTN_HOME) { tap(BTN_EDIT); tap(BTN_HOME); } else tap(P[i].b);
        for (k = 0; k < n; k++) { a[k] = where(); if (k + 1 < n) tap(P[i].b); }
        tap(P[i].b);
        CK(where() == a[0], "%s ui %d: the button does not come round", P[i].n, ui);
        for (k = 1; k <= n; k++) { uint32_t h = vals(); turn(ENC_ALGORITHM, 1); CK(where() == a[k % n] && (P[i].b == BTN_SAVE || vals() == h), "%s ui %d: ALGO right, step %d: at %d", P[i].n, ui, k, where()); }   /* (SAVE: the name loses its last spaces) */
        for (k = n - 1; k >= 0; k--) { turn(ENC_ALGORITHM, -1); CK(where() == a[k], "%s ui %d: ALGO left, step %d: at %d", P[i].n, ui, k, where()); }
        for (k = 0; k < n; k++) {
            uint32_t h = vals();
            turn(ENC_SELECT, 2); turn(ENC_SELECT, -1); turn(ENC_SELECT, -1);
            CK(win == 8u || vals() == h, "%s ui %d tab %d: SELECT changed a value", P[i].n, ui, k);   /* (PIANO ROLL: it moves the step) */
            CK(where() == a[k], "%s ui %d tab %d: SELECT left the view", P[i].n, ui, k);
            name_note(); h = vals();
            if (save_view()) { turn(ENC_ALGORITHM, 1); continue; }   /* (a name being typed) */
            turn(ENC_PRESETS, 1);
            CK(where() == a[k], "%s ui %d tab %d: PRESETS left the view", P[i].n, ui, k);
            if (P[i].b == BTN_SEQ) CK(vals() != h && (vidx() == V_GROOVE || name_same()), "SEQ tab %d: PRESETS is not on the patterns", k);
            else CK(!name_same(), "%s ui %d tab %d: PRESETS does not change the sound", P[i].n, ui, k);
            turn(ENC_ALGORITHM, 1);
        }
    }
#define ON3(k) (C3_ON && !win && page == S[k].pg)
    tap(BTN_GLO);
    for (i = 0; i < 6; i++) {
        uint32_t h = vals();
        tap(S[i].b); CK(ON3(i), "SHIFT: button %d opens %d", i, where());
        tap(S[i].b); CK(ON3(i), "SHIFT: button %d again goes to %d", i, where());
        for (k = 1; k <= 6; k++) { turn(ENC_ALGORITHM, 1); CK(ON3((i + k) % 6), "SHIFT: ALGO right from %d, step %d: at %d", i, k, where()); }
        for (k = 5; k >= 0; k--) { turn(ENC_ALGORITHM, -1); CK(ON3((i + k) % 6), "SHIFT: ALGO left from %d, step %d: at %d", i, k, where()); }
        turn(ENC_SELECT, 3); turn(ENC_SELECT, -3); CK(ON3(i) && vals() == h, "SHIFT: SELECT on %d", i);
        name_note(); turn(ENC_PRESETS, 1); CK(ON3(i) && !name_same(), "SHIFT: PRESETS on %d", i);
        win_go(6); ms(40); tap(S[i].b); CK(ON3(i), "SHIFT: button %d from the FX pads: at %d", i, where());
        tap(BTN_SEQ); CK(!C3_ON && vidx() == V_SEQ && !win, "SHIFT: SEQ from %d: at %d", i, where());
        tap(BTN_ARP); CK(!C3_ON && vidx() == V_ARP, "SHIFT: ARP: at %d", where());
        tap(S[i].b); CK(ON3(i), "SHIFT: button %d from the ARP: at %d", i, where());
    }
#undef ON3
    set.ui = 0; tap(BTN_GLO); tap(BTN_HOME);
}

/* ---- PRESETS on SEQ */
static uint32_t slot(int dr, uint32_t k)        /* what a pattern holds (a rest: nothing) */
{
    uint32_t h = 1, i;
    if (dr) return hash(dk.pat[k].on, DK_MAX, 1);
    for (i = 0; i < SQ_MAX; i++) if (*sq_fp(k, i) & SF_ON) h = (h ^ i ^ (uint32_t)*sq_np(k, i) << 8 ^ (uint32_t)*sq_fp(k, i) << 16) * 16777619u;
    return h;
}
static void bass_wipe(uint32_t k) { uint32_t i; for (i = 0; i < SQ_MAX; i++) *sq_fp(k, i) = 0; }
static void pat_round(int dr)                   /* a whole round, then back: the user's patterns as they were */
{
    uint32_t np = dr ? DK_NPAT : SQ_NPAT, nl = dr ? NDKP : NSQP, s0[SQ_NPAT], kept = 0, lib = 0, own = 0, i, k;
    go(dr ? V_DRUM : V_SEQ);
    item_set(dr ? G_DK_PAT : G_SQ_PAT, 0);
    for (k = 0; k < np; k++) { s0[k] = slot(dr, k); kept += !pat_empty(dr, k); }
    for (i = 0; i < kept + nl; i++) {
        uint32_t sel, cur;
        turn(ENC_PRESETS, 1);
        sel = dr ? dk_psel : sq_psel; cur = dr ? dk.cur : perf.cur;
        if (sel) lib++; else own++;
        CK(!pat_empty(dr, cur), "%s: stops on an empty pattern", dr ? "drums" : "bass");
        for (k = 0; k < np; k++) CK(slot(dr, k) == s0[k] || (k == cur && sel), "%s: pattern %u was written over", dr ? "drums" : "bass", k + 1u);
    }
    CK(own == kept && lib == nl, "%s: a round is %u of %u kept, %u of %u in the library", dr ? "drums" : "bass", own, kept, lib, nl);
    for (i = 0; i < kept + nl + 3u; i++) turn(ENC_PRESETS, -1);
    if (dr ? dk_psel : sq_psel) item_set(dr ? G_DK_PRE : G_SQ_PRESET, 0);
    for (k = 0; k < np; k++) CK(slot(dr, k) == s0[k], "%s: pattern %u is not as it was", dr ? "drums" : "bass", k + 1u);
}
static void test_patterns(void)
{
    uint32_t k, i, at, s1, s4, sa, h, all[SQ_NPAT];
    dk_defaults(); item_set(G_DK_PAT, 2); item_set(G_DK_PRE, 4); dk_edited(); item_set(G_DK_PAT, 0);   /* one drum pattern kept, two of the bass */
    for (k = 0; k < SQ_NPAT; k++) if (k != 1u && k != 4u) bass_wipe(k);
    sq_edited();
    pat_round(0); pat_round(1);
    /* a library pattern changed by hand stays */
    go(V_SEQ); item_set(G_SQ_PAT, 1); s1 = slot(0, 1); s4 = slot(0, 4);
    for (i = 0; i < 9u && !sq_psel; i++) turn(ENC_PRESETS, 1);
    at = perf.cur;
    *sq_np(at, 0) += 1; *sq_fp(at, 0) |= SF_ON; sq_edited(); sa = slot(0, at);
    for (i = 0; i < 12u; i++) turn(ENC_PRESETS, 1);
    CK(slot(0, at) == sa && slot(0, 1) == s1 && slot(0, 4) == s4, "a library pattern changed by hand is lost");
    if (sq_psel) item_set(G_SQ_PRESET, 0);
    /* no empty pattern: only the user's, and GROOVE does nothing */
    for (k = 0; k < SQ_NPAT; k++) *sq_fp(k, 3) |= SF_ON;
    sqx_mark();
    for (k = 0; k < SQ_NPAT; k++) all[k] = slot(0, k);
    for (i = 0; i < 40u; i++) { turn(ENC_PRESETS, 1); CK(!sq_psel, "all full: a library pattern shows"); }
    for (k = 0; k < SQ_NPAT; k++) CK(slot(0, k) == all[k], "all full: pattern %u was written over", k + 1u);
    go(V_GROOVE); h = vals(); turn(ENC_PRESETS, 1);
    CK(vals() == h, "all full: GROOVE wrote something");
    /* GROOVE keeps what was there, and what was changed since */
    for (k = 2; k < SQ_NPAT; k++) bass_wipe(k);
    grp_cur = 0; item_set(G_SQ_PAT, 0); item_set(G_DK_PAT, 2);
    all[0] = slot(0, 0); all[1] = slot(0, 1); all[2] = slot(1, 2);
    for (i = 0; i < 30u; i++) turn(ENC_PRESETS, 1);
    CK(slot(0, 0) == all[0] && slot(0, 1) == all[1] && slot(1, 2) == all[2], "GROOVE over a pattern kept");
    at = perf.cur; *sq_fp(at, 5) ^= SF_ON; sq_edited(); sa = slot(0, at);
    turn(ENC_PRESETS, 1);
    CK(slot(0, at) == sa && perf.cur != at, "GROOVE over one changed by hand");
}

/* ---- the pages with knobs of their own */
static int moves(uint32_t id, uint32_t e, int32_t d) { int32_t v = item_get(id); turn(e, d); if (item_get(id) == v) turn(e, -d); return item_get(id) != v; }
static void test_pages(void)
{
    uint32_t h;
    int32_t v, x, y;
    int i;
    tap(BTN_EDIT); tap(BTN_HOME);
    turn(ENC_SELECT, 4); CK(moves(MS_VOL, ENC_KNOB4, -3) && where() == 0, "HOME: K4 is not VOLUME on the second four");
    turn(ENC_ALGORITHM, 1); turn(ENC_ALGORITHM, 1); CK(where() == 0 && !cursor[0], "HOME does not open on its first four");
    tap(BTN_ARP); i = where(); turn(ENC_ALGORITHM, 1); CK(where() == i, "ARP: ALGO left the page");
    name_note(); turn(ENC_PRESETS, 1); CK(!name_same() && vidx() == V_ARP, "ARP: PRESETS");
    /* SAVE */
    tap(BTN_SAVE);
    for (i = 0; i < 4 && !save_view(); i++) turn(ENC_ALGORITHM, 1);
    CK(save_view(), "SAVE: ALGO does not reach SAVE PATCH");
    for (i = 0; i < 4; i++) {                   /* the button and ALGO go right through the top bar: SAVE PATCH, BANK A, B, round */
        static const uint8_t V[4] = {2, 0, 1, 2};
        tap(BTN_EDIT); tap(BTN_SAVE);
        for (x = 0; x < i; x++) tap(BTN_SAVE);
        CK(page == PG_PRE && vcur[PG_PRE] == V[i], "SAVE pressed %d times: view %u", i + 1, vcur[PG_PRE]);
        ms(200); CK((fb[21 * 240 + 43] == K_LIME) == (i % 3 == 0), "SAVE pressed %d times: the first tab is %s", i + 1, i % 3 ? "lit" : "not lit");
        tap(BTN_EDIT); tap(BTN_SAVE); turn(ENC_ALGORITHM, i);
        CK(vcur[PG_PRE] == V[i], "SAVE, ALGO %d right: view %u", i, vcur[PG_PRE]);
    }
    name_note(); turn(ENC_PRESETS, 1); CK(name_same(), "SAVE PATCH: PRESETS lost the name");
    CK(moves(P_STYLE, ENC_KNOB4, 1), "SAVE PATCH: K4 is not STYLE");
    turn(ENC_SELECT, 4); h = vals(); turn(ENC_KNOB2, 2); turn(ENC_KNOB4, 2); CK(vals() == h, "SAVE PATCH, NEW: K2 or K4 did something");
    for (i = 0; i < 20; i++) turn(ENC_KNOB1, -1);
    CK(vals() == h && new_arm == 1u, "NEW PRESET: one long spin does it");
    ms(600); turn(ENC_KNOB1, -1); CK(vals() != h, "NEW PRESET: not done when turned again");
    /* FX PADS */
    tap(BTN_HOME); win_go(6);
    turn(ENC_ALGORITHM, 1); CK(win == 6u, "FX PADS: ALGO left the page");
    v = set.pquant; turn(ENC_SELECT, 1); turn(ENC_KNOB1, 2); CK(set.pquant != v, "FX PADS: K1 is not QUANTIZE");
    h = vals(); turn(ENC_KNOB3, 3); CK(vals() == h, "FX PADS, QUANTIZE: K3 did something");
    turn(ENC_SELECT, -1); CK(moves(F_RES, ENC_KNOB2, 9), "FX PADS: K2 is not RESONANCE");
    pad_mask = 1u << PB_SAT | 1u << PB_CRUSH; pad_apply(); turn(ENC_PRESETS, 1);
    CK(!pad_ov && !(patch[DR_AMT] == 110 && patch[DR_MIX] == 127 && patch[CR_BITS] == 24), "FX PADS: a held effect went into the next sound");
    /* the SEL windows */
    win = 0; tap(BTN_EDIT); tap(BTN_HOME); tap(BTN_SEL); to_win(7);
    CK(moves(G_MC1 + 2, ENC_KNOB3, 9), "PERFORM: K3");
    turn(ENC_SELECT, 5); x = mx_x; y = mx_y; turn(ENC_KNOB1, 20); turn(ENC_KNOB2, -9);
    CK(mx_x == x + 20 && mx_y == y - 9, "PERFORM: K1 and K2 are not X and Y");
    to_win(2);
    h = vals(); turn(ENC_SELECT, 5); CK(vals() == h && mc_pos >> 1 == 5, "MACROS: SELECT");
    turn(ENC_KNOB1, 3); CK(perf.mc_dst[5] && perf.mc_amt[5], "MACROS: K1 is not the target");
    v = perf.mc_amt[5]; turn(ENC_KNOB2, -6); CK(perf.mc_amt[5] != v, "MACROS: K2 is not the amount");
    CK(moves(G_MC1 + 1, ENC_KNOB4, 7), "MACROS: K4 does not turn the macro");
    h = vals(); turn(ENC_KNOB3, 1); CK(mc_pos == 16 && vals() == h, "MACROS: K3 is not the next macro");
    to_win(1);
    turn(ENC_SELECT, 5); turn(ENC_KNOB1, 5); CK(win_cur == 4, "FX LIVE: K1 on the second page");
    h = vals(); turn(ENC_KNOB4, 5); CK(vals() == h, "FX LIVE: K4 has nothing there");
    to_win(5); to_win(4);
}

/* ---- something held: the knobs are its own, and letting go is not a press */
static void test_held(void)
{
    uint32_t h;
    int a;
    go(V_DRUM); cursor[V_DRUM] = 0;
    ksub_keys(1u << PK_WHITE[3]); ms(60);
    h = vals(); turn(ENC_SELECT, 1); turn(ENC_ALGORITHM, 1); turn(ENC_PRESETS, 1);
    CK(vals() == h && vidx() == V_DRUM, "a step held: SELECT, ALGO or PRESETS did something");
    turn(ENC_KNOB1, 2); CK(vals() != h, "a step held: K1 is not RATCHET");
    h = vals(); turn(ENC_KNOB2, 9); CK(vals() != h, "a step held: K2 is not ECHO");
    h = vals(); turn(ENC_KNOB3, 9); CK(vals() == h, "a step held, second page: K3 did something");
    turn(ENC_SELECT, -1); turn(ENC_KNOB3, 9); CK(vals() != h, "a step held: K3 is not DECAY");
    ksub_keys(0); ms(60);
    CK(dk_pp()->on[dk_cur / 16 * 16 + 3] >> dk_trk & 1, "a step locked went off when let go");
    tap(BTN_HOME); tap(BTN_EDIT);
    ksub_button(BTN_LFO, 1); ms(80); h = vals(); turn(ENC_ALGORITHM, 1); ksub_button(BTN_LFO, 0); ms(60);
    CK(page != PG_LFO && vals() == h, "LFO held + ALGO: letting go opened LFO");
    go(0); cursor[0] = 0; a = where();
    ksub_button(BTN_LFO, 1); ms(80); h = vals(); turn(ENC_KNOB1, 5); ksub_button(BTN_LFO, 0); ms(60);
    CK(vals() != h && where() == a, "LFO held + K1: no quick assign");
    seq_play(1); tap(BTN_EDIT); tap(BTN_HOME); ms(200);
    ksub_button(BTN_REC, 1); ms(100);
    h = locks(); turn(ENC_SELECT, 1); CK(cursor[0] == 1 && locks() == h, "REC held + SELECT");
    turn(ENC_KNOB1, 3); CK(locks() != h, "REC held + K1: no automation");
    ksub_button(BTN_REC, 0); ms(50); seq_play(0);
}

static int has(const char *s, const char *w) { for (; *s; s++) { uint32_t i = 0; while (w[i] && s[i] == w[i]) i++; if (!w[i]) return 1; } return 0; }
/* ---- the holds: 2 s each (the help 1 s), not a moment before; HOME SHIFT or CLASSIC, on PLAY; OCT alone nothing; SEQ a new pattern, never over the user's */
static void press(uint32_t b, uint32_t t) { ksub_button(b, 1); ms(t); }
static void let(uint32_t b) { ksub_button(b, 0); ms(60); }
static void test_holds(void)
{
    static const uint32_t FROM[] = {BTN_EDIT, BTN_ENV, BTN_SEL, BTN_SEQ, BTN_LFO, BTN_FX, BTN_ARP, BTN_SAVE, BTN_GLO, BTN_HOME};
    static const uint32_t PB[] = {BTN_HOME, BTN_EDIT, BTN_FX, BTN_SEQ, BTN_GLO};
    uint32_t i, k, h, ui, own;
    set.ui = 0;
    for (i = 0; i < 20u; i++) {                 /* (each page in both modes) */
        uint32_t u = set.ui;
        tap(BTN_EDIT); tap(BTN_HOME); tap(FROM[i % 10u]);
        press(BTN_HOME, 1900); CK(set.ui == u, "HOME held 1.9 s: changed mode"); ms(200);
        CK(set.ui == !u && page == PG_PLAY && !win && !vcur[PG_PLAY] && !!C3_ON == !u, "HOME held from %u: mode %u, at %d", i, set.ui, where());
        let(BTN_HOME); CK(set.ui == !u && page == PG_PLAY && !win, "HOME let go: at %d", where());
        if (i == 9u) press(BTN_HOME, 2100), let(BTN_HOME);
    }
    for (ui = 0; ui < 2u; ui++) {
        set.ui = (uint8_t)ui; tap(BTN_EDIT); tap(BTN_HOME);
        press(BTN_GLO, 900); CK(!help_on, "GLO held 0.9 s: the help"); ms(200); CK(help_on, "GLO held 1.1 s: no help"); let(BTN_GLO); tap(BTN_EDIT); CK(!help_on, "the help stays");
        tap(BTN_HOME); press(BTN_FX, 1900); CK(win != 6u, "FX held 1.9 s"); ms(200); CK(win == 6u, "FX held 2.1 s: no pads"); let(BTN_FX); tap(BTN_HOME);
        turn(ENC_KNOB1, 3); ms(1600); h = vals();
        for (k = 0; k < 2u; k++) { uint32_t b = k ? BTN_OCT_UP : BTN_OCT_DOWN; press(b, 4000); CK(vals() == h && !toast_ms, "OCT held alone did something"); let(b); CK(vals() == h, "OCT held, let go"); }
        press(BTN_OCT_DOWN, 3000); turn(ENC_KNOB1, 2); CK(vals() != h, "OCT- held 3 s + K1: nothing"); let(BTN_OCT_DOWN);
        if (ui) { h = (uint32_t)patch[COL3[0].id[1][0]]; press(BTN_OCT_DOWN, 3000); turn(ENC_KNOB1, h ? -1 : 1); CK((uint32_t)patch[COL3[0].id[1][0]] != h, "SHIFT, OCT- held 3 s + K1: not the middle column"); let(BTN_OCT_DOWN); }
        ms(1600); h = hash(patch, NP_MAX, 1); turn(ENC_KNOB1, 5); ms(100);
        ksub_button(BTN_SAVE, 1); ms(80); tap(BTN_OCT_DOWN); CK(hash(patch, NP_MAX, 1) == h, "SAVE held + OCT-: no undo"); tap(BTN_OCT_UP); CK(hash(patch, NP_MAX, 1) != h, "SAVE held + OCT+: no redo"); let(BTN_SAVE);
        tap(BTN_ENV);
        for (i = 0; i < 5u; i++) {              /* (a page's button held: the knobs stay on the page shown) */
            int8_t a = patch[AE_A], c = patch[F_CUT];
            press(PB[i], 100); turn(ENC_KNOB1, a > 60 ? -2 : 2); CK(patch[AE_A] != a && patch[F_CUT] == c, "button %u held + K1: not the page shown", PB[i]);
            ms(500); turn(ENC_KNOB1, 1); ms(2500); let(PB[i]); CK(page == PG_ENV && !help_on && !win, "button %u held + K1: at %d", PB[i], where());
        }
        for (i = 0; i < 3u; i++) {              /* RANDOM on SEQ BASS, DRUMS, GROOVE, then from HOME */
            static const uint8_t V[3] = {V_SEQ, V_DRUM, V_GROOVE};
            uint32_t s0[SQ_NPAT], d0[DK_NPAT], f = 0;
            int8_t p0[NP_MAX];
            tap(BTN_HOME); if (V[i] != V_SEQ) go(V[i]); else tap(BTN_SEQ);
            memcpy(p0, patch, NP_MAX);
            if (V[i] != V_DRUM && pat_room(0, perf.cur) == SQ_NPAT) bass_wipe(SQ_NPAT - 1u);
            if (V[i] != V_SEQ && pat_room(1, dk.cur) == DK_NPAT) memset(dk.pat[DK_NPAT - 1u].on, 0, sizeof dk.pat[0].on);
            for (k = 0; k < SQ_NPAT; k++) s0[k] = slot(0, k);
            for (k = 0; k < DK_NPAT; k++) d0[k] = slot(1, k);
            for (own = 0; own < 3u; own++) {
                uint32_t b = perf.cur, d = dk.cur, hb0 = slot(0, b), hd0 = slot(1, d);
                press(BTN_SEQ, 2100); let(BTN_SEQ);
                CK(V[i] == V_DRUM ? slot(0, b) == hb0 && perf.cur == b : slot(0, perf.cur) != hb0 && !sq_empty(perf.cur), "SEQ held, view %u: the bass pattern", V[i]);
                CK(V[i] == V_SEQ ? slot(1, d) == hd0 && dk.cur == d : slot(1, dk.cur) != hd0 && !pat_empty(1, dk.cur), "SEQ held, view %u: the drum pattern", V[i]);
                if (own) CK(perf.cur == b && dk.cur == d, "SEQ held again: another pattern taken");
                CK(vidx() == V[i], "SEQ held: at %d", where());
                if (V[i] != V_DRUM) CK(str_eq(sq_name(perf.cur), "RANDOM"), "SEQ held: the pattern is called %s", sq_name(perf.cur));
            }
            for (k = 0; k < SQ_NPAT; k++) f += slot(0, k) != s0[k] && k != perf.cur;
            for (k = 0; k < DK_NPAT; k++) f += slot(1, k) != d0[k] && k != dk.cur;
            CK(!f, "SEQ held, view %u: a pattern of the user's was written over", V[i]);
            CK(!memcmp(p0, patch, NP_MAX), "SEQ held, view %u: the sound changed", V[i]);
        }
        for (k = 0; k < SQ_NPAT; k++) if (sq_empty(k)) *sq_fp(k, 0) = SF_ON;   /* (none empty: it says so) */
        *sq_np(perf.cur, 0) ^= 1u;              /* (the last one changed: it is the user's now) */
        tap(BTN_HOME); h = song(); press(BTN_SEQ, 2100); let(BTN_SEQ); CK(song() == h && has(toast_txt, "No empty"), "SEQ held, no empty pattern: %s", toast_txt);
        for (k = 1; k < SQ_NPAT; k++) bass_wipe(k);
    }
    for (i = 0; i < 8u; i++) {                  /* (the dice as at power-on, SEQ held at another moment: another bass line) */
        static uint32_t seen[8];
        ui_rng = 0x2545F491u; ms(50u + 13u * i); press(BTN_SEQ, 2100); let(BTN_SEQ); seen[i] = slot(0, perf.cur);
        for (k = 0; k < i; k++) CK(seen[k] != seen[i], "SEQ held after power-on: line %u is line %u again", i, k);
    }
    set.ui = 0; tap(BTN_EDIT); tap(BTN_HOME);
}

/* ---- the lines of the help and the hints, in the three fonts, loupe off and on */
static void fits(const char *s) { CK(g_text_w(g_fit(T_XS, s, 196), s) <= 196, "too wide (font %u, loupe %u): %s", set.font, set.zoom, s); }
/* one control to a line, K1 to K4 first and in order, each on what its knob is on; OCT- and OCT+ alone may share one */
static void help_order(uint32_t k, const char **l, uint32_t m)
{
    static const char *const W[] = {"K1", "K2", "K3", "K4", "SELECT", "PRESETS", "ALGO"};
    uint32_t i, j, q = 0, end = 0;
    for (i = 1; i < m; i++) {
        uint32_t c = 0;
        if (l[i][0] == 'K' && l[i][1] >= '1' && l[i][1] <= '4' && l[i][2] == ':') {
            CK(!end && (uint32_t)(l[i][1] - '1') == q, "help %u: \"%s\" is out of order", k, l[i]); q++;
            CK(ksub_knob_label(q - 1u)[0], "help %u: \"%s\" is on a knob with nothing", k, l[i]);
        } else if (l[i][0] != ' ' && !(l[i][0] == 'K' && l[i][3] <= 'Z')) end = 1;
        for (j = 0; j < sizeof W / sizeof W[0]; j++) c += (uint32_t)has(l[i], W[j]);
        CK(c <= 1u || has(l[i], "held + "), "help %u: two controls on \"%s\"", k, l[i]);
        CK(!has(l[i], "\xB7"), "help %u: two things on \"%s\"", k, l[i]);
    }
    if (k < (uint32_t)NVIEW) for (j = 0; j < 4u; j++) if (vrow(&VIEWS[k], j) != I_NONE) CK(str_eq(l[1u + j] + 4, help_kname(vrow(&VIEWS[k], j))), "help %u: K%u says \"%s\"", k, j + 1u, l[1u + j]);
}
/* the SELECTED block: what the setting is, what its value means, why it is not heard, LFO and ENV held, what moves it:
 * each row fits, none is left unsaid; returns how many rows there are, how many on its value in *vr */
static uint32_t help_rows(uint32_t id, uint32_t *vr)
{
    uint32_t i, n;
    if (vr) *vr = 0;
    if (id == I_NONE) return 0;
    CK(help_item_desc(id)[0], "help on %s: nothing said", help_kname(id));
    n = help_sel_rows(id, 0, 0);
    CK(n && n < 40u, "help on %s: %u rows", help_kname(id), n);
    for (i = 0; i < n; i++) {
        char b[80];
        uint32_t k;
        memset(b, 0x7F, sizeof b); b[0] = 0;
        CK(help_sel_rows(id, i, b) == n, "help on %s: the rows change", help_kname(id));
        for (k = 0; k < sizeof b && b[k]; k++) {}
        CK(k && k < 64u, "help on %s: row %u empty or too long", help_kname(id), i);
        if (k && k < 64u) CK(g_text_w(T_XS, b) <= 196, "help on %s: too wide (font %u, loupe %u): %s", help_kname(id), set.font, set.zoom, b);
    }
    if (vr) {                                   /* (the rows without the value's, taken off) */
        hrow_t h = {0, 0, 0, 0, 0};
        help_value(&h, id); *vr = h.n;
    }
    return n;
}
/* every value of every setting of a sound, and of the lists elsewhere, is explained in words */
static void help_values(void)
{
    static const uint16_t G[] = {G_AR_MODE, G_AR_GATE, G_SQ_GATE, G_SQ_PROB, G_DK_PROB, G_SQ_SWING, G_GR_DENS, G_GR_BDENS, G_GR_BOCT, G_DK_KSAT, G_DK_SNAP, G_CLOCK, G_MIDICH, G_L3_SHP};
    uint32_t id, i, vr;
    int32_t v, lo, hi;
    for (id = 0; id < NP; id++) {
        int8_t k = patch[id];
        if (!help_item_desc(id)[0]) continue;   /* (not on any page) */
        for (v = PD[id].lo; v <= PD[id].hi; v++) {
            patch[id] = (int8_t)v; help_rows(id, &vr);
            if (id != DL_TIME || v) CK(vr, "help on %s: nothing on the value %d", help_kname(id), v);
        }
        patch[id] = k;
    }
    for (i = 0; i < sizeof G / sizeof G[0]; i++) {
        item_range(G[i], &lo, &hi);
        for (v = lo; v <= hi; v++) CK(help_val(G[i], v), "help on %s: nothing on the value %d", help_kname(G[i]), v);
    }
}
/* names and values are in Title Case: four capitals in a row only in ADSR, MIDI, the buttons, and the names of sounds and patterns */
static void caps(const char *s, const char *of, uint32_t id)
{
    static const char *const OK[] = {"MIDI", "ADSR"};
    uint32_t i, n = 0;
    for (i = 0; i < 2u; i++) if (has(s, OK[i])) return;
    for (; *s; s++) { n = *s >= 'A' && *s <= 'Z' ? n + 1u : 0u; if (n == 4u) { CK(0, "still in capitals: %s of setting %u", of, id); return; } }
}
static void test_case(void)
{
    char b[64];
    uint32_t id, i;
    int32_t v;
    for (i = 0; i < (uint32_t)NVIEW; i++) for (id = 0; id < VIEWS[i].n; id++) { caps(item_name(VIEWS[i].it[id]), "name", VIEWS[i].it[id]); caps(item_sname(VIEWS[i].it[id]), "knob", VIEWS[i].it[id]); }
    for (id = 0; id < NP; id++) {
        int8_t k = patch[id];
        for (v = PD[id].lo; v <= PD[id].hi; v++) { patch[id] = (int8_t)v; b[0] = 0; item_text(id, b); caps(b, "value", id); }
        patch[id] = k;
    }
    for (id = 0; id < NENG; id++) { caps(ENG_TITLE[id], "engine", id); caps(ENG_SUB[id], "engine", id); }
    for (id = 0; id < ND; id++) caps(dst_name(id), "target", id);
}
static void help_rows0(uint32_t id) { uint32_t vr; help_rows(id, &vr); }
static void test_help(void)
{
    uint32_t f, z, k, c, i, m, f0 = set.font, z0 = set.zoom;
    for (z = 0; z < 2u; z++) for (f = 0; f < 3u; f++) {
        set.font = (uint8_t)f; set.zoom = (uint8_t)z;
        font_set(f, z);
        for (k = 0; k < (uint32_t)NVIEW + 10u; k++) {   /* (the views, then the windows) */
            uint32_t n = k < (uint32_t)NVIEW && VIEWS[k].n ? VIEWS[k].n : 1u;
            for (c = 0; c < n; c++) {
                const char *l[HELP_MAX];
                if (k < (uint32_t)NVIEW) { go(k); cursor[k] = (uint8_t)c; } else win = (uint8_t)(k - (uint32_t)NVIEW + 1u);
                m = help_lines(l);
                CK(m < HELP_MAX, "view %u: too many help lines", k);
                for (i = 0; i < m; i++) fits(l[i]);
                if (!z && !f) help_order(k, l, m);
                help_rows0(help_sel());
                {                               /* (SELECT gets to the last row, and no further) */
                    uint32_t tot = help_total(m);
                    help_on = 1; help_scroll = 0;
                    for (i = 0; i < 80u; i++) on_enc(ENC_SELECT, 1);
                    CK(help_scroll == (tot > HELP_VIS ? tot - HELP_VIS : 0u), "help %u: SELECT stops at %u of %u", k, help_scroll, tot);
                    help_on = 0; help_scroll = 0;
                }
            }
        }
        win = 0; set.ui = 1;                    /* (SHIFT: the 3 columns) */
        for (k = 0; k < NPAGE; k++) if (COL3[k].title) for (c = 0; c < 12u; c++) {
            const char *l[HELP_MAX];
            page = (uint8_t)k; vcur[k] = 0; c3_cur = (uint8_t)c;
            m = help_lines(l);
            for (i = 0; i < m; i++) fits(l[i]);
            help_rows0(help_sel());
            for (i = 0; i < 4u; i++) CK(str_eq(l[1u + i] + 4, help_kname(COL3[k].id[c >> 2][i])), "SHIFT help, page %u: K%u says \"%s\"", k, i + 1u, l[1u + i]);
        }
        set.ui = 0; go(0);
        help_values();
        for (k = 0; k < NENGO; k++) {           /* (what P1..P4 and the cutoff say goes with the engine and the filter) */
            int8_t e0 = patch[A_ENG];
            patch[A_ENG] = (int8_t)ENG_ORDER[k];
            help_rows0(A_P1); help_rows0(A_P2); help_rows0(A_P3); help_rows0(A_P4);
            patch[A_ENG] = e0;
        }
        for (k = 0; k < NFT; k++) { int8_t t0 = patch[F_TYPE]; patch[F_TYPE] = (int8_t)k; help_rows0(F_CUT); patch[F_TYPE] = t0; }
        for (k = 0; k < 2u; k++) { int8_t y0 = patch[L1_SYNC]; patch[L1_SYNC] = (int8_t)k; help_rows0(I_L1RATE); patch[L1_SYNC] = y0; }
        {                                       /* (all that can move one setting at once: a row each) */
            int8_t keep[NP_MAX], l3[NL3];
            uint32_t all, one;
            memcpy(keep, patch, sizeof keep); memcpy(l3, set.l3, sizeof l3);
            patch[L1_DEP] = patch[L2_DEP] = patch[ME_AMT] = patch[ST_DEP] = set.l3[L3_DEP] = patch[F_ENV] = 0;
            for (k = 0; k < 4u; k++) patch[M1_AMT + k * 3u] = 0;
            all = help_sel_rows(F_CUT, 0, 0); one = help_sel_rows(A_SEMI, 0, 0);
            patch[L1_DST] = patch[L2_DST] = patch[ME_DST] = patch[ST_DST] = set.l3[L3_DST] = D_CUT; patch[ST_ON] = 1;
            patch[L1_DEP] = patch[L2_DEP] = patch[ME_AMT] = patch[ST_DEP] = set.l3[L3_DEP] = patch[F_ENV] = -64;
            for (k = 0; k < 4u; k++) { patch[M1_SRC + k * 3u] = SR_VEL; patch[M1_DST + k * 3u] = D_CUT; patch[M1_AMT + k * 3u] = -64; }
            help_rows0(F_CUT);
            all = help_sel_rows(F_CUT, 0, 0) - all;
            CK(all == 10u, "help: %u rows on what moves the cutoff, not 10", all);
            patch[L1_DST] = D_PITCH;
            CK(help_sel_rows(A_SEMI, 0, 0) - one == 1u, "help: PITCH does not show on an oscillator's SEMI");
            memcpy(patch, keep, sizeof keep); memcpy(set.l3, l3, sizeof l3);
        }
    }
    set.font = (uint8_t)f0; set.zoom = (uint8_t)z0; font_set(f0, z0);
}

/* ---- the settings of an older firmware: a LANGUAGE byte after pquant */
static void test_settings(void)
{
    static const uint8_t N[] = {78, 62, 51, 45, 44, 43, 28};
    uint8_t keep[sizeof set], want[sizeof set], o[78], *t = (uint8_t *)&set;
    uint32_t at = (uint32_t)(&set.sync - t), i, k, m;
    memcpy(keep, t, sizeof set);
    for (k = 0; k < sizeof N; k++) {
        memcpy(t, keep, sizeof set);
        set.midich = 5; set.bpm10 = 1740; set.theme = 3; set.fav[2] = 0x5A; set.bri = 2; set.deep = 4; set.pquant = 4;
        set.sync = 1; set.l3[2] = 33; set.l3[4] = 21; set.fav2[1] = 0x3C; set.fav3[0] = 0x11; set.scale = 2; set.root = 7; set.click = 2;
        memcpy(want, t, sizeof set);
        memcpy(o, t, at); o[0] = 6; o[at] = 2; memcpy(o + at + 1u, t + at, sizeof o - at - 1u);
        settings_save(o, N[k]);
        memcpy(t, keep, sizeof set);
        ksub_init();
        m = N[k] <= at ? N[k] : N[k] - 1u;      /* (how many bytes it holds, once the LANGUAGE is out) */
        for (i = 1; i < m && i < sizeof set - 1u; i++)
            CK(t[i] == want[i] || i == 3u || &t[i] == &set.contrast, "settings of %u bytes: byte %u is %u, not %u", N[k], i, t[i], want[i]);
        for (; i < sizeof set - 1u; i++) CK(t[i] == keep[i] || &t[i] == &set.contrast, "settings of %u bytes: byte %u is not the default", N[k], i);
        CK(set.ver == SET_VER, "settings of %u bytes: not made new", N[k]);
        set.sync = 1; settings_write(); set.sync = 0; ksub_init();
        CK(set.sync == 1, "settings: a new save does not load back");
    }
    memcpy(t, keep, sizeof set); w_settings[0] = 0;
}

/* ---- factory sounds added: the user slots' favourites and MORPH codes of an older save follow */
static int fav_on(uint32_t i) { return *fav_b(i) >> (i & 7u) & 1; }
static void test_moves(void)
{
    static const struct { uint8_t askv, nf; } OLD[2] = {{18, 121}, {14, 97}};   /* (1.2.20b; before the SYNTH sounds) */
    uint8_t keep[sizeof set], pk[sizeof perf];
    uint32_t k, i, n, m_;
    CK(str_eq(FACTORY[120].name, "INIT SYNTH") && NFACTORY == 123u, "a factory sound changed its number");
    memcpy(keep, &set, sizeof set); memcpy(pk, &perf, sizeof perf);
    for (k = 0; k < 2u; k++) {
        uint32_t nf = OLD[k].nf;
        memset(set.fav, 0, sizeof set.fav); memset(set.fav2, 0, sizeof set.fav2); memset(set.fav3, 0, sizeof set.fav3);
        *fav_b(nf - 1u) |= (uint8_t)(1u << ((nf - 1u) & 7u)); *fav_b(nf) |= (uint8_t)(1u << (nf & 7u)); *fav_b(nf + 31u) |= (uint8_t)(1u << ((nf + 31u) & 7u));
        perf.mx_pre[0] = 2; perf.mx_pre[1] = (uint8_t)(MX_VAR + nf - 1u); perf.mx_pre[2] = (uint8_t)(MX_VAR + nf); perf.mx_pre[3] = (uint8_t)(MX_VAR + nf + 31u);
        perf.ab_pre = (uint8_t)(MX_VAR + nf + 7u);
        set.askv = OLD[k].askv; settings_write(); perf_touch(); perf_save();
        for (i = 0; i < 2u; i++) {              /* (the second start moves nothing more) */
            ksub_init();
            CK(set.askv == 19u, "from %u: the move is not marked done", OLD[k].askv);
            CK(fav_on(nf - 1u) && fav_on(NFACTORY) && fav_on(NFACTORY + 31u), "from %u, start %u: a favourite is lost", OLD[k].askv, i);
            for (n = 0, m_ = 0; n < 160u; n++) m_ += (uint32_t)fav_on(n);
            CK(m_ == 3u, "from %u, start %u: %u favourites, not 3", OLD[k].askv, i, m_);
            CK(perf.mx_pre[0] == 2u && perf.mx_pre[1] == MX_VAR + nf - 1u && perf.mx_pre[2] == MX_VAR + NFACTORY && perf.mx_pre[3] == MX_VAR + NFACTORY + 31u
               && perf.ab_pre == MX_VAR + NFACTORY + 7u, "from %u, start %u: a MORPH sound moved", OLD[k].askv, i);
            settings_write(); perf_save();
        }
    }
    memcpy(&set, keep, sizeof set); memcpy(&perf, pk, sizeof perf); w_settings[0] = 0; perf_save();
}

/* ---- the start: HOME at once, and why it stopped, for 6 s, only when nobody asked for it */
static void test_start(void)
{
    CK(!page && !vcur[0] && !win && !ask_on, "the start is not HOME");
    CK(!toast_ms, "the start says something: %s", toast_txt);
    tap(BTN_EDIT); CK(page == PG_BASS, "the first press after the start does nothing"); tap(BTN_HOME);
    rst_bad = 1; ksub_init(); ms(5000);
    CK(toast_ms && str_eq(toast_txt, "Last stop: -"), "a crash is not said at the start");
    ms(2000); CK(!toast_ms, "LAST STOP stays");
    rst_bad = 0; ksub_init();
}

int main(void)
{
    ksub_init(); ms(3000);
    test_start();
    ask_on = 0;
    test_tabs();
    test_patterns();
    test_pages();
    test_held();
    test_holds();
    test_help();
    test_case();
    ksub_init(); ms(3000); ask_on = 0;   /* (from the start again: every row is turned) */
    test_rows();
    test_settings();
    test_moves();
    printf("knobs     %d bad\n", bad);
    return bad ? 1 : 0;
}
