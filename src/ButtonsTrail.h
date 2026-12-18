#pragma once

#include "platform/CHGamePlatform.h"
#include "entities/Entities.h"
#include "images/Images.h"
#include "utils/Enums.h"
#include "utils/GameCookie.h"
#include "puzzles/Puzzles.h"
#include "sounds/Sounds.h"


class Game {

    private:

        SplashScreenVariables splashScreenVariables;
        CharacterVariables characterVariables;
        LevelSelectVars levelSelectVars;
        GameState gameState = GameState::Splash;
        GameStats gameStats;
        Player player;
        Player other;
        FallingTile fallingTiles[Constants::FallingTilesCount];
        Arrow arrows[3];

        Tiles board[Constants::BoardHeight][Constants::BoardWidth];
        Particle particles[Constants::ParticlesMax];

        GameCookie *cookie;

        // The view over the board, which is drawn at the original's size: the
        // top-left of the view in the board's (the original's) pixels, and the
        // box the view is kept inside (the level's tiles).
        int16_t camX = 0, camY = 0;
        int16_t boundsX0 = 0, boundsX1 = 0, boundsY0 = 0, boundsY1 = 0;


    public:

        void setup(GameCookie *cookie);
        void loop();

    private:

        void splashScreen();
        void game_Init();
        void game();
        void instructions_Init();
        void instructions();
        void levelSelect_Init();
        void levelSelect();
        void title_Init();
        void title();
        void congratulations_Init();
        void congratulations();

        void removeTile(Player &character);
        void initGame(uint8_t level);
        bool endOfGame();
        void launchParticles(int16_t x, int16_t y, bool firstHalf);
        void updateAndRenderParticles();
        void renderBoard();
        void renderHUD();
        void findBounds();
        void updateCamera(bool snap);
        void drawWorld(int16_t x, int16_t y, const uint8_t *image);

        void playTheme();
        void muteTheme();
        void playSoundEffect(SoundEffect soundEffect);
        void moveOther();
        bool canMoveToTile(int8_t x, int8_t y);
        void renderLargeCharacter();
        void renderLightning(uint8_t step);
        void renderFire(int16_t y);
        void renderStory();
        void renderHeading(const char *text);

};

