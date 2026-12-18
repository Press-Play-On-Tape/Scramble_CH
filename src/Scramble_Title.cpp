#include "Scramble.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::title_Init() {

    this->gameState = GameState::Title;
    this->playTheme(Themes::Main);

    this->titleScreenVars.reset();
    this->stars.reset();

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::title() {

    PD::oy = Layout::Title_OY;


    // Handle player actions ..

    if (PC::buttons.pressed(BTN_A)) {

        this->titleScreenVars.setLettersToTop();
        this->titleScreenVars.counter = 87;
        this->gameState = GameState::Scenario_Init;

    }

    if (PC::buttons.pressed(BTN_B)) {

        cookie->setLastScore(0);
        this->gameState = GameState::HighScore_Init;

    }

    if (PC::buttons.pressed(BTN_UP)) {

        this->cookie->sfx--;
        this->cookie->saveCookie();

        if (this->cookie->sfx != SoundEffects::Both && this->cookie->sfx != SoundEffects::Music) {

            this->muteTheme();

        }
        else {

            this->playTheme(Themes::Main);

        }

    }

    if (PC::buttons.pressed(BTN_DOWN)) {

        this->cookie->sfx++;
        this->cookie->saveCookie();

        if (this->cookie->sfx != SoundEffects::Both && this->cookie->sfx != SoundEffects::Music) {

            this->muteTheme();

        }
        else {

            this->playTheme(Themes::Main);

        }

    }


    // Create explosions ..

    if (PC::frameCount % 60 == 0 && this->titleScreenVars.counter >= 87) {

        this->explode(rnd(16, 200) + this->gameScreenVars.distance, rnd(55, 55 + 37) + this->gameScreenVars.viewY, static_cast<ExplosionSize>(rnd(1, 4)), this->gameScreenVars.getColor());

    }

    this->stars.moveY();



    // Increase counters ..

    if (this->titleScreenVars.counter < 87) {
        this->titleScreenVars.counter = this->titleScreenVars.counter + 4;
    }


    // Render page ..

    this->renderStars(false);


    // Title underline ..

    // (under where the letters land: Pokitto row TitleSeq[55] - 2)

    this->renderUnderline(PD::sy(Pathways::TitleSeq[55] - 2) + Images::Title_A[1] - 1, this->titleScreenVars.counter);

    const uint8_t *word = this->titleScreenVars.charsIdx;
    this->renderWord((128 - this->wordWidth(word, 9)) / 2, 0, word, 9, this->titleScreenVars.charsY, -2);

    this->titleScreenVars.incLetters();



    switch (this->cookie->sfx) {

        case SoundEffects::Music:
            PD::drawImage(Layout::Sound_Right - Images::Sound_Music[0], Layout::Sound_Bottom - Images::Sound_Music[1], Images::Sound_Music);
            break;

        case SoundEffects::SFX:
            PD::drawImage(Layout::Sound_Right - Images::Sound_SFX[0], Layout::Sound_Bottom - Images::Sound_SFX[1], Images::Sound_SFX);
            break;

        case SoundEffects::Both:
            PD::drawImage(Layout::Sound_Right - Images::Sound_Both[0], Layout::Sound_Bottom - Images::Sound_Both[1], Images::Sound_Both);
            break;

        default:
            PD::drawImage(Layout::Sound_Right - Images::Sound_None[0], Layout::Sound_Bottom - Images::Sound_None[1], Images::Sound_None);
            break;

    }


    // Render shockwaves and particles ..

    this->renderShockwave(this->gameScreenVars.distance, this->gameScreenVars.viewY);
    this->renderParticles(this->gameScreenVars.distance, this->gameScreenVars.viewY);

}


// ----------------------------------------------------------------------------
//  The red and gold line under the lettering, at screen row y: from the
//  screen's middle out to counter (Pokitto pixels) either side.
//
void Game::renderUnderline(int16_t y, int16_t counter) {

    const int16_t half = PD::len(counter);

    if (counter > 4) {

        for (int16_t x = 64 - half; x < 64 + half; x = x + 2) {
            PD::drawImage(x, y, Images::Title_Mid);
        }

    }

    PD::drawImage(64 - half - Images::Title_Left[0], y, Images::Title_Left);
    PD::drawImage(64 + half, y, Images::Title_Right);

}


// ----------------------------------------------------------------------------
//  A word in the big letters (Images::TitleLetters[idx[i]], Layout::Word_Space
//  a gap), each letter overlapping the one before by a pixel. At screen x, y;
//  or, given bounce, letter j at Pokitto row bounce[j] + bounceY.
//
int16_t Game::wordWidth(const uint8_t *idx, uint8_t n) {

    int16_t w = 1;

    for (uint8_t i = 0; i < n; i++) {
        w = w + (idx[i] == Layout::Word_Space ? Layout::Word_Space_Width : Images::TitleLetters[idx[i]][0] - 1);
    }

    return w;

}

void Game::renderWord(int16_t x, int16_t y, const uint8_t *idx, uint8_t n, const int8_t *bounce, int8_t bounceY) {

    uint8_t j = 0;

    for (uint8_t i = 0; i < n; i++) {

        if (idx[i] == Layout::Word_Space) {
            x = x + Layout::Word_Space_Width;
            continue;
        }

        const uint8_t *image = Images::TitleLetters[idx[i]];
        PD::drawImage(x, bounce ? PD::sy(bounce[j++] + bounceY) : y, image);
        x = x + image[0] - 1;

    }

}
