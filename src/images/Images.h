#pragma once

// The game's pictures. The sprites themselves are made from art/*.png by
// scripts/make_art.py (Sprites.h); these are the sets the game picks from by
// number, as the original's images/*.h had them.

#include "Sprites.h"

namespace Images {

    extern const uint8_t * const Tiles[24];             // by Tiles value
    extern const uint8_t * const Tile_06[3];            // a switch that is on, glinting
    extern const uint8_t * const Tile_Falling[6];       // 0-2 a tile, 3-5 a linked tile
    extern const uint8_t * const Gems[4];

    extern const uint8_t * const Players[4];            // right (2 frames), left (2 frames)
    extern const uint8_t * const Players_Falling[2];
    extern const uint8_t * const Other[8];              // red: right, left; green: right, left

    extern const uint8_t * const Explosion[7];
    extern const uint8_t * const Fire[12];
    extern const uint8_t * const Skulls_Title[5];

    extern const uint8_t * const Numbers[10];
    extern const uint8_t * const Numbers_HUD[10];
    extern const uint8_t * const Numbers_Disabled[10];

}
