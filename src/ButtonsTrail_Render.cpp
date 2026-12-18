#include "ButtonsTrail.h"
#include "utils/Utils.h"



void Game::renderBoard() {

    gfx_setClip(0, View::Y0, View::Width, View::Height);


    // Render falling tiles ..
                
    for (FallingTile &fallingTile : fallingTiles) {

        if (fallingTile.isActive()) {

            this->drawWorld(Constants::Board_XOffset + (fallingTile.getX() * Constants::CellWidth_PlusBorder), 
                           Constants::Board_YOffset + (fallingTile.getY() * Constants::CellHeight_PlusBorder) + fallingTile.getYOffset() + this->gameStats.yOffset, 
                           Images::Tile_Falling[fallingTile.getImageIndex() + (fallingTile.isLinked() ? 3 : 0)]);

        }

    }


    // Render board ..

    for (uint16_t y = 0; y < Constants::BoardHeight; y++){

        for (uint16_t x = 0; x < Constants::BoardWidth; x++){

            switch (static_cast<Tiles>(board[y][x])) {

                case Tiles::None:
                    break;

                case Tiles::NormalFloor:
                case Tiles::DoubleFloor:
                case Tiles::SolidFloor:
                case Tiles::LinkedFloor:
                case Tiles::Button1:
                case Tiles::Exit:
                case Tiles::LinkedFloor_Alt:
                
                    this->drawWorld(Constants::Board_XOffset + this->gameStats.xOffset + (x * Constants::CellWidth_PlusBorder), 
                                   Constants::Board_YOffset + (y * Constants::CellHeight_PlusBorder) + this->gameStats.yOffset, 
                                   Images::Tiles[static_cast<uint8_t>(board[y][x])]);
                    break;

                case Tiles::Gem_LinkedFloor:
                case Tiles::Gem_NormalFloor:
                case Tiles::Gem_SolidFloor:
                    {
                        uint8_t frame = (PC::frameCount % 64) / 16;

                        this->drawWorld(Constants::Board_XOffset + this->gameStats.xOffset + (x * Constants::CellWidth_PlusBorder), 
                                    Constants::Board_YOffset + (y * Constants::CellHeight_PlusBorder) + this->gameStats.yOffset, 
                                    Images::Tiles[static_cast<uint8_t>(board[y][x])]);
                        this->drawWorld(Constants::Board_XOffset + this->gameStats.xOffset + (x * Constants::CellWidth_PlusBorder), 
                                    Constants::Board_YOffset + (y * Constants::CellHeight_PlusBorder) + this->gameStats.yOffset - 4, 
                                    Images::Gems[frame]);

                    }
                    break;

                case Tiles::Gem_Only:
                    {
                        uint8_t frame = (PC::frameCount % 64) / 16;
                        this->drawWorld(Constants::Board_XOffset + this->gameStats.xOffset + (x * Constants::CellWidth_PlusBorder), 
                                    Constants::Board_YOffset + (y * Constants::CellHeight_PlusBorder) + this->gameStats.yOffset - 4, 
                                    Images::Gems[frame]);

                    }
                    break;


                case Tiles::Button2:
                    {
                        uint8_t idx = (PC::frameCount % 72);            
                        idx = (idx >= 24 ? 0 : idx / 8);

                        this->drawWorld(Constants::Board_XOffset + this->gameStats.xOffset + (x * Constants::CellWidth_PlusBorder), 
                                       Constants::Board_YOffset + (y * Constants::CellHeight_PlusBorder) + this->gameStats.yOffset, 
                                       Images::Tile_06[idx]);

                    }

                    break;

            }

        }

    }



    // Render arrows .. (if defined)

    // for (Arrow &arrow : arrows) {

    //     if (arrow.getX() > 0 || arrow.getY() > 0) {
    
    //         this->drawWorld(Constants::Board_XOffset + this->gameStats.xOffset + (arrow.getX() * Constants::CellWidth_PlusBorder) - 1, 
    //                        Constants::Board_YOffset + (arrow.getY() * Constants::CellHeight_PlusBorder) + arrow.getYOffset() + this->gameStats.yOffset - 1, 
    //                        Images::Arrow);


    //     }

    // }


    // Render player ..

    if (this->gameStats.xOffset == 0) {

        uint8_t frame = (PC::frameCount % 32) / 16;

        if (this->player.getDirection() == Direction::Left) frame = frame + 2;

        if (player.isDying()) {

            if (player.isMoving()) {

                this->drawWorld(Constants::Board_XOffset + (player.getX() * Constants::CellWidth_PlusBorder) + player.getXOffset(), 
                               Constants::Board_YOffset + (player.getY() * Constants::CellHeight_PlusBorder) + player.getYOffset() + this->gameStats.yOffset - 4, 
                               Images::Players[frame]);

            }
            else {

                this->drawWorld(Constants::Board_XOffset + (player.getX() * Constants::CellWidth_PlusBorder), 
                               Constants::Board_YOffset + (player.getY() * Constants::CellHeight_PlusBorder) + player.getYDyingOffset_1() + this->gameStats.yOffset - 3, 
                               Images::Players_Falling[this->player.getImageIndex()]);

            }
    
        }
        else {

            this->drawWorld(Constants::Board_XOffset + (player.getX() * Constants::CellWidth_PlusBorder) + player.getXOffset(), 
                           Constants::Board_YOffset + (player.getY() * Constants::CellHeight_PlusBorder) + player.getYOffset() + this->gameStats.yOffset - 4, 
                           Images::Players[frame]);

        }
        
    }


    // Render puff of smoke ..

    if (this->gameStats.xOffset == 0 && this->other.isActive() && this->gameStats.puffOfSmoke > 0) {

        if (this->gameStats.puffOfSmoke == 41) this->playSoundEffect(SoundEffect::Tone_08);

        this->drawWorld(Constants::Board_XOffset + (other.getX() * Constants::CellWidth_PlusBorder) + other.getXOffset() - 15, 
                        Constants::Board_YOffset + (other.getY() * Constants::CellHeight_PlusBorder) + other.getYOffset() + this->gameStats.yOffset - 17, 
                        Images::Explosion[this->gameStats.puffOfSmoke / 6]);
        
    }


    // Render other ..

    if (this->gameStats.xOffset == 0 && this->other.isActive() && this->gameStats.puffOfSmoke < 24) {

        uint8_t frame = (PC::frameCount % 32) / 16;

        if (this->other.getDirection() == Direction::Left) frame = frame + 2;
        if (this->gameStats.mode == GameMode::Attack) frame = frame + 4;

        this->drawWorld(Constants::Board_XOffset + (other.getX() * Constants::CellWidth_PlusBorder) + other.getXOffset(), 
                        Constants::Board_YOffset + (other.getY() * Constants::CellHeight_PlusBorder) + other.getYOffset() + this->gameStats.yOffset - 4, 
                        Images::Other[frame]);
        
    }

    gfx_resetClip();

}

