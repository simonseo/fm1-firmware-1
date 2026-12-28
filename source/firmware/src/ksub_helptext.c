/* SPDX-License-Identifier: GPL-3.0-only */
/* K-WASUB: the HELP's words: what each setting is, and what the value it is on means (1.2.22b). Included by ksub_help.c, which
 * wraps them to the screen. Plain words, for someone new to synths: what you hear, where a thing is found, and what the FM-1
 * does not have. Checked against ksub_dsp.c. A list's texts are in the order of its values: tests/knobs.c asks for all of them */
static const char *const HO_T[NENG][4][5] = {             /* an oscillator's P1..P4 by engine: what it is, then 0, low, middle, high */
    [E_ANALOG] = {
        [0] = {"The shape of the wave, which sets how bright it is.", "pure and round.", "soft, a little brighter than a sine.", "bright and buzzy.", "full and hollow."},
        [1] = {"How narrow the square wave is. Heard when Wave is near Square.", "even and full.", "slightly thinner.", "thin and nasal.", "a very thin buzz."},
        [2] = {"Overdrives this oscillator on its own.", "clean.", "warmer.", "thick.", "heavily overdriven."},
        [3] = {"Folds the wave back on itself, which adds bright, metallic tones.", "not folded.", "a little brighter.", "bright and metallic.", "extreme and glassy."},
    },
    [E_CS] = {
        [0] = {"The shape of both layers.", "bright and buzzy.", "bright, with some body.", "full and rich.", "thin and nasal."},
        [1] = {"How far apart the two layers are tuned.", "exactly together, not wide.", "slightly wide.", "wide and rich.", "clearly out of tune."},
        [2] = {"How much the layers move by themselves.", "still.", "slow movement inside the sound.", "lively, like a string section.", "loose and breathy, like old gear."},
        [3] = {"Multiplies the two layers, for a bell-like clang.", "off.", "a hint of metal.", "clearly like a bell.", "harsh and clangy."},
    },
    [E_WAVE] = {
        [0] = {"Where you are in the row of 8 waves.", "the first wave, the plainest.", "near the start.", "around the middle.", "near the end, usually the brightest."},
        [1] = {"Which row of 8 waves you move through."},
        [2] = {"Squeezes the wave to one side, which adds buzz.", "as drawn.", "a little brighter.", "clearly buzzier.", "sharp and thin."},
        [3] = {"Folds the wave back on itself, which adds bright, metallic tones.", "not folded.", "a little brighter.", "bright and metallic.", "extreme and glassy."},
    },
    [E_FM] = {
        [0] = {"How strongly the waves shake each other.", "a plain, soft tone.", "warm, with a little bite.", "bright, like an electric piano hit hard.", "harsh and metallic."},
        [1] = {"The pitch of the shaking waves against your note."},
        [2] = {"One wave shaking itself.", "clean.", "a bit more edge.", "buzzy, like a saw.", "noisy and broken."},
        [3] = {"Which of the 4 waves shake which. A > means shakes."},
    },
    [E_PHASE] = {
        [0] = {"How far the wave is squeezed out of shape.", "a plain sine.", "slightly brighter.", "bright.", "very bright and thin."},
        [1] = {"The shape the sine is squeezed into."},
        [2] = {"Mixes a plain sine back in, for body.", "none. The thinnest.", "a little body.", "a balanced mix.", "mostly a plain sine."},
        [3] = {"Folds the wave back on itself, which adds bright, metallic tones.", "not folded.", "a little brighter.", "bright and metallic.", "extreme and glassy."},
    },
    [E_SYNC] = {
        [0] = {"How high the restarted wave is pushed. Moving it makes the tearing sound.", "not pushed, a plain wave.", "a little edge.", "bright and tearing.", "very sharp."},
        [1] = {"The shape of the restarted wave.", "a saw: bright.", "mostly a saw.", "in between.", "mostly a square: hollow."},
        [2] = {"Softens the hard edge of each restart.", "as sharp as it gets.", "slightly softened.", "clearly smoother.", "soft and round."},
        [3] = {"Folds the wave back on itself, which adds bright, metallic tones.", "not folded.", "a little brighter.", "bright and metallic.", "extreme and glassy."},
    },
    [E_KICK] = {
        [0] = {"How high the note starts before it falls. This is the thump.", "no fall, just the low note.", "a soft thump.", "a hard kick.", "a laser-like zap."},
        [1] = {"How long that fall takes.", "a tiny click.", "short and tight.", "a clear drop.", "a long dive."},
        [2] = {"Overdrives the low note, so small speakers can play it.", "clean and deep.", "warmer.", "thick and buzzy.", "heavily distorted."},
        [3] = {"A tiny tick at the start, so the bass is heard in a busy mix.", "no tick.", "a light tick.", "a clear click.", "a hard snap."},
    },
    [E_GROWL] = {
        [0] = {"How rough the tone is before it reaches the mouth.", "smooth.", "a little rough.", "a proper growl.", "very rough."},
        [1] = {"The shape of the mouth. Put an LFO on it to make it talk.", "closed.", "rounded.", "open.", "wide."},
        [2] = {"How sharp and dirty the vowel is.", "soft.", "clearer.", "sharp.", "biting and distorted."},
        [3] = {"The kind of growl."},
    },
    [E_ADD] = {
        [0] = {"Balance between low and high tones.", "very dark.", "dark and round.", "balanced.", "bright."},
        [1] = {"How many tones are stacked on the note.", "one, almost a plain sine.", "a few. Soft.", "several. Full.", "all of them. The brightest."},
        [2] = {"Takes away every other tone.", "all of them play.", "losing the even ones: hollow.", "close to the hollowest.", "losing the odd ones: thinner and higher."},
        [3] = {"Which tones of the organ are pulled out."},
    },
};
static const char *const HO_WAVE2[8] = {
    "from a sine to a triangle, saw, square and thin pulse.",
    "starts plain and gains more and more treble.",
    "a rough peak that climbs higher.",
    "vowels: U, O, A, E, I.",
    "like FM: from plain to metallic.",
    "a square that gets thinner and thinner.",
    "a sine broken into steps, like old computers.",
    "a tearing saw that climbs higher."};
static const char *const HO_PHASE2[6] = {
    "bright and buzzy.",
    "hollow.",
    "thin, a short spike.",
    "a saw with a ringing whistle on top.",
    "a softer tone with a ringing whistle.",
    "a fuller tone with a ringing whistle."};
static const char *const HO_FM4[8] = {
    "wave 2 shakes wave 1. The classic, simple pair.",
    "a chain: 4 shakes 3, 3 shakes 2, 2 shakes 1. The wildest.",
    "3 and 4 both shake 2, which shakes 1. Dense.",
    "3 shakes 2, 2 and 4 both shake 1.",
    "4 shakes 3, 3 and 2 both shake 1.",
    "two pairs side by side. Good for electric pianos.",
    "4 shakes the other three, which you hear together. Wide and bright.",
    "none shakes another: like an organ. Index sets how loud 2, 3 and 4 are."};
static const char *const HO_GROWL4[8] = {
    "the plain talking bass.",
    "hollow and open.",
    "deeper, with a sub inside.",
    "rough and noisy.",
    "clangy and inharmonic.",
    "clear, like a small voice.",
    "high and piercing.",
    "fully distorted."};
static const char *const HO_ADD4[8] = {
    "every tone, like a bright saw wave.",
    "the three lowest. Warm jazz organ.",
    "the two lowest. Almost a sub.",
    "all of them at full. Big and loud.",
    "the four lowest. Rich gospel organ.",
    "every other one. Hollow, like a clarinet.",
    "a few high ones. Light, like a flute.",
    "a mix from low to high. A church organ."};
static const char *help_osc_val(uint32_t e, uint32_t k, int32_t v)   /* what P1..P4's value means */
{
    if (e >= NENG || k > 3u || !HO_T[e][k][0]) return 0;
    if (e == E_WAVE && k == 1u) return HO_WAVE2[clampi(v >> 4, 0, 7)];
    if (e == E_PHASE && k == 1u) return HO_PHASE2[clampi((v * 258 * 6) >> 15, 0, 5)];
    if (e == E_FM && k == 3u) return HO_FM4[clampi(v >> 4, 0, 7)];
    if (e == E_GROWL && k == 3u) return HO_GROWL4[clampi(v >> 4, 0, 7)];
    if (e == E_ADD && k == 3u) return HO_ADD4[clampi(v >> 4, 0, 7)];
    if (e == E_FM && k == 1u) {                 /* (RATIO: whole ones ring with the note) */
        uint32_t r = RATIO_Q8[clampi(v >> 3, 0, 15)];
        return r & 127u ? "it does not fit the note: clangy, like a bell or a gong." : r & 255u ? "half steps against the note: hollow, a little strange." : r == 256u ? "the same as your note: full and smooth." : "a whole number, so it stays in tune. Higher is brighter.";
    }
    if (e == E_ADD && k == 2u && v > 63) return HO_T[e][k][4];
    return HO_T[e][k][!v ? 1 : v < 43 ? 2 : v < 85 ? 3 : 4];
}
/* ---- the lists: a text a value */
static const char *const HV_A_ENG[11] = {
    "the classic synth waves: sine, triangle, saw and square. Simple and warm.",
    "two layers slightly out of tune, after the Yamaha CS-80. Wide and rich.",
    "a row of 8 waves you move through with Position. Good for sounds that change shape.",
    "waves that shake each other, as in a Yamaha DX7. Bells, electric pianos, metallic basses.",
    "a sine wave squeezed out of shape, as in a Casio CZ. Thin and glassy.",
    "an old engine, no longer used.",
    "a wave forced to start again with every note cycle. Sharp and tearing.",
    "an old engine, no longer used.",
    "a drum machine kick you can play as a bass: a thump, then a long low note.",
    "a rough tone through a filter shaped like a mouth. The talking bass of dubstep.",
    "plain tones stacked up like the drawbars of an organ."};
