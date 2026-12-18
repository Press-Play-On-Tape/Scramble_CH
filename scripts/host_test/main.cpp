// Plays Scrambler on this computer (not the board): an autopilot that steers
// for the middle of the cavern ahead, fires and bombs, through the splash,
// title, score table, a game (a few stages, then letting its lives go), the
// new high score and the table. It saves a frame of each to shots/*.ppm
// (run.sh). UBSan stops it on any undefined behaviour.
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include "CHGame.h"
#define private public                     // the harness looks at the game's state
#include "src/Scramble.h"
#undef private
#include "src/utils/Palettes.h"

HostChGame chgame;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
int audio::sfxCount = 0, audio::melodies = 0; bool audio::music_ = false;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;
uint32_t micros() { static uint32_t t = 12345; return t += 25013; }

extern Game game;
extern GameCookie cookie;
Game game;
GameCookie cookie;

// --- the framebuffer --------------------------------------------------------------

void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (c == 15) { fprintf(stderr, "drew the clear colour (15) at %d, %d\n", x, y); abort(); }
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) return;
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void gfx_clear(uint8_t c) { memset(gfx_fb, c | (c << 4), sizeof gfx_fb); }
void gfx_hline(int x, int y, int w, uint8_t c) { for (int i = 0; i < w; i++) gfx_pixel(x + i, y, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { for (int i = 0; i < h; i++) gfx_pixel(x, y + i, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) gfx_hline(x, y + j, w, c); }
void gfx_circle(int cx, int cy, int r, uint8_t c) {
    int x = r, y = 0, e = 1 - r;
    while (x >= y) {
        gfx_pixel(cx + x, cy + y, c); gfx_pixel(cx - x, cy + y, c); gfx_pixel(cx + x, cy - y, c); gfx_pixel(cx - x, cy - y, c);
        gfx_pixel(cx + y, cy + x, c); gfx_pixel(cx - y, cy + x, c); gfx_pixel(cx + y, cy - x, c); gfx_pixel(cx - y, cy - x, c);
        y++; if (e < 0) e += 2 * y + 1; else { x--; e += 2 * (y - x) + 1; }
    }
}
void gfx_fillCircle(int cx, int cy, int r, uint8_t c) {
    for (int y = -r; y <= r; y++) for (int x = -r; x <= r; x++) if (x * x + y * y <= r * r + r) gfx_pixel(cx + x, cy + y, c);
}
void gfx_sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int) {
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) gfx_pixel(x + col + i, y + r, remap ? remap[c] : c);
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}
static const uint8_t F35[][3] = {
    {0x00,0x17,0x00},{0x03,0x00,0x03},{0x1F,0x0A,0x1F},{0x12,0x1F,0x09},{0x19,0x04,0x13},{0x0A,0x15,0x1A},{0x00,0x03,0x00},{0x00,0x0E,0x11},
    {0x11,0x0E,0x00},{0x0A,0x04,0x0A},{0x04,0x0E,0x04},{0x20,0x10,0x00},{0x04,0x04,0x04},{0x00,0x10,0x00},{0x18,0x06,0x01},{0x1F,0x11,0x1F},
    {0x12,0x1F,0x10},{0x1D,0x15,0x17},{0x11,0x15,0x1F},{0x07,0x04,0x1F},{0x17,0x15,0x1D},{0x1F,0x15,0x1D},{0x01,0x01,0x1F},{0x1F,0x15,0x1F},
    {0x17,0x15,0x1F},{0x0A,0x00,0x00},{0x20,0x1A,0x00},{0x04,0x0A,0x11},{0x0A,0x0A,0x0A},{0x11,0x0A,0x04},{0x02,0x29,0x06},{0x00,0x00,0x00},
    {0x1F,0x05,0x1F},{0x1F,0x15,0x1B},{0x1F,0x11,0x11},{0x1F,0x11,0x0E},{0x1F,0x15,0x11},{0x1F,0x05,0x01},{0x1F,0x11,0x1D},{0x1F,0x04,0x1F},
    {0x00,0x1F,0x00},{0x10,0x10,0x1F},{0x1F,0x04,0x1B},{0x1F,0x10,0x10},{0x1F,0x06,0x1F},{0x1F,0x01,0x1F},{0x1F,0x11,0x1F},{0x1F,0x05,0x07},
    {0x1F,0x31,0x1F},{0x1F,0x05,0x1B},{0x17,0x15,0x1D},{0x01,0x1F,0x01},{0x1F,0x10,0x1F},{0x0F,0x10,0x0F},{0x1F,0x0C,0x1F},{0x1B,0x04,0x1B},
    {0x07,0x1C,0x07},{0x19,0x15,0x13},
};
int text35(int x, int y, const char *s, uint8_t c) {
    int x0 = x;
    for (; *s; s++, x += 4) {
        char ch = *s;
        if (ch >= 'a' && ch <= 'z') ch -= 32;
        if (ch < '!' || ch > 'Z') continue;
        for (int i = 0; i < 3; i++) for (int r = 0; r < 6; r++) if (F35[ch - '!'][i] >> r & 1) gfx_pixel(x + i, y + r, c);
    }
    return x - x0;
}
int text35Width(const char *s) { int n = strlen(s); return n ? n * 4 - 1 : 0; }

