#pragma once

#include <stdint.h>

#define SOUNDS
#define COOKIE_INITIALISED 16

namespace Constants {

    constexpr uint8_t No_Score = 255;
    constexpr uint8_t HighScore_Count = 4;      // the table's entries (the Pokitto kept five)
    constexpr uint8_t Star_Count = 40;

    constexpr uint8_t Screen_Height = 176;
    constexpr uint8_t Distance = 64;
    constexpr uint8_t GrindToHalt = 113;

    constexpr uint8_t Player_Width = 20;
    constexpr uint8_t Player_Height = 13;
    constexpr uint8_t Player_Inertia = 8;
    constexpr uint8_t Player_X_Max = 220 - Constants::Player_Width - 2;

    constexpr uint8_t Player_Bullet_Count = 6;
    constexpr uint8_t Player_Bullet_Width = 8;
    constexpr uint8_t Player_Bullet_Height = 5;
    constexpr uint8_t Bullet_None = 255;

    constexpr uint8_t Player_Bomb_Count = 2;
    constexpr uint8_t Player_Bomb_Width = 5;
    constexpr uint8_t Player_Bomb_Height = 8;

    constexpr uint8_t Bomb_None = 255;

    constexpr uint8_t Enemy_Bullet_Count = 4;
    constexpr uint8_t Enemy_Bullet_Width = 2;
    constexpr uint8_t Enemy_Bullet_Height = 2;
    constexpr uint8_t Enemy_Max_Width = 50;
    constexpr uint8_t Enemy_Count = 10;
    constexpr uint8_t Enemy_None = 255;    

    constexpr uint8_t Enemy_Space = 3;
    constexpr uint8_t Rocket_Width = 9;
    constexpr uint8_t Rocket_Height = 20;
    constexpr uint8_t Rocket_Hit_X = 3;         // the hit box: the rocket's 4 x 11 screen pixels, inside
    constexpr uint8_t Rocket_Hit_Y = 2;         // the art's 1 pixel border (x 2 .. 5, y 1 .. 11, / S)
    constexpr uint8_t Rocket_Hit_Width = 7;
    constexpr uint8_t Rocket_Hit_Height = 19;

    constexpr uint8_t FuelDepot_Width = 23;
    constexpr uint8_t FuelDepot_Height = 31;

    constexpr uint8_t GroundPod_Width = 16;
    constexpr uint8_t GroundPod_Height = 16;
    constexpr uint8_t GroundPod_Hit_X = 2;      // the hit box: the pod's 8 x 8 screen pixels inside the
    constexpr uint8_t GroundPod_Hit_Y = 2;      // art's 1 pixel border (x, y 1 .. 8, / S)
    constexpr uint8_t GroundPod_Hit_Width = 14;
    constexpr uint8_t GroundPod_Hit_Height = 14;

    constexpr uint8_t SurfaceAir_Width = 24;
    constexpr uint8_t SurfaceAir_Height = 18;

    constexpr uint8_t Mine_Width = 15;
    constexpr uint8_t Mine_Height = 15;
    constexpr uint8_t Mine_Hit_Width = 19;      // the hit box: all of the mine's 11 x 11 screen pixels (/ S)
    constexpr uint8_t Mine_Hit_Height = 19;
    constexpr uint8_t Mine_Path_Count = 10;

    constexpr uint8_t City_Width = 50;
    constexpr uint8_t City_Height = 21;

    constexpr uint8_t FuelCan_Width = 12;
    constexpr uint8_t FuelCan_Height = 16;

    constexpr uint8_t Particle_Count = 75;
    constexpr uint8_t Particle_None = 255;
    constexpr uint8_t Shockwave_Count = 20;
    constexpr uint8_t Shockwave_None = 255;

    constexpr uint8_t Stage_Transition_Phase_Length = 172;


    // Scenery limits ..

    constexpr uint16_t Scenery_Top = 15;
    constexpr uint16_t Scenery_DistanceBetween_Min_Start = 0;
    constexpr uint16_t Scenery_DistanceBetween_Min_End = Scenery_DistanceBetween_Min_Start + 100;
    constexpr uint16_t Scenery_DistanceBetween_Normal_Start = Scenery_DistanceBetween_Min_End + 1;
    constexpr uint16_t Scenery_DistanceBetween_Normal_End = Scenery_DistanceBetween_Normal_Start + 100;

    constexpr uint16_t Scenery_DistanceBetweenEnemies_Min = 2;
    constexpr uint16_t Scenery_DistanceBetweenEnemies_Max = 8;


    // Enemy limits ..

    constexpr uint16_t LaunchEnemy_Gap = 2200;
    constexpr uint16_t LaunchEnemy_Start = 0;
    constexpr uint16_t LaunchEnemy_Nothing = LaunchEnemy_Start + LaunchEnemy_Gap;

