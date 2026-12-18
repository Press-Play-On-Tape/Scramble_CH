#include "Scramble.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  The rock, roof and floor.
//
//  The Pokitto drew a line of rock for each of its 220 columns: the roof from
//  under the HUD down to scenery.top[], the floor from top[] + bot[] down to
//  the bottom HUD, each with a dark green edge. Here each of the 128 screen
//  columns takes the Pokitto column under it, and the edge runs down a step
//  to its neighbours, so a steep slope keeps an unbroken line at this scale.
//
void Game::renderScenery() {

    constexpr int16_t Rock = 15;            // Pokitto colours (PD::map makes 15 CHGame's 14)
    constexpr int16_t Edge = 3;

    const int16_t top = Layout::Playfield_Top;
    const int16_t bottom = Layout::Playfield_Bottom + 1;

    int16_t roof[128];
    int16_t floor[128];

    for (uint8_t c = 0; c < 128; c++) {

        uint8_t i = (c * 55) >> 5;          // c * 220 / 128
        roof[c] = PD::sy(this->gameScreenVars.scenery.top[i] - this->gameScreenVars.viewY);
        floor[c] = PD::sy(this->gameScreenVars.scenery.top[i] + this->gameScreenVars.scenery.bot[i] - this->gameScreenVars.viewY);

    }

    const uint8_t rock = PD::map(Rock);
    const uint8_t edge = PD::map(Edge);

    for (uint8_t c = 0; c < 128; c++) {


        // Roof: rock down to the row above roof[c], its edge from the
        // shallower of its neighbours' down to it.

        int16_t r = roof[c];
        int16_t e = r;
        if (c > 0 && roof[c - 1] < e) e = roof[c - 1];
        if (c < 127 && roof[c + 1] < e) e = roof[c + 1];
        e = e - 1;

        if (r > top) {

            if (r > bottom) r = bottom;
            if (e < top) e = top;
            if (e > r - 1) e = r - 1;

            if (e > top) gfx_vline(c, top, e - top, rock);
            gfx_vline(c, e, r - e, edge);

        }


        // Floor: rock from floor[c] down, its edge from there down to the
        // deeper of its neighbours'.

        int16_t f = floor[c];
        int16_t g = f;
        if (c > 0 && floor[c - 1] > g) g = floor[c - 1];
        if (c < 127 && floor[c + 1] > g) g = floor[c + 1];
        g = g + 1;

        if (f < bottom) {

            if (f < top) f = top;
            if (g > bottom) g = bottom;
            if (g < f + 1) g = f + 1;

            gfx_vline(c, f, g - f, edge);
            if (g < bottom) gfx_vline(c, g, bottom - g, rock);

        }

    }

}


// ----------------------------------------------------------------------------
//  The HUD: the Pokitto's two bars, drawn again to fit 128 across (the bars
//  are art/HUD_Top.png and HUD_Bottom.png; where things go in them is Layout::).
//
void Game::renderHUD() {

    PD::drawImage(0, 0, Images::HUD_Top);


    // Lives ..

    for (uint8_t i = 0; i < 3; i++) {
        PD::drawImage(Layout::Lives_X + (i * 7), Layout::Lives_Y, Images::Lives[this->player.getLives() > i]);
    }


    // Render fuel left: 15 bars, the last ones red and orange, all flashing
    // when the tank is low ..

    {
        const uint8_t colors[] = { 8, 8, 9, 9, 9, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 };
        const uint8_t bars = (this->player.getFuel() * 3) / 10;

        if (this->player.getFuel() > 30 || PC::frameCount % 64 < 32) {

            for (uint8_t i = 0; i < bars; i = i + 3) {

                PD::setColor(colors[i / 3]);
                PD::fillRect(Layout::Fuel_X + i, Layout::Fuel_Y, 2, Layout::Fuel_Height);

            }

        }

    }


    // Render score ..

    PD::printDigits(Layout::Score_X, Layout::Score_Y, this->gameScreenVars.score, 6, 7);


    PD::drawImage(0, Layout::HUD_Bottom_Y, Images::HUD_Bottom);


    // Render stages ..

    PD::printDigits(Layout::Stage_X, Layout::Stage_Y, this->gameScreenVars.stage, 3, 7);


    // Render stage progress left ..

    for (uint8_t i = 0; i < 31; i++) {

        if (this->gameScreenVars.stageCount < i) {

            PD::setColor(5);

        }
        else {

            switch (i) {

                case 0 ... 5:
                case 11 ... 15:
                case 21 ... 25:
                    PD::setColor(13);
                    break;

                default:
                    PD::setColor(6);
                    break;

            }

        }

        PD::fillRect(Layout::Progress_X + ((i * 5) >> 1), Layout::Progress_Y, 2, Layout::Progress_Height);

    }

}


