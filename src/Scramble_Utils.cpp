#include "Scramble.h"
#include "sounds/Sounds.h"


void Game::playTheme(Themes theme) {

    #ifdef SOUNDS

    // The Pokitto streamed music/Scram_01.raw (looped) and Scram_02.raw from
    // the SD card; here they are melodies on the buzzer (src/sounds/Sounds.h).

    switch (this->cookie->sfx) {

        case SoundEffects::Music:
        case SoundEffects::Both:

            switch (theme) {

                case Themes::Main:
                    audio::melody(Sounds::THEME, true);
                    break;

                case Themes::StageComplete:
                    audio::melody(Sounds::STAGE_COMPLETE, false);
                    break;

            }

            break;

        case SoundEffects::SFX:
        case SoundEffects::None:

            this->muteTheme();

    }

    #endif

}

void Game::muteTheme() {

    #ifdef SOUNDS
    audio::stopMusic();
    #endif

}


void Game::playSoundEffect(SoundEffect soundEffect) {

    #ifdef SOUNDS

    switch (this->cookie->sfx) {

        case SoundEffects::SFX:
        case SoundEffects::Both:
            audio::sfx(soundEffect);        // Sounds::EFFECTS is in SoundEffect's order
            break;

        default: break;

    }

    #endif

}


// ----------------------------------------------------------------------------
//  The rock's roof and floor (Pokitto rows) at a column of the view, 0 .. 219.
//
//  The Pokitto read scenery.top[] and bot[] straight from a world column less
//  the distance flown, in 16-bit sums: off the view's edge, or once the
//  distance passed 65,535, that read outside the arrays. A column off the view
//  is taken as its nearest edge.
//
uint16_t Game::sceneryTop(int32_t column) {

    if (column < 0) column = 0;
    if (column > 219) column = 219;

    return this->gameScreenVars.scenery.top[column];

}

uint16_t Game::sceneryBottom(int32_t column) {

    if (column < 0) column = 0;
    if (column > 219) column = 219;

    return this->gameScreenVars.scenery.top[column] + this->gameScreenVars.scenery.bot[column];

}


bool Game::collide(Rect rect1, Rect rect2) {

   return !(rect2.x                >= rect1.x + rect1.width  ||
            rect2.x + rect2.width  <= rect1.x                ||
            rect2.y                >= rect1.y + rect1.height ||
            rect2.y + rect2.height <= rect1.y);

}


bool Game::collide(Point point, Rect rect) {

   return ((point.getX() >= rect.x) && (point.getX() < rect.x + rect.width) &&
       (point.getY() >= rect.y) && (point.getY() < rect.y + rect.height));

}


void Game::checkPlayerBulletCollision(Bullet &bullet) {

    Rect bulletRect = bullet.getRect();


    // Collide with scenery?

    for (int32_t x = bulletRect.x; x < bulletRect.x + bulletRect.width; x = x + 2) {

        Point point;
        point.setX(x);
        point.setY(this->sceneryTop(x - this->gameScreenVars.distance));


        // Collide with top ?

        if (this->collide(point, bulletRect)) {

            this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Small, this->gameScreenVars.getColor());
            bullet.setActive(false);

            #ifdef SOUNDS
                playSoundEffect(SoundEffect::Explosion_02);
            #endif

            return;

        }


        // Collide with bottom ?

        point.setY(this->sceneryBottom(x - this->gameScreenVars.distance));

        if (this->collide(point, bulletRect)) {

            this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Small, this->gameScreenVars.getColor());
            bullet.setActive(false);

            #ifdef SOUNDS
                playSoundEffect(SoundEffect::Explosion_02);
            #endif

            return;

        }

    }


    // Collide with enemy?

    for (Enemy &enemy : this->enemies.enemies) {

        if (enemy.getActive()) {

            Rect enemyRect = enemy.getRect();

            if (this->collide(enemyRect, bulletRect)) {

                switch (enemy.getEnemyType()) {

                    case EnemyType::Rocket:
                        this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Medium, this->gameScreenVars.getColor());
                        this->gameScreenVars.score = this->gameScreenVars.score + 20;
                        break;

                    case EnemyType::FuelDepot:
                        this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Large, this->gameScreenVars.getColor());
                        this->gameScreenVars.score = this->gameScreenVars.score + 100;
                        this->player.incFuel(rnd(10, 25));
                        break;

                    case EnemyType::GroundPod:
                        this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Medium, this->gameScreenVars.getColor());
                        this->gameScreenVars.score = this->gameScreenVars.score + 75;
                        break;

                    case EnemyType::SurfaceAir:
                        this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Medium, this->gameScreenVars.getColor());
                        this->gameScreenVars.score = this->gameScreenVars.score + 100;
                        break;

                    case EnemyType::Mine:
                        this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Medium, this->gameScreenVars.getColor());
                        this->gameScreenVars.score = this->gameScreenVars.score + 25;
                        break;

                    case EnemyType::FuelCan:
                        this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Medium, this->gameScreenVars.getColor());
                        break;

                    case EnemyType::Eighter:
                    case EnemyType::Circler:
                        this->explode(bullet.getX() + (Constants::Player_Bullet_Width / 2), bullet.getY() + (Constants::Player_Bullet_Height / 2), ExplosionSize::Small, this->gameScreenVars.getColor());
                        this->gameScreenVars.score = this->gameScreenVars.score + 20;
                        break;

                }

                #ifdef SOUNDS
                    playSoundEffect(SoundEffect::Explosion_01);
                #endif

                enemy.setActive(false);
                bullet.setActive(false);
                return;

            }

        }

    }

}


