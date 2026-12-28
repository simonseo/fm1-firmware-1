/* SPDX-License-Identifier: GPL-3.0-only */
/* Buoyage: a bass synthesizer for the M-VAVE FM-1 (drum & bass, dub, dubstep, techno).
 *
 * Two oscillators with nine engines each (ANALOG, 808, CS, WAVETABLE, FM, GROWL, ADDITIVE, PHASE DIST, HARD
 * SYNC), added, ring-modulated or cross-modulated, a sub, a noise and a sample (OSC C), a filter with nine
 * characters (ladder LP 24 / LP 12 / BP / HP / NOTCH / VOWEL / COMB / DIODE / BAND 24), three envelopes,
 * three LFOs locked to the tempo for the wobble (rate changes stay on the beat), a 4-slot matrix, and an
 * effect rack (saturation, crush, chorus, phaser, dub delay, reverb, compressor, OTT, EQ, glue). Mono, legato
 * or 4 voices. Two sequencers (SEQ BASS, DRUMS) and an arpeggiator.
 *
 * Built directly on the Felucca FM-1 platform: platform.c gives updates, the USB rescue, USB-MIDI and audio,
 * the panel, the screen and flash. One compilation unit:
 *   buoyage_data.c     the patch's parameters, lists, factory presets
 *   buoyage_dsp.c      the voices and the effects
 *   buoyage_gfx.c      drawing in bands
 *   buoyage_ui.c       the pages, the panel, MIDI, app_main
 * and, included by buoyage_ui.c where they are needed (the order matters):
 *   buoyage_store.c    what is kept in the flash: the sounds, the settings, the patterns
 *   buoyage_patlib.c   the pattern library, as text
 *   buoyage_seq.c      whole patterns: names, the library loaded, GROOVE
 *   buoyage_help.c     the HELP's lines
 *   buoyage_steps.c    steps: the parameter locks, the keys on DRUMS and SEQ BASS
 *   buoyage_draw.c     what each page looks like
 * then
 *   buoyage_link.c     the backup with the web page, over USB
 * Rules of the chip: integers only, no 64-bit division, keep the audio interrupt short. */
#define APP_NAME "BUOYAGE"
#ifndef APP_VER
#define APP_VER "0.2"
#endif
#ifndef FELUCCA_ID
#define FELUCCA_ID "FM-1_970"                   /* package identity */
#endif
#if !defined(BUOYAGE_WASM)
#define STORE_LO 0x00097000u                    /* the store: 32 user patches; SEQ BASS, ARP, MACROS, the slots' rest; SEQ BASS's steps 17..64; DRUMS (2); PARAMETER LOCKS; SEQ BASS 17..32 + CHAIN (2) */
#define STORE_HI 0x0009F000u
#endif
#include "platform.c"
#if !defined(BUOYAGE_WASM)
#define POOL __attribute__((section(".pool")))
#else
#define POOL
#endif
#include "buoyage_tables.h"
#include "buoyage_fonts.h"
#include "buoyage_samples.h"
#include "buoyage_data.c"
#include "buoyage_dsp.c"
#include "buoyage_gfx.c"
#include "buoyage_ui.c"
#include "buoyage_link.c"
