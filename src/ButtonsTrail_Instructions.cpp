#include "ButtonsTrail.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::instructions_Init() {
    
    this->gameState = GameState::Instructions;
    this->characterVariables.armCount = 0;
    this->characterVariables.armDirection = Direction::Down;
    
}   


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::instructions() {


    // Draw upper border ..

    // (In the screen's pixels: dividers are 16 wide, 15 high.)

    for (int16_t x = 0; x < 128; x = x + 16) {
        PD::drawImage(x, 21, Images::Divider);
    }


    // Draw character ..

    if (PC::frameCount % 16 == 0) {

        switch (this->characterVariables.armDirection) {

            // The arms bob between 0 and 2 px down. (The original only turned
            // them at exactly 0 or 2: arriving here going up from 0 took the
            // count below 0, round to 65535, and the arms rose off the screen.)

            case Direction::Down:
                if (this->characterVariables.armCount < 2) this->characterVariables.armCount++;
                if (this->characterVariables.armCount >= 2) this->characterVariables.armDirection = Direction::Up;
                break;

            default:
                if (this->characterVariables.armCount > 0) this->characterVariables.armCount--;
                if (this->characterVariables.armCount == 0) this->characterVariables.armDirection = Direction::Down;
                break;
                
        } 
    }


    // Draw lower border ..

    for (int16_t x = 0; x < 128; x = x + 16) {
        PD::drawImage(x, 128 - 15, Images::Divider);        // on the bottom edge
    }


    // Handle player actions ..

    if (PC::buttons.pressed(BTN_LEFT) && this->gameStats.instruction > 0) { 

        this->gameStats.instruction--;

    }         

    if (PC::buttons.pressed(BTN_RIGHT) || PC::buttons.pressed(BTN_A)) {

        if (this->gameStats.instruction < 3) { 

            this->gameStats.instruction++;

        }
        else {

            this->gameState = GameState::Game_Init;

        }

    }         


    // Render page ..

    PD::drawImage((128 - gfx_sprite4W(Images::Instructions)) / 2, 1, Images::Instructions);
    PD::setColor(6);

    switch (this->gameStats.instruction) {

        case 0:

            PD::drawBitmap(157, 32, Images::Body);
            PD::drawBitmap(153, 92 + this->characterVariables.armCount, Images::Arm_Left);
            PD::drawBitmap(192, 92 + this->characterVariables.armCount, Images::Arm_Right);
            
            if (PC::frameCount % 128 < 2) {

                PD::drawImage(PD::tx(157) + 9, PD::ty(32) + 28, Images::EyesClosed);    // over the body's eyes (art/Body.png 9, 28)

            }

            PD::drawBitmap(214, 18, Images::Arrow_Right);

            // (Lines of 21 characters at most: the character is beside them.
            // On every page lines are 8 px apart, with 4 px more between
            // paragraphs.)

            PD::setScreenCursor(4, 41);
            PD::print("Move between the");

            PD::setScreenCursor(4, 49);
            PD::print("tiles to turn on all");

            PD::setScreenCursor(4, 57);
            PD::print("the switches and");

            PD::setScreenCursor(4, 65);
            PD::print("collect any gems.");

            PD::setScreenCursor(4, 77);
            PD::print("Be careful, as some");

            PD::setScreenCursor(4, 85);
            PD::print("tiles collapse when");

            PD::setScreenCursor(4, 93);
            PD::print("crossed, so you can't");

            PD::setScreenCursor(4, 101);
            PD::print("back-track!");

            break;

        // Pages 1 - 3 show the play pieces at their size on the board, so
        // they are laid out in the screen's pixels: rows 15 apart (19 with
        // the switches), with the text 20 px in.

        case 1:
            PD::drawBitmap(205, 18, Images::Arrow_Left);
            PD::drawBitmap(214, 18, Images::Arrow_Right);
            renderHeading("Floor Tiles");

            PD::drawImage(4, 48, Images::Tiles[1]);
            PD::setScreenCursor(20, 53);
            PD::print("Normal: falls once crossed.");

            PD::drawImage(4, 63, Images::Tiles[4]);
            PD::setScreenCursor(20, 68);
            PD::print("Double: crossed twice.");

            PD::drawImage(4, 78, Images::Tiles[2]);
            PD::setScreenCursor(20, 83);
            PD::print("Solid: never falls away.");

            PD::drawImage(4, 93, Images::Tiles[3]);
            PD::setScreenCursor(20, 98);
            PD::print("Linked: all fall together.");
            break;

        case 2:
            {
                PD::drawBitmap(205, 18, Images::Arrow_Left);
                PD::drawBitmap(214, 18, Images::Arrow_Right);
                renderHeading("Switches and Gems");

                PD::drawImage(4, 48, Images::Tiles[static_cast<uint8_t>(Tiles::Button1)]);
                PD::setScreenCursor(20, 53);
                PD::print("Off: the switch is OFF.");

                uint8_t idx = (PC::frameCount % 72);
                idx = (idx >= 24 ? 0 : idx / 8);

                PD::drawImage(4, 67, Images::Tile_06[idx]);
                PD::setScreenCursor(20, 72);
                PD::print("On: the switch is ON.");

                PD::drawImage(4, 88, Images::Tiles[2]);
                PD::drawImage(4, 84, Images::Gems[(PC::frameCount % 64) / 16]);
                PD::setScreenCursor(20, 91);
                PD::print("Gems: gather all of them!");

            }

            break;

        case 3:
            {
                PD::drawBitmap(205, 18, Images::Arrow_Left);
                PD::drawBitmap(214, 18, Images::Arrow_Right);
                renderHeading("Shadows");

                uint8_t frame = (PC::frameCount % 32) / 16;

                PD::drawImage(4, 52, Images::Other[frame]);
                PD::setScreenCursor(20, 53);
                PD::print("Red: moves in step with");
                PD::setScreenCursor(20, 61);
                PD::print("you. Watch they don't step");
                PD::setScreenCursor(20, 69);
                PD::print("on tiles you need later.");

                frame = (frame == 0 ? 1 : 0) + 6;

                PD::drawImage(4, 80, Images::Other[frame]);
                PD::setScreenCursor(20, 81);
                PD::print("Green: comes for you, to");
                PD::setScreenCursor(20, 89);
                PD::print("block your path to glory!");

            }
            break;

}

}


// A page's heading: red over its burgundy shade, as the original drew it.
void Game::renderHeading(const char *text) {

    PD::setColor(2);
    PD::setCursor(6, 58);
    PD::print(text);
    PD::setColor(8);
    PD::setCursor(6, 57);
    PD::print(text);
    PD::setColor(6);

}
