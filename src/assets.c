#include "assets.h"

static Texture2D LoadTextureSafe(const char* path) {
    if (FileExists(path)) {
        return LoadTexture(path);
    }
    TraceLog(LOG_WARNING, "Missing texture: %s", path);
    return (Texture2D){ 0 };
}

GameAssets LoadGameAssets(void) {
    GameAssets assets = { 0 };
    assets.map         = LoadTextureSafe("assets/maps/game.image.png");
    assets.startScreen = LoadTextureSafe("assets/maps/startscreen.png");
    assets.player      = LoadTextureSafe("assets/sprites/player.png");

    for (int i = 0; i < MAX_GHOSTS; i++) {
        const char* path = TextFormat("assets/sprites/ghost%d.png", i + 1);
        assets.ghosts[i] = LoadTextureSafe(path);
    }
    return assets;
}

void UnloadGameAssets(GameAssets* assets) {
    if (assets->map.id != 0)         UnloadTexture(assets->map);
    if (assets->startScreen.id != 0) UnloadTexture(assets->startScreen);
    if (assets->player.id != 0)      UnloadTexture(assets->player);

    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (assets->ghosts[i].id != 0) {
            UnloadTexture(assets->ghosts[i]);
        }
    }
}
