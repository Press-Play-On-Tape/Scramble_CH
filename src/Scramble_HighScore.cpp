#include "Scramble.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::highScore_Init() {

    this->gameState = GameState::HighScore;
    this->cursor = 0;
    this->stars.reset();

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
//  The Pokitto set every line in its 8 x 9 lettering (Char_*). The scores and
//  names still are, 8 apart; the two longer lines (ENTER YOUR INITIALS, TOP
//  FOUR SCORES) are in the 3 x 5 font, as they would not fit 128 across.
//
void Game::highScore() {

    bool flash = PC::frameCount % 48 < 24;
    uint32_t index = cookie->getScoreIndex();



	// Handle other input ..

    if (index != Constants::No_Score) {

        if (PC::buttons.pressed(BTN_LEFT) && this->cursor > 0) {
            this->cursor--;
        }

        if (PC::buttons.pressed(BTN_RIGHT) && this->cursor < 2) {
            this->cursor++;
        }

        if (PC::buttons.pressed(BTN_UP) || PC::buttons.repeat(BTN_UP, 16)) {

            uint32_t val = cookie->initials[index][this->cursor];
            val++;
            if (val > 38) val = 0;
            cookie->initials[index][this->cursor] = val;

        }

        if (PC::buttons.pressed(BTN_DOWN) || PC::buttons.repeat(BTN_DOWN, 16)) {

            uint32_t val = cookie->initials[index][this->cursor];
            if (val == 0) val = 38;
            val--;
            cookie->initials[index][this->cursor] = val;

        }

        if (PC::buttons.pressed(BTN_A) && cookie->initials[index][0] != 0 && cookie->initials[index][1] != 0 && cookie->initials[index][2] != 0) {

            cookie->saveCookie();
            cookie->setLastScore(0);

        }

    }
    else {

        if (PC::buttons.pressed(BTN_A)) {
        	this->gameState = GameState::Title_Init;
        }

    }

    this->stars.moveY();


    // ----------------------------------------------------------------------------
    //  Render the state ..

    this->renderStars(false);

    // HIGH SCORE in the title's letters, underlined ..

    static const uint8_t banner[10] = { 5, 6, 4, 5, Layout::Word_Space, 11, 2, 9, 10, 3 };     // H I G H _ S C O R E

    this->renderUnderline(Layout::HighScore_Banner_Y + Images::Title_A[1] - 1, 87);
    this->renderWord((128 - this->wordWidth(banner, 10)) / 2, Layout::HighScore_Banner_Y, banner, 10);


    // Has a new High Score been set ?

    const char *heading = (index != Constants::No_Score ? "ENTER YOUR INITIALS" : "TOP FOUR SCORES");
    PD::printShadow((128 - PD::width(heading)) / 2, Layout::HighScore_Heading_Y, heading, 7, 2);


    // The column labels, SCORE over the scores and NAME over the names ..

    {
        const uint8_t score[] = { 19, 3, 15, 18, 5 };       // S C O R E (HS_Font)
        const uint8_t name[] = { 14, 1, 13, 5 };            // N A M E

        const int16_t scoreX = Layout::HighScore_Score_X + (8 * 8 - 5 * 8) / 2;
        const int16_t nameX = Layout::HighScore_Name_X + (3 * 8 - 4 * 8) / 2;

        for (uint8_t i = 0; i < 5; i++) PD::drawImage(scoreX + (i * 8), Layout::HighScore_Labels_Y, Images::HS_Font[score[i]]);
        for (uint8_t i = 0; i < 4; i++) PD::drawImage(nameX + (i * 8), Layout::HighScore_Labels_Y, Images::HS_Font[name[i]]);
    }


    // The scores and names, the new one's initials flashing at the cursor ..

    for (uint32_t y = 0; y < Constants::HighScore_Count; y++) {

        const int16_t rowY = Layout::HighScore_Rows_Y + (y * Layout::HighScore_Row_Gap);

        uint8_t digits[8] = {};
        extractDigits(digits, cookie->score[y]);

        for (uint8_t j = 8; j > 0; --j) {

            PD::drawImage(Layout::HighScore_Score_X + ((8 - j) * 8), rowY, Images::HS_Font[digits[j - 1] + 27]);

        }

        for (uint32_t x = 0; x < 3; x++) {

            if (index != y || this->cursor != x || flash) {

                PD::drawImage(Layout::HighScore_Name_X + (x * 8), rowY, Images::HS_Font[cookie->initials[y][x]]);

            }

        }

        if (index == y) {

            PD::drawImage(Layout::HighScore_Left_X, rowY, Images::HS_Highlight);
            PD::drawImage(Layout::HighScore_Right_X, rowY, Images::HS_Highlight);

        }

    }

}