void Game::renderEnemies() {

    for (uint8_t i = 0; i < Constants::Enemy_Count; i++) {

        Enemy &enemy = this->enemies.enemies[i];

        if (enemy.getActive()) {

            if (enemy.getX() >= this->gameScreenVars.distance - Constants::Enemy_Max_Width && enemy.getX() < this->gameScreenVars.distance + 220) {

                switch (enemy.getEnemyType()) {

                    case EnemyType::Rocket:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::Rocket);

                        if (enemy.getInFlight()) {
                            // (in screen pixels from the rocket's corner: under its nozzle, between the fins)
                            PD::drawImage(PD::sx(enemy.getX() - this->gameScreenVars.distance) + Layout::Rocket_Flame_X,
                                          PD::sy(enemy.getY() - this->gameScreenVars.viewY) + Layout::Rocket_Flame_Y, Images::Flame[PC::frameCount % 16 / 4]);
                        }
                        break;

                    case EnemyType::FuelDepot:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::FuelDepot);
                        break;

                    case EnemyType::GroundPod:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::GroundPod);
                        break;

                    case EnemyType::SurfaceAir:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::SurfaceToAir[static_cast<uint8_t>(enemy.getDirection())]);
                        break;

                    case EnemyType::Mine:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::Mine);
                        break;

                    case EnemyType::City_00:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::City_00);
                        break;

                    case EnemyType::City_01:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::City_01);
                        break;

                    case EnemyType::City_02:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::City_02);
                        break;

                    case EnemyType::FuelCan:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::FuelCan);
                        break;

                    case EnemyType::Eighter:
                    case EnemyType::Circler:
                        PD::drawBitmap(enemy.getX() - this->gameScreenVars.distance, enemy.getY() - this->gameScreenVars.viewY, Images::Eighter[PC::frameCount % 32 / 8]);
                        break;
                        

                }

            }

        }

    }

}


void Game::renderPlayerBullets() {


    // Render player bullets ..
    
    for (Bullet &bullet : bullets.bullets) {
                                
        if (bullet.getActive()) {
                
            if (bullet.getMuzzleIndex() > 1) {

                PD::drawBitmap(bullet.getX() - this->gameScreenVars.distance, bullet.getY() - this->gameScreenVars.viewY, Images::Muzzle[bullet.getMuzzleIndex() >= 8 ? 0 : 3 - (bullet.getMuzzleIndex() / 2)]);

            }
            else {

                PD::drawBitmap(bullet.getX() - this->gameScreenVars.distance, bullet.getY() - this->gameScreenVars.viewY, Images::Bullet);

            }

        }

    }

}


void Game::renderPlayerBombs() {


    // Render player bombs ..
    
    for (Bullet &bomb : bullets.bombs) {
                                
        if (bomb.getActive()) {
                
            if (bomb.getMuzzleIndex() > 1) {

                PD::drawBitmap(bomb.getX() - this->gameScreenVars.distance, bomb.getY() - this->gameScreenVars.viewY, Images::Muzzle[bomb.getMuzzleIndex() >= 8 ? 0 : 3 - (bomb.getMuzzleIndex() / 2)]);

            }
            else {

                PD::drawBitmap(bomb.getX() - this->gameScreenVars.distance, bomb.getY() - this->gameScreenVars.viewY, Images::Bomb);

            }

        }

    }

}


