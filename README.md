# Scrambler for CHGame

Fly your ship through the caverns, shooting and bombing as you go. Fuel burns away as you fly, and blowing up the fuel dumps tops it up. Watch out for rockets launching from the ground, missile bases shooting back, mines and spinning fireballs.

This is Press Play On Tape's Pokitto game, ported to CHGame. The Pokitto project is kept unchanged in [original/](original/).

## Controls

| Button | Title | Playing |
|---|---|---|
| D-pad | UP / DOWN: music, effects, both or none | Fly |
| A | Start (and again past the score table) | Fire |
| B | The high scores | Drop a bomb |
| START | Skips the splash. Hold for 3 s to go back to the CHGame menu | Same |

- **New high score:** LEFT / RIGHT pick a letter, UP / DOWN change it, A saves (all three letters must be set).
- **Game over:** A goes on to the high scores.

## Screen layout

The Pokitto's screen is 220 × 176. The game still works in those coordinates for everything it moves and collides, so it plays the same. It is drawn through one scale, 149/256 (about 0.58), across and down, so the Pokitto's 220 columns fill CHGame's 128 and nothing is squashed. See [src/platform/CHGamePlatform.h](src/platform/CHGamePlatform.h).

- **In play**, the screen is 128 rows at that scale, so the view shows about 190 of the cavern's rows where the Pokitto showed 148. The ship sits in the same band, so there is more room above and below it.
- **The HUD bars** are drawn again to fit: FUEL, lives and score across the top, the stage number and its progress bar across the bottom.
- **The score table and high scores** are laid out again for 128 × 128. The longer headings use the 3 × 5 font.

All of these positions are in [src/utils/Enums.h](src/utils/Enums.h), under `Layout`.

## Art

Every image is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data:

```
python3 scripts/make_art.py
```

This writes [src/images/Sprites.h](src/images/Sprites.h) and [Sprites.cpp](src/images/Sprites.cpp), plus `art/sheet.png` (every sprite, 4×) so you can check the result.

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** the PNGs are indexed in the game's 15 colours, the Pokitto's palette (`PAL` in `scripts/make_art.py`). Any other colour becomes the nearest of those. To pick them in an editor, use `art/palette/Scramble.clr` (the Mac colour picker: Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`) or `Scramble.ase` (Photoshop, Aseprite, Affinity, Pixelmator); `Scramble_Splash.*` hold the splash colours. If you change `PAL`, run `python3 scripts/make_swatches.py` to remake them.
- **Animation frames** are named `Name_00.png`, `Name_01.png`, and so on. The sets the game picks from by number, such as `Images::Eighter[]`, are listed in [src/images/Images.cpp](src/images/Images.cpp).
- **Splash screen:** the `Splash_*` images and the splash's animation come from Dark Trails (Buttons Trail for CHGame). They have their own palette, `SPLASH_PAL`.
- **HUD:** `HUD_Top.png` and `HUD_Bottom.png` are the bars' frames. The game draws the fuel, lives, score, stage and progress into the boxes.
- **High score lettering** (`Char_*`) and the sound icons (`Sound_*`) are at the Pokitto's size, because they are drawn on the screen's own pixels.

`scripts/convert_pokitto_art.py` made the first PNGs from the Pokitto originals. It shrinks the play pieces and lettering to the game's scale and draws the two HUD bars. It never overwrites a PNG already in art/ unless you name it or pass `--force`, so your edits are safe.

## Sound

CHGame has one buzzer and plays one note at a time. The Pokitto streamed its music from the SD card and played sampled effects, so here:

- the theme and the stage-complete jingle are short melodies written for the buzzer;
- each effect is a short sweep shaped like the sample it replaces.

They are all in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Changes from the Pokitto version

- **Stage-complete music:** it now plays its own jingle once. The Pokitto code asked for the looping main theme there.
- **Long-game fixes:** some positions were kept in 16 bits, and they went wrong once the distance flown passed 32,767 or 65,535 (about 5 to 10 minutes of play). Ground enemies stopped appearing, mines stopped homing, explosions and collisions landed in the wrong place, and scenery reads went past the end of their arrays. These are now 32 bits, and scenery reads stay inside the arrays.
- **A new best score:** setting one ran a loop below zero, writing outside the high-score table. It now stops at the new score's place.
- **Missile shots:** a missile base's shot drew its muzzle flash from outside the flash's frames on its first frame. It now starts at the first frame.
- **Explosions** use whole numbers (fixed point) in place of floating point, because CHGame has no floating-point hardware. They look the same.

## Building

Open `Scramble_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
```

This uses the board package's own compiler and settings. It writes `build/rev0/Scramble_CH.bin` and `build/rev1/Scramble_CH.bin`. A build uses about 35 KB of the 50.9 KB of flash, and 15.6 KB of the 18.4 KB of RAM.

To pack both into `build/Scramble_CH.chgame` for the SD card menu:

```
python3 scripts/make_chgame.py
```

The menu picture is [docs/cart.png](docs/cart.png). The Pokitto original had no LICENSE file. If you add one at the top of the sketch, `make_chgame.py` includes it in the package.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

This plays the game on a Mac with stand-ins for the CHGame library. An autopilot runs through the splash, title, score table and a game, then the new-high-score entry and the table. It saves a frame of each to `scripts/host_test/shots/` and stops on any undefined behaviour. `python3 scripts/make_cart.py` remakes `docs/cart.png` from those frames.
