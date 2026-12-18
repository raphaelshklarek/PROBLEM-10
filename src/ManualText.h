/* the manual in the plugin (to be replaced by the manual tools' file once the manual is on the homepage) */
#pragma once
#include "SwtdHelp.h"

static const swtd::ManLine kManual[] = {
    { 'H', "PROBLEM 10", nullptr },
    { 'P', "A ten-voice analog-style polysynth in the spirit of the Prophet-5 and Prophet-10: two oscillators per voice, Poly-Mod, Wheel-Mod, one 4-pole filter in two characters.", nullptr },
    { 'R', "5 / 10", "Five voices and one program, or ten voices: SINGLE, LAYER (A and B on every key) or SPLIT (B below the split point)." },
    { 'R', "EDIT A / B", "Which of the two programs the panel shows." },
    { 'R', "REV", "The filter: Rev 1/2 (round, juicy) or Rev 3 (tight, bright)." },
    { 'R', "VINTAGE", "4 is stable, 1 lets every voice drift its own way." },
    { 'R', "UNISON", "Hold a chord, press UNISON: the chord plays from one key." },
};
