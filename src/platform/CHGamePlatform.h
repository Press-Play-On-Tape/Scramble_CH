#pragma once

// -----------------------------------------------------------------------------
//  The parts of the Pokitto library Scrambler used, rebuilt on CHGame's.
//
//  The game keeps the Pokitto's 220 x 176 coordinates for everything it moves
//  and collides, so it plays as it did. Display draws them through one scale,
//  S = 149 / 256 (about 0.58), the same across and down: the Pokitto's 220
//  columns fill CHGame's 128, nothing is squashed, and the art in art/ is drawn
//  at that scale (scripts/convert_pokitto_art.py). Down, the scale leaves the
//  128 rows room for more: in play the view shows about 190 of the world's
//  rows where the Pokitto showed 148 (see Layout in src/utils/Enums.h).
//
//  A Pokitto row y is drawn at screen row y * S + Display::oy; each screen
//  sets oy to place itself (Layout::*_OY).
// -----------------------------------------------------------------------------

#include <Arduino.h>
#include <CHGame.h>

#define BTN_LEFT    0
#define BTN_UP      1
#define BTN_RIGHT   2
#define BTN_DOWN    3
#define BTN_A       4
#define BTN_B       5
#define BTN_C       6
#define NUM_BTN     7

namespace CHGamePlatform {

    // The Pokitto's buttons: a count of the frames each has been held
    // (0 = up, 1 = went down this poll, 0xFFFF = came up this poll).
    class Buttons {

        public:

            void pollButtons();

            bool pressed(uint8_t b) const                   { return states[b] == 1; }
            bool released(uint8_t b) const                  { return states[b] == 0xFFFF; }
            bool held(uint8_t b, uint8_t frames) const      { return states[b] == (uint16_t)(frames + 1); }
            bool repeat(uint8_t b, uint16_t period) const {
                if (states[b] == 0xFFFF || states[b] == 0) return false;
                return period <= 1 ? true : (states[b] % period) == 1;
            }

        private:

            uint16_t states[NUM_BTN] = {};

    };

    struct Core {

        static Buttons buttons;
        static uint32_t &frameCount;

    };

    class Display {

        public:

            // The scale, as a fraction of 256.
            static constexpr int32_t S = 149;

            // Where Pokitto row 0 is drawn on the screen.
            static int16_t oy;

            // Pokitto pixels to the screen's: a place, and a length.
            static int16_t sx(int32_t x)                    { return (int16_t)((x * S) >> 8); }
            static int16_t sy(int32_t y)                    { return (int16_t)(((y * S) >> 8) + oy); }
            static int16_t len(int32_t n)                   { return (int16_t)((n * S + 128) >> 8); }

            static void clear()                             { gfx_clear(0); }

            // A sprite (src/images/Sprites.h) at a Pokitto place ..
            static void drawBitmap(int32_t x, int32_t y, const uint8_t *image) { gfx_sprite4(image, sx(x), sy(y)); }

            // .. or at a place on the screen.
            static void drawImage(int16_t x, int16_t y, const uint8_t *image) { gfx_sprite4(image, x, y); }

            static void setColor(uint8_t c)                 { color = map(c); }

            // At Pokitto places, in the colour set.
            static void drawPixel(int32_t x, int32_t y)     { gfx_pixel(sx(x), sy(y), color); }
            static void drawCircle(int32_t x, int32_t y, int16_t r);
            static void fillCircle(int32_t x, int32_t y, int16_t r);

            // On the screen, in the colour set.
            static void fillRect(int16_t x, int16_t y, int16_t w, int16_t h) { gfx_fillRect(x, y, w, h, color); }

            // Text in the 3 x 5 font, on the screen; with a shadow one pixel below.
            static int16_t print(int16_t x, int16_t y, const char *s, uint8_t c) { return text35(x, y, s, map(c)); }
            static void printShadow(int16_t x, int16_t y, const char *s, uint8_t c, uint8_t shadow);
            static int16_t width(const char *s)             { return text35Width(s); }

            // A number in the 3 x 5 font, leading zeros and all.
            static void printDigits(int16_t x, int16_t y, uint32_t value, uint8_t digits, uint8_t c);

            // A Pokitto colour to CHGame's: 14 and 15 change places (14 is
            // clear in the Pokitto's art, 15 in span4).
            static uint8_t map(uint8_t c)                   { return c == 14 ? 15 : (c == 15 ? 14 : c); }

        private:

            static uint8_t color;

    };

}

// The game's random numbers, as the Pokitto's random() gave them (an
// xorshift here: newlib's rand() costs flash).
void rndSeed(uint32_t seed);
int32_t rnd(int32_t lo, int32_t hi);        // lo .. hi - 1

using PC = CHGamePlatform::Core;
using PD = CHGamePlatform::Display;
using PB = CHGamePlatform::Buttons;