void Game::renderEnemyBullets() {


    // Render enemy bullets ..
    
    for (Bullet &bullet : bullets.enemyBullets) {
                                
        if (bullet.getActive()) {
                
            if (bullet.getMuzzleIndex() > 1) {

                PD::drawBitmap(bullet.getX() - this->gameScreenVars.distance - 2, bullet.getY() - this->gameScreenVars.viewY - 2, Images::Muzzle[bullet.getMuzzleIndex() >= 8 ? 0 : 3 - (bullet.getMuzzleIndex() / 2)]);

            }
            else {

                PD::drawBitmap(bullet.getX() - this->gameScreenVars.distance, bullet.getY() - this->gameScreenVars.viewY, Images::EnemyBullet);

            }

        }

    }

}


void Game::renderStars(bool incOffset) {

    const uint8_t colors[] = {1, 5, 6 };

    for (uint8_t i = 0; i < Constants::Star_Count; i++) {

        Star &star = this->stars.stars[i];

        if ((PC::frameCount + i) % 8 > 1) {

            PD::setColor(colors[i % 3]);

            if (incOffset) {

                // In play: the world's stars, through the view.
                PD::drawPixel(star.getX(), star.getY() - this->gameScreenVars.viewY);

            }
            else {

                // Behind the title and the scores: the Pokitto's whole screen
                // over all of this one.
                gfx_pixel(PD::sx(star.getX()), (star.getY() * 128) / 176, PD::map(colors[i % 3]));

            }

        }

    }

}

void Game::renderGameOver() {


    // Increase underline ..

    if (this->gameScreenVars.gameOver_Counter < 87) {
        this->gameScreenVars.gameOver_Counter = this->gameScreenVars.gameOver_Counter + 4;
    }

    // (under where the letters land: Pokitto row TitleSeq[55] + 5)

    this->renderUnderline(PD::sy(Pathways::TitleSeq[55] + 5) + Images::Title_A[1] - 1, this->gameScreenVars.gameOver_Counter);

    const uint8_t *word = this->gameScreenVars.gameOver_CharsIdx;
    this->renderWord((128 - this->wordWidth(word, 9)) / 2, 0, word, 9, this->gameScreenVars.gameOver_CharsY, 5);

    this->gameScreenVars.incGameOverLetters();
    
}

void Game::renderStageComplete() {



    // Render stage complete ..

    if (this->gameScreenVars.stageTransition > 0) {


        switch (static_cast<uint16_t>(TransitionMode::Sequence_End) - this->gameScreenVars.stageTransition) {

            case static_cast<uint16_t>(TransitionMode::LineEntry_Start) ... static_cast<uint16_t>(TransitionMode::LineEntry_End):
                this->gameScreenVars.stageLineCounter = this->gameScreenVars.stageLineCounter + 4;
                break;

            case static_cast<uint16_t>(TransitionMode::TextEntry_Start) ... static_cast<uint16_t>(TransitionMode::TextEntry_End):
                this->gameScreenVars.stageCompT = this->gameScreenVars.stageCompT + 4;
                break;

            case static_cast<uint16_t>(TransitionMode::TextExit_Start) ... static_cast<uint16_t>(TransitionMode::TextExit_End):
                this->gameScreenVars.stageCompT = this->gameScreenVars.stageCompT + 4;
                break;

            case static_cast<uint16_t>(TransitionMode::LineExit_Start) ... static_cast<uint16_t>(TransitionMode::LineExit_End) - 2:
                this->gameScreenVars.stageLineCounter = this->gameScreenVars.stageLineCounter - 4;
                break;

            case static_cast<uint16_t>(TransitionMode::LineExit_End) - 1 ... static_cast<uint16_t>(TransitionMode::LineExit_End):
                this->gameScreenVars.stageLineCounter = this->gameScreenVars.stageLineCounter - 4;
                this->gameScreenVars.resetAnimation(GameState::Game);
                this->gameScreenVars.stage++;
                this->gameScreenVars.stageCount = 31;
                break;

            default:
                break;

        }


        // Stage Complete underline ..

        if (static_cast<uint16_t>(TransitionMode::Sequence_End) - this->gameScreenVars.stageTransition >= static_cast<uint16_t>(TransitionMode::LineEntry_Start) &
            static_cast<uint16_t>(TransitionMode::Sequence_End) - this->gameScreenVars.stageTransition <= static_cast<uint16_t>(TransitionMode::LineExit_End)) {

            this->renderUnderline(Layout::Stage_Underline_Y, this->gameScreenVars.stageLineCounter);

        }


        // Stage

        // (centred once stageCompT reaches Stage_Rest_X, sliding in from the
        // left and out to the right; Complete the other way)

        const int16_t slide = PD::sx(this->gameScreenVars.stageCompT - Layout::Stage_Rest_X);
        const uint8_t *top = this->gameScreenVars.stageCompT_CharsIdx;
        this->renderWord((128 - this->wordWidth(top, 5)) / 2 + slide, Layout::Stage_Word_Top_Y, top, 5);

        // Complete

        const uint8_t *bottom = this->gameScreenVars.stageCompB_CharsIdx;
        this->renderWord((128 - this->wordWidth(bottom, 8)) / 2 - slide, Layout::Stage_Word_Bottom_Y, bottom, 8);

    }

}

