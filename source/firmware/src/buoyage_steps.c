/* SPDX-License-Identifier: GPL-3.0-only */
/* Buoyage: the patterns a step at a time: the step playing, the parameter locks, the keys on DRUMS and SEQ BASS, a step held,
 * CLEAR. Included by buoyage_ui.c, where it stood. */
/* REC LIVE (PLAY on): the nearest step to now (the one playing, or the next past its half); the time held sets the length */
static struct { uint8_t on, n, step; uint32_t at; } rec_hold;
static uint32_t sq_now_step(void)
{
    uint32_t len = sq_len(), s = sq_show == 0xFF ? 0u : sq_show, fr = (uint32_t)(((uint64_t)ks_beats * STEP_PB[sq_pat()->rate % 6u]) & 0xFFFFFFu);
    return (fr >= 0x800000u ? s + 1u : s) % len;
}
static uint32_t dk_now_step(void)
{
    uint32_t len = dk_len(), s = dk_show == 0xFF ? 0u : dk_show, fr = (uint32_t)(((uint64_t)ks_beats * 4u) & 0xFFFFFFu);
    return (fr >= 0x800000u ? s + 1u : s) % len;
}
/* ---- PARAMETER LOCKS: the list (pl); a step held on DRUMS, the LOCK rows of SEQ BASS, or REC while it plays */
static const char *const PLD_NAME[NPKD] = {"Level", "Tune", "Decay", "Tone", "Ratchet", "Echo"};
static const char *const PLB_NAME[NPKB] = {"Cutoff", "Reso", "Filt Env", "Drive", "Wob Rate", "A Shape", "Smp Start"};
static uint8_t sq_lkp;                          /* SEQ BASS: the LOCK row's setting */
static uint8_t dk_hold, dk_hold_used, dk_hold_was;   /* DRUMS: the step held (+1; 0 none), a lock set while held, it was on */
static int32_t pl_find(uint32_t pat, uint32_t step, uint32_t tp)
{
    uint32_t i, n = pl.n <= PL_MAX ? pl.n : 0u;
    for (i = 0; i < n; i++) if (pl.l[i].pat == pat && pl.l[i].step == step && pl.l[i].tp == tp) return (int32_t)i;
    return -1;
}
static int pl_set(uint32_t pat, uint32_t step, uint32_t tp, int32_t v)
{
    int32_t i = pl_find(pat, step, tp);
    if (i < 0) {
        if (pl.n >= PL_MAX) { toast("Locks full (512)"); return 0; }
        i = pl.n;
        pl.l[i].pat = (uint8_t)pat; pl.l[i].step = (uint8_t)step; pl.l[i].tp = (uint8_t)tp; pl.l[i].v = (int8_t)v;
        pl.n++;                                 /* (after the entry: the sound reads up to n) */
    } else pl.l[i].v = (int8_t)v;
    pl_mark(); perf_touch();
    return 1;
}
static void pl_drop(uint32_t pat, int32_t step, int32_t trk, int32_t what)   /* (-1: any) */
{
    uint32_t i = 0;
    while (i < pl.n && pl.n <= PL_MAX) {
        const plk_t *e = &pl.l[i];
        if (e->pat == pat && (step < 0 || e->step == (uint32_t)step) && (trk < 0 || (e->tp >> 4) == (uint32_t)trk) && (what < 0 || (e->tp & 15u) == (uint32_t)what)) {
            pl.l[i] = pl.l[pl.n - 1u]; pl.n--;
        } else i++;
    }
    pl_mark(); perf_touch();
}
/* AUTOMATION (0.9.59): REC held while it plays, a knob turned records its setting on SEQ BASS's step now; played back by
 * the main loop at each step (the value held to the next automated step), the sound's own value back at STOP. REC held
 * without a knob: the automation of the steps it passes is erased. In the same list: pat PL_AUTO | the SEQ BASS pattern,
 * tp the setting (a patch parameter) */