static constexpr int16_t BarBottom = 120;

void Game::renderHUD() {

    // The bars, from the screen's corners: the top one over rows 0 - 10, the
    // bottom one from row 120 (the view is between them, View::Y0).

    for (int16_t x = 0; x < 128; x = x + 12) {
        PD::drawImage(x, 0, Images::Background_Top);
        PD::drawImage(x, BarBottom, Images::Background_Bottom);
    }

    // The webs at their own size, in the corners, 2 px over the bars as in the original.

    const int16_t webTop = gfx_sprite4H(Images::Background_Top) - 2;
    const int16_t webBottom = BarBottom + 2 - gfx_sprite4H(Images::Web_02);
    const int16_t webRight = 128 - gfx_sprite4W(Images::Web_01);

    PD::drawImage(0, webTop, Images::Web_00);
    PD::drawImage(webRight, webTop, Images::Web_01);
    PD::drawImage(0, webBottom, Images::Web_02);
    PD::drawImage(webRight, webBottom, Images::Web_03);

    PD::drawImage(PD::tx(26), 2, Images::HUD_Level);

    PD::drawDigits(82, 3, this->gameStats.level, 3, Images::Numbers_HUD, -1);


    PD::drawImage(PD::tx(134), 2, Images::HUD_Moves);

    PD::drawDigits(188, 3, this->gameStats.moves < 999 ? this->gameStats.moves : 999, 3, Images::Numbers_HUD, -1);

}


// ----------------------------------------------------------------------------
//  The view over the board ..
//
//  The board is drawn at the original's size, so the view follows the player
//  over it (as the Arduboy version's zoomed view did), kept inside the level's
//  tiles: a level that fits is centred and still.

void Game::findBounds() {

    int8_t minX = Constants::BoardWidth, maxX = -1, minY = Constants::BoardHeight, maxY = -1;

    for (int8_t y = 0; y < Constants::BoardHeight; y++) {

        for (int8_t x = 0; x < Constants::BoardWidth; x++) {

            if (this->board[y][x] != Tiles::None) {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }

        }

    }

    if (maxX < 0) { minX = 0; maxX = Constants::BoardWidth - 1; minY = 0; maxY = Constants::BoardHeight - 1; }

    // A tile is 13 x 16 on a 14 px grid; gems and figures stand 4 px above it.

    this->boundsX0 = Constants::Board_XOffset + (minX * Constants::CellWidth_PlusBorder) - 4;
    this->boundsX1 = Constants::Board_XOffset + (maxX * Constants::CellWidth_PlusBorder) + 13 + 4;
    this->boundsY0 = Constants::Board_YOffset + (minY * Constants::CellHeight_PlusBorder) + this->gameStats.yOffset - 8;
    this->boundsY1 = Constants::Board_YOffset + (maxY * Constants::CellHeight_PlusBorder) + 16 + this->gameStats.yOffset + 6;

}

static int16_t follow(int16_t target, int16_t lo, int16_t hi, int16_t size) {

    if (hi - lo <= size) return lo - ((size - (hi - lo)) / 2);     // it fits: centre it
    if (target < lo) return lo;
    if (target > hi - size) return hi - size;
    return target;

}

void Game::updateCamera(bool snap) {

    const int16_t px = Constants::Board_XOffset + (this->player.getX() * Constants::CellWidth_PlusBorder) + this->player.getXOffset() + 6;
    const int16_t py = Constants::Board_YOffset + (this->player.getY() * Constants::CellHeight_PlusBorder) + this->player.getYOffset() + this->gameStats.yOffset + 4;

    const int16_t tx = follow(px - (View::Width / 2), this->boundsX0, this->boundsX1, View::Width);
    const int16_t ty = follow(py - (View::Height / 2), this->boundsY0, this->boundsY1, View::Height);

    if (snap) {
        this->camX = tx;
        this->camY = ty;
        return;
    }

    // Ease towards it: a move slides 8 px and then snaps the last 6 into the
    // cell, and the view should not jump with it.

    int16_t dx = tx - this->camX, dy = ty - this->camY;
    this->camX += (dx / 3 != 0 ? dx / 3 : (dx > 0) - (dx < 0));
    this->camY += (dy / 3 != 0 ? dy / 3 : (dy > 0) - (dy < 0));

}

void Game::drawWorld(int16_t x, int16_t y, const uint8_t *image) {

    gfx_sprite4(image, x - this->camX, y - this->camY + View::Y0);

}
