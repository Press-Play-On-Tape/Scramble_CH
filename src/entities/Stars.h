
#pragma once

#include "Star.h"
#include "../platform/CHGamePlatform.h"

class Stars {

    public:

        Star stars[Constants::Star_Count];

    public:
        
        void reset() {

            for (Star &star : this->stars) {

                star.setX(rnd(0, 220));
                star.setY(rnd(0, 176));

            }

        }

        void moveX(uint16_t yOffset) {

            for (Star &star : this->stars) {

                star.setX(star.getX() - 2);

                if (star.getX() > 250) {

                    star.setX(220);
                    star.setY(yOffset + rnd(Layout::View_Top, Layout::View_Bottom));     // the Pokitto: 0 .. 176, its view

                }

            }

        }

        void moveY() {

            for (Star &star : this->stars) {

                star.setY(star.getY() + 2);

                if (star.getY() > 178) {

                    star.setY(0);
                    star.setX(rnd(0, 220));

                }

            }

        }

};