#define PL_AUTO 0x40u
static uint8_t aut_saved[(NP + 7u) / 8u], aut_last = 0xFF, aut_erasing, aut_any;
static int8_t aut_base[NP];
static uint32_t aut_erased;
static void aut_hold_base(uint32_t id) { if (!(aut_saved[id >> 3] >> (id & 7u) & 1u)) { aut_saved[id >> 3] |= (uint8_t)(1u << (id & 7u)); aut_base[id] = patch[id]; aut_any = 1; } }
static void aut_restore(void)                   /* STOP: every automated setting back to the sound's own value */
{
    uint32_t id;
    for (id = 0; id < NP; id++) if (aut_saved[id >> 3] >> (id & 7u) & 1u) patch[id] = aut_base[id];
    memset(aut_saved, 0, sizeof aut_saved);
    aut_last = 0xFF; aut_any = 0;
    prev_dirty = 1;
}
static void lk_toast(uint32_t step, const char *what, const char *val)
{
    char t[56], *p = str_cat(t, "Step ");
    p = fmt_u(p, step + 1u, 0); p = str_cat(p, " \xB7 "); p = str_cat(p, what); p = str_cat(p, " "); str_cat(p, val);
    toast(t);
}
static uint8_t dk_lpg;                          /* a step held: K1-K4 LEVEL TUNE DECAY TONE, or (SELECT right) K1 RATCHET, K2 ECHO */
static const int8_t DLK_LO[NPKD] = {0, -64, 0, 0, 1, 0}, DLK_HI[NPKD] = {127, 63, 127, 127, 4, 127};
static int32_t dk_lock_get(uint32_t s, uint32_t w)   /* DRUMS: what the track chosen plays on step s: its lock w, or its own */
{
    uint32_t t = dk_trk % NDK;
    int32_t i = pl_find(dk.cur % DK_NPAT, s, t << 4 | w);
    return i >= 0 ? pl.l[i].v : w < 4u ? dk.prm[t][w] : w == PK_RAT ? 1 : DK_SEND[t] / 258;
}
static void dk_lock_text(uint32_t w, int32_t v, char *b)
{
    if (w == PK_RAT) { char *p = fmt_u(b, (uint32_t)v, 0); str_cat(p, v > 1 ? " hits" : " hit"); }
    else if (w == PK_TUNE) fmt_s(b, v);
    else fmt_u(b, (uint32_t)v, 0);
}
static void dk_lock_at(uint32_t s, uint32_t w, int32_t d)   /* DRUMS: lock w of the track chosen on step s, d further */
{
    uint32_t t = dk_trk % NDK, k = dk.cur % DK_NPAT;
    int32_t v = clampi(dk_lock_get(s, w) + d, DLK_LO[w], DLK_HI[w]);
    char b[12];
    if (!(dk_pp()->on[s] >> t & 1u)) { dk_pp()->on[s] |= (uint8_t)(1u << t); dk_edited(); dk_touch(); }   /* (a lock makes a hit) */
    if (!pl_set(k, s, t << 4 | w, v)) return;
    dk_hold_used = 1;
    dk_lock_text(w, v, b);
    lk_toast(s, PLD_NAME[w], b);
}
static void lk_text(uint32_t id, int32_t v, char *b);
static void sq_lock_at(uint32_t s, uint32_t w, int32_t d)   /* SEQ BASS: lock w on step s, d further (REC while it plays) */
{
    uint32_t k = perf.cur % SQ_NPAT, id = PB_ID[w];
    int32_t i = pl_find(PL_BASS | k, s, w), v = i >= 0 ? pl.l[i].v : patch[id];
    char b[24];
    v = clampi(v + d * (PD[id].hi - PD[id].lo > 64 ? 2 : 1), PD[id].lo, PD[id].hi);
    if (!pl_set(PL_BASS | k, s, w, v)) return;
    sq_lkv[w] = (int8_t)v; sq_lkm |= (uint8_t)(1u << w);   /* (heard at once) */
    lk_text(id, v, b);
    lk_toast(s, PLB_NAME[w], b);
}
/* ---- DRUMS (its view, no window open): BLACK keys 1-8 choose the instrument (and play it; REC LIVE: record it now),
 * 9 mutes it, 10 clears its track (OCT- held + a black key 1-8: that one muted / back); WHITE keys 1-16: its steps on
 * the page shown (OCT- / OCT+: the page) */
