/* The manual's screens, from the firmware itself on the computer (1.1.02): each view set directly (page, view,
 * window), no button-by-button route to keep in step with the menus. The working screens in Daylight, the default
 * theme, then one screen in each of the six themes. Writes build/shots/NAME.raw (240 x 240 RGB565);
 * tests/manual_shots.py turns them into ../docs/img/NAME.png at 480 x 480. With a theme's number (0..5): the same
 * screens in that theme for the web pages, plus the nine engines, the drums playing (a frame each 50 ms) and the wave
 * of the home page (wave.s16), in build/shots/N.
 *   cc -O1 -DBUOYAGE_WASM -DAPP_VER='"x"' -Ifirmware/src -Ifirmware/gen -Iweb tests/manual_shots.c -o build/host/shots */
#include "buoyage.c"
#include <stdio.h>
#include <stdlib.h>
static void st(int n) { for (int i = 0; i < n; i++) { buoyage_audio(); buoyage_step(); } }
static const char *dir = "build/shots";
static void put(const char *name)
{
    char p[96];
    snprintf(p, sizeof p, "%s/%s.raw", dir, name);
    FILE *f = fopen(p, "wb");
    if (!f) { perror(p); exit(1); }
    fwrite(fb, 2, 240 * 240, f); fclose(f);
}
static void shot(const char *name) { g_force = 1; st(40); put(name); }
static void goview(uint32_t vi) { uint32_t pg = 0; while (pg + 1u < NPAGE && PAGE_V0[pg + 1u] <= vi) pg++; page = (uint8_t)pg; vcur[pg] = (uint8_t)(vi - PAGE_V0[pg]); win = 0; }
static uint32_t vnamed(const char *cat) { for (uint32_t j = 0; j < sizeof VIEWS / sizeof VIEWS[0]; j++) if (str_eq(VIEWS[j].cat, cat)) return j; return 0; }
static void keys(uint32_t m) { buoyage_keys(m); st(20); }
static void play(int on) { if (on != (int)sq_play) { seq_play(on); st(10); } }
static uint32_t dkp(const char *n) { for (uint32_t i = 0; i < sizeof DKP / sizeof DKP[0]; i++) if (str_eq(DKP[i].name, n)) return i + 1u; return 1; }
static uint32_t pnamed(const char *n) { char t[24]; int8_t p[NP_MAX]; for (uint32_t k = 0; k < NFACTORY; k++) { preset_factory(k, p, t); if (str_eq(t, n)) return k; } return 0; }
/* one bar of a held bass, 34 frames of 50 ms: the home screen, and its wave (256 points from a rising zero) */
static void wave_shots(void)
{
    static int16_t ring[4096];
    char p[96], n[24];
    uint32_t k, i, b, w = 0;
    FILE *f;
    load_preset(0, pnamed("HOOVER DNB")); st(300);
    goview(0); keys(1u << 5); st(690);
    snprintf(p, sizeof p, "%s/wave.s16", dir);
    f = fopen(p, "wb");
    for (k = 0; k < 34u; k++) {
        snprintf(n, sizeof n, "f-home-%02u", (unsigned)k); put(n);
        for (b = 0; b < 8u + (k % 5u < 3u); b++) {
            const float *o = buoyage_audio();
            for (i = 0; i < HALF_FRAMES; i++) ring[w++ & 4095u] = (int16_t)(o[2u * i] * 32767.0f);
            buoyage_step();
        }
        for (i = w - 2300u; i < w - 1100u && !(ring[i & 4095u] <= 0 && ring[(i + 1u) & 4095u] > 0); i++) {}
        for (b = 0; b < 256u; b++) fwrite(&ring[(i + b * 4u) & 4095u], 2, 1, f);
    }
    fclose(f); keys(0); st(200);
}
/* the web pages' own: called with the theme set */
static void site_shots(void)
{
    static const char *const EN[NENGO] = {"e-analog", "e-808", "e-cs", "e-wave", "e-fm", "e-growl", "e-additive", "e-phase", "e-sync"};
    char n[24];
    uint32_t i, k;
    goview(vnamed("OSCILLATOR A"));
    for (i = 0; i < NENGO; i++) { item_set(A_ENG, ENG_ORDER[i]); st(260); shot(EN[i]); }
    wave_shots(); load_preset(0, 0); st(300);
    goview(V_DRUM); dk_load_preset(dkp("DNB")); dk_psel = (uint8_t)dkp("DNB"); item_set(G_DK_LEN, 16); play(1);
    while (dk_step != 0) st(1);
    for (k = 0; k < 34u; k++) { snprintf(n, sizeof n, "f-drums-%02u", (unsigned)k); put(n); st(8 + (k % 5u < 3u)); }   /* (8.6 blocks: 50 ms) */
    play(0); st(100);
}

