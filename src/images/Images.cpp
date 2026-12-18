#include "Images.h"

namespace Images {

    const uint8_t * const Tiles[24] = {
        Tile_00, // 00 Never used
        Tile_01, // 01 Normal
        Tile_02, // 02 Solid
        Tile_03, // 03 Linked
        Tile_04, // 04 Double
        Tile_05, // 05 Button1
        Tile_00, // 06 Button2 (drawn from Tile_06)
        Tile_00, // 07 Never used
        Tile_00, // 08 Never used
        Tile_00, // 09 Never used
        Tile_10, // 10 Exit
        Tile_00, // 11 Never used
        Tile_01, // 12 Gem Only
        Tile_00, // 13 Linked floor, not yet linked
        Tile_00, // 14 Never used
        Tile_00, // 15 Never used
        Tile_00, // 16 Never used
        Tile_00, // 17 Never used
        Tile_00, // 18 Never used
        Tile_00, // 19 Never used
        Tile_00, // 20 Never used
        Tile_01, // 21 Gem Normal Floor
        Tile_02, // 22 Gem Solid Floor
        Tile_03, // 23 Gem Linked Floor
    };

    const uint8_t * const Tile_06[3] = { Tile_06_00, Tile_06_01, Tile_06_02 };

    const uint8_t * const Tile_Falling[6] = {
        Tile_Falling_00, Tile_Falling_01, Tile_Falling_02, Tile_Falling_03, Tile_Falling_04, Tile_Falling_05,
    };

    const uint8_t * const Gems[4] = { Gem_00, Gem_01, Gem_02, Gem_03 };

    const uint8_t * const Players[4] = { Player_00, Player_01, Player_02, Player_03 };
    const uint8_t * const Players_Falling[2] = { Player_Falling_00, Player_Falling_01 };
    const uint8_t * const Other[8] = { Other_00, Other_01, Other_02, Other_03, Other_04, Other_05, Other_06, Other_07 };

    const uint8_t * const Explosion[7] = {
        Explosion_06, Explosion_05, Explosion_04, Explosion_03, Explosion_02, Explosion_01, Explosion_00,
    };

    const uint8_t * const Fire[12] = {
        Fire_01, Fire_02, Fire_03, Fire_04, Fire_05, Fire_06, Fire_07, Fire_08, Fire_09, Fire_10, Fire_11, Fire_12,
    };

    const uint8_t * const Skulls_Title[5] = { Skull_Title_00, Skull_Title_01, Skull_Title_02, Skull_Title_03, Skull_Title_04 };

    const uint8_t * const Numbers[10] = {
        Number_00, Number_01, Number_02, Number_03, Number_04, Number_05, Number_06, Number_07, Number_08, Number_09,
    };

    const uint8_t * const Numbers_HUD[10] = {
        Number_HUD_00, Number_HUD_01, Number_HUD_02, Number_HUD_03, Number_HUD_04,
        Number_HUD_05, Number_HUD_06, Number_HUD_07, Number_HUD_08, Number_HUD_09,
    };

    const uint8_t * const Numbers_Disabled[10] = {
        Number_Disabled_00, Number_Disabled_01, Number_Disabled_02, Number_Disabled_03, Number_Disabled_04,
        Number_Disabled_05, Number_Disabled_06, Number_Disabled_07, Number_Disabled_08, Number_Disabled_09,
    };

}