static const char *const HV_S_WAVE[4] = {
    "the purest and deepest, with no buzz.",
    "almost as pure, easier to hear on small speakers.",
    "hollow and buzzy, easy to hear.",
    "thin and nasal, the buzziest."};
static const char *const HV_S_OCT[3] = {
    "two octaves below your note. Very deep: small speakers may not play it.",
    "one octave below your note. The usual choice.",
    "the same note you play. Adds body, not depth."};
static const char *const HV_S_ROUTE[2] = {
    "closing the filter makes the sub quieter too.",
    "the sub skips the filter, so the low end stays steady when the filter moves."};
static const char *const HV_S_LOCK[2] = {
    "the sub runs on its own. Some notes may sound weaker than others.",
    "the sub follows Osc A exactly. It needs Osc A's Semi at 0."};
static const char *const HV_X_MODE[4] = {
    "both are simply heard together.",
    "the two are multiplied. Clangy, like a bell or a robot voice.",
    "Osc B shakes Osc A very fast. Rough and metallic. X-Mod sets how much.",
    "Osc A makes Osc B start again each time round. Sharp and tearing. X-Mod raises Osc B."};
static const char *const HV_F_TYPE[9] = {
    "takes away treble, steeply. The classic synth sound, warm and round.",
    "takes away treble, gently. Brighter and more open than LP 24.",
    "keeps the middle, takes away treble and bass. Thin, like a phone.",
    "takes away bass. Thin and light. Good for a build-up.",
    "cuts a narrow hole in the middle. Subtle, until you move the cutoff.",
    "shapes the sound like a mouth. The cutoff goes from A to E, I, O, U.",
    "adds a short echo that rings like a pipe or a string.",
    "takes away treble with a squelch, like a TB-303 acid bass.",
    "keeps a narrow slice of the middle. Thinner than Band."};
static const char *const HV_L1_SHP[9] = {
    "a smooth, even rise and fall.",
    "a straight rise and fall. A little firmer than a sine.",
    "jumps up, then falls. A pluck each time round.",
    "rises, then drops. Builds up each time round.",
    "jumps between two values. On, off, on, off.",
    "jumps to a new random value each time round.",
    "starts open and closes in a curve. Made for wobble basses.",
    "climbs in four steps, then starts again.",
    "slides slowly between random values. Never the same twice."};
static const char *const HV_L1_SYNC[2] = {
    "the speed is set in Hz (times per second) and ignores the tempo.",
    "the speed is set in beats, so the movement fits the music."};
static const char *const HV_L1_TRIG[2] = {
    "it keeps going round whatever you play, so notes start at different points.",
    "every note starts the movement from the same point."};
static const char *const HV_G_WOB_RCP[5] = {
    "pick one by turning right.",
    "a vowel that opens and closes, twice a beat.",
    "the classic dubstep wobble, once a beat.",
    "fast little steps that change the tone.",
    "slow vowels, like a voice speaking."};
static const char *const HV_ST_ON[2] = {
    "no effect. The rows for it do nothing yet.",
    "the rhythm is running on the sound."};
static const char *const HV_ST_PAT[16] = {
    "silent on the beat, loud between. Like the bass in house music.",
    "swells up after every beat, like a pumping kick.",
    "short chops with gaps, for dub chords.",
    "fast gating, the trance pad effect.",
    "loud on every third step.",
    "an uneven rhythm, like a breakbeat.",
    "short stabs off the beat, like a reggae guitar.",
    "long then two quick: a galloping rhythm.",
    "gets louder step by step over the bar.",
    "gets quieter step by step over the bar.",
    "the rolling rhythm of drum and bass.",
    "long blocks: a beat on, a beat off.",
    "quick repeats, then a hold and a gap.",
    "all levels mixed up, like an acid line.",
    "accents where you do not expect them.",
    "a new random rhythm on every bar."};
static const char *const HV_ST_RATE[6] = {
    "one step per beat. 16 steps last 4 bars.",
    "2 steps per beat. 16 steps last 2 bars.",
    "3 steps per beat (a triplet): a rolling, waltz-like feel.",
    "4 steps per beat. 16 steps last 1 bar. The usual choice.",
    "6 steps per beat (a triplet): fast and rolling.",
    "8 steps per beat. Very fast: 16 steps last half a bar."};
static const char *const HV_G_AR_RATE[6] = {
    "one note per beat.",
    "2 notes per beat.",
    "3 notes per beat (a triplet): a rolling feel.",
    "4 notes per beat. The usual choice.",
    "6 notes per beat (a triplet): fast and rolling.",
    "8 notes per beat. Very fast."};
static const char *const HV_M1_SRC[12] = {
    "this slot does nothing. Turn right to pick something.",
    "a wave that goes up and down over and over. Set its speed on the LFO page, LFO 1.",
    "a second wave that goes up and down over and over. Set its speed on the LFO page, LFO 2.",
    "rises and falls once per note. It is the filter's own: set it with Attack to Release on the SEL page.",
    "rises and falls once per note. Set it on the ENV page, second tab.",
    "how hard a note is played. The FM-1's own keys always send the same (100 of 127). It changes with a MIDI keyboard, or in the Bass Sequencer: hold a step's key and turn K4.",
    "a wheel you push with your thumb, left of the keys on most MIDI keyboards. The FM-1 has none: connect a keyboard to its MIDI jack, or through a computer by USB. Until you push one, nothing moves.",
    "pressing harder on a key you already hold (aftertouch). The FM-1's keys cannot feel it. It needs a MIDI keyboard that sends it.",
    "how high the key is. Middle C changes nothing, higher keys push up, lower keys push down.",
    "a new random amount for every note, so no two sound the same.",
    "the 16-step rhythm on the LFO page, Step Effects tab.",
    "a wave shared by all your sounds: it stays when you change sound. Set it on the LFO page, LFO 3."};
static const char *const HV_DR_ON[2] = {
    "the sound passes clean.",
    "the sound goes through it. Amount sets how much."};
static const char *const HV_CR_ON[2] = {
    "the sound passes clean.",
    "the sound goes through it. Bits and Rate set how rough."};
static const char *const HV_RV_ON[2] = {
    "the sound is dry, with no space around it.",
    "you hear the space. Mix sets how much."};
static const char *const HV_DL_ON[2] = {
    "no echoes.",
    "each note is repeated. Mix sets how loud."};
static const char *const HV_CH_ON[2] = {
    "the sound is left as it is.",
    "the sound is widened. Mix sets how much."};
static const char *const HV_PH_ON[2] = {
    "the sound is left as it is.",
    "the swoosh is running. Mix sets how much."};
static const char *const HV_CP_ON[2] = {
    "the sound keeps its natural ups and downs.",
    "loud parts are held down. Amount sets how much."};
static const char *const HV_DR_TYPE[4] = {
    "rounds the peaks. Warm and gentle.",
    "warm, a little lopsided, like an old tube amp.",
    "chops the peaks flat. Harsh and loud.",
    "bends the peaks back down. Metallic and strange."};
static const char *const HV_RV_TYPE[4] = {
    "small and short. Adds closeness.",
    "large and long. Good for pads.",
    "a metal plate: bright, thick and smooth.",
    "the boingy spring inside a guitar amp."};
static const char *const HV_DL_TYPE[4] = {
    "echoes jump between left and right.",
    "warm echoes that waver, like an old tape machine.",
    "clean, exact copies.",
    "dark echoes that go on longer, jumping left and right. The reggae sound."};
static const char *const HV_CP_PRATE[4] = {
    "on every beat, like a house or techno kick.",
    "twice a beat. Nervous and fast.",
    "every two beats. Slow and heavy.",
    "once a bar. A long swell."};
static const char *const HV_MB_MONO[7] = {
    "the bass stays as wide as the sound makes it.",
    "only the deepest sub is centered.",
    "the sub is centered.",
    "the sub and the low bass are centered.",
    "the bass is centered, the rest stays wide. A safe choice.",
    "all the bass is centered.",
    "the bass and part of the low mids are centered."};
static const char *const HV_SM_SEL[29] = {
    "no sample plays.",
    "a long, deep drum machine boom.",
    "a short kick drum.",
    "a snare drum.",
    "a voice saying \"oi\".",
    "a wide, detuned bass that repeats.",
    "a rough FM bass that repeats.",
    "a plucked string.",
    "a glassy electronic bell.",
    "a hit on a piece of metal.",
    "a short brass-like chord hit.",
    "the crackle of an old record.",
    "the hiss of a cassette.",
    "rain falling.",
    "wind blowing.",
    "random computer bleeps.",
    "what you recorded with Bounce.",
    "a guitar pick on a string. Adds a sharp start.",
    "a wooden bar hit with a mallet, like a marimba.",
    "the puff of air at the start of a flute note.",
    "the knock of a piano hammer.",
    "a laser falling fast.",
    "a slapped bass string.",
    "a tiny tick, to sharpen the start of a note.",
    "a record pushed back and forth.",
    "high bells, scattered.",
    "a soft, dark minor chord that follows the keys.",
    "bubbles under water.",
    "an electric hum with a ticking relay."};
