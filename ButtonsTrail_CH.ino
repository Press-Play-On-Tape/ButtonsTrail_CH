// Buttons Trail, for CHGame.
//
// Cross the Dark Trails' tiles, turning on every switch and collecting every
// gem, before they fall away. The original is filmote's
// ButtonsTrail_Pokitto (its files are kept in original/); src/platform/CHGamePlatform.h
// rebuilds the parts of the original's library it uses on the CHGame library, and says how
// its 220x176 screens were fitted to CHGame's 128x128.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/ButtonsTrail.h"
#include "src/utils/GameCookie.h"
#include "src/utils/Palettes.h"

Game game;
GameCookie cookie;

void setup() {

    chgame.boot();
    dbg::begin("BTRL 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A/FX_B
    chgame.setFrameRate(60);            // the original game ran at 60: its animations count frames

    cookie.load();
    game.setup(&cookie);

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();

    pal::tick();
    audio::update();
    gfx_wait();                         // the last frame has gone: draw this one
    cookie.flush();                     // a changed save is written here, clear of the flush
    pal::commit();

    game.loop();                        // the original game updates and draws in one pass

    gfx_flushAsync();

}
