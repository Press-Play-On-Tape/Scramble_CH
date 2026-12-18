#pragma once

// The game's pictures. The sprites themselves are made from art/*.png by
// scripts/make_art.py (Sprites.h); these are the sets the game picks from by
// number, as the original's images/*.h had them.

#include "Sprites.h"

namespace Images {

    extern const uint8_t * const SurfaceToAir[4];       // left, up, right, up
    extern const uint8_t * const Eighter[4];
    extern const uint8_t * const Flame[4];              // under a rocket
    extern const uint8_t * const Muzzle[3];
    extern const uint8_t * const PlayerFlame[4];
    extern const uint8_t * const Lives[2];              // lost, left
    extern const uint8_t * const TitleLetters[16];      // A B C E G H I L M O R S V T P N
    extern const uint8_t * const HS_Font[39];           // _ A .. Z 0 .. 9 . (space)

}
