#ifndef ASSETS_H
#define ASSETS_H

#include "raylib.h"
#include "config.h"

typedef struct GameAssets {
    Texture2D map;
    Texture2D startScreen;
    Texture2D player;
    Texture2D ghosts[MAX_GHOSTS];
} GameAssets;

GameAssets LoadGameAssets(void);
void UnloadGameAssets(GameAssets* assets);

#endif
