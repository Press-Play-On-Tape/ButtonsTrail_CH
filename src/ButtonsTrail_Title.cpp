#include "ButtonsTrail.h"
#include "utils/Utils.h"

// The menu, in screen pixels: each item is a full-size skull (10 px) and its
// words (33 px) 2 px to the right, 45 px in all. New Game alone is centred;
// with Continue the pair is, 8 px apart.
static constexpr int16_t MenuItem = 10 + 2 + 33, MenuGap = 8, MenuY = 78;
static constexpr int16_t MenuOnly = (128 - MenuItem) / 2;
static constexpr int16_t MenuX0 = (128 - MenuItem * 2 - MenuGap) / 2, MenuX1 = MenuX0 + MenuItem + MenuGap;

// The title, centred less a pixel (the eyes blink at a place on it), and the sound
// setting, at its original size, centred under the menu.
static constexpr int16_t TitleX = 5, TitleY = 24;
static constexpr int16_t SoundX = (128 - 28) / 2, SoundY = 89;




// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::title_Init() {

    uint8_t maxLevel = this->cookie->levelMax;
    uint8_t curlevel = this->cookie->levelCurrent;

    this->gameStats.titleSel = maxLevel > 0 ? TitleScreenMode::LevelSelect : TitleScreenMode::NewGame;
    this->gameStats.maxLevel = maxLevel;
    this->gameStats.level = curlevel;
    
    this->gameState = GameState::Title;
    this->playTheme();

}   


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::title() {

    updateAndRenderParticles();

    if (PC::frameCount % 32 == 0) launchParticles(rnd(32, 188), rnd(16, 120), PC::frameCount % 64 == 0);


    // Handle player actions ..

    if (PC::buttons.pressed(BTN_LEFT) && this->gameStats.titleSel != TitleScreenMode::NewGame) { 

        switch (this->gameStats.titleSel) {
            
            case TitleScreenMode::SoundEffects:
                if (this->gameStats.maxLevel > 0) { 
                    this->gameStats.titleSel = TitleScreenMode::LevelSelect;
                }
                else {
                    this->gameStats.titleSel = TitleScreenMode::NewGame;
                }
                break;

            case TitleScreenMode::LevelSelect:
                this->gameStats.titleSel--;
                break;

            default: break;

        }

    }         

    if (PC::buttons.pressed(BTN_RIGHT)) {

        switch (this->gameStats.titleSel) {
            
            case TitleScreenMode::NewGame:
                if (this->gameStats.maxLevel > 0) { 
                    this->gameStats.titleSel = TitleScreenMode::LevelSelect;
                }
                else {
                    this->gameStats.titleSel = TitleScreenMode::SoundEffects;
                }
                break;

            case TitleScreenMode::LevelSelect:
                this->gameStats.titleSel++;
                break;

            default: break;

        }

    }         

    if (this->gameStats.titleSel == TitleScreenMode::SoundEffects) {

        if (PC::buttons.pressed(BTN_UP)) {

            this->cookie->sfx--;
            this->cookie->saveCookie();

            if (this->cookie->sfx != SoundEffects::Both && this->cookie->sfx != SoundEffects::Music) {

                this->muteTheme();
                
            }
            else {

                this->playTheme();

            }

        }

        if (PC::buttons.pressed(BTN_DOWN)) {

            this->cookie->sfx++;
            this->cookie->saveCookie();

            if (this->cookie->sfx != SoundEffects::Both && this->cookie->sfx != SoundEffects::Music) {

                this->muteTheme();
                
            }
            else {

                this->playTheme();
                
            }
            
        }

    }


    if (PC::buttons.pressed(BTN_A)) { 

        if (gameStats.titleSel == TitleScreenMode::NewGame) { 
            this->gameStats.level = 0;
            this->gameStats.instruction = 0;
            this->gameState = GameState::Instructions_Init;
            this->cookie->levelCurrent = this->gameStats.level;
            this->cookie->saveCookie();
        }
        else {
            this->gameState = GameState::LevelSelect_Init;
        }

    }         


    // Render page ..

    PD::drawImage(TitleX, TitleY, Images::Title);
    const int16_t newX = this->gameStats.maxLevel > 0 ? MenuX0 : MenuOnly;
    PD::drawImage(newX + 12, MenuY, Images::Title_New);

    if (PC::frameCount % 128 < 2) {

        PD::drawImage(TitleX + 49, TitleY + 28, Images::Eyes);   // over the eyes in art/Title.png (49 - 63, 28 - 31)

    }


    if (this->gameStats.maxLevel > 0) {
     
        PD::drawImage(MenuX1 + 12, MenuY, Images::Title_Continue);

    }

    switch (this->cookie->sfx) {

        case SoundEffects::Music:
            PD::drawImage(SoundX, SoundY, this->gameStats.titleSel == TitleScreenMode::SoundEffects ? Images::Sound_Music_White: Images::Sound_Music_Grey);
            break;

        case SoundEffects::SFX:
            PD::drawImage(SoundX, SoundY, this->gameStats.titleSel == TitleScreenMode::SoundEffects ? Images::Sound_SFX_White: Images::Sound_SFX_Grey);
            break;

        case SoundEffects::Both:
            PD::drawImage(SoundX, SoundY, this->gameStats.titleSel == TitleScreenMode::SoundEffects? Images::Sound_Both_White: Images::Sound_Both_Grey);
            break;

        default:
            PD::drawImage(SoundX, SoundY, this->gameStats.titleSel == TitleScreenMode::SoundEffects ? Images::Sound_None_White: Images::Sound_None_Grey);
            break;

    }

    uint8_t frame = (PC::frameCount % 60) / 12;

    switch (this->gameStats.titleSel) {

        case TitleScreenMode::NewGame:
            PD::drawImage(newX, MenuY, Images::Skulls_Title[frame]);
            break;

        case TitleScreenMode::LevelSelect:
            PD::drawImage(MenuX1, MenuY, Images::Skulls_Title[frame]);
            break;
            
    }

    renderFire(142);

}


// ----------------------------------------------------------------------------
//  A row of flames along the bottom ..
//
void Game::renderFire(int16_t y) {

    static const int8_t spacing[] = { 0, 1, 0, -1, -2, 0, 1, 2, 1, 3, 0, 1, -2, 1 };

    for (int16_t x = -18, i = 0; x < 220;) {

        PD::drawBitmap(x, y, Images::Fire[((PC::frameCount + (spacing[i] * 6)) % 60) / 5]);
        x = x + 28 + spacing[i];
        i++;

    }

}
