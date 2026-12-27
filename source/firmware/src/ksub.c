/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB: a bass synthesizer for the M-VAVE FM-1 (drum & bass, dub, dubstep, techno), born from KAWA.
 *
 * Two oscillators with nine engines each (ANALOG, 808, CS, WAVETABLE, FM, GROWL, ADDITIVE, PHASE DIST, HARD
 * SYNC), added, ring-modulated or cross-modulated, a sub, a noise and a sample (OSC C), a filter with seven
 * characters (ladder LP 24 / LP 12 / BP / HP / NOTCH, VOWEL, COMB), three envelopes, three LFOs locked to the
 * tempo for the wobble (rate changes stay on the beat), a 4-slot matrix, and an effect rack (saturation, crush,
 * chorus, phaser, dub delay, reverb, compressor, OTT, EQ, glue). Mono, legato or 4 voices. Two sequencers
 * (SEQ BASS, DRUMS) and an arpeggiator.
 *
 * Built on KAWA's platform (Dinghy, Felucca, SLOOP): platform.c gives updates, the USB rescue, USB-MIDI
 * and audio, the panel, the screen and flash. One compilation unit:
 *   ksub_data.c   the patch's parameters, lists, factory presets
 *   ksub_dsp.c    the voices (core 1) and the effects (core 0)
 *   ksub_gfx.c    drawing in bands
 *   ksub_ui.c     the pages, the panel, MIDI, app_main
 * and, included by ksub_ui.c where they are needed (the order matters):
 *   ksub_store.c  what is kept in the flash: the sounds, the settings, the patterns
 *   ksub_patlib.c the pattern library, as text
 *   ksub_seq.c    whole patterns: names, the library loaded, GROOVE
 *   ksub_help.c   the HELP's lines
 *   ksub_steps.c  steps: the parameter locks, the keys on DRUMS and SEQ BASS
 *   ksub_draw.c   what each page looks like
 * then
 *   ksub_link.c   the backup with the web page, over USB
 * Rules of the chip (docs/RULES.md of Dinghy): integers only, no 64-bit division, the audio interrupt short. */
#define APP_NAME "K-WASUB"
#ifndef APP_VER
#define APP_VER "0.2"
#endif
#ifndef FELUCCA_ID
#define FELUCCA_ID "FM-1_970"                   /* K-WASUB's identity (KAWA's are 95N / 96N) */
#endif
#if !defined(DINGHY_HOST) && !defined(KAWA_WASM)
#define STORE_LO 0x00097000u                    /* the store: 32 user patches; SEQ BASS, ARP, MACROS, the slots' rest; SEQ BASS's steps 17..64; DRUMS (2); PARAMETER LOCKS; SEQ BASS 17..32 + CHAIN (2) */
#define STORE_HI 0x0009F000u                    /* (1.0.53: two sectors more, SEQ BASS 17..32 and the CHAIN) */
#endif
#include "platform.c"
#if !defined(DINGHY_HOST) && !defined(KAWA_WASM)
#include "fm1_cpu1.h"
#ifndef KS_DUAL
#define KS_DUAL 0                               /* the voices on core 1: off (0.9.52, it crashed for someone), SYSTEM no longer offers it */
#endif
#define POOL __attribute__((section(".pool")))
#else
#define POOL
#endif
#include "ksub_tables.h"
#include "ksub_fonts.h"
#include "ksub_samples.h"
#include "ksub_logo.h"
#include "ksub_data.c"
#include "ksub_dsp.c"
#include "ksub_gfx.c"
#include "ksub_ui.c"
#include "ksub_link.c"
