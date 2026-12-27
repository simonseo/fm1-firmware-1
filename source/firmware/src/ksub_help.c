/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB: the HELP: what each setting does, what each button, key and knob does on each page. Included by ksub_ui.c,
 * where it stood. A line must fit the screen: tests/run_knobs.sh checks them all. */
/* ---- HELP (1.2.14b): GLO held shows what each button, key and knob does on the page shown; SELECT scrolls, any button closes it */
static uint8_t help_on, help_scroll;
static uint32_t help_sel(void)                  /* the setting its knob edits once the HELP is closed (I_NONE: a window, a list of sounds) */
{
    const view_t *v = view();
    if (win) return I_NONE;
    if (C3_ON) return COL3[page].id[c3_cur >> 2][c3_cur & 3u];
    return cursor[vidx()] < v->n ? v->it[cursor[vidx()]] : I_NONE;
}
static const char *help_osc_desc(uint32_t e, uint32_t k)   /* an oscillator's P1..P4 (k 0..3): what it is depends on the engine */
{
    static const char *const T[NENG][3] = {
        [E_ANALOG] = {"Blends one wave into the next:\nsine, triangle, saw, square.\nFurther right is brighter.",
                 "Width of the square, 50 to 95%.\nWider sounds thinner and nasal.\nHeard with WAVE near square.",
                 "Pushes this oscillator, 1 to 8 times.\nAdds harmonics and weight,\nbefore it meets the other one."},
        [E_CS] = {"Two channels: saw, both, or pulse.\nPast the middle the pulse narrows\nand sounds thinner.",
                 "Sets the two channels apart,\n0 to 35 cents.\nA little is wide, a lot is sour.",
                 "First half: the pulse width moves.\nSecond half: pitch drift and\na breath of noise come in too."},
        [E_WAVE] = {"Moves through the table's 8 waves,\nblending from one to the next.\nTry an LFO on it.",
                 "Picks one of 8 wavetables: Basic,\nHarmonic, Growl, Vocal, FM, PWM,\nDigital, Sync.",
                 "Squeezes the wave to one side.\nAdds bright, buzzy harmonics.\n0% leaves the wave as it is."},
        [E_FM] = {"How hard the operators bend\neach other. 0% is a plain sine.\nMore is brighter and more metallic.",
                 "Pitch of the other operators\nagainst the note, 0.5 to 11 times.\nWhole numbers are in tune.",
                 "The top operator bends itself.\nGoes from smooth to a saw edge,\nthen to noise."},
        [E_PHASE] = {"How far the wave is bent.\nWorks like opening a filter:\nmore is brighter.",
                 "Picks one of 6 shapes: Saw, Square,\nPulse, and three resonant ones:\nSaw, Triangle, Trapezoid.",
                 "Mixes a plain sine back in.\nGives a thin sound its\nlow end back."},
        [E_SYNC] = {"Pitch of the synced wave,\n1 to 8 times the note.\nSweep it for a tearing sound.",
                 "Blends from saw to square.\nSaw is brighter,\nsquare is more hollow.",
                 "Fades each cycle out before\nit restarts. Softens the\nhard edge of the sync."},
        [E_KICK] = {"How high the note starts before\nit falls, up to 48 semitones.\nMore is a harder thump.",
                 "How long the fall takes,\n5 to 300 ms. Short is a click,\nlong is a laser drop.",
                 "Pushes the sine, 1 to 8 times.\nAdds harmonics, so the bass is\nheard on small speakers."},
        [E_GROWL] = {"How much FM goes into the vowels.\nMore is rougher\nand brighter.",
                 "Glides through U, O, A, E, I.\nPut an LFO on it to make\nthe bass talk.",
                 "Sharpens the vowels and drives\nthem harder. More is a\nnastier growl."},
        [E_ADD] = {"Balance of low and high partials.\nLeft is darker,\nright is brighter.",
                 "How many harmonics play, 1 to 8.\n1 is close to a sine,\n8 is the full sound.",
                 "Left half fades the even harmonics:\nhollow. Right half fades the\nodd ones. 0%: all play."},
    };
    if (k < 3u) return T[e][k] ? T[e][k] : "Not used by this engine.";
    switch (e) {
    case E_CS: return "Multiplies the two channels.\nGives clangy, bell-like tones.\n0% leaves them as they are.";
    case E_KICK: return "A 3 ms tick at the start of the note.\nHelps the bass cut through\na busy mix.";
    case E_FM: return "Picks one of 8 ways to wire the four\noperators. 2>1 means 2 bends 1.\nWith + they are simply mixed.";
    case E_GROWL: return "Picks one of 8 growls: Classic,\nHollow, Sub Growl, Snarl, Metal,\nTalk, Screech, Rip.";
    case E_ADD: return "Picks one of 8 drawbar settings: Saw,\nJazz, Sub, Full, Gospel, Hollow,\nFlute, Church.";
    default: return "Folds the wave back on itself,\n1 to 6 times. Adds bright,\nmetallic harmonics.";
    }
}
/* what the selected setting does, in plain English: three lines or so ('\n' between them): what it is and its range, then
 * what it does to the sound. Checked against ksub_dsp.c, not against the names */