static const char *const HV_SM_DIR[3] = {
    "from start to end, the normal way.",
    "backwards, from end to start.",
    "forwards, then backwards."};
static const char *const HV_SM_MODE[3] = {
    "drums play once, loops and textures repeat.",
    "repeats as long as you hold the key.",
    "plays one time, even if you keep holding."};
static const char *const HV_SM_KEY[3] = {
    "notes follow the keys, textures and clicks do not.",
    "higher keys play it higher.",
    "always the same pitch, whichever key you press."};
static const char *const HV_G_RS_LEN[3] = {
    "about one bar at 120 BPM.",
    "records 3 seconds.",
    "about two bars at 120 BPM."};
static const char *const HV_V_MODE[3] = {
    "one note at a time, each with a fresh start. The usual choice for bass.",
    "one note at a time. If you overlap two keys, the second flows on from the first.",
    "up to 4 notes at once, for chords."};
static const char *const HV_G_MU_LOCK[4] = {
    "Mutate may change anything.",
    "keeps the oscillators, changes the filter and movement.",
    "keeps the filter, changes the oscillators and movement.",
    "keeps the oscillators and the filter. Only the movement and dirt change."};
static const char *const HV_G_SQ_TYPE[5] = {
    "this step is silent.",
    "a normal note.",
    "a louder note, to stress it.",
    "glides in from the note before, without a new start.",
    "glides in, and is louder too."};
static const char *const HV_G_SQ_COND[11] = {
    "plays every time.",
    "plays on the 1st round of every 2.",
    "plays on the 2nd round of every 2.",
    "plays on the 1st round of every 4.",
    "plays on the 2nd round of every 4.",
    "plays on the 3rd round of every 4.",
    "plays on the 4th round of every 4. Good for a fill.",
    "plays only the first time after PLAY.",
    "plays every time except the first.",
    "plays only if the step before it played.",
    "plays only if the step after it is going to play."};
static const char *const HV_G_SQ_ON[3] = {
    "only the drums run. Play the bass yourself.",
    "the bassline runs, and you can play over it.",
    "the bassline runs. Press a key to move the whole line to that note."};
static const char *const HV_G_SQ_LKP[7] = {
    "how bright this step is.",
    "how much this step rings.",
    "how far the filter opens by itself on this step.",
    "how dirty the filter is on this step.",
    "how fast LFO 1 wobbles on this step.",
    "Osc A's first tone control on this step.",
    "where the sample starts on this step."};
static const char *const HV_G_SQ_CHAIN[2] = {
    "the pattern you see repeats.",
    "the patterns in the chain play in order, then start again."};
static const char *const HV_G_DK_KIT[4] = {
    "the deep, soft drum machine of hip hop and trap.",
    "the hard, punchy drum machine of house and techno.",
    "soft, deep drums with a chord stab and an echo.",
    "real-sounding drums, with a conga and a ride."};
static const char *const HV_G_DK_TRK[8] = {
    "the low thump that carries the beat.",
    "the sharp crack, usually on beats 2 and 4.",
    "a hand clap, often on top of the snare.",
    "a short, tight tick that keeps time.",
    "a longer, open hiss. The closed hat cuts it off.",
    "a round, tuned drum, for fills.",
    "an extra sound that depends on the kit.",
    "a long crash, to mark a new part."};
static const char *const HV_G_DK_HIT[3] = {
    "silent on this step.",
    "the drum plays.",
    "the drum plays louder."};
static const char *const HV_G_DK_ECHO[2] = {
    "the kit plays without echoes.",
    "the snare, toms and chord leave echoes."};
static const char *const HV_G_DK_MODE[3] = {
    "the drums and the bassline.",
    "the drums alone.",
    "the bassline alone."};
static const char *const HV_G_GR_STYLE[19] = {
    "",
    "a kick on every beat, hats in between.",
    "a kick on every beat, claps on 2 and 4.",
    "slow and spacious, the snare on beat 3.",
    "fast and broken, snares on 2 and 4.",
    "chopped, with loose extra snares.",
    "half speed: one heavy snare on beat 3.",
    "an uneven kick, like a sampled funk drummer.",
    "a skipping kick with shuffled hats.",
    "robot funk, with a skipping kick.",
    "a few small sounds around a steady kick.",
    "slow and heavy, the snare on beat 3.",
    "a deep kick with fast, rattling hats.",
    "a steady kick with hats on every step.",
    "only a kick, on every beat.",
    "a soft, steady kick with loose hats.",
    "a straight rock beat.",
    "a busy, syncopated groove.",
    "a swinging ride cymbal and a light kick."};
static const char *const HV_G_DK_PRE[19] = {
    "your own beat. Turning back here brings it back.",
    "a kick on every beat, hats in between.",
    "a kick on every beat, claps on 2 and 4.",
    "slow and spacious, the snare on beat 3.",
    "fast and broken, snares on 2 and 4.",
    "chopped, with loose extra snares.",
    "half speed: one heavy snare on beat 3.",
    "an uneven kick, like a sampled funk drummer.",
    "a skipping kick with shuffled hats.",
    "robot funk, with a skipping kick.",
    "a few small sounds around a steady kick.",
    "slow and heavy, the snare on beat 3.",
    "a deep kick with fast, rattling hats.",
    "a steady kick with hats on every step.",
    "only a kick, on every beat.",
    "a soft, steady kick with loose hats.",
    "a straight rock beat.",
    "a busy, syncopated groove.",
    "a swinging ride cymbal and a light kick."};
static const char *const HV_G_GR_FILL[4] = {
    "no break.",
    "two quick snares at the end.",
    "four quick snares at the end.",
    "four snares with toms, then a cymbal on the next round."};
static const char *const HV_G_GR_SCALE[8] = {
    "every note is allowed, wrong ones too.",
    "sad or serious. The safest choice for bass music.",
    "bright and happy.",
    "minor, but a little brighter. Funky.",
    "dark and tense, almost Spanish.",
    "only 5 notes, so everything fits. Easy to play.",
    "minor with an eastern, dramatic turn.",
    "6 notes with a bluesy edge."};
static const char *const HV_G_GR_KICK[3] = {
    "notes fall anywhere.",
    "bass and kick hit together. Heavy.",
    "the bass fills the gaps, so the kick stays clear."};
static const char *const HV_G_GR_LEN[3] = {
    "1 bar.",
    "2 bars.",
    "4 bars."};
static const char *const HV_G_AR_ON[2] = {
    "keys play normally.",
    "hold two or more keys to hear it."};
static const char *const HV_G_AR_MODE[5] = {
    "from the lowest note to the highest.",
    "from the highest note to the lowest.",
    "up, then back down.",
    "in no fixed order.",
    "in the order you pressed the keys."};
static const char *const HV_G_AR_OCT[4] = {
    "only the notes you hold.",
    "the notes, then again one octave up.",
    "the notes over 3 octaves.",
    "the notes over 4 octaves."};
static const char *const HV_G_DEEP[5] = {
    "the bass is left as it is.",
    "a gentle lift below 90 Hz.",
    "a strong lift below 90 Hz. Can be too much on big speakers.",
    "adds tones above the sub, so small speakers can play it.",
    "the gentle lift and the added tones together."};
static const char *const HV_G_GRID[2] = {
    "all speeds, with the rolling ones: triplets (T) and dotted (D).",
    "only the straight speeds. Harder to pick a wrong one while playing."};
static const char *const HV_G_THEME[6] = {
    "warm light grey and blue.",
    "dark grey and sky blue, easy on the eyes at night.",
    "dark brown and orange.",
    "pale green and dark green.",
    "black and bright lime.",
    "off-white and red."};
static const char *const HV_G_FONT[3] = {
    "plain and clear.",
    "round and modern.",
    "square and technical."};
static const char *const HV_G_UI[2] = {
    "one list per page. K1 to K4 work the rows you see.",
    "12 settings per page in three columns. Hold OCT- or OCT+ for the outer two."};
static const char *const HV_G_ZOOM[2] = {
    "the normal size.",
    "easier to read from further away."};
static const char *const HV_G_BRI[4] = {
    "dim. Saves power.",
    "fine for indoors.",
    "for a bright room.",
    "as bright as it goes."};
static const char *const HV_G_QLFO[2] = {
    "LFO 1, the one used for wobbles.",
    "LFO 2, so the wobble on LFO 1 is left alone."};
static const char *const HV_G_ASAVE[2] = {
    "only what you save yourself is kept.",
    "saves once a minute, when no note is playing."};
static const char *const HV_G_NORM[2] = {
    "each sound keeps its own loudness.",
    "the volume adjusts itself over a few seconds. The drums are left alone."};
static const char *const HV_G_CLICK[3] = {
    "no tick.",
    "you hear it only while recording.",
    "you hear it whenever the sequencer plays."};
static const char *const HV_G_ACCEL[4] = {
    "a knob always moves by the same amount.",
    "a fast turn moves a bit further.",
    "a fast turn moves much further.",
    "keep turning and it speeds up even more."};