static int dk_view(void) { return page == PG_FILT && vidx() == V_DRUM && !win && !ask_on && !C3_ON; }   /* (SHIFT: not while its 3 columns show) */
static void dk_key(uint32_t k)
{
    dkpat_t *q = dk_pp();
    uint32_t i, s, len = dk_len(), t = dk_trk % NDK;
    for (i = 0; i < 11u && PK_BLACK[i] != k; i++) {}
    if (i < 11u) {
        if (i < NDK && (fm1_in.buttons >> BTN_OCT_DOWN & 1u)) {   /* OCT- (SHIFT) held: that instrument muted / back */
            char tt[32];
            dk.mute ^= (uint8_t)(1u << i);
            if (hb.b == BTN_OCT_DOWN) hb.used = 1;   /* (no page, no UNDO when OCT- is let go) */
            dk_touch();
            str_cat(str_cat(tt, dk_tname(i)), dk.mute >> i & 1u ? " muted" : " on");
            toast(tt);
            return;
        }
        if (i == 9u && (fm1_in.buttons >> BTN_OCT_DOWN & 1u)) {   /* (1.2.11b) OCT- held + black 10: the whole pattern cleared, every track */
            uint32_t tt;
            if (hb.b == BTN_OCT_DOWN) hb.used = 1;
            for (s = 0; s < DK_MAX; s++) { q->on[s] = 0; q->acc[s] = 0; for (tt = 0; tt < NDK; tt++) q->pc[tt][s] = 0; }
            pl_drop(dk.cur % DK_NPAT, -1, -1, -1);
            dk_psel = 0; dk_edited(); dk_touch(); toast("Pattern cleared");
            return;
        }
        if (i < NDK) {
            dk_trk = (uint8_t)i;
            ev_push(EV_DRUM, i, 110);
            if (sq_rec && sq_play) { s = dk_now_step(); q->on[s] |= (uint8_t)(1u << i); dk_edited(); dk_touch(); }
            else toast(dk_tname(i));
        } else if (i == 8u) { dk.mute ^= (uint8_t)(1u << t); dk_touch(); toast(dk.mute >> t & 1u ? "Track muted" : "Track on"); }
        else if (i == 9u && dk_hold) { pl_drop(dk.cur % DK_NPAT, dk_hold - 1, (int32_t)t, -1); dk_hold_used = 1; toast("Step locks cleared"); }
        else if (i == 9u) {
            for (s = 0; s < DK_MAX; s++) { q->on[s] &= (uint8_t)~(1u << t); q->acc[s] &= (uint8_t)~(1u << t); q->pc[t][s] = 0; }
            pl_drop(dk.cur % DK_NPAT, -1, (int32_t)t, -1);
            dk_edited(); dk_touch(); toast("Track cleared");
        }
        return;
    }
    for (i = 0; i < 16u && PK_WHITE[i] != k; i++) {}
    if (i >= 16u) return;
    s = dk_cur / 16u * 16u + i;
    if (s >= len) { toast("Past the pattern's end"); return; }
    dk_cur = (uint8_t)s;                        /* (held: K1-K4 lock it, SELECT the two others; let go untouched: an on step goes off) */
    dk_hold = (uint8_t)(s + 1u); dk_hold_used = 0; dk_lpg = 0; dk_hold_was = (uint8_t)(q->on[s] >> t & 1u);
    if (!dk_hold_was) {
        q->on[s] |= (uint8_t)(1u << t);
        if (!sq_play) ev_push(EV_DRUM, t, 96);
        dk_edited(); dk_touch();
    }
}
static void dk_key_up(uint32_t k)
{
    uint32_t i, s, t = dk_trk % NDK;
    dkpat_t *q = dk_pp();
    for (i = 0; i < 16u && PK_WHITE[i] != k; i++) {}
    if (i >= 16u || !dk_hold) return;
    s = dk_cur / 16u * 16u + i;
    if (s + 1u != dk_hold) return;
    if (dk_hold_was && !dk_hold_used) {
        q->on[s] &= (uint8_t)~(1u << t); q->acc[s] &= (uint8_t)~(1u << t);
        pl_drop(dk.cur % DK_NPAT, (int32_t)s, (int32_t)t, -1);
        dk_edited(); dk_touch();
    }
    dk_hold = 0;
}

/* ---- SEQ BASS (its view, no REC, no window): the WHITE keys are the steps of the page shown (OCT- / OCT+ the page), as on
 * DRUMS; a key held + K1 NOTE, K2 LENGTH, K3 CONDITION, K4 VELOCITY (fl bits 3-7); a key tapped turns its step on / off (1.0.60) */
