#include "CHGamePlatform.h"

namespace CHGamePlatform {

    // -------------------------------------------------------------------------
    //  Buttons

    Buttons Core::buttons;
    uint32_t &Core::frameCount = chgame.frameCount;

    void Buttons::pollButtons() {

        const uint8_t now = chgame.buttons();
        static const uint8_t masks[NUM_BTN] = {
            LEFT_BUTTON, UP_BUTTON, RIGHT_BUTTON, DOWN_BUTTON, A_BUTTON, B_BUTTON, START_BUTTON | SELECT_BUTTON
        };

        for (uint8_t i = 0; i < NUM_BTN; i++) {

            if (now & masks[i]) {
                if (states[i] == 0xFFFF) states[i] = 0;
                if (states[i] < 0xFFFE) states[i]++;
            }
            else {
                states[i] = (states[i] != 0 && states[i] != 0xFFFF) ? 0xFFFF : 0;
            }

        }

    }


    // -------------------------------------------------------------------------
    //  Display

    int16_t Display::oy = 0;
    uint8_t Display::color = 7;

    void Display::drawCircle(int32_t x, int32_t y, int16_t r) {

        gfx_circle(sx(x), sy(y), len(r), color);

    }

    void Display::fillCircle(int32_t x, int32_t y, int16_t r) {

        const int16_t r0 = len(r);

        if (r0 < 1) {
            gfx_pixel(sx(x), sy(y), color);
        }
        else {
            gfx_fillCircle(sx(x), sy(y), r0, color);
        }

    }

    void Display::printShadow(int16_t x, int16_t y, const char *s, uint8_t c, uint8_t shadow) {

        text35(x, y + 1, s, map(shadow));
        text35(x, y, s, map(c));

    }

    void Display::printDigits(int16_t x, int16_t y, uint32_t value, uint8_t digits, uint8_t c) {

        char buffer[11];
        if (digits > 10) digits = 10;
        buffer[digits] = 0;

        for (int8_t i = digits - 1; i >= 0; i--) {
            buffer[i] = '0' + (value % 10);
            value /= 10;
        }

        text35(x, y, buffer, map(c));

    }

}


// -----------------------------------------------------------------------------
//  Random numbers

static uint32_t rndState = 0x9E3779B9;

void rndSeed(uint32_t seed) {

    rndState = seed != 0 ? seed : 0x9E3779B9;

}

int32_t rnd(int32_t lo, int32_t hi) {

    if (lo >= hi) return lo;

    uint32_t x = rndState;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rndState = x;

    return lo + (int32_t)(x % (uint32_t)(hi - lo));

}
