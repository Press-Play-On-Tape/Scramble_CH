#include "Scramble.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  A random number from min to max, in 256ths (the Pokitto's getRandomFloat()).
//
int16_t Game::getRandomQ8(int8_t min, int8_t max) {

    return (min * Part::One) + rnd(0, (max - min) * Part::One + 1);

}

void Game::explode(int32_t x, int32_t y, ExplosionSize explosionSize, ExplosionColor explosionColor) {

    const uint8_t sizeMax[] = { 3, 6, 12, 16 };
    const uint8_t deltaMax[] = { 4, 8, 8, 10 };
    const uint8_t ageMax[] = { 10, 12, 12, 14 };
    const uint8_t ageStart[] = { 2, 3, 4, 5 };
    const uint8_t particlesToLaunch[] = { 20, 30, 45, 75 };
    const uint8_t shockwaveRadius[] = { 0, 40, 45, 55 };

    const uint8_t size = static_cast<uint8_t>(explosionSize);

    for (uint8_t i = 0; i < particlesToLaunch[size]; i++) {

        uint8_t particleIdx = this->particles.getInactiveParticle();

        if (particleIdx != Constants::Particle_None) {

            Part &particle = this->particles.particles[particleIdx];

            particle.setX(x * Part::One);
            particle.setY(y * Part::One);
            particle.setDeltaX(this->getRandomQ8(-deltaMax[size], deltaMax[size]));
            particle.setDeltaY(this->getRandomQ8(-deltaMax[size], deltaMax[size]));
            particle.setAge(rnd(0, ageStart[size]));
            particle.setMaxAge(ageMax[size] + rnd(0, ageMax[size]));
            particle.setColor(explosionColor);
            particle.setActive(true);

            if (i > particlesToLaunch[size] / 2) {

                particle.setSize(Part::One);

            }
            else {

                particle.setSize(this->getRandomQ8(1, sizeMax[size]));

            }

        }

    }

    if (shockwaveRadius[size] > 0) {

        createShockwave(x, y, shockwaveRadius[size]);

    }

}


void Game::createShockwave(int32_t x, int32_t y, uint8_t maxRadius) {

    uint8_t shockwaveIdx = this->shockwaves.getInactiveShwave();

    if (shockwaveIdx != Constants::Shockwave_None) {

        Shockwave &shockwave = this->shockwaves.shockwaves[shockwaveIdx];

        shockwave.setX(x);
        shockwave.setY(y);
        shockwave.setRadius(3);
        shockwave.setMaxRadius(maxRadius);
        shockwave.setSpeed(3);
        shockwave.setActive(true);

    }

}


void Game::renderShockwave(uint32_t distTravelled, int16_t viewY) {

    for (Shockwave &shockwave : this->shockwaves.shockwaves) {

        if (shockwave.getActive()) {

            uint8_t color = 7 - ((shockwave.getRadius() + 1) / (shockwave.getMaxRadius() / 3));
            if (color == 4) color = 5;

            PD::setColor(color);
            PD::drawCircle(shockwave.getX() - (int32_t)distTravelled, shockwave.getY() - viewY, shockwave.getRadius());

            shockwave.setRadius(shockwave.getRadius() + shockwave.getSpeed());

            if (shockwave.getRadius() > shockwave.getMaxRadius()) {

                shockwave.setActive(false);

            }

        }

    }

}

void Game::renderParticles(uint32_t distTravelled, int16_t viewY) {

    for (Part &particle : this->particles.particles) {

        if (particle.getActive()) {

            uint8_t color = 7;

            switch (particle.getColor()) {

                case ExplosionColor::Blue:
                    color = this->getBlueShade(particle.getAge());
                    break;

                case ExplosionColor::Red:
                    color = this->getRedShade(particle.getAge());
                    break;

            }

            const int32_t x = (particle.getX() >> 8) - (int32_t)distTravelled;
            const int32_t y = (particle.getY() >> 8) - viewY;

            PD::setColor(color);

            if (particle.getSize() < 2 * Part::One) {

                PD::drawPixel(x, y);

            }
            else {

                PD::fillCircle(x, y, particle.getSize() >> 8);

            }


            // Move, and slow to 0.65 of the speed ..

            particle.setX(particle.getX() + particle.getDeltaX());
            particle.setY(particle.getY() + particle.getDeltaY());

            particle.setDeltaX((particle.getDeltaX() * 166) / 256);
            particle.setDeltaY((particle.getDeltaY() * 166) / 256);
            particle.incAge();

            if (particle.getAge() > particle.getMaxAge()) {

                particle.setSize(particle.getSize() - (Part::One / 2));

            }

            if (particle.getSize() < 0) {

                particle.setActive(false);

            }

        }

    }

}

uint8_t Game::getRedShade(uint8_t page) {

    switch (page) {

        case 6 ... 7:
            return 10;

        case 8 ... 10:
            return 9;

        case 11 ... 12:
            return 8;

        case 13 ... 15:
            return 2;

        case 16 ... 255:
            return 5;

        default:
            return 7;
    }

}

uint8_t Game::getBlueShade(uint8_t page) {

    switch (page) {

        case 6 ... 7:
            return 6;

        case 8 ... 10:
            return 12;

        case 11 ... 12:
            return 13;

        case 13 ... 15:
            return 1;

        case 16 ... 255:
            return 1;

        default:
            return 7;

    }

}
