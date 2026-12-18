#pragma once

#include "platform/CHGamePlatform.h"
#include "utils/Enums.h"
#include "entities/Entities.h"
#include "images/Images.h"
#include "utils/GameCookie.h"


class Game {

    private:

        SplashScreenVariables splashScreenVariables;
        TitleScreenVariables titleScreenVars;
        GameScreenVars gameScreenVars;
        GameState gameState = GameState::Splash;
        GameCookie *cookie;

        Particles particles;
        Shockwaves shockwaves;
        Player player;

        Enemies enemies;
        Bullets bullets;
        Stars stars;

        uint8_t cursor;

    public:

        void setup(GameCookie *cookie);
        void loop();

    private:

        void splashScreen();
        void title_Init();
        void title();
        void scenario_Init();
        void scenario();
        void game_Init();
        void game();
        void highScore_Init();
        void highScore();

        bool collide(Rect rect1, Rect rect2);
        bool collide(Point point, Rect rect);
        uint16_t sceneryTop(int32_t column);
        uint16_t sceneryBottom(int32_t column);
        void checkPlayerBulletCollision(Bullet &bullet);
        void checkEnemyBulletCollision(Bullet &bullet);
        void checkPlayerCollision();
        void playerActions();
        void redirectSurfaceToAir();
        void launchRockets();
        void launchMines();
        void launchFuelCans();
        void launchEighterOrCircler();
        void movePlayerBullets();
        void movePlayerBombs();
        void moveEnemyBullets();

        void renderScenery();
        void renderPlayerBullets();
        void renderPlayerBombs();
        void renderEnemyBullets();
        void renderEnemies();
        void renderHUD();
        void renderStars(bool incOffset);
        void renderGameOver();
        void renderStageStart();
        void renderStageComplete();
        void renderUnderline(int16_t y, int16_t counter);
        int16_t wordWidth(const uint8_t *idx, uint8_t n);
        void renderWord(int16_t x, int16_t y, const uint8_t *idx, uint8_t n, const int8_t *bounce = nullptr, int8_t bounceY = 0);


        // Music and sounds ..

        void playTheme(Themes theme);
        void muteTheme();
        void playSoundEffect(SoundEffect soundEffect);


        // Scenery ..

        int32_t launchEnemy(EnemyType enemyType, int32_t x, int16_t y);
        void createScenery(uint8_t x);
        void moveScenery(uint8_t x);
        uint8_t getScenerySpace(uint8_t rockets, uint8_t fuelDepots, uint8_t groundPods, uint8_t surfaceAir, uint8_t city);


        // Explosions ..

        void explode(int32_t x, int32_t y, ExplosionSize explosionSize, ExplosionColor color);
        void createShockwave(int32_t x, int32_t y, uint8_t maxRadius);
        void renderShockwave(uint32_t distTravelled, int16_t viewY);
        void renderParticles(uint32_t distTravelled, int16_t viewY);
        int16_t getRandomQ8(int8_t min, int8_t max);
        uint8_t getBlueShade(uint8_t page);
        uint8_t getRedShade(uint8_t page);

};
