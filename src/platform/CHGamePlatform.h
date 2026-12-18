#pragma once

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

    class Buttons {

        public:

            void pollButtons();

            bool pressed(uint8_t b) const                   { return states[b] == 1; }
            bool released(uint8_t b) const                  { return states[b] == 0xFFFF; }
            bool held(uint8_t b, uint8_t frames) const      { return states[b] == (uint16_t)(frames + 1); }
            bool repeat(uint8_t b, uint8_t period) const {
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

            // The original's pixels to the screen's.
            static int16_t tx(int16_t x);
            static int16_t ty(int16_t y);

            static void clear()                             { gfx_clear(0); }
            static void fillScreen(uint8_t c)               { gfx_clear(map(c)); }

            // A sprite (src/images/Sprites.h) at a place in the original's pixels ..
            static void drawBitmap(int16_t x, int16_t y, const uint8_t *image) __attribute__((noinline));

            // .. or in the screen's.
            static void drawImage(int16_t x, int16_t y, const uint8_t *image) { gfx_sprite4(image, x, y); }

            // A number in digit sprites, 4 px apart, the units' digit at the
            // original's (x, y) (moved dy screen pixels down) and the others to
            // its left, leading zeros and all.
            static void drawDigits(int16_t x, int16_t y, uint16_t value, uint8_t digits, const uint8_t * const *images, int8_t dy = 0);
            static void drawScreenDigits(int16_t x, int16_t y, uint16_t value, uint8_t digits, const uint8_t * const *images);   // .. or the screen's

            static void setColor(uint8_t c)                 { color = map(c); }
            static void setColor(uint8_t c, uint8_t)        { color = map(c); }

            static void drawPixel(int16_t x, int16_t y)             { gfx_pixel(tx(x), ty(y), color); }
            static void drawPixel(int16_t x, int16_t y, uint8_t c)  { gfx_pixel(tx(x), ty(y), map(c)); }
            static void drawRectangle(int16_t x, int16_t y, int16_t w, int16_t h);
            static void fillRectangle(int16_t x, int16_t y, int16_t w, int16_t h);

            // The text cursor, in the original's pixels (scaled) or the screen's.
            static void setCursor(int16_t x, int16_t y)     { cursorX = tx(x); cursorY = ty(y); }
            static void setScreenCursor(int16_t x, int16_t y) { cursorX = x; cursorY = y; }
            // Text, in the 3x5 font, at the cursor, moving it on: 4 px a
            // character, but 'i' takes 2 and 'l', ',' and a space take 3.
            static void print(const char *s);

            // An original colour to CHGame's: 14 and 15 change places (14 is
            // clear in the original art, 15 in span4).
            static uint8_t map(uint8_t c)                   { return c == 14 ? 15 : (c == 15 ? 14 : c); }

        private:

            static uint8_t color;
            static int16_t cursorX, cursorY;

    };

}

// The game's random numbers, as Arduino's random() gave them (an xorshift
// here: newlib's rand() costs flash).
void rndSeed(uint32_t seed);
int32_t rnd(int32_t lo, int32_t hi);        // lo .. hi - 1

using PC = CHGamePlatform::Core;
using PD = CHGamePlatform::Display;
using PB = CHGamePlatform::Buttons;
