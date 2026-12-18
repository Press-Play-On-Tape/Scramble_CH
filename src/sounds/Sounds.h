#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The original streamed its theme from the SD card (original/music/*.raw)
//  and played eight sampled effects (original/src/sounds/*.h, 8-bit). CHGame
//  plays one note at a time, so the theme and the stage jingle are short
//  melodies written for it, and each effect is a step table shaped on the
//  sample it replaces.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    // PlayerLaser: a quick zap down.
    AUDIO_STEPS(LASER) = { AUDIO_STEP(2800, 1400, 40) };

    // PlayerBomb: a short whistle down as the bomb leaves.
    AUDIO_STEPS(BOMB) = { AUDIO_STEP(1600, 700, 90) };

    // Explosion_00, the player's ship: a long, falling rumble.
    AUDIO_STEPS(EXPLOSION_00) = { AUDIO_STEP(900, 300, 30), AUDIO_STEP(420, 700, 30), AUDIO_STEP(640, 220, 40),
                                  AUDIO_STEP(300, 520, 40), AUDIO_STEP(480, 180, 50), AUDIO_STEP(260, 420, 50),
                                  AUDIO_STEP(380, 140, 70), AUDIO_STEP(220, 320, 70), AUDIO_STEP(260, 100, 120) };

    // Explosion_01, an enemy hit: a shorter rumble.
    AUDIO_STEPS(EXPLOSION_01) = { AUDIO_STEP(1200, 400, 25), AUDIO_STEP(600, 900, 25), AUDIO_STEP(700, 260, 40),
                                  AUDIO_STEP(380, 560, 40), AUDIO_STEP(420, 140, 60) };

    // Explosion_02, a shot on the rock or a rocket on the roof: a crack (the
    // original played it quietly).
    AUDIO_STEPS(EXPLOSION_02) = { AUDIO_STEP(900, 300, 30), AUDIO_STEP(500, 200, 25) };

    // RocketLaunch: a whoosh up (the original played it at half volume).
    AUDIO_STEPS(ROCKET) = { AUDIO_STEP(260, 700, 160), AUDIO_STEP(700, 1100, 90) };

    // SurfaceToAir: a missile's zap up.
    AUDIO_STEPS(SURFACE_TO_AIR) = { AUDIO_STEP(900, 2400, 70), AUDIO_STEP(1800, 1200, 40) };

    // FuelUp: a climbing chime.
    AUDIO_STEPS(FUEL_UP) = { AUDIO_STEP(1047, 0, 50), AUDIO_STEP(1319, 0, 50), AUDIO_STEP(1568, 0, 50),
                             AUDIO_STEP(2093, 0, 60), AUDIO_STEP(2637, 0, 120) };

    // In the order of SoundEffect (src/utils/Enums.h). A higher priority is not
    // cut off by a lower one: the ship's end over everything, then the rest.
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(LASER, 1),
        AUDIO_EFFECT(BOMB, 1),
        AUDIO_EFFECT(EXPLOSION_00, 6),
        AUDIO_EFFECT(EXPLOSION_01, 3),
        AUDIO_EFFECT(EXPLOSION_02, 2 | audio::SOFT),
        AUDIO_EFFECT(ROCKET, 2 | audio::SOFT),
        AUDIO_EFFECT(SURFACE_TO_AIR, 2),
        AUDIO_EFFECT(FUEL_UP, 4),
    };

    // The theme (Scram_01): (MIDI note, length) pairs, 0 = a rest. E minor,
    // a march into the caves.
    static const uint8_t THEME_NOTES[] = {
        88,2, 91,1, 93,1, 95,2, 93,1, 91,1, 88,2, 86,2, 88,4, 0,2,
        88,2, 91,1, 93,1, 95,2, 98,2, 95,2, 93,2, 91,4, 0,2,
        93,2, 95,1, 96,1, 98,2, 96,1, 95,1, 93,2, 91,2, 93,4, 0,2,
        95,2, 93,1, 91,1, 90,2, 91,1, 93,1, 95,2, 90,2, 88,6, 0,4,
    };

    static const audio::Melody THEME = { THEME_NOTES, sizeof(THEME_NOTES) / 2, 110, 16 };

    // The stage jingle (Scram_02), once through.
    static const uint8_t STAGE_COMPLETE_NOTES[] = {
        91,1, 95,1, 98,1, 103,3, 0,1, 98,1, 103,4,
    };

    static const audio::Melody STAGE_COMPLETE = { STAGE_COMPLETE_NOTES, sizeof(STAGE_COMPLETE_NOTES) / 2, 100, 12 };

}
