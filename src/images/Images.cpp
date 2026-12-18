#include "Images.h"

namespace Images {

    const uint8_t * const SurfaceToAir[4] = { SurfaceToAir_00, SurfaceToAir_01, SurfaceToAir_02, SurfaceToAir_01 };

    const uint8_t * const Eighter[4] = { Eighter_00, Eighter_01, Eighter_02, Eighter_03 };

    const uint8_t * const Flame[4] = { Flame_00, Flame_01, Flame_02, Flame_03 };

    const uint8_t * const Muzzle[3] = { Muzzle_00, Muzzle_01, Muzzle_02 };

    const uint8_t * const PlayerFlame[4] = { PlayerFlame_00, PlayerFlame_01, PlayerFlame_02, PlayerFlame_03 };

    const uint8_t * const Lives[2] = { Live_Grey, Live };

    const uint8_t * const TitleLetters[16] = {
        Title_A, //0
        Title_B, //1
        Title_C, //2
        Title_E, //3
        Title_G, //4
        Title_H, //5
        Title_I, //6
        Title_L, //7
        Title_M, //8
        Title_O, //9
        Title_R, //10
        Title_S, //11
        Title_V, //12
        Title_T, //13
        Title_P, //14
        Title_N, //15
    };

    const uint8_t * const HS_Font[39] = {
        Char_Underscore, Char_A, Char_B, Char_C, Char_D, Char_E, Char_F, Char_G, Char_H, Char_I, Char_J, Char_K, Char_L, Char_M,
        Char_N, Char_O, Char_P, Char_Q, Char_R, Char_S, Char_T, Char_U, Char_V, Char_W, Char_X, Char_Y, Char_Z, Char_0, Char_1,
        Char_2, Char_3, Char_4, Char_5, Char_6, Char_7, Char_8, Char_9, Char_Dot, Char_Space,
    };

}