int main(int argc, char **argv)
{
    static char d[24];
    buoyage_init(); st(900);
    if (argc > 1) { snprintf(d, sizeof d, "build/shots/%s", argv[1]); dir = d; item_set(G_THEME, atoi(argv[1])); st(400); }

    goview(0); keys(1u << 12 | 1u << 14); st(60); shot("p-home"); keys(0); st(150);
    goview(vnamed("OSCILLATOR A")); shot("osc");
    goview(vnamed("AMP ENVELOPE")); shot("env");
    goview(vnamed("BASS")); shot("bass");
    goview(V_GROOVE); item_set(G_GR_SCALE, 1); item_set(G_GR_ROOT, 9); item_set(G_GR_STYLE, 2); play(1); st(500); shot("d-groove"); play(0); st(100);
    goview(V_SEQ); item_set(G_SQ_PRESET, 1); play(1); st(500); shot("d-seq"); play(0); st(100);
    goview(V_DRUM); dk_load_preset(dkp("TECHNO")); dk_psel = (uint8_t)dkp("TECHNO"); play(1); st(500); shot("d-drums");
    play(0); st(60); keys(1u << PK_WHITE[4]); { int i; for (i = 0; i < 6; i++) { buoyage_turn(3, 2); st(4); } } shot("d-lock"); keys(0); st(60);
    item_set(G_DK_KIT, 2); dk_load_preset(dkp("DUB TECHNO")); dk_psel = (uint8_t)dkp("DUB TECHNO"); play(1); st(500); shot("d-drums-dub"); play(0); item_set(G_DK_KIT, 0); st(100);
    goview(V_SMP); item_set(SM_SEL, 7); patch[SM_START] = 40; patch[SM_END] = 90; keys(1u << 12); st(200); shot("v-sample-cut"); keys(0); patch[SM_SEL] = 0; st(100);
    goview(0); win = 4; mx_open(); st(10); buoyage_turn(2, 40); buoyage_turn(3, -30); st(40); shot("w-morph-xy"); win = 0; st(30);
    goview(0); win = 6; st(10); keys(1u << 2 | 1u << 12); st(60); shot("w-pads"); keys(0); win = 0; st(60);
    set.ui = 1; goview(vnamed("OSCILLATOR A")); shot("s-osc"); set.ui = 0;
    goview(PAGE_V0[PG_FILT]); shot("x-sel-filter");
    goview(V_SEQ); win = 8; shot("x-piano-roll"); win = 0;
    goview(V_ARP); item_set(G_AR_ON, 1); item_set(G_AR_OCT, 1); keys(1u << 5 | 1u << 9 | 1u << 12); st(60); shot("x-arp"); keys(0); item_set(G_AR_ON, 0); st(60);
    save_open(); shot("x-save");
    goview(PAGE_V0[PG_PRE]); shot("x-presets");

    goview(vnamed("LFO 1 \xB7 WOBBLE")); item_set(G_WOB_RCP, 2); shot("g-lfo"); item_set(G_WOB_RCP, 0);
    goview(0); win = 2; st(10); shot("w-macros"); win = 0; st(30);
    if (argc > 1) { site_shots(); return 0; }
    {                                           /* the themes: the same screen (OSC A) in each */
        static const char *const TH[NSTUDIO_THEMES] = {"t-daylight", "t-midnight", "t-braun-amber", "t-matcha-paper", "t-acid-lab", "t-crimson-tape"};
        for (uint32_t i = 0; i < NSTUDIO_THEMES; i++) { item_set(G_THEME, (int32_t)i); goview(vnamed("OSCILLATOR A")); st(120); shot(TH[i]); }
    }
    puts("shots done");
    return 0;
}