    constexpr uint16_t LaunchEnemy_City_00_Start = LaunchEnemy_Nothing + 1;
    constexpr uint16_t LaunchEnemy_City_00_End = LaunchEnemy_City_00_Start + 4;
    constexpr uint16_t LaunchEnemy_City_01_Start = LaunchEnemy_City_00_End + 1;
    constexpr uint16_t LaunchEnemy_City_01_End = LaunchEnemy_City_01_Start + 4;
    constexpr uint16_t LaunchEnemy_City_02_Start = LaunchEnemy_City_01_End + 1;
    constexpr uint16_t LaunchEnemy_City_02_End = LaunchEnemy_City_02_Start + 4;

    constexpr uint16_t LaunchEnemy_OneRocket_Start = LaunchEnemy_City_02_End + 1;
    constexpr uint16_t LaunchEnemy_OneRocket_End = LaunchEnemy_OneRocket_Start + 24;
    constexpr uint16_t LaunchEnemy_TwoRocket_Start = LaunchEnemy_OneRocket_End + 1;
    constexpr uint16_t LaunchEnemy_TwoRocket_End = LaunchEnemy_TwoRocket_Start + 12;
    constexpr uint16_t LaunchEnemy_ThreeRocket_Start = LaunchEnemy_TwoRocket_End + 1;
    constexpr uint16_t LaunchEnemy_ThreeRocket_End = LaunchEnemy_ThreeRocket_Start + 1;

    constexpr uint16_t LaunchEnemy_OneRocket_FuelDepot_Start = LaunchEnemy_ThreeRocket_End + 1;
    constexpr uint16_t LaunchEnemy_OneRocket_FuelDepot_End = LaunchEnemy_OneRocket_FuelDepot_Start + 2;
    constexpr uint16_t LaunchEnemy_TwoRocket_FuelDepot_Start = LaunchEnemy_OneRocket_FuelDepot_End + 1;
    constexpr uint16_t LaunchEnemy_TwoRocket_FuelDepot_End = LaunchEnemy_TwoRocket_FuelDepot_Start + 1;

    constexpr uint16_t LaunchEnemy_FuelDepot_OneRocket_Start = LaunchEnemy_TwoRocket_FuelDepot_End + 1;
    constexpr uint16_t LaunchEnemy_FuelDepot_OneRocket_End = LaunchEnemy_FuelDepot_OneRocket_Start + 2;
    constexpr uint16_t LaunchEnemy_FuelDepot_TwoRocket_Start = LaunchEnemy_FuelDepot_OneRocket_End + 1;
    constexpr uint16_t LaunchEnemy_FuelDepot_TwoRocket_End = LaunchEnemy_FuelDepot_TwoRocket_Start + 1;

    constexpr uint16_t LaunchEnemy_OneRocket_FuelDepot_OneRocket_Start = LaunchEnemy_FuelDepot_TwoRocket_End + 1;
    constexpr uint16_t LaunchEnemy_OneRocket_FuelDepot_OneRocket_End = LaunchEnemy_OneRocket_FuelDepot_OneRocket_Start + 1;

    constexpr uint16_t LaunchEnemy_OneRocket_GroundPod_Start = LaunchEnemy_OneRocket_FuelDepot_OneRocket_End + 1;
    constexpr uint16_t LaunchEnemy_OneRocket_GroundPod_End = LaunchEnemy_OneRocket_GroundPod_Start + 1;
    constexpr uint16_t LaunchEnemy_TwoRocket_GroundPod_Start = LaunchEnemy_OneRocket_GroundPod_End + 1;
    constexpr uint16_t LaunchEnemy_TwoRocket_GroundPod_End = LaunchEnemy_TwoRocket_GroundPod_Start + 1;

    constexpr uint16_t LaunchEnemy_GroundPod_OneRocket_Start = LaunchEnemy_TwoRocket_GroundPod_End + 1;
    constexpr uint16_t LaunchEnemy_GroundPod_OneRocket_End = LaunchEnemy_GroundPod_OneRocket_Start + 1;
    constexpr uint16_t LaunchEnemy_GroundPod_TwoRocket_Start = LaunchEnemy_GroundPod_OneRocket_End + 1;
    constexpr uint16_t LaunchEnemy_GroundPod_TwoRocket_End = LaunchEnemy_GroundPod_TwoRocket_Start + 1;

    constexpr uint16_t LaunchEnemy_OneRocket_GroundPod_OneRocket_Start = LaunchEnemy_GroundPod_TwoRocket_End + 1;
    constexpr uint16_t LaunchEnemy_OneRocket_GroundPod_OneRocket_End = LaunchEnemy_OneRocket_GroundPod_OneRocket_Start + 1;

