#include "Scramble.h"
#include "utils/Utils.h"
#include "sounds/Sounds.h"

bool GameCookie::dirty = false;


void Game::setup(GameCookie *cookie) {

    this->cookie = cookie;

    // Sound is on; whether the music, the effects or both play is the
    // player's choice on the title (cookie->sfx), checked in playTheme() and
    // playSoundEffect().

    audio::begin(Sounds::EFFECTS, sizeof(Sounds::EFFECTS) / sizeof(Sounds::EFFECTS[0]), true);

}

void Game::loop() {

    PD::clear();
    PC::buttons.pollButtons();

    switch (this->gameState) {

        case GameState::Splash_Init:
        case GameState::Splash:
            this->splashScreen();
            break;

        case GameState::Title_Init:
            this->title_Init();
            [[fallthrough]];

        case GameState::Title:
            this->title();
            break;

        case GameState::Scenario_Init:
            this->scenario_Init();
            [[fallthrough]];

        case GameState::Scenario:
            this->scenario();
            break;

        case GameState::Game_Init:
            this->game_Init();
            [[fallthrough]];

        case GameState::Game:
        case GameState::Game_Start:
        case GameState::GameOver:
            this->game();
            break;

        case GameState::HighScore_Init:
            this->highScore_Init();
            [[fallthrough]];

        case GameState::HighScore:
            this->highScore();
            break;

    }

}
