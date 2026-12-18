#include "ButtonsTrail.h"
#include "utils/Utils.h"



// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::congratulations_Init() {

    this->gameState = GameState::Congratulations;
    this->characterVariables.armCount = 0;
    this->playSoundEffect(SoundEffect::Tone_09);

}


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::congratulations() { 

    PD::setColor(2);

    updateAndRenderParticles();

    switch (this->characterVariables.armCount) {

        case 0 ... 29:
            if (PC::frameCount % 3 == 0) {
                this->characterVariables.armCount++;
            }
            this->renderLargeCharacter();
            break;

        case 30 ... 39:                                 // the spell: lightning strikes him
            if (PC::frameCount % 2 == 0) {
                this->characterVariables.armCount++;
            }
            this->renderLightning(this->characterVariables.armCount - 30);
            break;

        case 40:                                        // .. a last white flash
            if (PC::frameCount % 2 == 0) {
                this->characterVariables.armCount++;
            }
            PD::fillScreen(7);
            break;

        case 41 ... 44:
            this->characterVariables.armCount++;
            break;

        case 45 ... 137:
            this->characterVariables.armCount++;
            this->renderStory();
            for (uint8_t i = 0; i < 220; i = i + 20) {
                PD::drawBitmap(i, this->characterVariables.armCount - 45, Images::GameOverText_Mask);
            }
            break;

        case 138 ... 171:
            this->characterVariables.armCount++;
            this->renderStory();
            for (uint8_t i = 0; i < 220; i = i + 20) {
                PD::drawBitmap(i, this->characterVariables.armCount - 45, Images::GameOverText_Mask);
            }

            this->renderFire(142 + (171 - characterVariables.armCount));

            break;

        case 172 ... 221:
            this->characterVariables.armCount++;
            this->renderStory();
            for (uint8_t i = 0; i < 220; i = i + 20) {
                PD::drawBitmap(i, this->characterVariables.armCount - 45, Images::GameOverText_Mask);
            }

            this->renderFire(142);

            break;

        case 222:
            this->renderStory();
            if (PC::frameCount % 32 == 0) {
                launchParticles(rnd(32, 188), rnd(16, 120), PC::frameCount % 64 == 0);
            }


            this->renderFire(142);

            break;

    }



    // Handle player input ..

    if (PC::buttons.pressed(BTN_A)) {

        this->gameState = GameState::Title_Init; 

    }

}


// The story, set again in the 3x5 font (scripts/convert_pokitto_art.py): drawn
// in the screen's pixels, centred where the original had it.
void Game::renderStory() {

    PD::drawImage((128 - gfx_sprite4W(Images::GameOverText)) / 2, PD::ty(36), Images::GameOverText);

}

// ----------------------------------------------------------------------------
//  Lightning, step 0 - 9 (2 frames each): strikes on the even steps, dark on
//  the odd, so it flickers. Each strike is one or two jagged bolts from the
//  top of the screen onto his head (a white core in a blue glow, with thin
//  lavender forks) over a navy sky, the last one lavender. The bolts' shapes
//  come from the step, so they hold still for its two frames.
//
void Game::renderLightning(uint8_t step) {

    const bool strike = (step % 2 == 0);

    if (strike) PD::fillScreen(step == 8 ? 13 : 1);

    this->renderLargeCharacter();

    if (!strike) return;

    uint32_t seed = 0x9E3779B9u * (step + 1);

    auto next = [&seed](int16_t range) -> int16_t {           // xorshift: -range .. range
        seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
        return (int16_t)(seed % (uint32_t)(range * 2 + 1)) - range;
    };

    const int16_t targetX = 64, targetY = 46;                  // the top of his head, between the horns
    const uint8_t bolts = (step == 2 || step == 8) ? 2 : 1;

    for (uint8_t b = 0; b < bolts; b++) {

        int16_t x = targetX + next(40);
        int16_t y = -2;

        while (y < targetY) {

            // Down 5 - 9 px, wandering, drawn toward the head as it nears it.

            const int16_t dy = 7 + next(2);
            const int16_t ny = y + dy > targetY ? targetY : y + dy;
            const int16_t left = targetY - y;
            int16_t nx = x + next(5) + ((targetX - x) * 7) / (left > 7 ? left : 7);
            if (ny == targetY) nx = targetX;

            gfx_line(x - 1, y, nx - 1, ny, 12);                // the glow
            gfx_line(x + 1, y, nx + 1, ny, 12);
            gfx_line(x, y, nx, ny, 7);                         // the core

            // Sometimes a fork: a few short steps down and away.

            if (next(3) == 3 && ny < targetY - 8) {

                int16_t fx = nx, fy = ny;
                const int16_t dir = (next(1) >= 0 ? 1 : -1);

                for (uint8_t f = 0; f < 3; f++) {
                    const int16_t gx = fx + dir * (3 + next(2)) , gy = fy + 4 + next(1);
                    gfx_line(fx, fy, gx, gy, 13);
                    fx = gx; fy = gy;
                }

            }

            x = nx; y = ny;

        }

    }

}

void Game::renderLargeCharacter() {

    //                   0   1   2   3   4   5   6   7   8   9   0   1   2   3   4   5   6   7   8   9   0   1   2   3   4   5   6   7   8   9   0
    const int8_t x[] = { 0,  0,  0,  0,  0,  1,  2,  3,  4,  5,  6,  7,  7,  6,  5,  4,  3,  2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, };
    const int8_t y[] = { 0,  0,  0,  0,  0, -2, -4, -5, -5, -4, -2,  2,  4,  6,  7,  7,  6,  4,  2, -4, -8,-12,-16,-20,-24,-28,-20,-14, -8, -3,  1, };

    PD::drawBitmap(83, 60, Images::Body);
    PD::drawBitmap(79 - x[this->characterVariables.armCount], 120 + y[this->characterVariables.armCount], Images::Arm_Left);
    PD::drawBitmap(118 + x[this->characterVariables.armCount], 120 + y[this->characterVariables.armCount], Images::Arm_Right);
    
    if (PC::frameCount % 128 < 2) {

        PD::drawImage(PD::tx(83) + 9, PD::ty(60) + 28, Images::EyesClosed);    // over the body's eyes (art/Body.png 9, 28)

    }

}