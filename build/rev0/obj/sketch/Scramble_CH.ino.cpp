#include <Arduino.h>
#line 1 "/Users/simonholmes/projects/Scramble_CH/Scramble_CH.ino"
// Scrambler, for CHGame.
//
// Fly through the caverns, bombing rockets, fuel dumps and missile bases and
// shooting down mines and fireballs, before your fuel runs out. The original
// is Press Play On Tape's Pokitto game (its files are kept in original/).
//
// The game keeps the Pokitto's 220 x 176 coordinates and draws them through
// one scale (src/platform/CHGamePlatform.h), so it plays as it did; the view
// shows more of the cavern above and below.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Scramble.h"
#include "src/utils/GameCookie.h"
#include "src/utils/Palettes.h"

Game game;
GameCookie cookie;

void setup() {

    chgame.boot();
    dbg::begin("SCRM 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A/FX_B
    chgame.setFrameRate(55);            // the Pokitto's rate: the game counts frames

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