static const char *help_item_desc(uint32_t id)
{
    switch (id) {
    /* Oscillators A & B */
    case A_ENG: case B_ENG:
        return "How this oscillator makes its sound.\n"
               "9 engines: Analog, 808, CS, Wave, FM,\n"
               "Growl, Additive, Phase, Sync.\n"
               "The next rows change with it.";
    case A_LVL: case B_LVL:
        return "Volume of this oscillator, 0 to 100%.\n"
               "0% turns it off.\n"
               "More also drives the filter harder.";
    case A_P1: case A_P2: case A_P3: return help_osc_desc((uint32_t)patch[A_ENG] % NENG, id - A_P1);
    case B_P1: case B_P2: case B_P3: return help_osc_desc((uint32_t)patch[B_ENG] % NENG, id - B_P1);
    case A_P4: return help_osc_desc((uint32_t)patch[A_ENG] % NENG, 3u);
    case B_P4: return help_osc_desc((uint32_t)patch[B_ENG] % NENG, 3u);
    case A_OCT: case B_OCT:
        return "Moves this oscillator by octaves,\n"
               "-3 to +2.\n"
               "The other oscillator stays put.";
    case A_SEMI: case B_SEMI:
        return "Moves this oscillator by semitones,\n"
               "-12 to +12.\n"
               "+7 is a fifth above the other one.";
    case A_FINE: case B_FINE:
        return "Fine tuning, -50 to +50 cents.\n"
               "A few cents apart from the other\n"
               "oscillator gives a slow beating.";
    case I_ABMIX:
        return "Balance between Osc A and Osc B.\n"
               "Left: only A. Right: only B.\n"
               "In the middle both are equal.";
    /* Sub, noise, how A and B meet */
    case S_LVL:
        return "Volume of the sub, 0 to 100%.\n"
               "A simple low wave under the sound.\n"
               "It adds weight, not brightness.";
    case S_OCT:
        return "How low the sub plays: 2 octaves\n"
               "down, 1 octave down, or on the note.\n"
               "Too low is lost on small speakers.";
    case S_WAVE:
        return "Shape of the sub.\n"
               "Sine is the cleanest and deepest.\n"
               "Triangle, square and pulse have\n"
               "more buzz.";
    case S_ROUTE:
        return "FILTER: the sub goes through the\n"
               "filter with the rest.\n"
               "DIRECT: it skips the filter,\n"
               "so the low end stays steady.";
    case S_LOCK:
        return "Ties the sub to Osc A's pitch\n"
               "and phase, so the lows never\n"
               "cancel out.\n"
               "Needs Osc A's SEMI at 0.";
    case N_LVL:
        return "Volume of the noise, 0 to 100%.\n"
               "A little adds air and grit.\n"
               "A lot sounds like wind.";
    case N_COL:
        return "Tone of the noise.\n"
               "0% is a bright hiss.\n"
               "100% is a dark rumble.";
    case X_MODE:
        return "How Osc A and Osc B meet.\n"
               "ADD mixes them. RING multiplies them.\n"
               "X-MOD: B bends A.\n"
               "SYNC: A restarts B.";
    case X_AMT:
        return "Its job depends on X-MOD TYPE.\n"
               "X-MOD: how hard B bends A.\n"
               "SYNC: raises B, up to 24 semitones.\n"
               "ADD and RING do not use it.";
    case X_DRIFT:
        return "Lets each oscillator's pitch wander\n"
               "slowly, like an old analog synth.\n"
               "0% is perfectly steady.";
    /* Filter and envelopes */
    case F_TYPE:
        return "Picks what the filter removes.\n"
               "LP cuts highs, HIGH cuts lows,\n"
               "BAND keeps the middle. The others\n"
               "add a color of their own.";
    case F_CUT:                                 /* (the filter's own type says what the cutoff does) */
        switch (patch[F_TYPE]) {
        case FT_LP24: return "Low-pass cutoff, 20 Hz to 18 kHz.\nRolls off highs above it\nat 24 dB per octave.\nLeft is darker, right is brighter.";
        case FT_LP12: return "Low-pass cutoff, 20 Hz to 18 kHz.\nRolls off highs above it\nat 12 dB per octave.\nLeft is darker, right is brighter.";
        case FT_DIODE: return "Low-pass cutoff, 20 Hz to 18 kHz.\nRolls off highs above it\nat 18 dB per octave, acid style.\nLeft is darker, right is brighter.";
        case FT_HP: return "High-pass cutoff, 20 Hz to 18 kHz.\nRemoves what is below it.\nTurn right for a thinner sound.";
        case FT_BP: case FT_BP24: return "Band center, 20 Hz to 18 kHz.\nKeeps what is around it and\nremoves the lows and highs.";
        case FT_NOTCH: return "Notch center, 20 Hz to 18 kHz.\nCuts a slot out of the sound.\nSweep it for a phaser-like move.";
        case FT_VOWEL: return "Moves through the vowels.\nSweep it, or put an LFO on it,\nto make the sound talk.";
        default: return "Pitch of the comb, 20 Hz to 18 kHz.\nRings like a tuned pipe.\nSweep it for a flanger-like move.";
        }
    case F_RES:
        return "Boosts the sound at the cutoff,\n"
               "0 to 100%.\n"
               "A little adds bite. A lot whistles,\n"
               "and can thin out the lows.";
    case F_DRV:
        return "Pushes the sound into the filter,\n"
               "0 to 100%.\n"
               "More is thicker, dirtier\n"
               "and more even in level.";
    case F_ENV:
        return "How far the filter envelope moves\n"
               "the cutoff, -100 to +100%.\n"
               "Plus opens it on each note.\n"
               "Minus closes it.";
    case F_KEY:
        return "Makes the cutoff follow the keys.\n"
               "At 100% it moves with the note, so\n"
               "high notes are as bright as low ones.";
    case F_VEL:
        return "How much key velocity moves the\n"
               "cutoff. Hard hits open the filter,\n"
               "soft hits close it.\n"
               "0%: no effect.";
    case AE_A:
        return "Time to reach full volume,\n"
               "0.5 ms to 12 s.\n"
               "Short is punchy, long fades in.";
    case AE_D:
        return "Time to fall to the sustain level,\n"
               "0.5 ms to 12 s.\n"
               "With SUSTAIN at 0 it sets\n"
               "how long a pluck lasts.";
    case AE_S:
        return "Volume while the key is held,\n"
               "0 to 100%.\n"
               "0% dies away like a pluck.\n"
               "100% holds like an organ.";
    case AE_R:
        return "Time to fade once the key is up,\n"
               "0.5 ms to 12 s.\n"
               "Long notes can overlap\n"
               "and cloud the bass.";
    case FE_A:
        return "Time for the filter envelope to\n"
               "reach its top, 0.5 ms to 12 s.\n"
               "Heard when ENV AMOUNT is not 0.";
    case FE_D:
        return "Time for the filter envelope to fall\n"
               "to its sustain, 0.5 ms to 12 s.\n"
               "Short gives a pluck or an acid blip.";
    case FE_S:
        return "Where the filter envelope stays\n"
               "while the key is held, 0 to 100%.\n"
               "0% lets the cutoff fall all\n"
               "the way back.";
    case FE_R:
        return "Time for the filter envelope to fall\n"
               "once the key is up,\n"
               "0.5 ms to 12 s.";
    case ME_A:
        return "Time for the mod envelope to reach\n"
               "its top, 0.5 ms to 12 s.\n"
               "It then moves the DEST setting.";
    case ME_D:
        return "Time for the mod envelope to fall\n"
               "back to zero, 0.5 ms to 12 s.\n"
               "It has no sustain:\n"
               "good for blips and drops.";
    case ME_AMT:
        return "How far the mod envelope moves its\n"
               "DEST, -100 to +100%.\n"
               "Minus moves it the other way.\n"
               "0%: no effect.";
    case ME_DST:
        return "The setting the mod envelope moves\n"
               "on every note.\n"
               "PITCH gives a drop or a zap.";
    /* LFOs, STEP FX, matrix */
    case I_L1RATE: case I_L2RATE: case G_L3_RATE:   /* (in beats or in Hz, as SYNC says) */
        if (id == I_L1RATE ? patch[L1_SYNC] : id == I_L2RATE ? patch[L2_SYNC] : set.l3[L3_SYNC])
            return "Speed of the LFO, in beats:\n4 bars to 1/64. T is a triplet,\nD is dotted.\nTurn SYNC off to set it in Hz.";
        return "Speed of the LFO,\n0.02 to 40 Hz.\nTurn SYNC on to set it in beats.";
    case L1_RATE: case L2_RATE:
        return "Speed of the LFO,\n"
               "0.02 to 40 Hz.\n"
               "Used when SYNC is off.";
    case L1_DEP: case L2_DEP: case G_L3_DEP:
        return "How far the LFO moves its DEST,\n"
               "-100 to +100%.\n"
               "Minus moves it the other way.\n"
               "0% turns the LFO off.";
    case L1_SHP: case L2_SHP: case G_L3_SHP:
        return "The shape of the movement.\n"
               "Sine and tri are smooth, saws ramp,\n"
               "square jumps, S&H is random,\n"
               "WUB and STEPS are rhythmic.";
    case L1_DST: case L2_DST: case G_L3_DST:
        return "The setting this LFO moves.\n"
               "CUTOFF gives the classic wobble.\n"
               "PITCH gives vibrato,\n"
               "AMP gives tremolo.";
    case L1_SYNC: case L2_SYNC: case G_L3_SYNC:
        return "ON: the speed is in beats and\n"
               "follows the tempo.\n"
               "OFF: the speed is in Hz\n"
               "and runs free.";
    case L1_TRIG: case L2_TRIG:
        return "NOTE: the LFO starts again on every\n"
               "note, so each one sounds the same.\n"
               "FREE: it keeps running\n"
               "through the notes.";
    case L1_PH: case L2_PH:
        return "Where in its cycle the LFO starts,\n"
               "0 to 100%.\n"
               "Use it to put the open part\n"
               "of a wobble on the beat.";
    case L1_SMO: case L2_SMO:
        return "Rounds off the LFO's corners,\n"
               "0 to 100%.\n"
               "Takes the clicks out of SQUARE,\n"
               "S&H and STEPS.";
    case G_WOB_RCP:
        return "Loads a ready-made wobble:\n"
               "YOY, WUB, NEURO or TALK.\n"
               "It sets LFO 1 and the filter,\n"
               "and uses one matrix slot.";
    case ST_ON:
        return "Turns the 16-step effect on or off.\n"
               "Each step cuts the volume (GATE)\n"
               "or moves a setting (DEST).";
    case ST_PAT:
        return "Picks one of 16 rhythms, such as\n"
               "OFFBEAT, TRANCE, GALLOP, ACID.\n"
               "RANDOM is new on every bar.";
    case ST_RATE:
        return "Length of one step: 1/4 to 1/32.\n"
               "1/8T and 1/16T are triplets.\n"
               "It follows the tempo.";
    case ST_GATE:
        return "How far low steps cut the volume.\n"
               "0%: no cut.\n"
               "100%: a step at zero is silent.";
    case ST_DST:
        return "The setting the steps move,\n"
               "on top of the volume cut.\n"
               "OFF: only GATE is heard.";
    case ST_DEP:
        return "How far the steps move their DEST,\n"
               "-100 to +100%.\n"
               "Minus moves it the other way.";
    case ST_SMO:
        return "Glides from one step to the next,\n"
               "0 to 100%.\n"
               "0% jumps, more is softer\n"
               "and takes out clicks.";
    case M1_AMT: case M2_AMT: case M3_AMT: case M4_AMT:
        return "How far this slot's source moves\n"
               "its target, -100 to +100%.\n"
               "Minus moves it the other way.";
    case M1_SRC: case M2_SRC: case M3_SRC: case M4_SRC:
        return "What does the moving in this slot:\n"
               "an LFO, an envelope, velocity,\n"
               "mod wheel, pressure, the note,\n"
               "a random value or the steps.";
    case M1_DST: case M2_DST: case M3_DST: case M4_DST:
        return "The setting this slot moves.\n"
               "Choose a SOURCE and set\n"
               "an AMOUNT to hear it.";
    /* Effects */
    case DR_ON:
        return "Turns the saturation on or off.\n"
               "It comes after the filter,\n"
               "on the whole sound.";
    case DR_TYPE:
        return "SOFT is warm and round.\n"
               "TUBE adds even harmonics.\n"
               "HARD clips with a sharp edge.\n"
               "FOLD is metallic.";
    case DR_AMT:
        return "How hard the sound is pushed,\n"
               "0 to 100%.\n"
               "Adds harmonics and loudness.\n"
               "Works when DRIVE is on.";
    case DR_MIX:
        return "Clean sound against saturated,\n"
               "0 to 100%.\n"
               "Lower keeps more of the clean lows.";
    case CR_ON:
        return "Turns the bitcrusher on or off.\n"
               "It gives a harsh, lo-fi,\n"
               "old sampler sound.";
    case CR_BITS:
        return "Takes bits away, from 16 down to 3.\n"
               "More adds a gritty noise\n"
               "that follows the sound.";
    case CR_RATE:
        return "Holds each sample up to 32 times.\n"
               "More gives a metallic ring\n"
               "and a lower sample rate.";
    case CR_MIX:
        return "Clean sound against crushed,\n"
               "0 to 100%.\n"
               "A little adds bite\n"
               "without losing the bass.";
    case RV_ON:
        return "Turns the reverb on or off.\n"
               "It places the sound in a space.";
    case RV_MIX:
        return "How much reverb is heard,\n"
               "0 to 100%.\n"
               "Keep it low on a bass\n"
               "or the low end gets cloudy.";
    case RV_SIZE:
        return "Length of the reverb tail,\n"
               "0 to 100%.\n"
               "Small is a room,\n"
               "large is a long wash.";
    case RV_TYPE:
        return "ROOM is short. HALL is long.\n"
               "PLATE is bright and dense.\n"
               "SPRING has the narrow twang\n"
               "of a guitar amp.";
    case RV_DAMP:
        return "Darkens the tail as it fades,\n"
               "0 to 100%.\n"
               "More sounds like soft walls,\n"
               "less like tiles.";
    case DL_ON:
        return "Turns the delay on or off.\n"
               "Its echoes follow the tempo.";
    case DL_MIX:
        return "How loud the echoes are,\n"
               "0 to 100%.\n"
               "The dry sound stays as it is.";
    case DL_TIME:
        return "Time between echoes, in beats:\n"
               "1/2 to 1/32.\n"
               "D is dotted, T is a triplet.\n"
               "1/8D gives the classic bounce.";
    case DL_FB:
        return "How much each echo feeds the next,\n"
               "0 to 100%.\n"
               "0% is a single echo.\n"
               "More makes them last.";
    case DL_TYPE:
        return "PING-PONG jumps left and right.\n"
               "TAPE is warm and wavers.\n"
               "DIGITAL is clean.\n"
               "DUB is darker and lasts longer.";
    case DL_TONE:
        return "Brightness of the echoes,\n"
               "0 to 100%.\n"
               "Lower gets darker each time.\n"
               "DIGITAL does not use it.";
    case CH_ON:
        return "Turns the chorus on or off.\n"
               "It widens and thickens the sound.";
    case CH_MIX:
        return "How much chorus is heard,\n"
               "0 to 100%.\n"
               "More is wider,\n"
               "but softens the bass.";
    case CH_RATE:
        return "Speed of the chorus,\n"
               "0 to 100%.\n"
               "Slow is lush, fast warbles.";
    case CH_DEP:
        return "How far the chorus bends the pitch,\n"
               "0 to 100%.\n"
               "A lot sounds out of tune.";
    case PH_ON:
        return "Turns the phaser on or off.\n"
               "It sweeps notches\n"
               "through the sound.";
    case PH_MIX:
        return "How much phaser is heard,\n"
               "0 to 100%.\n"
               "It is strongest\n"
               "around the middle.";
    case PH_RATE:
        return "Speed of the phaser's sweep,\n"
               "0.02 to 40 Hz.\n"
               "Slow for movement,\n"
               "fast for a wobble.";
    case PH_DEP:
        return "How far the phaser sweeps,\n"
               "0 to 100%.\n"
               "Less stays in one place.";
    case PH_FB:
        return "Feeds the phaser into itself,\n"
               "0 to 100%.\n"
               "More is sharper\n"
               "and more vocal.";
    case CP_ON:
        return "Turns the compressor on or off.\n"
               "It evens out loud and soft parts.\n"
               "PUMP needs it on too.";
    case CP_AMT:
        return "How hard the compressor works,\n"
               "0 to 100%.\n"
               "More is louder, denser\n"
               "and more even.";
    case CP_ATK:
        return "How fast it clamps down,\n"
               "up to about 30 ms.\n"
               "Longer lets the punch through.";
    case CP_REL:
        return "How fast it lets go,\n"
               "10 ms to about 0.8 s.\n"
               "Short is lively,\n"
               "long is smooth.";
    case CP_PUMP:
        return "Ducks the sound on every beat, as\n"
               "if a kick were pushing it down.\n"
               "0% is off, 100% goes silent\n"
               "for a moment.";
    case CP_PRATE:
        return "How often PUMP ducks:\n"
               "1/4, 1/8, 1/2 or every bar.\n"
               "1/4 is the house and techno pump.";
    case OT_AMT:
        return "Squeezes lows, mids and highs apart:\n"
               "loud parts down, quiet parts up.\n"
               "Makes the sound big\n"
               "and in your face.";
    case OT_LOW:
        return "Level of the low band after OTT,\n"
               "-100 to +100%.\n"
               "Works when OTT AMOUNT is up.";
    case OT_HIGH:
        return "Level of the high band after OTT,\n"
               "-100 to +100%.\n"
               "Turn it down if OTT is too sharp.";
    case MS_VOL:
        return "Volume of this sound, up to +2 dB.\n"
               "It is saved with the sound.\n"
               "MASTER sets the overall volume.";
    case MS_GLUE:
        return "A gentle compressor on everything,\n"
               "0 to 100%.\n"
               "Holds the parts of the\n"
               "sound together.";
    case MS_SUB:
        return "Lifts the lowest part of the sound,\n"
               "0 to 100%.\n"
               "Adds weight on big speakers.";
    case MB_MONO:
        return "Makes the bass mono below this\n"
               "frequency: OFF, or 60 to 200 Hz.\n"
               "Keeps the lows solid\n"
               "on club systems.";
    /* OSC C, the sample */
    case SM_SEL:
        return "The sample layered on the sound.\n"
               "Hits, loops, textures and attacks.\n"
               "RESAMPLE is the one you recorded\n"
               "with BOUNCE.";
    case SM_LVL:
        return "Volume of the sample, 0 to 100%.\n"
               "It is added after the filter.";
    case SM_START:
        return "Cuts the beginning, 0 to 100%.\n"
               "Skip the attack, or start\n"
               "in the middle of a loop.";
    case SM_END:
        return "Cuts the end, 0 to 100%.\n"
               "0% plays to the end.\n"
               "More makes it shorter.";
    case SM_SPEED:
        return "Plays from 10% to 400% speed.\n"
               "The pitch does not change.\n"
               "Left is faster, right is slower.";
    case SM_DIR:
        return "FORWARD, REVERSE,\n"
               "or PING-PONG: there and back.";
    case SM_MODE:
        return "LOOP repeats while the key is held.\n"
               "ONCE plays one time.\n"
               "AUTO picks what suits the sample.";
    case SM_TUNE:
        return "Moves the sample by semitones,\n"
               "-24 to +24.";
    case SM_KEY:
        return "KEYS: the sample follows the keys.\n"
               "FIXED: always the same pitch.\n"
               "AUTO picks what suits the sample.";
    case G_RS_GO:
        return "Records what you hear into Osc C,\n"
               "so you can play it from the keys.\n"
               "REC LENGTH sets how long.\n"
               "It is lost when you switch off.";
    case G_RS_LEN:
        return "How long BOUNCE records:\n"
               "2, 3 or 4 seconds.";
    /* Voice, macros, mutate */
    case V_MODE:
        return "MONO: one note at a time.\n"
               "LEGATO: one note, no new attack\n"
               "on tied notes.\n"
               "POLY: up to 4 notes.";
    case V_GLIDE:
        return "Time to slide from note to note,\n"
               "OFF, or up to 2 s.\n"
               "Around 60 ms gives a bass slide.";
    case V_BEND:
        return "How far a MIDI pitch wheel bends,\n"
               "0 to 24 semitones.";
    case V_VEL:
        return "How much key velocity changes the\n"
               "volume, 0 to 100%.\n"
               "0%: every note is as loud.";
    case G_MC1: case G_MC2:
        return "One knob that moves up to 4 settings.\n"
               "This one is saved with the sound.\n"
               "See or change what it moves\n"
               "in SEL, MACROS.";
    case G_MC3: case G_MC4:
        return "One knob that moves up to 4 settings.\n"
               "This one is the same\n"
               "for every sound.";
    case G_MUTATE:
        return "Drifts toward a new sound near\n"
               "this one, 0 to 100%.\n"
               "Back to 0 brings yours back.\n"
               "Up again tries another.";
    case G_MU_LOCK:
        return "What MUTATE must leave alone:\n"
               "the engines, the filter,\n"
               "both, or nothing.";
    /* SEQ BASS */
    case G_SQ_PRESET:
        return "Loads a bassline from the library\n"
               "over this pattern.\n"
               "MY PATTERN brings yours back.";
    case G_SQ_LEN:
        return "Steps before the pattern repeats,\n"
               "1 to 64. 16 steps is one bar\n"
               "when RATE is 1/16.";
    case G_SQ_STEP:
        return "The step you are editing.\n"
               "NOTE, LENGTH, TYPE, PROBABILITY\n"
               "and CONDITION act on it.";
    case G_SQ_NOTE:
        return "Pitch of this step.\n"
               "Turning it on an empty step\n"
               "writes a note there.";
    case G_SQ_GATE:
        return "How long the note lasts:\n"
               "1/8 of a step to 64 steps.\n"
               "HOLD ties it to the next note.";
    case G_SQ_TYPE:
        return "REST is silent. NOTE is normal.\n"
               "ACCENT is louder.\n"
               "SLIDE glides in with\n"
               "no new attack.";
    case G_SQ_PROB:
        return "Chance that this step plays,\n"
               "0 to 100%.\n"
               "Below 100% the line\n"
               "changes each time round.";
    case G_SQ_COND: case G_DK_COND:
        return "Which times round this step plays.\n"
               "2/4: the 2nd time out of 4.\n"
               "START: only the first time.\n"
               "IF BEFORE: if the last step played.";
    case G_SQ_PAT:
        return "The bass pattern in use, 1 to 32.\n"
               "Your changes stay in it.";
    case G_SQ_SWING: case G_DK_SWING:
        return "Delays every other step.\n"
               "OFF is straight,\n"
               "75% is the most swing.";
    case G_SQ_RATE:
        return "Length of one step: 1/4 to 1/32.\n"
               "1/8T and 1/16T are triplets.\n"
               "1/32 is twice as fast as 1/16.";
    case G_SQ_ON:
        return "KEYS PLAY: you play over the line.\n"
               "KEYS TRANSPOSE: a key moves the\n"
               "whole line.\n"
               "OFF: only the drums run.";
    case G_SQ_COPY:
        return "Copies this pattern.\n"
               "Go to another PATTERN\n"
               "and paste it there.";
    case G_SQ_LKP:
        return "The setting to lock on this step:\n"
               "cutoff, resonance, envelope, drive...\n"
               "Then set LOCK VALUE.";
    case G_SQ_LKV:
        return "This step's own value for the setting\n"
               "in P-LOCK.\n"
               "OFF: it uses the sound's value.";
    case G_SQ_CHAIN:
        return "ON: plays up to 16 patterns\n"
               "one after the other.\n"
               "OFF: repeats this one.";
    case G_SQ_CHPOS:
        return "The place in the chain you are\n"
               "editing, 1 to 16.";
    case G_SQ_CHPAT:
        return "The pattern played at this place.\n"
               "END: the chain starts again there.";
    /* DRUMS */
    case G_DK_LVL:
        return "Volume of the chosen instrument.\n"
               "The others stay as they are.";
    case G_DK_TUNE:
        return "Pitch of the chosen instrument.\n"
               "Lower is heavier,\n"
               "higher is tighter.";
    case G_DK_DEC:
        return "How long the instrument rings.\n"
               "Short is dry and tight.";
    case G_DK_TONE:
        return "Color of the chosen instrument.\n"
               "Its effect depends on the kit.";
    case G_DK_PAT:
        return "The drum pattern in use, 1 to 8.\n"
               "Your changes stay in it.";
    case G_DK_PRE:
        return "Loads a rhythm from the library\n"
               "over this pattern.\n"
               "MY PATTERN brings yours back.";
    case G_DK_KIT:
        return "The set of drum sounds:\n"
               "808, 909, DUB TECHNO or ACOUSTIC.\n"
               "The pattern stays the same.";
    case G_DK_LEN:
        return "Steps before the drums repeat,\n"
               "1 to 64. 16 steps is one bar.";
    case G_DK_TRK:
        return "The instrument you are editing.\n"
               "Its steps are the ones\n"
               "on the white keys.";
    case G_DK_STEP:
        return "The step you are editing.\n"
               "HIT, PROBABILITY and CONDITION\n"
               "act on it.";
    case G_DK_HIT:
        return "OFF: silent. ON: a hit.\n"
               "ACCENT: a louder hit.";
    case G_DK_PROB:
        return "Chance that this hit plays.\n"
               "Below 100% the beat\n"
               "changes each time round.";
    case G_DK_VOL:
        return "Volume of all the drums together.\n"
               "The bass stays as it is.";
    case G_DK_KSAT:
        return "Pushes the kick: OFF, or 1 to 7.\n"
               "More is louder, dirtier\n"
               "and cuts through better.";
    case G_DK_SNAP:
        return "The snare's wires: OFF, or 1 to 7.\n"
               "More is louder\n"
               "and lasts longer.";
    case G_DK_ECHO:
        return "The echo built into the\n"
               "DUB TECHNO kit, on or off.\n"
               "The other kits do not use it.";
    case G_DK_MODE:
        return "What PLAY starts:\n"
               "bass and drums, only the drums,\n"
               "or only the bass.";
    /* GROOVE */
    case G_GR_PRE:
        return "Sets everything in one turn: drums,\n"
               "kit, bassline, scale, tempo\n"
               "and a sound to match.\n"
               "It writes over both patterns.";
    case G_GR_STYLE:
        return "The rhythm GROOVE writes, such as\n"
               "TECHNO, DNB, JUNGLE or TRAP.";
    case G_GR_DENS:
        return "How busy the drums are, 0 to 10.\n"
               "5 is the style as written.\n"
               "Kick and snare do not change.";
    case G_GR_VAR:
        return "Another take on the same settings,\n"
               "0 to 99. It changes\n"
               "the drums and the bass.";
    case G_GR_FILL:
        return "A drum fill at the end.\n"
               "LIGHT: 2 steps. MEDIUM: 4 steps.\n"
               "BIG adds toms and a cymbal.";
    case G_GR_SCALE:
        return "The keys and the bassline stay\n"
               "in this scale: no wrong notes.\n"
               "OFF allows every note.";
    case G_GR_ROOT:
        return "The home note of the scale.\n"
               "The bassline is built on it.";
    case G_GR_BDENS:
        return "How many notes the bassline has,\n"
               "0 to 10. Low leaves space.";
    case G_GR_BOCT:
        return "Chance that a bass note jumps up\n"
               "an octave, 0 to 10.";
    case G_GR_BSLIDE:
        return "Chance that a bass note slides in\n"
               "from the last one, 0 to 10.";
    case G_GR_KICK:
        return "FREE: the bass goes anywhere.\n"
               "ON THE KICKS: they hit together.\n"
               "BETWEEN KICKS: it rolls around them.";
    case G_GR_LEN:
        return "Length of the drums and the bass:\n"
               "16, 32 or 64 steps.";
    case G_CLEAR:
        return vidx() == V_GROOVE ? "Empties the drum pattern\nand the bassline."
             : vidx() == V_DRUM ? "Empties this drum pattern,\nevery instrument." : "Empties this bass pattern,\nevery step.";
    /* Arpeggiator */
    case G_AR_ON:
        return "ON: plays the notes you hold\n"
               "one at a time, on the tempo.\n"
               "OFF: the keys play as usual.";
    case G_AR_MODE:
        return "The order of the notes: UP, DOWN,\n"
               "UP-DOWN, RANDOM, or ORDER:\n"
               "the order you pressed them.";
    case G_AR_RATE:
        return "Speed of the notes: 1/4 to 1/32.\n"
               "1/8T and 1/16T are triplets.";
    case G_AR_OCT:
        return "Repeats the notes over\n"
               "1 to 4 octaves.";
    case G_AR_GATE:
        return "How long each note lasts,\n"
               "10 to 100% of its time.\n"
               "Short is choppy.";
    /* GLO: the system and MIDI */
    case G_BPM:
        return "Speed of the song, 60 to 240 BPM.\n"
               "The sequencers, the synced LFOs\n"
               "and the delay follow it.";
    case G_DEEP:
        return "Lifts everything under 90 Hz:\n"
               "+4 dB (DEEP) or +7 dB (MAX).\n"
               "HARMONICS makes the sub heard\n"
               "on small speakers.";
    case G_GRID:
        return "ALL: the LFO speeds include triplet\n"
               "and dotted beats.\n"
               "STRAIGHT: only the even ones,\n"
               "easier to play live.";
    case G_THEME:
        return "The colors of the screen: 6 themes.\n"
               "The layout does not change.";
    case G_FONT:
        return "The lettering on the screen:\n"
               "SANS, OUTFIT or TEKTUR.";
    case G_UI:
        return "CLASSIC: one list, K1 to K4 on it.\n"
               "SHIFT: three columns.\n"
               "Hold OCT- or OCT+ for the side ones.";
    case G_ZOOM:
        return "ON: bigger names and values,\n"
               "easier to read from a distance.";
    case G_BRI:
        return "Brightness of the screen:\n"
               "ECO, NORMAL, BRIGHT or MAX.\n"
               "ECO saves the battery.";
    case G_QLFO:
        return "Which LFO you put on a setting by\n"
               "holding LFO and turning its knob.";
    case G_ASAVE:
        return "Keeps the sound you are making,\n"
               "every minute, once it is silent.\n"
               "It comes back at the next start.";
    case G_NORM:
        return "Brings every sound to a similar\n"
               "loudness, over a few seconds.\n"
               "The drums are left alone.";
    case G_CLICK:
        return "A tick on every beat, higher on the\n"
               "first one: OFF, WHILE RECORDING\n"
               "or WHILE PLAYING.";
    case G_CPU:
        return "How busy the processor is.\n"
               "Near 100% voices may be dropped.\n"
               "Use fewer effects or notes.";
    case G_RST:
        return "Why the FM-1 last restarted.\n"
               "Useful in a bug report.";
    case G_ACCEL:
        return "Turn a knob fast and it moves in\n"
               "bigger steps.\n"
               "OFF, ON, FAST or ULTRA.";
    case G_ASK:
        return "YES: asks CLASSIC or SHIFT\n"
               "at every start.";
    case G_CON:
        return "Contrast of the screen:\n"
               "NORMAL, HIGH or MAX.";
    case G_NEWSONG:
        return "Starts from nothing: the sound, the\n"
               "drums, the bassline, the locks\n"
               "and the EQ.\n"
               "Your saved sounds stay.";
    case G_MLEARN:
        return "Links a MIDI controller to a setting.\n"
               "Turn it on, turn a knob here,\n"
               "then move the controller.";
    case G_MMAP:
        return "How many controllers are linked.\n"
               "Turn left to clear them all.";
    case G_MIDICH:
        return "The MIDI channel it listens to:\n"
               "1 to 16, or OMNI for all of them.";
    case G_CLOCK:
        return "INTERNAL: uses its own tempo.\n"
               "MIDI: follows the clock\n"
               "of your computer or gear.";
    case G_MSTART:
        return "What a MIDI start does:\n"
               "plays the sequencer, or nothing.";
    case G_MPROG:
        return "What a MIDI program change does:\n"
               "loads a sound, or nothing.";
    case G_MCLK:
        return "What it sends over USB MIDI:\n"
               "the clock, the keys, both,\n"
               "or nothing.";
    case G_SYNC:
        return "Sends a pulse on the left output\n"
               "for a Pocket Operator or a Volca.\n"
               "The sound is mono on the right.";
    case G_MIDIMON:
        return "Shows the MIDI coming in,\n"
               "to check a cable or a channel.";
    default: return "Adjusts this setting.";
    }
}
#define HELP_MAX 36u
#define HELP_VIS 8u                             /* the lines the sheet shows at once */
static const char *item_name(uint32_t id);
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
/* the SELECTED block, a row at a time: what the setting does, how to turn it, LFO and ENV held, then what moves it now, one
 * thing to a row. Row `want` goes to b (0: only count them); *meta: the first of the rows on what moves it */