    constexpr uint16_t LaunchEnemy_OneRocket_SurfaceAir_Start = LaunchEnemy_OneRocket_GroundPod_OneRocket_End + 1;
    constexpr uint16_t LaunchEnemy_OneRocket_SurfaceAir_End = LaunchEnemy_OneRocket_SurfaceAir_Start + 1;
    constexpr uint16_t LaunchEnemy_TwoRocket_SurfaceAir_Start = LaunchEnemy_OneRocket_SurfaceAir_End + 1;
    constexpr uint16_t LaunchEnemy_TwoRocket_SurfaceAir_End = LaunchEnemy_TwoRocket_SurfaceAir_Start + 1;

    constexpr uint16_t LaunchEnemy_SurfaceAir_OneRocket_Start = LaunchEnemy_TwoRocket_SurfaceAir_End + 1;
    constexpr uint16_t LaunchEnemy_SurfaceAir_OneRocket_End = LaunchEnemy_SurfaceAir_OneRocket_Start + 1;
    constexpr uint16_t LaunchEnemy_SurfaceAir_TwoRocket_Start = LaunchEnemy_SurfaceAir_OneRocket_End + 1;
    constexpr uint16_t LaunchEnemy_SurfaceAir_TwoRocket_End = LaunchEnemy_SurfaceAir_TwoRocket_Start + 1;

    constexpr uint16_t LaunchEnemy_OneRocket_SurfaceAir_OneRocket_Start = LaunchEnemy_SurfaceAir_TwoRocket_End + 1;
    constexpr uint16_t LaunchEnemy_OneRocket_SurfaceAir_OneRocket_End = LaunchEnemy_OneRocket_SurfaceAir_OneRocket_Start + 1;

    constexpr uint16_t LaunchEnemy_Max = LaunchEnemy_OneRocket_SurfaceAir_OneRocket_End;

};

// -----------------------------------------------------------------------------
//  Where things go on CHGame's 128 x 128 (screen pixels, unless it says
//  Pokitto). See src/platform/CHGamePlatform.h for the scale.

namespace Layout {

    // Where each screen puts the Pokitto's row 0 (Display::oy).
    constexpr int16_t Game_OY = 12;             // the Pokitto's playfield (rows 14 .. 162) centred on the screen's
    constexpr int16_t Title_OY = 20;            // the title, its underline and the explosions behind, centred

    // The playfield, between the HUD bars.
    constexpr int16_t HUD_Top_Height = 10;
    constexpr int16_t HUD_Bottom_Y = 118;
    constexpr int16_t Playfield_Top = HUD_Top_Height;
    constexpr int16_t Playfield_Bottom = HUD_Bottom_Y - 1;

    // The Pokitto rows the playfield shows, as many as the view holds: bombs
    // and stars go to its edges, not the Pokitto's.
    constexpr int16_t View_Top = -4;            // (10 - 12) / S
    constexpr int16_t View_Bottom = 183;        // (118 - 12) / S

    // The HUD (the boxes are in art/HUD_Top.png and HUD_Bottom.png).
    constexpr int16_t Fuel_X = 23;              // 15 bars, 2 wide, 3 apart
    constexpr int16_t Fuel_Y = 2;
    constexpr int16_t Fuel_Height = 5;
    constexpr int16_t Lives_X = 72;             // three ships, 7 apart
    constexpr int16_t Lives_Y = 3;
    constexpr int16_t Score_X = 97;             // six digits
    constexpr int16_t Score_Y = 2;
    constexpr int16_t Stage_X = 28;             // three digits
    constexpr int16_t Stage_Y = HUD_Bottom_Y + 3;
    constexpr int16_t Progress_X = 45;          // 31 bars, 2 wide, 2.5 apart
    constexpr int16_t Progress_Y = HUD_Bottom_Y + 4;
    constexpr int16_t Progress_Height = 3;

    // The big lettering (Images::TitleLetters): each letter overlaps the one
    // before by a pixel (their black outlines), words are centred, and the
    // underline (Title_Left / Mid / Right) sits under them, overlapping a pixel.
    constexpr uint8_t Word_Space = 0xFF;        // in a word, a gap this many pixels wide ..
    constexpr int16_t Word_Space_Width = 6;
    constexpr int16_t Stage_Word_Top_Y = 41;    // STAGE / START, over the underline
    constexpr int16_t Stage_Underline_Y = 59;
    constexpr int16_t Stage_Word_Bottom_Y = 65;  // COMPLETE / SCRAMBLING, under it
    constexpr int16_t Stage_Rest_X = 58;        // the Pokitto x the sliding words stop at

    // The rocket's flame, from the rocket's corner (screen pixels).
    constexpr int16_t Rocket_Flame_X = 4;
    constexpr int16_t Rocket_Flame_Y = 10;

    // The title's sound setting.
    // right / bottom aligned, whatever the Sound_*.png's size
    constexpr int16_t Sound_Right = 126;
    constexpr int16_t Sound_Bottom = 126;

