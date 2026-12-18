#include "ButtonsTrail.h"
#include "utils/Utils.h"


#define LEVELS_TO_SHOW 6


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::levelSelect_Init() {

    this->gameState = GameState::LevelSelect;

    this->levelSelectVars.cursor = this->cookie->levelCurrent;
    this->gameStats.maxLevel = this->cookie->levelMax;
    this->characterVariables.armCount = 0;
    this->characterVariables.armDirection = Direction::Down;

    if (this->gameStats.maxLevel <= LEVELS_TO_SHOW / 2)                                 { levelSelectVars.topRow = 0; }
    else if (levelSelectVars.cursor <= LEVELS_TO_SHOW / 2)                              { levelSelectVars.topRow = 0; }
    else if (levelSelectVars.cursor > Puzzles::Count - 1 - (LEVELS_TO_SHOW / 2))        { levelSelectVars.topRow = Puzzles::Count - 1 -LEVELS_TO_SHOW; }
    else                                                                                { levelSelectVars.topRow = levelSelectVars.cursor - 3; }
}


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::levelSelect() { 

    PD::drawBitmap(38, 7, Images::LevelSelect);
    PD::setColor(2);


    // Draw upper border ..

    for (uint8_t x = 0; x < 220; x = x + 28) {
        PD::drawBitmap(x, 32, Images::Divider);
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

    PD::drawBitmap(145, 35, Images::Body);
    PD::drawBitmap(141, 95 + this->characterVariables.armCount, Images::Arm_Left);
    PD::drawBitmap(180, 95 + this->characterVariables.armCount, Images::Arm_Right);
    
    if (PC::frameCount % 128 < 2) {

        PD::drawImage(PD::tx(145) + 9, PD::ty(35) + 28, Images::EyesClosed);    // over the body's eyes (art/Body.png 9, 28)

    }


    // Draw lower border ..

    for (uint8_t x = 0; x < 220; x = x + 28) {
        PD::drawBitmap(x, 150, Images::Divider);
    }



    // Handle player input ..

    if (levelSelectVars.cursorFlashTop > 0)     levelSelectVars.cursorFlashTop--;
    if (levelSelectVars.cursorFlashBottom > 0)  levelSelectVars.cursorFlashBottom--;

    if (PC::buttons.pressed(BTN_A)) {

        this->gameStats.level = levelSelectVars.cursor;
        this->gameStats.moves = 0;
        this->cookie->levelCurrent = this->gameStats.level;
        this->cookie->saveCookie();
        this->gameState = GameState::Game_Init; 

    }

    if (PC::buttons.pressed(BTN_B)) {

        this->gameState = GameState::Title_Init; 

    }

    if (PC::buttons.pressed(BTN_UP) && levelSelectVars.cursor > 0) {

        levelSelectVars.cursor--;
        levelSelectVars.cursorFlashTop = 4;

        if (this->gameStats.maxLevel <= LEVELS_TO_SHOW / 2)                                 { levelSelectVars.topRow = 0; }
        else if (levelSelectVars.cursor <= LEVELS_TO_SHOW / 2)                              { levelSelectVars.topRow = 0; }
        else if (levelSelectVars.cursor > Puzzles::Count - 1 - (LEVELS_TO_SHOW / 2))        { levelSelectVars.topRow = Puzzles::Count - 1 - LEVELS_TO_SHOW; }
        else                                                                                { levelSelectVars.topRow = levelSelectVars.cursor - 3; }

    }

    if (PC::buttons.pressed(BTN_DOWN) && levelSelectVars.cursor < this->gameStats.maxLevel) {

        levelSelectVars.cursor++;
        levelSelectVars.cursorFlashBottom = 4;

        if (this->gameStats.maxLevel <= LEVELS_TO_SHOW / 2)                                 { levelSelectVars.topRow = 0; }
        else if (levelSelectVars.cursor <= LEVELS_TO_SHOW / 2)                              { levelSelectVars.topRow = 0; }
        else if (levelSelectVars.cursor > Puzzles::Count - 1 - (LEVELS_TO_SHOW / 2))        { levelSelectVars.topRow = Puzzles::Count - 1 - LEVELS_TO_SHOW; }
        else                                                                                { levelSelectVars.topRow = levelSelectVars.cursor - 3; }

    }


    // Render rows, in the screen's pixels: 9 apart (the original's 12 scaled
    // would fall 8 or 9 apart).

    int16_t y = 43;

    for (uint8_t i = levelSelectVars.topRow; i <= (levelSelectVars.topRow + LEVELS_TO_SHOW > Puzzles::Count - 1 ? Puzzles::Count - 1 : levelSelectVars.topRow + LEVELS_TO_SHOW); i++) {

        uint8_t enabled = i <= gameStats.maxLevel;

        PD::drawImage(13, y, enabled ? Images::Level : Images::Level_Disabled);
        PD::drawScreenDigits(41, y + 1, i, 2, enabled ? Images::Numbers : Images::Numbers_Disabled);

        uint8_t stars = this->cookie->levelRating[i];
        static const uint8_t starX[] = { 50, 59, 68 };

        for (uint8_t s = 0; s < 3; s++) {

            const uint8_t *star = enabled ? (stars > s ? Images::Star_Filled : Images::Star_Hollow)
                                          : (stars > s ? Images::Star_Filled_Disabled : Images::Star_Hollow_Disabled);
            PD::drawImage(starX[s], y, star);

        }

        if (i == levelSelectVars.cursor) {
            PD::drawImage(6, y, Images::Arrow_Right);         // the selector, just before "Level"
        }

        y = y + 9;

    }


}
