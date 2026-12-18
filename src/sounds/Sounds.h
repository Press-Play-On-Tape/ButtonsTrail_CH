#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The original streamed a theme from the SD card (original/music/DarkB_01.raw)
//  and played ten sampled effects (original/music/Tone_0x.raw, 11025 Hz).
//  CHGame plays one note at a time, so the theme is a short melody written for
//  it, and each effect is a step table shaped on the sample it replaces (the
//  pitches the samples had are in the comments).
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    // Tone_00 .. 02, the stars: three rising chimes (the samples: 520, 585, 660 Hz).
    AUDIO_STEPS(TONE_00) = { AUDIO_STEP(2093, 0, 70), AUDIO_STEP(2093, 0, 30) };
    AUDIO_STEPS(TONE_01) = { AUDIO_STEP(2349, 0, 70), AUDIO_STEP(2349, 0, 30) };
    AUDIO_STEPS(TONE_02) = { AUDIO_STEP(2637, 0, 70), AUDIO_STEP(2637, 0, 40) };

    // Tone_03, a gem or a switch: a sparkle.
    AUDIO_STEPS(TONE_03) = { AUDIO_STEP(2637, 0, 30), AUDIO_STEP(3951, 0, 30), AUDIO_STEP(3136, 0, 30),
                             AUDIO_STEP(4186, 0, 50) };

    // Tone_04, a level done: a climb (the sample: 1150 to 2800 Hz).
    AUDIO_STEPS(TONE_04) = { AUDIO_STEP(1175, 0, 45), AUDIO_STEP(1397, 0, 45), AUDIO_STEP(1760, 0, 45),
                             AUDIO_STEP(2349, 0, 45), AUDIO_STEP(2794, 0, 110) };

    // Tone_05, a tile giving way: a low thump and a crack.
    AUDIO_STEPS(TONE_05) = { AUDIO_STEP(600, 220, 50), AUDIO_REST(20), AUDIO_STEP(1040, 0, 12) };

    // Tone_06, a double tile or a switch stepped on: a thump and a click.
    AUDIO_STEPS(TONE_06) = { AUDIO_STEP(600, 220, 40), AUDIO_REST(20), AUDIO_STEP(1880, 0, 14) };

    // Tone_07, falling off: a slide down (the sample: 450 to 200 Hz).
    AUDIO_STEPS(TONE_07) = { AUDIO_STEP(1800, 500, 340) };

    // Tone_08, a shadow appearing in a puff of smoke: a rumble.
    AUDIO_STEPS(TONE_08) = { AUDIO_STEP(300, 500, 40), AUDIO_STEP(480, 260, 40), AUDIO_STEP(360, 520, 40),
                             AUDIO_STEP(500, 280, 40), AUDIO_STEP(340, 500, 40), AUDIO_STEP(480, 240, 60) };

    // Tone_09, the end of the trail: a fanfare.
    AUDIO_STEPS(TONE_09) = { AUDIO_STEP(1047, 0, 120), AUDIO_STEP(1319, 0, 120), AUDIO_STEP(1568, 0, 120),
                             AUDIO_STEP(2093, 0, 240), AUDIO_REST(60), AUDIO_STEP(1568, 0, 120),
                             AUDIO_STEP(2093, 0, 400) };

    // In the order of SoundEffect (src/utils/Enums.h).
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(TONE_00, 3),
        AUDIO_EFFECT(TONE_01, 3),
        AUDIO_EFFECT(TONE_02, 3),
        AUDIO_EFFECT(TONE_03, 2),
        AUDIO_EFFECT(TONE_04, 3),
        AUDIO_EFFECT(TONE_05, 1),
        AUDIO_EFFECT(TONE_06, 1),
        AUDIO_EFFECT(TONE_07, 4),
        AUDIO_EFFECT(TONE_08, 2),
        AUDIO_EFFECT(TONE_09, 5),
    };

    // The theme: (MIDI note, length) pairs, 0 = a rest. A minor, slow and dark.
    static const uint8_t THEME_NOTES[] = {
        93,2, 96,2, 100,2, 96,2, 98,2, 96,2, 95,2, 92,2,
        93,2, 96,2, 100,2, 103,2, 101,4, 100,4,
        98,2, 101,2, 105,2, 101,2, 100,2, 98,2, 96,2, 95,2,
        93,4, 88,2, 92,2, 93,4, 0,4,
    };

    static const audio::Melody THEME = { THEME_NOTES, sizeof(THEME_NOTES) / 2, 150, 20 };

}
