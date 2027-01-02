#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "raylib.h"
#include "config.h"
#include "assets.h"

typedef enum GameScreen {
    SCREEN_TITLE,
    SCREEN_PLAYING,
    SCREEN_GAME_OVER
} GameScreen;

typedef struct GameState {
    GameScreen screen;
    float gameOverTimer;

    // Player
    Vector2 playerPos;
    Vector2 aimDir;
    int health;
    int score;
    float damageCooldown;

    // Ghosts / levels
    int level;
    int ghostCount;
    float ghostSpeed;
    Vector2 ghostPos[MAX_GHOSTS];
    bool ghostActive[MAX_GHOSTS];

    // Bullet / reload
    Vector2 bulletPos;
    Vector2 bulletDir;
    bool bulletActive;
    float reloadTimer;

    // View
    Camera2D camera;
    float screenWidth;
    float screenHeight;
} GameState;

void InitGame(GameState* game, float screenWidth, float screenHeight);
void UpdateGame(GameState* game, const GameAssets* assets, float dt);
void DrawGame(const GameState* game, const GameAssets* assets);

#endif