static uint8_t sb_hold, sb_used, sb_was, sb_prev = 0xFF;   /* (sb_prev: the step's note sounding as a preview, 0xFF none; 1.2.10b) */
static void sb_prev_set(uint32_t n) { if (sb_prev != 0xFFu) ev_push(EV_OFF, sb_prev, 0); sb_prev = (uint8_t)n; if (n != 0xFFu) ev_push(EV_ON, n, 100); }
static void edit_item(uint32_t id, int32_t d);
static int sb_view(void) { return page == PG_FILT && vidx() == V_SEQ && !win && !ask_on && !C3_ON && !sq_rec; }
static uint8_t clr_arm;
static uint32_t clr_ms;
static void pat_clear(uint32_t what)            /* (1.2.13b) 1 the bass pattern shown, 2 the drums', 3 both: steps, locks, automation */
{
    uint32_t s, t;
    if (what & 1u) {
        uint32_t kk = perf.cur % SQ_NPAT;
        for (s = 0; s < SQ_MAX; s++) *sq_fp(kk, s) = 0;
        pl_drop(PL_BASS | kk, -1, -1, -1); pl_drop(PL_AUTO | kk, -1, -1, -1);
        sq_edited(); sqx_touch();
    }
    if (what & 2u) {
        dkpat_t *q = dk_pp();
        for (s = 0; s < DK_MAX; s++) { q->on[s] = 0; q->acc[s] = 0; for (t = 0; t < NDK; t++) q->pc[t][s] = 0; }
        pl_drop(dk.cur % DK_NPAT, -1, -1, -1);
        dk_psel = 0; dk_edited(); dk_touch();
    }
    toast(what == 3u ? "Bass + drums cleared" : "Pattern cleared");
    g_force = 1;
}
static void clr_step(void)                      /* the CLEAR row: the first turn asks, the second (within 3 s) does it */
{
    if (!clr_arm || fm1_ms - clr_ms > 3000u) { clr_arm = 1; clr_ms = fm1_ms; g_force = 1; toast(vidx() == V_DRUM ? "Clear the drums? Turn again" : vidx() == V_SEQ ? "Clear the bass? Turn again" : "Clear bass + drums? Turn again"); return; }
    clr_arm = 0;
    pat_clear(vidx() == V_DRUM ? 2u : vidx() == V_SEQ ? 1u : 3u);
}
static void sb_key(uint32_t k, int down)
{
    uint32_t i, s, kk = perf.cur % SQ_NPAT;
    uint8_t *f;
    if (down && k == PK_BLACK[9] && (fm1_in.buttons >> BTN_OCT_DOWN & 1u)) {   /* (1.2.11b) OCT- held + black 10: the whole pattern cleared */
        if (hb.b == BTN_OCT_DOWN) hb.used = 1;
        pat_clear(1u);
        return;
    }
    for (i = 0; i < 16u && PK_WHITE[i] != k; i++) {}
    if (i >= 16u) return;
    s = sq_cur_step / 16u * 16u + i;
    f = sq_fp(kk, s);
    if (down) {
        if (s >= sq_len()) { toast("Past the pattern's end"); return; }
        sq_cur_step = (uint8_t)s; sb_hold = (uint8_t)(s + 1u); sb_used = 0; sb_was = (uint8_t)(*f & SF_ON);
        if (!sb_was) { *f |= SF_ON; sq_edited(); sqx_touch(); }
        if (!sq_play) sb_prev_set(24u + *sq_np(kk, s));
        g_force = 1;
    } else if (sb_hold == s + 1u) {
        sb_prev_set(0xFFu);                     /* (the note that sounds, whatever the step holds now or PLAY: 1.2.10b) */
        if (sb_was && !sb_used) { *f &= (uint8_t)~SF_ON; sq_edited(); sqx_touch(); }
        sb_hold = 0; g_force = 1;
    }
}
static void sb_knob(uint32_t w, int32_t d)     /* (a step held: its note, length, condition, velocity) */
{
    static const uint8_t SK[3] = {G_SQ_NOTE, G_SQ_GATE, G_SQ_COND};
    char t[24];
    sb_used = 1;
    if (w < 3u) { uint32_t kk = perf.cur % SQ_NPAT, s = sq_cur_step; edit_item(SK[w], d); if (!sq_play && w == 0u) sb_prev_set(24u + *sq_np(kk, s)); return; }
    {
        uint8_t *f = sq_fp(perf.cur % SQ_NPAT, sq_cur_step);
        int32_t v = *f >> 3 ? *f >> 3 : *f & SF_ACC ? 31 : 22;
        v = clampi(v + d, 1, 31);
        *f = (uint8_t)((*f & 7u) | (uint32_t)v << 3);
        str_cat(fmt_u(str_cat(t, "Velocity "), (uint32_t)v * 100u / 31u, 0), "%");
        toast(t); sq_edited(); sqx_touch();
    }
}