void Game::checkEnemyBulletCollision(Bullet &bullet) {

    Rect bulletRect = bullet.getRect();


    // Collide with scenery?

    for (int32_t x = bulletRect.x; x < bulletRect.x + bulletRect.width; x = x + 2) {

        Point point;
        point.setX(x);
        point.setY(this->sceneryTop(x - this->gameScreenVars.distance));


        // Collide with top ?

        if (this->collide(point, bulletRect)) {

            this->explode(bullet.getX() + (Constants::Enemy_Bullet_Width / 2), bullet.getY() + (Constants::Enemy_Bullet_Height / 2), ExplosionSize::Small, this->gameScreenVars.getColor());
            bullet.setActive(false);
            return;

        }


        // Collide with bottom ?

        point.setY(this->sceneryBottom(x - this->gameScreenVars.distance));

        if (this->collide(point, bulletRect)) {

            this->explode(bullet.getX() + (Constants::Enemy_Bullet_Width / 2), bullet.getY() + (Constants::Enemy_Bullet_Height / 2), ExplosionSize::Small, this->gameScreenVars.getColor());
            bullet.setActive(false);
            return;

        }

    }

}


void Game::checkPlayerCollision() {

    if (player.getActive()) {

        Rect playerRect = { this->player.getX() + 1, this->player.getY() + 1, Constants::Player_Width, Constants::Player_Height };

        for (uint16_t x = this->player.getX() - this->gameScreenVars.distance + 1; x < this->player.getX() - this->gameScreenVars.distance + Constants::Player_Width; x = x + 2) {

            Point point;
            point.setX(x + this->gameScreenVars.distance);
            point.setY(this->gameScreenVars.scenery.top[x]);


            // Top scenery ..

            if (this->collide(point, playerRect)) {

                if (this->gameScreenVars.stageTransition == 0) {

                    this->explode(this->player.getX() + (Constants::Player_Width / 2), this->player.getY() + (Constants::Player_Height / 2), ExplosionSize::Huge, this->gameScreenVars.getColor());
                    this->player.setActive(false);
                    this->player.setCountdown(1);
                    this->player.decLives();

                    #ifdef SOUNDS
                        playSoundEffect(SoundEffect::Explosion_00);
                    #endif

                    break;

                }
                else {

                    this->player.incY(2);

                    if (this->player.getY() - this->gameScreenVars.viewY > 176 - 90) {
                        this->gameScreenVars.viewY = this->gameScreenVars.viewY + 1;
                    }

                    break;

                }

            }


            // Bottom scenery ..

            point.setY(this->gameScreenVars.scenery.top[x] + this->gameScreenVars.scenery.bot[x]);

            if (this->collide(point, playerRect)) {

                if (this->gameScreenVars.stageTransition == 0) {

                    this->explode(this->player.getX() + (Constants::Player_Width / 2), this->player.getY() + (Constants::Player_Height / 2), ExplosionSize::Huge, this->gameScreenVars.getColor());
                    this->player.setActive(false);
                    this->player.setCountdown(1);
                    this->player.decLives();

                    #ifdef SOUNDS
                        playSoundEffect(SoundEffect::Explosion_00);
                    #endif

                    break;

                }
                else {

                    this->player.decY(2);

                    if (this->player.getY() - this->gameScreenVars.viewY < 70) {
                        this->gameScreenVars.viewY = this->gameScreenVars.viewY - 1;
                    }

                    break;

                }

            }

        }



        // Has the player collided with an enemy?

        if (this->gameScreenVars.stageTransition == 0) {

            for (Enemy &enemy : this->enemies.enemies) {

                if (enemy.getActive()) {

                    Rect enemyRect = enemy.getRect();

                    if (collide(enemyRect, playerRect)) {

                        enemy.setActive(false);

                        switch (enemy.getEnemyType()) {

                            case EnemyType::FuelCan:
                                this->explode(enemy.getX() + (Constants::FuelCan_Width / 2), enemy.getY() + (Constants::FuelCan_Height / 2), ExplosionSize::Small, this->gameScreenVars.getColor());
                                this->player.incFuel(rnd(0, 50) + 30);
                                
                                #ifdef SOUNDS
                                    playSoundEffect(SoundEffect::FuelUp);
                                #endif

                                break;

                            default:
                                this->explode(this->player.getX() + (Constants::Player_Width / 2), this->player.getY() + (Constants::Player_Height / 2), ExplosionSize::Huge, this->gameScreenVars.getColor());
                                this->player.setActive(false);
                                this->player.setCountdown(1);
                                this->player.decLives();

                                #ifdef SOUNDS
                                    playSoundEffect(SoundEffect::Explosion_00);
                                #endif

                                break;

                        }

                        break;

                    }

                }

            }


            // Has the player collided with an enemy bullet?

            for (Bullet &enemyBullet : this->bullets.enemyBullets) {

                if (enemyBullet.getActive()) {

                    Rect enemyBulletRect = enemyBullet.getRect();

                    if (collide(enemyBulletRect, playerRect)) {

                        this->explode(this->player.getX() + (Constants::Player_Width / 2), this->player.getY() + (Constants::Player_Height / 2), ExplosionSize::Huge, this->gameScreenVars.getColor());
                        this->player.setActive(false);
                        this->player.decLives();
                        this->player.setCountdown(1);
                        enemyBullet.setActive(false);

                        #ifdef SOUNDS
                            playSoundEffect(SoundEffect::Explosion_00);
                        #endif

                        break;

                    }

                }

            }

        }

    }

}