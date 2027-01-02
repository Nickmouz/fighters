#include "raylib.h"
#include "config.h"
#include "assets.h"
#include "game.h"


int main(void) {
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Ghost Rush");
    SetTargetFPS(TARGET_FPS);

    GameAssets assets = LoadGameAssets();
    GameState game = { 0 };
    InitGame(&game, (float)GetScreenWidth(), (float)GetScreenHeight());

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        DrawGame(&game, &assets);

        if (game.screen == SCREEN_GAME_OVER && game.gameOverTimer <= 0.0f) {
            break;
        }
    }

    UnloadGameAssets(&assets);
    CloseWindow();
    return 0;
}