typedef struct { uint32_t n, want; char *b; } hrow_t;
static void help_row(hrow_t *h, const char *a, const char *b)
{
    if (h->b && h->n == h->want) str_cat(str_cat(h->b, a), b);
    h->n++;
}
static void help_mod(hrow_t *h, const char *src, int32_t dst, int32_t d, int32_t amt)
{
    char t[8];
    if (!amt || (dst != d && !(dst == D_PITCH && IS_PITCH(d)))) return;   /* (PITCH moves both oscillators) */
    if (h->b && h->n == h->want) { str_cat(fmt_s(t, amt * 100 / 64), "%"); str_cat(str_cat(str_cat(h->b, src), " moves it: "), t); }
    h->n++;
}
static const char *help_kn(char *b)             /* the knob the selected setting is on, as it is turned: K1, OCT- + K1 */
{
    char *p = b;
    if (C3_ON && c3_cur >= 4u) p = str_cat(p, c3_cur < 8u ? "OCT- + " : "OCT+ + ");
    *p++ = 'K'; *p++ = (char)('1' + ((C3_ON ? c3_cur : cursor[vidx()]) & 3u)); *p = 0;
    return b;
}
static uint32_t help_sel_rows(uint32_t id, uint32_t want, char *b, uint32_t *meta)
{
    static const char *const LN[3] = {"LFO 1", "LFO 2", "LFO 3"};
    hrow_t h = {0, want, b};
    const char *s = help_item_desc(id);
    char kn[12], t[40];
    int32_t d = dest_of(id), lo = 0, hi = 0;
    uint32_t k;
    while (*s) {
        for (k = 0; s[k] && s[k] != '\n' && k < sizeof t - 1u; k++) t[k] = s[k];
        t[k] = 0;
        help_row(&h, t, "");
        s += k; if (*s) s++;
    }
    item_range(id, &lo, &hi);
    help_kn(kn);
    if (row_ask(id)) {
        str_cat(str_cat(t, kn), id == G_SQ_COPY ? " right: copy." : ": turn, stop, then turn again.");
        help_row(&h, t, "");
        if (id == G_SQ_COPY) { str_cat(str_cat(t, kn), " left, twice: paste."); help_row(&h, t, ""); }
    } else if (lo == hi) help_row(&h, "To read only: no knob changes it.", "");
    else { str_cat(str_cat(str_cat(t, C3_ON && c3_cur >= 4u ? "Hold " : "Turn "), kn), " to change it."); help_row(&h, t, ""); }
    if (meta) *meta = h.n;
    if (d < 0) return h.n;
    if (!(C3_ON && c3_cur >= 4u)) {             /* (OCT held picks another LFO: not from a side column) */
        str_cat(str_cat(str_cat(t, "Hold LFO + turn "), kn), set.qlfo ? ": LFO 2 on it." : ": LFO 1 on it."); help_row(&h, t, "");
        str_cat(str_cat(str_cat(t, "Hold ENV + turn "), kn), ": mod env on it."); help_row(&h, t, "");
    }
    if (meta) *meta = h.n;
    k = h.n;
    help_mod(&h, LN[0], patch[L1_DST], d, patch[L1_DEP]);
    help_mod(&h, LN[1], patch[L2_DST], d, patch[L2_DEP]);
    help_mod(&h, LN[2], set.l3[L3_DST], d, set.l3[L3_DEP]);
    help_mod(&h, "Mod env", patch[ME_DST], d, patch[ME_AMT]);
    if (d == D_CUT) help_mod(&h, "Filter env", D_CUT, d, patch[F_ENV]);
    if (patch[ST_ON]) help_mod(&h, "Step FX", patch[ST_DST], d, patch[ST_DEP]);
    for (lo = 0; lo < 4; lo++) if (patch[M1_SRC + lo * 3]) {
        static const char *const MN[4] = {"Matrix 1", "Matrix 2", "Matrix 3", "Matrix 4"};
        help_mod(&h, MN[lo], patch[M1_DST + lo * 3], d, patch[M1_AMT + lo * 3]);
    }
    if (h.n == k) help_row(&h, "Nothing moves it now.", "");
    return h.n;
}
static uint32_t help_total(uint32_t n)          /* the sheet's rows: the SELECTED block and its title, "Page controls", the page's lines */
{
    uint32_t sel = help_sel();
    return (sel != I_NONE ? 1u + help_sel_rows(sel, 0, 0, 0) : 0u) + (n > 1u ? n - 1u : 0u) + 1u;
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