static const char *const HV_G_ASK[2] = {
    "it starts with the layout you used last.",
    "it asks: Classic or Shift."};
static const char *const HV_G_CON[3] = {
    "softer blacks.",
    "deeper blacks.",
    "the deepest blacks."};
static const char *const HV_G_MLEARN[3] = {
    "turn right to start.",
    "now turn the knob here that you want to control.",
    "now move the knob on the other device."};
static const char *const HV_G_CLOCK[2] = {
    "the FM-1 uses its own Tempo.",
    "it follows the tempo of a computer or other gear."};
static const char *const HV_G_MSTART[2] = {
    "nothing happens here.",
    "the bassline and the drums start and stop too."};
static const char *const HV_G_MPROG[2] = {
    "nothing happens here.",
    "that sound is loaded."};
static const char *const HV_G_MCLK[4] = {
    "nothing is sent.",
    "only the tempo.",
    "only the keys you press, to record them.",
    "the keys you press, and the tempo."};
static const char *const HV_G_SYNC[2] = {
    "no pulse. Normal stereo sound.",
    "the left output carries the pulse, the right one all the sound. Use a cable that splits them."};
static const char *const HV_G_LV_STUT[6] = {
    "the sound plays normally.",
    "repeats one beat.",
    "repeats half a beat.",
    "repeats a quarter of a beat. The usual stutter.",
    "very fast repeats.",
    "so fast it turns into a buzz."};
static const char *const HV_G_EQ_T[7] = {
    "this band does nothing.",
    "takes away everything below its frequency.",
    "turns the bass below its frequency up or down.",
    "turns the area around its frequency up or down.",
    "removes a narrow slice at its frequency.",
    "turns the treble above its frequency up or down.",
    "takes away everything above its frequency."};
/* ---- the amounts: at 0, a little, about half, a lot */
static const struct { uint8_t id; const char *t[4]; } HB[] = {
    {A_LVL, {"it is off.", "quiet, just a hint behind the other one.", "a good part of the sound.", "full, it leads the sound."}},
    {B_LVL, {"it is off.", "quiet, just a hint behind the other one.", "a good part of the sound.", "full, it leads the sound."}},
    {S_LVL, {"no sub.", "a little extra weight.", "solid low end.", "a very heavy low end. Watch your speakers."}},
    {N_LVL, {"no noise.", "a breath of air on top.", "clearly breathy.", "as much wind as note."}},
    {N_COL, {"bright, like a hiss.", "slightly softened.", "dull, like distant wind.", "a dark rumble."}},
    {X_AMT, {"no effect.", "a touch of roughness.", "clearly rough and metallic.", "extreme. The note itself may get lost."}},
    {X_DRIFT, {"perfectly steady.", "just alive, you hardly notice it.", "clearly loose, like old gear.", "wobbly and out of tune."}},
    {F_RES, {"smooth, no ringing.", "a little edge.", "a clear squelch.", "a strong whistle. The bass gets thinner."}},
    {F_DRV, {"clean.", "a little warmer.", "thick and crunchy.", "heavily distorted."}},
    {F_KEY, {"the same for every key. High notes may sound dull.", "high keys are a little brighter.", "high keys are clearly brighter.", "the filter follows the keys almost exactly."}},
    {F_VEL, {"force makes no difference.", "soft notes are slightly darker.", "soft notes are clearly darker.", "soft notes are very dark, hard ones bright."}},
    {AE_S, {"drops all the way, like a pluck.", "drops low while you hold.", "stays about halfway.", "hardly drops, or not at all."}},
    {FE_S, {"drops all the way, like a pluck.", "drops low while you hold.", "stays about halfway.", "hardly drops, or not at all."}},
    {L1_PH, {"from the beginning.", "a little way in.", "about halfway through.", "near the end."}},
    {L2_PH, {"from the beginning.", "a little way in.", "about halfway through.", "near the end."}},
    {L1_SMO, {"jumps stay sharp.", "jumps are slightly softened.", "jumps turn into slides.", "very soft. Fast movement almost disappears."}},
    {L2_SMO, {"jumps stay sharp.", "jumps are slightly softened.", "jumps turn into slides.", "very soft. Fast movement almost disappears."}},
    {ST_GATE, {"the volume is not cut.", "quiet steps dip a little.", "quiet steps dip clearly.", "quiet steps are almost or fully silent."}},
    {ST_SMO, {"steps change at once.", "edges are slightly rounded.", "steps melt together.", "very soft. A fast rhythm almost disappears."}},
    {DR_AMT, {"hardly any distortion.", "warm and a bit louder.", "clearly gritty.", "fully overloaded."}},
    {DR_MIX, {"only the clean sound.", "mostly clean, a little dirt under it.", "half and half.", "mostly or only the effect."}},
    {CR_MIX, {"only the clean sound.", "mostly clean, a little dirt under it.", "half and half.", "mostly or only the effect."}},
    {CR_BITS, {"full quality.", "slightly grainy.", "like an old game console.", "almost pure noise and buzz."}},
    {CR_RATE, {"full quality.", "a little dull and grainy.", "a clear metallic ring.", "broken up, the note is hard to hear."}},
    {RV_MIX, {"no reverb is heard.", "a sense of space. Right for bass.", "clearly in a room.", "far away. The low end gets muddy."}},
    {RV_SIZE, {"as small as it gets.", "small and short.", "medium.", "huge, with a long tail."}},
    {RV_DAMP, {"bright all the way, like tiles.", "slightly softened.", "warm, like a room with curtains.", "dark, only the lows ring on."}},
    {DL_MIX, {"no echoes are heard.", "echoes in the background.", "clear echoes.", "echoes as loud as the notes."}},
    {DL_FB, {"one echo only.", "a few echoes.", "many echoes, slowly fading.", "they go on for a very long time."}},
    {DL_TONE, {"very dark echoes.", "dark, they sit behind the sound.", "slightly softened.", "bright, close to the original."}},
    {CH_MIX, {"not heard.", "subtle.", "clear.", "strong. The effect takes over."}},
    {PH_MIX, {"not heard.", "subtle.", "clear.", "strong. The effect takes over."}},
    {CH_RATE, {"almost still.", "slow and lush.", "a gentle shimmer.", "a fast warble."}},
    {CH_DEP, {"no detuning.", "slightly wide.", "wide and rich.", "seasick, clearly out of tune."}},
    {PH_DEP, {"it does not move.", "a small movement.", "a clear swoosh.", "sweeps the whole sound."}},
    {PH_FB, {"soft and hollow.", "slightly sharper.", "a clear, singing edge.", "sharp, almost like a whistle."}},
    {CP_AMT, {"hardly any effect.", "gentle.", "firm and dense.", "very flat and loud."}},
    {CP_ATK, {"at once. Smooth, but less punch.", "quickly.", "lets the start of each note through.", "slowly. The most punch."}},
    {CP_REL, {"at once. Can sound nervous.", "quickly, lively.", "smoothly.", "slowly, very steady."}},
    {CP_PUMP, {"no ducking.", "a light bounce.", "a clear pumping.", "drops to near silence each time."}},
    {G_LV_PUMP, {"no ducking.", "a light bounce.", "a clear pumping.", "drops to near silence each time."}},
    {OT_AMT, {"off.", "a little fuller.", "big and bright.", "extreme. Even quiet noise gets loud."}},
    {MS_GLUE, {"off.", "light.", "firm.", "strong. The sound may lose punch."}},
    {MS_SUB, {"off.", "a little deeper.", "clearly deeper.", "very heavy. Watch your speakers."}},
    {SM_LVL, {"silent.", "in the background.", "clearly there.", "in front."}},
    {SM_START, {"plays from the very beginning.", "skips the first moment.", "starts around the middle.", "starts near the end."}},
    {SM_END, {"plays to the end.", "stops a little early.", "stops around the middle.", "only a short piece plays."}},
    {V_VEL, {"every note is equally loud.", "soft notes are a bit quieter.", "soft notes are clearly quieter.", "soft notes almost vanish."}},
    {G_MC1, {"the sound as it was saved.", "a little.", "clearly changed.", "close to its furthest point."}},
    {G_MC2, {"the sound as it was saved.", "a little.", "clearly changed.", "close to its furthest point."}},
    {G_MC3, {"the sound as it was saved.", "a little.", "clearly changed.", "close to its furthest point."}},
    {G_MC4, {"the sound as it was saved.", "a little.", "clearly changed.", "close to its furthest point."}},
    {G_MUTATE, {"your own sound. Turn right for a new idea, back to 0 to undo it.", "very close to your sound.", "halfway to the new sound.", "the new sound. Go to 0 and up again for another."}},
    {G_DK_LVL, {"silent.", "quiet.", "medium.", "loud."}},
    {G_DK_VOL, {"silent.", "quiet.", "medium.", "loud."}},
    {G_DK_DEC, {"as short as it goes.", "short and dry.", "medium.", "long and ringing."}},
    {G_DK_TONE, {"the darkest or softest it gets.", "on the soft side.", "balanced.", "bright, with more click or snap."}},
    {G_LV_TAPE, {"normal speed.", "slightly slowed, lower in pitch.", "about half speed.", "almost or fully stopped."}},
    {G_LV_FRES, {"smooth.", "a little edge.", "a clear squelch.", "a strong whistle."}},
};
/* ---- the ones that go both ways: below 0, 0, above */
static const struct { uint8_t id; const char *t[3]; } HS[] = {
    {F_ENV, {"each note starts dark and opens up.", "the filter does not move by itself.", "each note starts bright, then closes. The classic pluck."}},
    {ME_AMT, {"pushes the setting down, then lets it come back.", "it does nothing.", "pushes the setting up, then lets it come back."}},
    {L1_DEP, {"moves it, but the other way round: down first.", "the LFO does nothing.", "moves it up and down by this much."}},
    {L2_DEP, {"moves it, but the other way round: down first.", "the LFO does nothing.", "moves it up and down by this much."}},
    {G_L3_DEP, {"moves it, but the other way round: down first.", "the LFO does nothing.", "moves it up and down by this much."}},
    {ST_DEP, {"loud steps push the setting down.", "the setting is not moved.", "loud steps push the setting up."}},
    {M1_AMT, {"pushes the setting down when the source goes up.", "this slot does nothing.", "pushes the setting up when the source goes up."}},
    {M2_AMT, {"pushes the setting down when the source goes up.", "this slot does nothing.", "pushes the setting up when the source goes up."}},
    {M3_AMT, {"pushes the setting down when the source goes up.", "this slot does nothing.", "pushes the setting up when the source goes up."}},
    {M4_AMT, {"pushes the setting down when the source goes up.", "this slot does nothing.", "pushes the setting up when the source goes up."}},
    {G_MC_AMT, {"turning the macro up turns this setting down.", "the macro does not move it.", "turning the macro up turns this setting up."}},
    {OT_LOW, {"less low end.", "as OTT makes it.", "more low end."}},
    {OT_HIGH, {"less treble, smoother.", "as OTT makes it.", "more treble, sharper."}},
    {A_OCT, {"deeper than the key you press.", "the octave you play.", "higher than the key you press."}},
    {B_OCT, {"deeper than the key you press.", "the octave you play.", "higher than the key you press."}},
    {A_FINE, {"slightly flat. Against the other oscillator it gives a slow beating.", "exactly in tune.", "slightly sharp. Against the other oscillator it gives a slow beating."}},
    {B_FINE, {"slightly flat. Against the other oscillator it gives a slow beating.", "exactly in tune.", "slightly sharp. Against the other oscillator it gives a slow beating."}},
    {G_DK_TUNE, {"lower and heavier.", "its normal pitch.", "higher and tighter."}},
    {G_LV_FLT, {"takes away treble. Further left is darker.", "nothing is taken away.", "takes away bass. Further right is thinner."}},
    {SM_SPEED, {"faster than normal.", "normal speed.", "slower than normal."}},
};
static const char *const HV_SEMI[12] = {
    "1 semitone (the next key)",
    "2 semitones (one full tone)",
    "3 semitones (a minor third)",
    "4 semitones (a major third)",
    "5 semitones (a fourth)",
    "6 semitones",
    "7 semitones (a fifth)",
    "8 semitones",
    "9 semitones (a sixth)",
    "10 semitones",
    "11 semitones",
    "one octave"};