void Game::renderStageStart() {



    // Render stage start ..

    if (this->gameScreenVars.stageTransition > 0) {


        switch (static_cast<uint16_t>(GameStartMode::Sequence_End) - this->gameScreenVars.stageTransition) {

            case static_cast<uint16_t>(GameStartMode::LineEntry_Start) ... static_cast<uint16_t>(GameStartMode::LineEntry_End):
                this->gameScreenVars.stageLineCounter = this->gameScreenVars.stageLineCounter + 4;
                break;

            case static_cast<uint16_t>(GameStartMode::TextEntry_Start) ... static_cast<uint16_t>(GameStartMode::TextEntry_End):
                this->gameScreenVars.stageCompT = this->gameScreenVars.stageCompT + 4;
                break;

            case static_cast<uint16_t>(GameStartMode::TextExit_Start) ... static_cast<uint16_t>(GameStartMode::TextExit_End):
                this->gameScreenVars.stageCompT = this->gameScreenVars.stageCompT + 4;
                break;

            case static_cast<uint16_t>(GameStartMode::LineExit_Start) ... static_cast<uint16_t>(GameStartMode::LineExit_End) - 2:
                this->gameScreenVars.stageLineCounter = this->gameScreenVars.stageLineCounter - 4;
                break;

            case static_cast<uint16_t>(GameStartMode::LineExit_End) - 1 ... static_cast<uint16_t>(GameStartMode::LineExit_End):
                this->gameScreenVars.stageLineCounter = this->gameScreenVars.stageLineCounter - 4;
                this->gameScreenVars.resetAnimation(GameState::Game);
                this->gameScreenVars.stageCount = 31;
                break;

            default:
                break;

        }


        // Stage Complete underline ..

        if (static_cast<uint16_t>(GameStartMode::Sequence_End) - this->gameScreenVars.stageTransition >= static_cast<uint16_t>(GameStartMode::LineEntry_Start) &
            static_cast<uint16_t>(GameStartMode::Sequence_End) - this->gameScreenVars.stageTransition <= static_cast<uint16_t>(GameStartMode::LineExit_End)) {

            this->renderUnderline(Layout::Stage_Underline_Y, this->gameScreenVars.stageLineCounter);

        }


        // Start

        if (this->gameScreenVars.stageTransition > 54) {
                
            const int16_t slide = PD::sx(this->gameScreenVars.stageCompT - Layout::Stage_Rest_X);
            const uint8_t *top = this->gameScreenVars.startGameT_CharsIdx;
            this->renderWord((128 - this->wordWidth(top, 5)) / 2 + slide, Layout::Stage_Word_Top_Y, top, 5);

            // Scrambling

            const uint8_t *bottom = this->gameScreenVars.startGameB_CharsIdx;
            this->renderWord((128 - this->wordWidth(bottom, 10)) / 2 - slide, Layout::Stage_Word_Bottom_Y, bottom, 10);

        }

    }
    else {

        this->gameState = GameState::Game;

    }

}