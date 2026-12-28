/* SPDX-License-Identifier: GPL-3.0-only */
/* Buoyage: the pattern library: the bass lines and the drum rhythms, as text. Included by buoyage_ui.c, where it stood. */
/* the first lines, one token a step: a note and its octave above C2 ("D#1"), ^ accent, ~ slide, - a rest */
static const char *const SQ_DEF[8][2] = {
    {"DNB ROLL", "C0^ - - C0 - - C0 - - - C0^ - D#0 - C0 -"},
    {"DUB STEPPA", "C0^ - C0 - G0 - F0 - C0^ - C0 - D#0 - F0~ G0"},
    {"TECHNO OFF", "- - C0 - - - C0^ - - - C0 - - - C0 C1"},
    {"HALFTIME", "C0^~ C0 - - - - - - F0^ - - - D#0~ C0 - -"},
    {"ACID", "C0 C1^ - C0~ D#0 C0 G0^ - C0 A#0~ C1 - C0^ F0 - D#0"},
    {"2-STEP", "C0^ - - C0 - - G0 - - C0 - - A#0~ G0 - -"},
    {"OCTAVES", "C0 C1 C0 C1 C0 C1 C0 C1 D#0 D#1 D#0 D#1 F0 F1 G0 G1"},
    {"ROOT", "C0 - - - C0 - - - C0 - - - C0 - - -"}};
/* a line of 16 tokens -> notes, flags, note lengths; ":" then a length: h 1/2 (the default), s 1/8, q 1/4, t 3/4,
 * 1 2 3 4 6 8 steps, c 12, g 16, x 24, w 32, z 64, H held until the next note */
static void sq_parse(const char *t, uint8_t *note, uint8_t *fl, uint8_t *gl)
{
    static const char GL_CH[17] = "hsqt123468cgxwzH";
    uint32_t i;
    for (i = 0; i < 16u; i++) { note[i] = 12; fl[i] = 0; gl[i] = 0; }
    for (i = 0; i < 16u && *t; i++) {
        while (*t == ' ') t++;
        if (*t == '-') { t++; continue; }
        if (*t >= 'A' && *t <= 'G') {
            static const uint8_t L2N[7] = {9, 11, 0, 2, 4, 5, 7};
            int32_t n = L2N[*t++ - 'A'];
            if (*t == '#') { n++; t++; }
            if (*t >= '0' && *t <= '3') n += (*t++ - '0') * 12;
            note[i] = (uint8_t)clampi(n + 12, 0, 48);
            fl[i] = SF_ON;
            while (*t == '^' || *t == '~') fl[i] |= *t++ == '^' ? SF_ACC : SF_SLIDE;
            if (*t == ':' && t[1]) { uint32_t g; for (g = 0; g < 16u && GL_CH[g] != t[1]; g++) {} gl[i] = (uint8_t)(g & 15u); t += 2; }
        }
        while (*t && *t != ' ') t++;
    }
}
/* the SEQ BASS library: each pattern in 16, 32 and 64 steps. A riff: played again, the third quarter of the 64 a fourth up,
 * the last bar ending on a fill. Long notes (stretch): the same notes spread over the length. */
