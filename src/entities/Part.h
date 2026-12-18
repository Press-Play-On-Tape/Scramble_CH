#pragma once

#include "Point.h"
#include "../utils/Enums.h"

// An explosion's particle. The Pokitto kept these in floats; CHGame has no
// floating point hardware, so they are fixed point here: the place, speed and
// size in 256ths of a Pokitto pixel (Q8).

struct Part {

    private:

        int32_t x = 0;
        int32_t y = 0;
        int16_t deltaX = 0;
        int16_t deltaY = 0;
        int16_t size = 0;

        uint8_t age = 0;
        uint8_t maxAge = 0;

        bool active = false;
        ExplosionColor color = ExplosionColor::Blue;


    public:

        static constexpr int16_t One = 256;

        int32_t getX()                          { return this->x; }
        int32_t getY()                          { return this->y; }
        int16_t getDeltaX()                     { return this->deltaX; }
        int16_t getDeltaY()                     { return this->deltaY; }
        int16_t getSize()                       { return this->size; }
        uint8_t getAge()                        { return this->age; }
        uint8_t getMaxAge()                     { return this->maxAge; }
        bool getActive()                        { return this->active; }
        ExplosionColor getColor()               { return this->color; }

        void setX(int32_t val)                  { this->x = val; }
        void setY(int32_t val)                  { this->y = val; }
        void setDeltaX(int16_t val)             { this->deltaX = val; }
        void setDeltaY(int16_t val)             { this->deltaY = val; }
        void setSize(int16_t val)               { this->size = val; }
        void setAge(uint8_t val)                { this->age = val; }
        void setMaxAge(uint8_t val)             { this->maxAge = val; }
        void setActive(bool val)                { this->active = val; }
        void setColor(ExplosionColor val)       { this->color = val; }


        void incAge() {

            this->age++;

        }

        void reset() {

            this->x = 0;
            this->y = 0;
            this->deltaX = 0;
            this->deltaY = 0;
            this->size = 0;
            this->age = 0;
            this->maxAge = 0;
            this->active = false;

        }
};