    // The score table (Scenario): the title rises until its letters are at
    // this Pokitto row (the Pokitto stopped them at 0), then the table is
    // drawn below it.
    constexpr int8_t Scenario_Title_Y = -30;
    constexpr int16_t Scenario_Heading_Y = 33;
    constexpr int16_t Scenario_Row_Y[3] = { 46, 70, 94 };
    constexpr int16_t Scenario_Icon_X[2] = { 12, 68 };
    constexpr int16_t Scenario_Text_X[2] = { 23, 83 };     // 2 pixels after the widest icon

    // The high scores.
    constexpr int16_t HighScore_Banner_Y = 4;   // HIGH SCORE, in the title's letters
    constexpr int16_t HighScore_Heading_Y = 37;
    constexpr int16_t HighScore_Labels_Y = 49;
    constexpr int16_t HighScore_Rows_Y = 64;    // four rows, 15 apart
    constexpr int16_t HighScore_Row_Gap = 15;
    constexpr int16_t HighScore_Score_X = 8;    // eight digits, 8 apart
    constexpr int16_t HighScore_Name_X = 92;    // three letters, 8 apart
    constexpr int16_t HighScore_Left_X = 3;     // the highlights either side of a new score
    constexpr int16_t HighScore_Right_X = 122;

}

namespace Pathways {

    // The Eighters' and Circlers' paths, as (x, y) steps, and the title
    // letters' bounce. In Pathways.cpp, so there is one copy in flash.
    extern const uint8_t Figure8[272];
    extern const uint8_t Circle[136];
    extern const int8_t TitleSeq[56];

};

enum class GameStartMode : int16_t {
    LineEntry_Start = 50,
    LineEntry_End = LineEntry_Start + 50,
    TextEntry_Start = LineEntry_End + 1,
    TextEntry_End = TextEntry_Start + 106,
    Pause_Start = TextEntry_End + 1,
    Pause_End = Pause_Start + 150,
    TextExit_Start = Pause_End + 1,
    TextExit_End = TextExit_Start + 111,
    LineExit_Start = TextExit_End + 1,
    LineExit_End = LineExit_Start + 50,
    Sequence_End = LineExit_End + 51
};

enum class TransitionMode : int16_t {
    LineEntry_Start = 50,
    LineEntry_End = LineEntry_Start + 50,
    TextEntry_Start = LineEntry_End + 1,
    TextEntry_End = TextEntry_Start + 99,
    Pause_Start = TextEntry_End + 1,
    Pause_End = Pause_Start + 150,
    TextExit_Start = Pause_End + 1,
    TextExit_End = TextExit_Start + 98,
    LineExit_Start = TextExit_End + 1,
    LineExit_End = LineExit_Start + 50,
    Sequence_End = LineExit_End + 51
};

enum class GameState : uint8_t {
    Splash_Init,
    Splash,
    Title_Init,
    Title,
    Scenario_Init,
    Scenario,
    Game_Init,
    Game_Start,
    Game,
    GameOver,
    HighScore_Init,
    HighScore,
};

enum class EnemyType : uint8_t {
    Rocket,
    FuelDepot,
    GroundPod,
    SurfaceAir,
    Mine,
    City_00,
    City_01,
    City_02,
    FuelCan,
    Eighter,
    Circler,
};

enum class Themes : uint8_t {
    Main,
    StageComplete
};

enum class ExplosionSize : int8_t {
    Small,
    Medium,
    Large,
    Huge
};

enum class ExplosionColor : int8_t {
    Blue,
    Red
};

enum class Direction : uint8_t {
    Left,
    Up,
    Right,
    Down,
    None,
};

enum class SoundEffects : uint8_t {
    Both,
    Music,
    SFX,
    None
};

enum class SoundEffect : uint8_t {
    PlayerLaser,
    PlayerBomb,
    Explosion_00,
    Explosion_01,
    Explosion_02,
    RocketLaunch,
    SurfaceToAir,
    FuelUp
};

inline SoundEffects &operator++(SoundEffects &c ) {
    c = static_cast<SoundEffects>( (static_cast<uint8_t>(c) + 1) % 4 );
    return c;
}

inline SoundEffects operator++(SoundEffects &c, int ) {
    SoundEffects result = c;
    ++c;
    return result;
}

inline SoundEffects &operator--(SoundEffects &c ) {
    if (static_cast<uint8_t>(c) > 0) {
        c = static_cast<SoundEffects>( (static_cast<uint8_t>(c) - 1) % 4 );
    }
    else {
        c = static_cast<SoundEffects>( 3 );
    }
    return c;
}

inline SoundEffects operator--(SoundEffects &c, int ) {
    SoundEffects result = c;
    --c;
    return result;
}