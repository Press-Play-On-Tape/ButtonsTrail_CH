#include "CHGamePlatform.h"

namespace CHGamePlatform {

    // -------------------------------------------------------------------------
    //  Buttons: a count of the frames each has been held, as the original's library kept
    //  (0 = up, 1 = went down this poll, 0xFFFF = came up this poll).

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

    uint8_t Display::color = 7;
    int16_t Display::cursorX = 0;
    int16_t Display::cursorY = 0;

    static int16_t scaled(int16_t v, int16_t n, int16_t d) {

        int32_t p = (int32_t)v * n;
        return (int16_t)(p >= 0 ? p / d : -((-p + d - 1) / d));      // rounds down

    }

    int16_t Display::tx(int16_t x) { return scaled(x, 4, 7) + 1; }
    int16_t Display::ty(int16_t y) { return scaled(y, 5, 7) + 1; }

    void Display::drawBitmap(int16_t x, int16_t y, const uint8_t *image) {

        gfx_sprite4(image, tx(x), ty(y));

    }

    void Display::drawDigits(int16_t x, int16_t y, uint16_t value, uint8_t digits, const uint8_t * const *images, int8_t dy) {

        drawScreenDigits(tx(x), ty(y) + dy, value, digits, images);

    }

    void Display::drawScreenDigits(int16_t sx, int16_t sy, uint16_t value, uint8_t digits, const uint8_t * const *images) {

        for (uint8_t i = 0; i < digits; i++) {
            gfx_sprite4(images[value % 10], sx, sy);
            value /= 10;
            sx -= 4;
        }

    }

    void Display::print(const char *s) {

        char ch[2] = { 0, 0 };

        for (; *s; s++) {

            ch[0] = *s;

            switch (*s) {

                case 'i':                                   // drawn in the middle of its 3 columns
                    text35(cursorX - 1, cursorY, ch, color);
                    cursorX += 2;
                    break;

                case 'l':                                   // drawn in the left two
                case ',':
                    text35(cursorX, cursorY, ch, color);
                    cursorX += 3;
                    break;

                case ' ':
                    cursorX += 3;
                    break;

                default:
                    cursorX += text35(cursorX, cursorY, ch, color);
                    break;

            }

        }

    }

    void Display::drawRectangle(int16_t x, int16_t y, int16_t w, int16_t h) {

        const int16_t x0 = tx(x), y0 = ty(y);
        const int16_t w0 = tx(x + w) - x0, h0 = ty(y + h) - y0;
        gfx_rect(x0, y0, w0 < 1 ? 1 : w0, h0 < 1 ? 1 : h0, color);

    }

    void Display::fillRectangle(int16_t x, int16_t y, int16_t w, int16_t h) {

        const int16_t x0 = tx(x), y0 = ty(y);
        gfx_fillRect(x0, y0, tx(x + w) - x0, ty(y + h) - y0, color);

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