static uint8_t prevFb[sizeof gfx_fb];
static void shot(const std::string &name) {
    std::string path = "shots/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    printf("  frame %6u  %s\n", chgame.frameCount, name.c_str());
}

// --- the autopilot ------------------------------------------------------------------

static uint8_t steer() {
    GameScreenVars &g = game.gameScreenVars;
    Player &p = game.player;
    if (!p.getActive()) return 0;
    int sx = p.getX() - (int32_t)g.distance;
    int target = 0, n = 0;
    for (int c = sx + 10; c <= sx + 46 && c < 220; c += 6, n++) target += g.scenery.top[c] + g.scenery.bot[c] / 2;
    target = n ? target / n : p.getY();
    int py = p.getY() + Constants::Player_Height / 2;
    uint8_t b = 0;
    if (py > target + 2) b |= UP_BUTTON;
    if (py < target - 2) b |= DOWN_BUTTON;
    if (sx < 60) b |= RIGHT_BUTTON;
    if (sx > 80) b |= LEFT_BUTTON;
    return b;
}

int main(int argc, char **argv) {
    long frames = argc > 1 ? atol(argv[1]) : 40000;
    int cheatStages = argc > 2 ? atoi(argv[2]) : 2;     // lives kept topped up until this stage
    pal::init(Palettes::Splash);
    cookie.load();
    game.setup(&cookie);

    int phase = 0; long since = 0; GameState last = GameState::Splash;
    int shots = 0, deaths = 0, maxStage = 0; uint8_t lastLives = 3;
    bool sawStart = false, sawComplete = false, sawGameOver = false, sawEntry = false, sawTable = false, sawTitle = false, sawTable2 = false;
    uint8_t tap = 0; int deathShots = 0;

    for (long f = 0; f < frames; f++) {
        GameState s = game.gameState;
        if (s != last) { since = 0; last = s; } else since++;
        uint8_t held = 0;

        switch (s) {
            case GameState::Splash:
                if (f == 30) shot("Splash");
                if (since == 45) tap = A_BUTTON;
                break;
            case GameState::Title:
                if (since == 130 && !sawTitle) { shot("Title"); sawTitle = true; }
                if (since == 140) tap = phase == 0 ? A_BUTTON : B_BUTTON;      // a game, then the scores
                break;
            case GameState::Scenario:
                if (since == 260) shot("Scenario");
                if (since == 270) tap = A_BUTTON;
                break;
            case GameState::Game_Start:
            case GameState::Game:
            case GameState::GameOver: {
                GameScreenVars &g = game.gameScreenVars;
                held = steer();
                if (s != GameState::GameOver && game.player.getActive() && f % 7 == 0) tap = A_BUTTON;
                if (s != GameState::GameOver && f % 19 == 0) tap = B_BUTTON;
                if (g.stage <= cheatStages && game.player.getLives() < 3 && game.player.getActive()) game.player.setLives(3);
                if (g.stage > maxStage) maxStage = g.stage;
                if (game.player.getLives() < lastLives) deaths++;
                lastLives = game.player.getLives();
                uint16_t t = g.stageTransition;
                if (s == GameState::Game && shots >= 6 && !sawComplete && g.stageCount > 1) g.stageCount = 1;     // to see Stage Complete sooner
                if (s == GameState::Game_Start && !sawStart && t == (uint16_t)GameStartMode::Sequence_End - 300) { shot("Game_Start"); sawStart = true; }
                if (s == GameState::Game && t > 0 && !sawComplete && t == (uint16_t)TransitionMode::Sequence_End - 280) { shot("Stage_Complete"); sawComplete = true; }
                if (s == GameState::Game && t == 0 && since % 500 == 250 && shots < 6) shot("Game_" + std::to_string(++shots));
                if (s == GameState::GameOver && !sawGameOver && since == 60) { shot("Game_Over"); sawGameOver = true; }
                if (s == GameState::GameOver && since == 70) tap = A_BUTTON;
                break;
            }
            case GameState::HighScore: {
                uint32_t index = cookie.getScoreIndex();
                if (index != Constants::No_Score) {
                    static const uint8_t keys[] = { UP_BUTTON, RIGHT_BUTTON, UP_BUTTON, UP_BUTTON, RIGHT_BUTTON, UP_BUTTON, UP_BUTTON, UP_BUTTON };
                    if (since % 6 == 0 && since / 6 < (long)sizeof keys) tap = keys[since / 6];
                    if (since == 70 && !sawEntry) { shot("HighScore_Entry"); sawEntry = true; }
                    if (since == 80) tap = A_BUTTON;
                }
                else {
                    if (since == 100 && phase == 0 && !sawTable) { shot("HighScore"); sawTable = true; }
                    if (since == 100 && phase == 1 && !sawTable2) { shot("HighScore_FromTitle"); sawTable2 = true; }
                    if (since == 110) { tap = A_BUTTON; phase++; }
                }
                break;
            }
            default: break;
        }
        if (phase >= 2) break;

        chgame.now = held | tap;
        tap = 0;
        chgame.frameCount++;
        bool wasActive = game.player.getActive();
        memcpy(prevFb, gfx_fb, sizeof gfx_fb);
        game.loop();
        if (wasActive && !game.player.getActive() && deathShots < 4) {
            uint8_t now[sizeof gfx_fb]; memcpy(now, gfx_fb, sizeof gfx_fb); memcpy(gfx_fb, prevFb, sizeof gfx_fb);
            shot("Death_" + std::to_string(++deathShots)); memcpy(gfx_fb, now, sizeof gfx_fb);
            GameScreenVars &g = game.gameScreenVars; Player &p = game.player;
            int px0 = p.getX() - (int32_t)g.distance;
            printf("    ship at view (%d, %d) world y %d viewY %d\n", px0, p.getY() - g.viewY, p.getY(), g.viewY);
            Rect pr = { p.getX() + 1, p.getY() + 1, Constants::Player_Width, Constants::Player_Height };
            for (Enemy &e : game.enemies.enemies) {
                Rect r = e.getRect();
                if (game.collide(r, pr)) printf("    overlaps enemy type %d (active %d) at view (%d, %d)\n", (int)e.getEnemyType(), e.getActive(), (int)(e.getX() - (int32_t)g.distance), e.getY() - g.viewY);
            }
            for (Bullet &b : game.bullets.enemyBullets) {
                Rect r = b.getRect();
                if (game.collide(r, pr)) printf("    overlaps enemy bullet (active %d) at view (%d, %d)\n", b.getActive(), (int)(b.getX() - (int32_t)g.distance), b.getY() - g.viewY);
            }
            int tmax = 0, bmin = 99999;
            for (int c = px0 + 1; c < px0 + 21 && c < 220; c++) { if (g.scenery.top[c] > tmax) tmax = g.scenery.top[c]; int b = g.scenery.top[c] + g.scenery.bot[c]; if (b < bmin) bmin = b; }
            printf("    roof down to %d, floor up to %d (ship %d .. %d)\n", tmax - g.viewY, bmin - g.viewY, p.getY() + 1 - g.viewY, p.getY() + 14 - g.viewY);
        }
        cookie.flush();
    }

    printf("final state %d, lives %d, active %d, countdown %d, transition %d\n", (int)game.gameState, game.player.getLives(), game.player.getActive(), game.player.getCountdown(), game.gameScreenVars.stageTransition);
    printf("stage %d reached, %d lives lost, score %u, %d effects, %d melodies, %d saves; best %u by %c%c%c\n",
           maxStage, deaths, game.gameScreenVars.score, audio::sfxCount, audio::melodies, save::stores,
           cookie.score[0], "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. "[cookie.initials[0][0]],
           "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. "[cookie.initials[0][1]], "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. "[cookie.initials[0][2]]);
    return 0;
}