static const char *help_time(uint32_t id, int32_t v)   /* a time, by what it feels like (KS_ENV_MS10: tenths of ms) */
{
    uint32_t t = KS_ENV_MS10[v & 127], k = t < 100u ? 0u : t < 800u ? 1u : t < 4000u ? 2u : t < 15000u ? 3u : 4u;
    static const char *const A[5] = {"at once. Punchy.", "quick, with a slightly soft start.", "a soft start, like a bow on a string.", "a slow swell.", "a very slow fade in. Short notes may not be heard."};
    static const char *const D[5] = {"a click, almost nothing.", "very short and tight.", "short, like a pluck.", "a long, smooth fall.", "a very slow fall."};
    static const char *const R[5] = {"stops at once.", "a short, clean end.", "a soft end.", "fades out slowly.", "rings on for a long time. Notes may blur together."};
    return id == AE_A || id == FE_A || id == ME_A ? A[k] : id == AE_R || id == FE_R ? R[k] : D[k];
}
static const char *help_cut(int32_t v)          /* the cutoff, by what is left of the sound */
{
    uint32_t hz = KS_CUT_HZ[(v & 127) * 2], k = hz < 150u ? 0u : hz < 500u ? 1u : hz < 1800u ? 2u : hz < 6000u ? 3u : 4u;
    static const char *const LP[5] = {"only the deepest lows are left.", "dark and muffled, as if behind a wall.", "warm and round, not much treble.", "fairly bright, only the top is softened.", "open: you hear nearly everything."};
    static const char *const HP[5] = {"nearly everything is left.", "the deep bass is gone.", "thin, the bass is gone.", "only treble is left.", "only a faint sizzle is left."};
    static const char *const BP[5] = {"works on the deep bass.", "works on the bass.", "works on the low middle, where voices are.", "works on the upper middle, where it bites.", "works on the treble."};
    switch (patch[F_TYPE]) {
    case FT_LP24: case FT_LP12: case FT_DIODE: return LP[k];
    case FT_HP: return HP[k];
    case FT_VOWEL: return v < 16 ? "near A, as in car." : v < 48 ? "near E, as in bed." : v < 80 ? "near I, as in see." : v < 112 ? "near O, as in more." : "near U, as in moon.";
    default: return BP[k];
    }
}
/* what the value v of a setting means, in words (0: it says it all by itself, or ksub_help.c works it out) */
static const char *help_val(uint32_t id, int32_t v)
{
    uint32_t i;
    switch (id) {
    case A_ENG: case B_ENG: return v >= 0 && v < 11 ? HV_A_ENG[v] : 0;
    case S_WAVE: return v >= 0 && v < 4 ? HV_S_WAVE[v] : 0;
    case S_OCT: return v >= 0 && v < 3 ? HV_S_OCT[v] : 0;
    case S_ROUTE: return v >= 0 && v < 2 ? HV_S_ROUTE[v] : 0;
    case S_LOCK: return v >= 0 && v < 2 ? HV_S_LOCK[v] : 0;
    case X_MODE: return v >= 0 && v < 4 ? HV_X_MODE[v] : 0;
    case F_TYPE: return v >= 0 && v < 9 ? HV_F_TYPE[v] : 0;
    case L1_SHP: case L2_SHP: case G_L3_SHP: return v >= 0 && v < 9 ? HV_L1_SHP[v] : 0;
    case L1_SYNC: case L2_SYNC: case G_L3_SYNC: return v >= 0 && v < 2 ? HV_L1_SYNC[v] : 0;
    case L1_TRIG: case L2_TRIG: return v >= 0 && v < 2 ? HV_L1_TRIG[v] : 0;
    case G_WOB_RCP: return v >= 0 && v < 5 ? HV_G_WOB_RCP[v] : 0;
    case ST_ON: return v >= 0 && v < 2 ? HV_ST_ON[v] : 0;
    case ST_PAT: return v >= 0 && v < 16 ? HV_ST_PAT[v] : 0;
    case ST_RATE: case G_SQ_RATE: return v >= 0 && v < 6 ? HV_ST_RATE[v] : 0;
    case G_AR_RATE: return v >= 0 && v < 6 ? HV_G_AR_RATE[v] : 0;
    case M1_SRC: case M2_SRC: case M3_SRC: case M4_SRC: return v >= 0 && v < 12 ? HV_M1_SRC[v] : 0;
    case DR_ON: return v >= 0 && v < 2 ? HV_DR_ON[v] : 0;
    case CR_ON: return v >= 0 && v < 2 ? HV_CR_ON[v] : 0;
    case RV_ON: return v >= 0 && v < 2 ? HV_RV_ON[v] : 0;
    case DL_ON: return v >= 0 && v < 2 ? HV_DL_ON[v] : 0;
    case CH_ON: return v >= 0 && v < 2 ? HV_CH_ON[v] : 0;
    case PH_ON: return v >= 0 && v < 2 ? HV_PH_ON[v] : 0;
    case CP_ON: return v >= 0 && v < 2 ? HV_CP_ON[v] : 0;
    case DR_TYPE: return v >= 0 && v < 4 ? HV_DR_TYPE[v] : 0;
    case RV_TYPE: return v >= 0 && v < 4 ? HV_RV_TYPE[v] : 0;
    case DL_TYPE: return v >= 0 && v < 4 ? HV_DL_TYPE[v] : 0;
    case CP_PRATE: case G_LV_PRATE: return v >= 0 && v < 4 ? HV_CP_PRATE[v] : 0;
    case MB_MONO: return v >= 0 && v < 7 ? HV_MB_MONO[v] : 0;
    case SM_SEL: return v >= 0 && v < 29 ? HV_SM_SEL[v] : 0;
    case SM_DIR: return v >= 0 && v < 3 ? HV_SM_DIR[v] : 0;
    case SM_MODE: return v >= 0 && v < 3 ? HV_SM_MODE[v] : 0;
    case SM_KEY: return v >= 0 && v < 3 ? HV_SM_KEY[v] : 0;
    case G_RS_LEN: return v >= 0 && v < 3 ? HV_G_RS_LEN[v] : 0;
    case V_MODE: return v >= 0 && v < 3 ? HV_V_MODE[v] : 0;
    case G_MU_LOCK: return v >= 0 && v < 4 ? HV_G_MU_LOCK[v] : 0;
    case G_SQ_TYPE: return v >= 0 && v < 5 ? HV_G_SQ_TYPE[v] : 0;
    case G_SQ_COND: case G_DK_COND: return v >= 0 && v < 11 ? HV_G_SQ_COND[v] : 0;
    case G_SQ_ON: return v >= 0 && v < 3 ? HV_G_SQ_ON[v] : 0;
    case G_SQ_LKP: return v >= 0 && v < 7 ? HV_G_SQ_LKP[v] : 0;
    case G_SQ_CHAIN: return v >= 0 && v < 2 ? HV_G_SQ_CHAIN[v] : 0;
    case G_DK_KIT: return v >= 0 && v < 4 ? HV_G_DK_KIT[v] : 0;
    case G_DK_TRK: return v >= 0 && v < 8 ? HV_G_DK_TRK[v] : 0;
    case G_DK_HIT: return v >= 0 && v < 3 ? HV_G_DK_HIT[v] : 0;
    case G_DK_ECHO: return v >= 0 && v < 2 ? HV_G_DK_ECHO[v] : 0;
    case G_DK_MODE: return v >= 0 && v < 3 ? HV_G_DK_MODE[v] : 0;
    case G_GR_STYLE: return v >= 0 && v < 19 ? HV_G_GR_STYLE[v] : 0;
    case G_DK_PRE: return v >= 0 && v < 19 ? HV_G_DK_PRE[v] : 0;
    case G_GR_FILL: return v >= 0 && v < 4 ? HV_G_GR_FILL[v] : 0;
    case G_GR_SCALE: return v >= 0 && v < 8 ? HV_G_GR_SCALE[v] : 0;
    case G_GR_KICK: return v >= 0 && v < 3 ? HV_G_GR_KICK[v] : 0;
    case G_GR_LEN: return v >= 0 && v < 3 ? HV_G_GR_LEN[v] : 0;
    case G_AR_ON: return v >= 0 && v < 2 ? HV_G_AR_ON[v] : 0;
    case G_AR_MODE: return v >= 0 && v < 5 ? HV_G_AR_MODE[v] : 0;
    case G_AR_OCT: return v >= 0 && v < 4 ? HV_G_AR_OCT[v] : 0;
    case G_DEEP: return v >= 0 && v < 5 ? HV_G_DEEP[v] : 0;
    case G_GRID: return v >= 0 && v < 2 ? HV_G_GRID[v] : 0;
    case G_THEME: return v >= 0 && v < 6 ? HV_G_THEME[v] : 0;
    case G_FONT: return v >= 0 && v < 3 ? HV_G_FONT[v] : 0;
    case G_UI: return v >= 0 && v < 2 ? HV_G_UI[v] : 0;
    case G_ZOOM: return v >= 0 && v < 2 ? HV_G_ZOOM[v] : 0;
    case G_BRI: return v >= 0 && v < 4 ? HV_G_BRI[v] : 0;
    case G_QLFO: return v >= 0 && v < 2 ? HV_G_QLFO[v] : 0;
    case G_ASAVE: return v >= 0 && v < 2 ? HV_G_ASAVE[v] : 0;
    case G_NORM: return v >= 0 && v < 2 ? HV_G_NORM[v] : 0;
    case G_CLICK: return v >= 0 && v < 3 ? HV_G_CLICK[v] : 0;
    case G_ACCEL: return v >= 0 && v < 4 ? HV_G_ACCEL[v] : 0;
    case G_ASK: return v >= 0 && v < 2 ? HV_G_ASK[v] : 0;
    case G_CON: return v >= 0 && v < 3 ? HV_G_CON[v] : 0;
    case G_MLEARN: return HV_G_MLEARN[ml_state % 3u];
    case G_CLOCK: return v >= 0 && v < 2 ? HV_G_CLOCK[v] : 0;
    case G_MSTART: return v >= 0 && v < 2 ? HV_G_MSTART[v] : 0;
    case G_MPROG: return v >= 0 && v < 2 ? HV_G_MPROG[v] : 0;
    case G_MCLK: return v >= 0 && v < 4 ? HV_G_MCLK[v] : 0;
    case G_SYNC: return v >= 0 && v < 2 ? HV_G_SYNC[v] : 0;
    case G_LV_STUT: return v >= 0 && v < 6 ? HV_G_LV_STUT[v] : 0;
    case G_EQ_T: return v >= 0 && v < 7 ? HV_G_EQ_T[v] : 0;
    case A_P1: case A_P2: case A_P3: return help_osc_val((uint32_t)patch[A_ENG], id - A_P1, v);
    case B_P1: case B_P2: case B_P3: return help_osc_val((uint32_t)patch[B_ENG], id - B_P1, v);
    case A_P4: return help_osc_val((uint32_t)patch[A_ENG], 3u, v);
    case B_P4: return help_osc_val((uint32_t)patch[B_ENG], 3u, v);
    case F_CUT: return help_cut(v);
    case AE_A: case AE_D: case AE_R: case FE_A: case FE_D: case FE_R: case ME_A: case ME_D: return help_time(id, v);
    case L1_RATE: case L2_RATE: case PH_RATE: {
        uint32_t h = KS_LFO_HZ100[v & 127];
        return h < 30u ? "very slow, a few seconds or more each time." : h < 200u ? "slow, easy to follow." : h < 800u ? "fast, like a wobble or vibrato." : "so fast it turns into a buzz.";
    }
    case I_ABMIX: return v < 8 ? "only Osc A." : v < 60 ? "more of Osc A." : v <= 68 ? "both the same." : v < 120 ? "more of Osc B." : "only Osc B.";
    case MS_VOL: return v < 40 ? "very quiet." : v < 85 ? "a bit quieter than usual." : v <= 105 ? "the usual level." : "louder than usual.";
    case V_GLIDE: { uint32_t t = KS_GLIDE_MS10[v & 127]; return !v ? "notes jump straight to pitch." : t < 400u ? "a very quick slide, just a hint." : t < 1500u ? "a clear bass slide." : "a long, slow slide."; }
    case V_BEND: return !v ? "the wheel does nothing." : v == 2 ? "one full tone each way. The usual setting." : v == 12 ? "a whole octave each way." : v == 24 ? "two octaves each way, for dives." : "the furthest the wheel can bend, each way.";
    case A_SEMI: case B_SEMI: case SM_TUNE:
        if (!v) return "the key you play.";
        return (v < 0 ? -v : v) > 12 ? (v < 0 ? "more than an octave lower." : "more than an octave higher.") : 0;
    case G_SQ_LKV: return v < PD[PB_ID[(uint32_t)item_get(G_SQ_LKP) % NPKB]].lo ? "this step uses the sound's own value. Turn right to give it another." : "this step has its own value.";
    case G_SQ_GATE: return v == 15 ? "it holds until the next note." : v == 4 ? "right up to the next step." : v < 4 ? "short, with a gap after it." : "it carries on over the next steps.";
    case G_SQ_PROB: return v >= 100 ? "always plays." : !v ? "never plays." : v < 50 ? "plays now and then." : v == 50 ? "plays half the time." : "plays most of the time.";
    case G_DK_PROB: return v >= 15 ? "always plays." : v > 6 ? "plays most of the time." : v == 6 ? "plays half the time." : "plays now and then.";
    case G_SQ_SWING: case G_DK_SWING: return !v ? "straight, exactly in time." : v < 17 ? "a light shuffle." : v < 36 ? "a clear swing." : "a heavy, limping swing.";
    case G_GR_DENS: return v < 5 ? "fewer hits than the style usually has." : v == 5 ? "the style as it is meant to be." : "extra hats fill it up.";
    case G_GR_BDENS: return v < 3 ? "a few notes, lots of space." : v < 7 ? "a steady line." : "a note on almost every step.";
    case G_GR_BOCT: case G_GR_BSLIDE: return !v ? "never." : v < 4 ? "now and then." : v < 8 ? "often." : "nearly always.";
    case G_AR_GATE: return v < 4 ? "short and choppy." : v < 8 ? "separate notes." : v < 10 ? "nearly touching." : "each runs into the next.";
    case G_DK_KSAT: return !v ? "a clean kick." : v < 3 ? "a bit more punch." : v < 6 ? "hard and loud." : "fully distorted.";
    case G_DK_SNAP: return !v ? "the kit's own snare." : v < 3 ? "a little more rattle." : v < 6 ? "a crisp, noisy snare." : "mostly noise, long.";
    case G_SQ_PRESET: return !v ? "your own bassline. Turning back here brings it back." : "from the library. Turn back to My Pattern to undo it.";
    case G_MIDICH: return !v ? "listens to all channels. The easy choice." : "listens to this channel only.";
    case G_MMAP: return v ? "these stay until you clear them." : "none yet. Use MIDI Learn to add one.";
    case G_SQ_LEN: case G_DK_LEN: return v == 16 ? "one bar, when a step is 1/16." : v == 32 ? "two bars, when a step is 1/16." : v == 64 ? "four bars, when a step is 1/16." : v % 4 ? "an odd length: it drifts against the beat." : "a part of a bar, so it shifts against the beat.";
    }
    for (i = 0; i < sizeof HB / sizeof HB[0]; i++) if (HB[i].id == id) return HB[i].t[!v ? 0 : v < 43 ? 1 : v < 85 ? 2 : 3];
    for (i = 0; i < sizeof HS / sizeof HS[0]; i++) if (HS[i].id == id) return HS[i].t[v < 0 ? 0 : v ? 2 : 1];
    return 0;
}
/* what a setting is */
static const char *help_item_desc(uint32_t id)
{
    switch (id) {
    case A_P1: case A_P2: case A_P3: return HO_T[(uint32_t)patch[A_ENG] % NENG][id - A_P1][0];
    case B_P1: case B_P2: case B_P3: return HO_T[(uint32_t)patch[B_ENG] % NENG][id - B_P1][0];
    case A_P4: return HO_T[(uint32_t)patch[A_ENG] % NENG][3][0];
    case B_P4: return HO_T[(uint32_t)patch[B_ENG] % NENG][3][0];
    case F_CUT:
        switch (patch[F_TYPE]) {
        case FT_LP24: case FT_LP12: case FT_DIODE: return "How bright the sound is. The filter takes away the treble above this point.";
        case FT_HP: return "How thin the sound is. The filter takes away the bass below this point.";
        case FT_VOWEL: return "Which vowel the filter says.";
        case FT_COMB: return "The pitch the filter rings at.";
        case FT_NOTCH: return "Where the filter cuts its hole.";
        default: return "Which part of the sound the filter keeps.";
        }
    case G_CLEAR:
        return vidx() == V_GROOVE ? "Erases the beat and the bassline." : vidx() == V_DRUM ? "Erases this whole beat, all the drums." : "Erases this whole bassline.";
    case A_ENG: case B_ENG:
        return "How this oscillator makes its sound. The rows below change with it.";
    case A_LVL: case B_LVL:
        return "How loud this oscillator is.";
    case A_OCT: case B_OCT:
        return "Moves this oscillator up or down by whole octaves.";
    case A_SEMI: case B_SEMI:
        return "Moves this oscillator up or down by single keys (semitones).";
    case A_FINE: case B_FINE:
        return "Fine tuning. 100 cents (ct) is one key.";
    case I_ABMIX:
        return "Balance between Osc A and Osc B.";
    case S_LVL:
        return "How loud the sub is: a plain low note under the sound, for weight.";
    case S_OCT:
        return "How far below your note the sub plays.";
    case S_WAVE:
        return "The tone of the sub.";
    case S_ROUTE:
        return "Whether the filter also works on the sub.";
    case S_LOCK:
        return "Keeps the sub in step with Osc A, so the two never cancel each other out.";
    case N_LVL:
        return "How loud the noise is: a hiss mixed into the sound.";
    case N_COL:
        return "The tone of the noise, from bright hiss to dark rumble.";
    case X_MODE:
        return "How Osc A and Osc B are put together.";
    case X_AMT:
        return "How strongly Osc B acts on Osc A, or how high it is pushed. X-Mod Type decides which.";
    case X_DRIFT:
        return "Lets the tuning wander a little, like an old analog synth.";
    case F_TYPE:
        return "Which part of the sound the filter takes away.";
    case F_RES:
        return "Makes the sound ring right at the cutoff point.";
    case F_DRV:
        return "Pushes the sound harder into the filter, for warmth, then dirt.";
    case F_ENV:
        return "How far the filter opens and closes by itself on each note. Attack to Release below set the timing.";
    case F_KEY:
        return "Opens the filter more for high keys, so they do not sound duller than low ones.";
    case F_VEL:
        return "Lets the force of a note open the filter. The FM-1's own keys always play at the same force: use a MIDI keyboard, or in the Bass Sequencer hold a step's key and turn K4.";
    case AE_A:
        return "How long a note takes to reach full volume.";
    case AE_D:
        return "After the start, how long the volume takes to drop to Sustain.";
    case AE_S:
        return "How loud the note stays while you hold the key.";
    case AE_R:
        return "How long the note fades after you let go.";
    case FE_A:
        return "How long the filter takes to open on each note.";
    case FE_D:
        return "How long the filter then takes to close to Sustain.";
    case FE_S:
        return "How open the filter stays while you hold the key.";
    case FE_R:
        return "How long the filter takes to close after you let go.";
    case ME_A:
        return "How long the mod envelope takes to rise. It moves one setting, once per note.";
    case ME_D:
        return "How long the mod envelope takes to fall back to nothing.";
    case ME_AMT:
        return "How far the mod envelope pushes its setting, once per note.";
    case ME_DST:
        return "The setting the mod envelope moves, once per note.";
    case I_L1RATE: case I_L2RATE: case G_L3_RATE: case L1_RATE: case L2_RATE:
        return "How fast the LFO goes round. An LFO is a slow wave that turns a setting up and down for you.";
    case L1_DEP: case L2_DEP: case G_L3_DEP:
        return "How far the LFO moves its setting.";
    case L1_SHP: case L2_SHP: case G_L3_SHP:
        return "The path the LFO follows each time round.";
    case L1_DST: case L2_DST: case G_L3_DST:
        return "The setting this LFO turns up and down.";
    case L1_SYNC: case L2_SYNC: case G_L3_SYNC:
        return "Whether the LFO follows the tempo.";
    case L1_TRIG: case L2_TRIG:
        return "Whether the LFO starts again with each note.";
    case L1_PH: case L2_PH:
        return "Where in its path the LFO starts.";
    case L1_SMO: case L2_SMO:
        return "Rounds off sudden jumps in the LFO.";
    case G_WOB_RCP:
        return "Ready-made wobbles. Choosing one sets LFO 1 and the filter for you.";
    case ST_ON:
        return "A 16-step rhythm that chops the sound or moves a setting.";
    case ST_PAT:
        return "The rhythm of the 16 steps.";
    case ST_RATE:
        return "How long each step lasts.";
    case ST_GATE:
        return "How much the quiet steps cut the volume.";
    case ST_DST:
        return "A setting the steps also move, on top of cutting the volume.";
    case ST_DEP:
        return "How far the steps move that setting.";
    case ST_SMO:
        return "Slides from one step to the next instead of jumping.";
    case M1_SRC: case M2_SRC: case M3_SRC: case M4_SRC:
        return "What does the moving in this slot. Dest is what gets moved.";
    case M1_DST: case M2_DST: case M3_DST: case M4_DST:
        return "The setting this slot moves.";
    case M1_AMT: case M2_AMT: case M3_AMT: case M4_AMT:
        return "How far this slot moves its setting.";
    case DR_ON:
        return "Saturation: rounds off and thickens the sound, like an overloaded amp.";
    case DR_TYPE:
        return "The kind of distortion.";
    case DR_AMT:
        return "How hard the sound is distorted.";
    case DR_MIX:
        return "Balance between the clean and the distorted sound.";
    case CR_ON:
        return "Bitcrusher: makes the sound rough and digital, like an old game.";
    case CR_BITS:
        return "How coarse the sound gets. More is grittier.";
    case CR_RATE:
        return "How low the digital quality goes. More adds a metallic ring.";
    case CR_MIX:
        return "Balance between the clean and the crushed sound.";
    case RV_ON:
        return "Reverb: the echo of a room around the sound.";
    case RV_MIX:
        return "How much reverb you hear.";
    case RV_SIZE:
        return "How big the space is, and how long it rings.";
    case RV_TYPE:
        return "The kind of space.";
    case RV_DAMP:
        return "How fast the treble dies away in the reverb.";
    case DL_ON:
        return "Delay: repeats the sound as echoes, in time with the tempo.";
    case DL_MIX:
        return "How loud the echoes are.";
    case DL_TIME:
        return "The gap between echoes.";
    case DL_FB:
        return "How long the echoes go on.";
    case DL_TYPE:
        return "The kind of echo.";
    case DL_TONE:
        return "How bright the echoes are.";
    case CH_ON:
        return "Chorus: a slightly detuned copy that makes the sound wide.";
    case CH_MIX:
        return "How much chorus you hear.";
    case CH_RATE:
        return "How fast the chorus moves.";
    case CH_DEP:
        return "How far the chorus detunes its copy.";
    case PH_ON:
        return "Phaser: a slow, hollow swoosh through the sound.";
    case PH_MIX:
        return "How much phaser you hear.";
    case PH_RATE:
        return "How fast the swoosh goes.";
    case PH_DEP:
        return "How far the swoosh travels.";
    case PH_FB:
        return "How sharp the swoosh is.";
    case CP_ON:
        return "Compressor: evens out loud and quiet parts. Pump works only when it is on.";
    case CP_AMT:
        return "How strongly loud parts are held down.";
    case CP_ATK:
        return "How quickly it reacts to a loud part.";
    case CP_REL:
        return "How quickly it lets go again.";
    case CP_PUMP:
        return "Ducks the sound in time with the tempo, as if a kick drum pushed it down.";
    case CP_PRATE:
        return "How often the sound ducks.";
    case OT_AMT:
        return "OTT: squashes lows, mids and highs separately, so everything is loud and up front.";
    case OT_LOW:
        return "How loud the lows come out of OTT.";
    case OT_HIGH:
        return "How loud the highs come out of OTT.";
    case MS_VOL:
        return "The volume of this sound. It is saved with it. The MASTER knob is for everything.";
    case MS_GLUE:
        return "A gentle squeeze on the whole sound, so its parts sit together.";
    case MS_SUB:
        return "Turns up the very lowest part of the sound.";
    case MB_MONO:
        return "Puts the low end in the center. Stereo bass gets weak on big speakers.";
    case SM_SEL:
        return "A recorded sound played along with your synth.";
    case SM_LVL:
        return "How loud the sample is.";
    case SM_START:
        return "Skips the beginning of the sample.";
    case SM_END:
        return "Cuts off the end of the sample.";
    case SM_SPEED:
        return "How fast the sample plays. The pitch stays the same.";
    case SM_DIR:
        return "Which way the sample plays.";
    case SM_MODE:
        return "Whether the sample repeats while you hold a key.";
    case SM_TUNE:
        return "Moves the sample up or down by single keys (semitones).";
    case SM_KEY:
        return "Whether the sample changes pitch with the keys.";
    case G_RS_GO:
        return "Records what you hear into Osc C, so you can play it from the keys. It is lost when you switch off.";
    case G_RS_LEN:
        return "How long Bounce records.";
    case V_MODE:
        return "How many notes sound at once.";
    case V_GLIDE:
        return "How long the pitch takes to slide from one note to the next.";
    case V_BEND:
        return "How far a pitch wheel bends the note. The FM-1 has no wheel: this is for a MIDI keyboard.";
    case V_VEL:
        return "How much softer a gentle note is. The FM-1's own keys always play at the same force: this is for a MIDI keyboard, or for steps in the Bass Sequencer (hold a step's key and turn K4).";
    case G_MC1: case G_MC2:
        return "One knob that turns several settings together. This macro is saved with the sound. Change what it moves in SEL, Macros.";
    case G_MC3: case G_MC4:
        return "One knob that turns several settings together. This macro is the same for every sound. Change what it moves in SEL, Macros.";
    case G_MC_DST:
        return "One of the settings this macro turns.";
    case G_MC_AMT:
        return "How far the macro turns this setting.";
    case G_MUTATE:
        return "Turns your sound into a random one close to it.";
    case G_MU_LOCK:
        return "The part of the sound Mutate must not touch.";
    case G_SQ_PRESET:
        return "Ready-made basslines. Choosing one writes over this pattern.";
    case G_SQ_LEN:
        return "How many steps play before the bassline starts again.";
    case G_SQ_STEP:
        return "The step you are editing. The rows below change this step only.";
    case G_SQ_NOTE:
        return "The note this step plays. Changing it on an empty step adds a note.";
    case G_SQ_GATE:
        return "How long this step's note lasts.";
    case G_SQ_TYPE:
        return "How this step plays.";
    case G_SQ_PROB:
        return "How likely this step is to play each time.";
    case G_SQ_COND: case G_DK_COND:
        return "Lets this step play only on some rounds of the pattern.";
    case G_SQ_PAT:
        return "Which of the 32 bass patterns you hear and edit.";
    case G_SQ_SWING:
        return "Plays every other bass step a little late, for a shuffle.";
    case G_DK_SWING:
        return "Plays every other drum step a little late, for a shuffle.";
    case G_SQ_RATE:
        return "How long each step of the bassline lasts.";
    case G_SQ_ON:
        return "What the bassline does, and what the keys do meanwhile.";
    case G_SQ_COPY:
        return "Copies this whole pattern. Then go to another Pattern and paste it.";
    case G_SQ_LKP:
        return "Gives one step its own value for a setting. First pick the setting here, then set Lock Value.";
    case G_SQ_LKV:
        return "The value this step uses for the P-Lock setting. Other steps are not changed.";
    case G_SQ_CHAIN:
        return "Plays several patterns one after the other, to make a song.";
    case G_SQ_CHPOS:
        return "The place in the chain you are filling in. Chain Pattern sets what plays there.";
    case G_SQ_CHPAT:
        return "The pattern that plays at this place in the chain.";
    case G_DK_LVL:
        return "How loud this drum is.";
    case G_DK_TUNE:
        return "How high or low this drum sounds.";
    case G_DK_DEC:
        return "How long this drum rings.";
    case G_DK_TONE:
        return "The character of this drum.";
    case G_DK_PAT:
        return "Which of the 8 drum patterns you hear and edit.";
    case G_DK_PRE:
        return "Ready-made beats. Choosing one writes over this pattern.";
    case G_DK_KIT:
        return "The set of drum sounds. The beat stays the same.";
    case G_DK_LEN:
        return "How many steps play before the beat starts again.";
    case G_DK_TRK:
        return "The drum you are editing. The white keys are its steps.";
    case G_DK_STEP:
        return "The step you are editing for this drum.";
    case G_DK_HIT:
        return "Whether the drum plays on this step.";
    case G_DK_PROB:
        return "How likely this hit is to play each time.";
    case G_DK_VOL:
        return "How loud all the drums are together.";
    case G_DK_KSAT:
        return "Distorts the kick, so it is louder and punchier.";
    case G_DK_SNAP:
        return "The rattle of the snare drum.";
    case G_DK_ECHO:
        return "The echo that belongs to the Dub Techno kit.";
    case G_DK_MODE:
        return "What you hear when you press PLAY.";
    case G_GR_PRE:
        return "A whole start in one turn: beat, bassline, scale, tempo and sound. It writes over both patterns.";
    case G_GR_STYLE:
        return "The style of the beat.";
    case G_GR_DENS:
        return "How busy the beat is. The kick and the snare do not change.";
    case G_GR_VAR:
        return "Another version of the same beat and bassline. Turn until you like one.";
    case G_GR_FILL:
        return "A little drum break at the end of the pattern.";
    case G_GR_SCALE:
        return "The notes you are allowed to play. The keys and the bassline stay on them.";
    case G_GR_ROOT:
        return "The home note: the bassline is built on it.";
    case G_GR_BDENS:
        return "How many notes the bassline has.";
    case G_GR_BOCT:
        return "How often a bass note jumps up an octave.";
    case G_GR_BSLIDE:
        return "How often the bass slides from one note to the next.";
    case G_GR_KICK:
        return "Where bass notes fall around the kick drum.";
    case G_GR_LEN:
        return "How long the beat and the bassline are before they repeat.";
    case G_AR_ON:
        return "Arpeggiator: hold a chord and it plays the notes one at a time.";
    case G_AR_MODE:
        return "The order the held notes play in.";
    case G_AR_RATE:
        return "How fast the notes follow each other.";
    case G_AR_OCT:
        return "Repeats the notes in higher octaves.";
    case G_AR_GATE:
        return "How long each note lasts before the next.";
    case G_BPM:
        return "The speed of the song, in beats per minute. Everything in time follows it.";
    case G_DEEP:
        return "Makes the low end of every bass bigger. Sounds of the Synth kind are left alone.";
    case G_GRID:
        return "Which speeds you can pick for an LFO.";
    case G_THEME:
        return "The colors of the screen.";
    case G_FONT:
        return "The lettering on the screen.";
    case G_UI:
        return "How the pages are laid out.";
    case G_ZOOM:
        return "Makes names and values bigger.";
    case G_BRI:
        return "How bright the screen is.";
    case G_QLFO:
        return "The LFO you attach when you hold LFO and turn a knob.";
    case G_ASAVE:
        return "Keeps the sound you are working on, so it is there after a restart.";
    case G_NORM:
        return "Makes every sound about as loud as the others.";
    case G_CLICK:
        return "A tick on every beat, to help you keep time.";
    case G_CPU:
        return "How hard the processor is working. Near 100%, notes may drop out: use fewer notes or effects.";
    case G_RST:
        return "Why the FM-1 last started again.";
    case G_ACCEL:
        return "Makes a fast turn of a knob move further than a slow one.";
    case G_ASK:
        return "Whether it asks for a page layout each time it starts.";
    case G_CON:
        return "The difference between light and dark on the screen.";
    case G_NEWSONG:
        return "Starts again from nothing: sound, drums, bassline and EQ. Your saved sounds stay.";
    case G_MLEARN:
        return "Lets a knob on another MIDI device control a setting here.";
    case G_MMAP:
        return "How many settings are controlled from another MIDI device. Turn left to forget them all.";
    case G_MIDICH:
        return "MIDI has 16 channels, like TV channels. Your keyboard must send on the one set here.";
    case G_CLOCK:
        return "Who sets the tempo.";
    case G_MSTART:
        return "What happens when other gear sends Start or Stop over MIDI.";
    case G_MPROG:
        return "What happens when other gear asks for another sound over MIDI.";
    case G_MCLK:
        return "What the FM-1 sends to a computer over USB.";
    case G_SYNC:
        return "A pulse to keep small gear, like a Pocket Operator or a Volca, in time.";
    case G_MIDIMON:
        return "The last MIDI message that came in. Use it to check a cable: play a note and it should change.";
    case G_LV_FLT:
        return "A DJ-style filter on everything you hear. Left takes away treble, right takes away bass.";
    case G_LV_PUMP:
        return "Ducks the sound in time, as if a kick drum pushed it down.";
    case G_LV_STUT:
        return "Repeats the last bit of sound over and over.";
    case G_LV_TAPE:
        return "Slows the sound down like a tape machine being stopped.";
    case G_LV_PRATE:
        return "How often Pump ducks the sound.";
    case G_LV_FRES:
        return "Makes the DJ Filter ring at its edge.";
    case G_EQ_T:
        return "What this EQ band does to the sound.";
    }
    return "";
}
