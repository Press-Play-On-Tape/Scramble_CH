#include "Scramble.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::scenario_Init() {

    this->gameState = GameState::Scenario;

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::scenario() {

    PD::oy = Layout::Title_OY;


    // Handle player actions ..

    if (PC::buttons.pressed(BTN_A)) {

        this->gameState = GameState::Game_Init;

    }

    if (PC::buttons.pressed(BTN_B)) {

        this->gameState = GameState::Title_Init;

    }


    this->stars.moveY();


    // Move title up (on the Pokitto to row 0; here higher, to the top of the
    // screen, to leave the table its room) ..

    if (this->titleScreenVars.charsY[0] > Layout::Scenario_Title_Y) {

        for (uint8_t i = 0; i < 9; i++) {

            this->titleScreenVars.charsY[i] = this->titleScreenVars.charsY[i] - 2;

        }

    }
    else {

        if (this->titleScreenVars.scenarioCounter <= 106) {
            this->titleScreenVars.scenarioCounter++;
        }

    }



    // Render page ..

    this->renderStars(false);


    // Title underline ..

    this->renderUnderline(PD::sy(this->titleScreenVars.charsY[0] + 1) + Images::Title_A[1] - 1, this->titleScreenVars.counter);

    const uint8_t *word = this->titleScreenVars.charsIdx;
    this->renderWord((128 - this->wordWidth(word, 9)) / 2, 0, word, 9, this->titleScreenVars.charsY, 1);

    constexpr uint8_t Shadow = 2;
    constexpr uint8_t Highlight = 7;

    if (this->titleScreenVars.charsY[0] <= Layout::Scenario_Title_Y) {

        const int16_t *rowY = Layout::Scenario_Row_Y;
        const int16_t *iconX = Layout::Scenario_Icon_X;
        const int16_t *textX = Layout::Scenario_Text_X;

        if (this->titleScreenVars.scenarioCounter > 0) {

            const char *heading = "-- SCORE TABLE --";
            PD::printShadow((128 - PD::width(heading)) / 2, Layout::Scenario_Heading_Y, heading, Highlight, Shadow);

        }

        if (this->titleScreenVars.scenarioCounter > 10 + 32) {

            // A rocket (its flame where it is in play) and an Eighter.

            PD::drawImage(iconX[0], rowY[0] - 4, Images::Rocket);
            PD::drawImage(iconX[0] + Layout::Rocket_Flame_X, rowY[0] - 4 + Layout::Rocket_Flame_Y, Images::Flame[PC::frameCount % 16 / 4]);
            PD::printShadow(textX[0], rowY[0], "... 20 PTS", Highlight, Shadow);

            PD::drawImage(iconX[1], rowY[0] - 4, Images::Eighter[PC::frameCount % 16 / 4]);
            PD::printShadow(textX[1], rowY[0], "... 20 PTS", Highlight, Shadow);

        }

        if (this->titleScreenVars.scenarioCounter > 10 + (2 * 32)) {

            PD::drawImage(iconX[0] - 2, rowY[1] - 2, Images::Mine);
            PD::printShadow(textX[0], rowY[1], "... 25 PTS", Highlight, Shadow);

            PD::drawImage(iconX[1] - 3, rowY[1] - 4, Images::SurfaceToAir[PC::frameCount % 128 / 32]);
            PD::printShadow(textX[1], rowY[1], "... 100 PTS", Highlight, Shadow);

        }

        if (this->titleScreenVars.scenarioCounter > 10 + (3 * 32)) {

            PD::drawImage(iconX[0] - 2, rowY[2] - 2, Images::GroundPod);
            PD::printShadow(textX[0], rowY[2], "... 75 PTS", Highlight, Shadow);

            PD::drawImage(iconX[1] - 3, rowY[2] - 3, Images::FuelDepot_Sml);
            PD::printShadow(textX[1], rowY[2], "... 100 PTS", Highlight, Shadow);
            PD::printShadow(textX[1], rowY[2] + 7, "    + FUEL", Highlight, Shadow);

        }

    }

}