static const struct { const char *name, *t; uint8_t stretch; } SQP[] = {
    {"DNB ROLL", "C0^ - - C0 - - C0 - - - C0^ - D#0 - C0 -", 0},
    {"DUB STEPPA", "C0^ - C0 - G0 - F0 - C0^ - C0 - D#0 - F0~ G0", 0},
    {"TECHNO OFF", "- - C0 - - - C0^ - - - C0 - - - C0 C1", 0},
    {"TECHNO ROLL", "- C0 C0^ C0 - C0 C0^ C0 - C0 C0^ C0 - C0 C1^ C0", 0},   /* (the kick's step left free, three 16ths after it, the off-beat pushed) */
    {"DNB ROLLER", "C0^ - - C0 - C0 - - C0^ - - C0 - C0 G0 -", 0},
    {"BOUNCE", "C0^ - C1 - - C0 - C1^ - C0 - C1 - - G0~ C1", 0},
    {"OFF BOUNCE", "- C0^:s - C0:s - C1^:s - C0:s - C0^:s - C1:s - C0^:s G0 C0", 0},
    {"SUB PULSE", "C0^:4 - - - C0:2 - C0:2 - C0^:4 - - - G0:2 - F0:2 -", 0},
    {"HALFTIME", "C0^~ C0 - - - - - - F0^ - - - D#0~ C0 - -", 0},
    {"ACID", "C0 C1^ - C0~ D#0 C0 G0^ - C0 A#0~ C1 - C0^ F0 - D#0", 0},
    {"2-STEP", "C0^ - - C0 - - G0 - - C0 - - A#0~ G0 - -", 0},
    {"OCTAVES", "C0 C1 C0 C1 C0 C1 C0 C1 D#0 D#1 D#0 D#1 F0 F1 G0 G1", 0},
    {"ROOT", "C0 - - - C0 - - - C0 - - - C0 - - -", 0},
    {"CONTINUOUS", "C0^:1 C0:1 C0:1 C0:1 D#0:1 D#0:1 C0:1 C0:1 G0^:1 G0:1 F0:1 F0:1 D#0:1 D#0:1 C0:1 C0:1", 0},
    {"LEGATO LINE", "C0^~ D#0~ F0~ G0~ A#0~ G0~ F0~ D#0~ C0^~ D#0~ F0~ G0~ D#0~ F0~ D#0~ C0", 0},
    {"ROLLING 16", "C0^ C0 C0 C0 C0^ C0 C0 C0 C0^ C0 C0 C0 C0^ C0 C0 C0", 0},
    {"DRONE", "C0^:H - - - - - - - - - - - - - - -", 1},
    {"DRONE FIFTH", "C0^:8 - - - - - - - G0:8 - - - - - - -", 1},
    {"SUSTAIN", "C0^:4 - - - D#0:4 - - - F0:4 - - - D#0:4 - - -", 1},
    {"LONG REESE", "C0^:6 - - - - - C0:2 - D#0^:6 - - - - - F0~:2 -", 1},
    {"WOBBLE HALF", "C0^:8 - - - - - - - C0:6 - - - - - G0~ C1", 1},
    {"PULSE", "C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q C0:q", 0},
    {"STACCATO 8", "C0^:s - C0:s - C0:s - C0:s - D#0^:s - D#0:s - F0:s - G0:s -", 0},
    {"GALLOP", "C0^ - C0 C0 C0 - C0 C0 C0^ - C0 C0 C0 - C0 C0", 0},
    {"HOUSE OFF", "- - C0^ - - - C0^ - - - C0^ - - - C0^ -", 0},
    {"UK GARAGE", "C0^ - - C0 - - - - - C0 - G0 - - C0~ D#0", 0},
    {"JUNGLE", "C0^ - - - - - - C0 - C0 - - G0~ C0 - -", 0},
    {"DUBSTEP", "C0^:3 - - - - - - - - - C0:2 - G0^:3 - - -", 0},
    {"NEURO STAB", "C0^:s - C0:s - - C1^:s - - C0:s - D#0^:s - - - G0:s -", 0},
    {"TRANCE ROLL", "- C0 C0 C0 - C0 C0 C0 - C0 C0 C0 - C0 C0 C0", 0},
    {"ARP MINOR", "C0 D#0 G0 C1 G0 D#0 C0 D#0 G0 C1 D#1 C1 G0 D#0 C0 G0", 0},
    {"SYNCOPE", "C0^ - - C0 - - C0^ - - C0 - - C0^ - C0 -", 0},
    {"MINIMAL", "C0:q - - - - - - - - - C0:q - - - - -", 0},
    {"WALKING", "C0 - D#0 - F0 - F#0 - G0 - A#0 - G0 - F0 -", 0},
    {"STABS", "C0^:2 - - - - - - - D#0^:2 - - - - - - -", 0}};
#define NSQP (sizeof SQP / sizeof SQP[0])
/* the DRUMS library: 8 tracks (KICK SNARE CLAP CL-HAT OP-HAT TOM PERC CYMBAL), "|" between them; x a hit, X an accent,
 * ? a hit half the time. 32 and 64: played again, a snare fill at the end (64: a cymbal on the first step) */
static const struct { const char *name, *t; } DKP[] = {
    {"TECHNO", "X...X...X...X...||....x.......x...|..x...x...x...x.|||.......x......x.|"},
    {"HOUSE", "X...X...X...X...||....x.......x...|x...x...x...x...|..x...x...x...x.|||"},
    {"DUB", "X.........x.....|........X.......||x.x.x.x.x.x.x.x.||..............x.|......x.......x.|"},
    {"DNB", "X.........X.....|....X.......X...||x.x.x.x.x.x.x.x.|.............x..|||"},
    {"JUNGLE", "X.........x.....|....X..?.?..X..?||x.xxx.xxx.xxx.xx|||.......x........|"},
    {"DUBSTEP", "X.........x.....|........X.......||x.x.x.x.x.x.x.x.||..............x.|......x......?..|"},
    {"BREAKBEAT", "X.....x...x.....|....X.......X..?||x.x.x.x.x.x.x.x.|..............x.|||"},
    {"UK GARAGE", "X......x..x.....|....X.......X...||..x...x...x...xx|.............x..|||"},
    {"ELECTRO", "X.....x.....x...|....X.......X...|....x.......x...|x.x.x.x.x.x.x.x.|||x.....x.....x...|"},
    {"MINIMAL", "X...X...X...X...||............x...|..x...x...x...x.|||...x.....x...x..|"},
    {"HALFTIME", "X.......x.x.....|........X.......||x.x.x.x.x.x.x.x.||..............x.||"},
    {"TRAP", "X......x..x.....|........X.......||xxxxxxxxx?x?xxxx||||"},
    {"ROLLING HATS", "X...X...X...X...||....x.......x...|xXxxxXxxxXxxxXxx||||"},
    {"FOUR FLOOR", "X...X...X...X...|||||||"},
    {"DUB TECHNO", "X...X...X...X...|||x.?.x.?.x.?.x.?.|..x...x...x...x.||...X......x...x.|"},   /* (made for the DUB TECHNO kit: PERC its chord) */
    {"ROCK", "X.......X.X.....|....X.......X...||x.x.x.x.x.x.x.x.||||"},                    /* (and these for ACOUSTIC) */
    {"FUNK", "X..x..x...X..x..|....X..?.?..X..?||xxxxxxxxxxxxxx.x|..............x.|||"},
    {"JAZZ RIDE", "x...x...x...x...|......?.......?.||....x.......x...||||x...x..xx...x..x"}};
#define NDKP (sizeof DKP / sizeof DKP[0])
