#include "game.h"
#include <math.h>

static void GetPlayerHalfSize(const GameAssets* assets, float* halfW, float* halfH) {
    if (assets->player.id != 0) {
        *halfW = assets->player.width * PLAYER_SCALE / 2.0f;
        *halfH = assets->player.height * PLAYER_SCALE / 2.0f;
    }
    else {
        *halfW = PLAYER_SIZE / 2.0f;
        *halfH = PLAYER_SIZE / 2.0f;
    }
}

static void ClampToPlayArea(Vector2* pos, float halfW, float halfH) {
    if (pos->y < PLAY_AREA_TOP)    pos->y = PLAY_AREA_TOP;
    if (pos->y > PLAY_AREA_BOTTOM) pos->y = PLAY_AREA_BOTTOM;
    if (pos->y < halfH)            pos->y = halfH;
    if (pos->y > MAP_HEIGHT - halfH) pos->y = MAP_HEIGHT - halfH;

    if (pos->x < SPAWN_MARGIN_X)   pos->x = SPAWN_MARGIN_X;
    if (pos->x < halfW)            pos->x = halfW;
    if (pos->x > MAP_WIDTH - halfW) pos->x = MAP_WIDTH - halfW;
}

static void SpawnWave(GameState* game) {
    game->ghostCount = GHOST_BASE_COUNT + game->level;
    if (game->ghostCount > MAX_GHOSTS) {
        game->ghostCount = MAX_GHOSTS;
    }

    game->ghostSpeed = GHOST_START_SPEED + (game->level - 1) * GHOST_SPEED_PER_LEVEL;

    for (int i = 0; i < MAX_GHOSTS; i++) {
        game->ghostPos[i].x = (i % 2 == 0) ? SPAWN_MARGIN_X : (MAP_WIDTH - SPAWN_MARGIN_X);
        game->ghostPos[i].y = (float)GetRandomValue((int)PLAY_AREA_TOP, (int)PLAY_AREA_BOTTOM);
        game->ghostActive[i] = (i < game->ghostCount);
    }
}

static void UpdateCameraFollow(GameState* game) {
    game->camera.target = game->playerPos;

    float halfViewWidth  = game->screenWidth / (2.0f * game->camera.zoom);
    float halfViewHeight = game->screenHeight / (2.0f * game->camera.zoom);

    if (MAP_WIDTH > halfViewWidth * 2.0f) {
        if (game->camera.target.x < halfViewWidth) {
            game->camera.target.x = halfViewWidth;
        }
        if (game->camera.target.x > MAP_WIDTH - halfViewWidth) {
            game->camera.target.x = MAP_WIDTH - halfViewWidth;
        }
    }
    else {
        game->camera.target.x = MAP_WIDTH / 2.0f;
    }

    if (MAP_HEIGHT > halfViewHeight * 2.0f) {
        if (game->camera.target.y < halfViewHeight) {
            game->camera.target.y = halfViewHeight;
        }
        if (game->camera.target.y > MAP_HEIGHT - halfViewHeight) {
            game->camera.target.y = MAP_HEIGHT - halfViewHeight;
        }
    }
    else {
        game->camera.target.y = MAP_HEIGHT / 2.0f;
    }
}

void InitGame(GameState* game, float screenWidth, float screenHeight) {
    *game = (GameState){ 0 };

    game->screen        = SCREEN_TITLE;
    game->gameOverTimer = GAME_OVER_DURATION;

    game->playerPos      = (Vector2){ PLAYER_START_X, PLAYER_START_Y };
    game->aimDir         = (Vector2){ 1.0f, 0.0f };
    game->health         = PLAYER_MAX_HEALTH;
    game->score          = 0;
    game->damageCooldown = 0.0f;

    game->level = 1;
    SpawnWave(game);

    game->bulletDir    = (Vector2){ 1.0f, 0.0f };
    game->bulletActive = false;
    game->reloadTimer  = 0.0f;

    game->screenWidth    = screenWidth;
    game->screenHeight   = screenHeight;
    game->camera.offset  = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
    game->camera.rotation = 0.0f;
    game->camera.zoom    = 1.0f;

    UpdateCameraFollow(game);
}

void UpdateGame(GameState* game, const GameAssets* assets, float dt) {
    if (game->screen == SCREEN_TITLE) {
        if (IsKeyPressed(KEY_ENTER)) {
            game->screen = SCREEN_PLAYING;
        }
        return;
    }

    if (game->screen == SCREEN_GAME_OVER) {
        game->gameOverTimer -= dt;
        return;
    }

    // Timers
    if (game->damageCooldown > 0.0f) {
        game->damageCooldown -= dt;
        if (game->damageCooldown < 0.0f) game->damageCooldown = 0.0f;
    }
    if (game->reloadTimer > 0.0f) {
        game->reloadTimer -= dt;
        if (game->reloadTimer < 0.0f) game->reloadTimer = 0.0f;
    }

    // Player movement input
    Vector2 direction = { 0.0f, 0.0f };
    if (IsKeyDown(KEY_D)) direction.x += 1.0f;
    if (IsKeyDown(KEY_A)) direction.x -= 1.0f;
    if (IsKeyDown(KEY_S)) direction.y += 1.0f;
    if (IsKeyDown(KEY_W)) direction.y -= 1.0f;

    if (direction.x != 0.0f || direction.y != 0.0f) {
        float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
        direction.x /= length;
        direction.y /= length;

        game->aimDir = direction;
        game->playerPos.x += direction.x * PLAYER_SPEED * dt;
        game->playerPos.y += direction.y * PLAYER_SPEED * dt;
    }

    float playerHalfW = 0.0f;
    float playerHalfH = 0.0f;
    GetPlayerHalfSize(assets, &playerHalfW, &playerHalfH);
    ClampToPlayArea(&game->playerPos, playerHalfW, playerHalfH);

    // Shooting
    if (IsKeyPressed(KEY_SPACE) && !game->bulletActive && game->reloadTimer <= 0.0f) {
        game->bulletPos    = game->playerPos;
        game->bulletDir    = game->aimDir;
        game->bulletActive = true;
        game->reloadTimer  = RELOAD_DURATION;
    }

    // Bullet update & ghost hits
    if (game->bulletActive) {
        game->bulletPos.x += game->bulletDir.x * BULLET_SPEED * dt;
        game->bulletPos.y += game->bulletDir.y * BULLET_SPEED * dt;

        for (int i = 0; i < game->ghostCount && game->bulletActive; i++) {
            if (game->ghostActive[i] &&
                CheckCollisionCircles(game->bulletPos, BULLET_RADIUS, game->ghostPos[i], GHOST_RADIUS)) {
                game->bulletActive = false;
                game->ghostActive[i] = false;
                game->score += GHOST_SCORE_VALUE;
            }
        }

        if (game->bulletPos.x < 0.0f || game->bulletPos.x > MAP_WIDTH ||
            game->bulletPos.y < 0.0f || game->bulletPos.y > MAP_HEIGHT) {
            game->bulletActive = false;
        }
    }

    // Ghost AI, clamping & player damage
    int activeGhosts = 0;
    float playerRadius = (playerHalfW > playerHalfH) ? playerHalfW : playerHalfH;

    for (int i = 0; i < game->ghostCount; i++) {
        if (!game->ghostActive[i]) continue;
        activeGhosts++;

        float dx = game->playerPos.x - game->ghostPos[i].x;
        float dy = game->playerPos.y - game->ghostPos[i].y;
        float distance = sqrtf(dx * dx + dy * dy);

        if (distance > 0.0f) {
            game->ghostPos[i].x += (dx / distance) * game->ghostSpeed * dt;
            game->ghostPos[i].y += (dy / distance) * game->ghostSpeed * dt;
        }

        ClampToPlayArea(&game->ghostPos[i], playerHalfW, playerHalfH);

        if (game->damageCooldown <= 0.0f &&
            CheckCollisionCircles(game->playerPos, playerRadius, game->ghostPos[i], GHOST_RADIUS)) {
            game->health -= PLAYER_DAMAGE_PER_HIT;
            if (game->health <= 0) {
                game->health = 0;
                game->screen = SCREEN_GAME_OVER;
            }
            game->damageCooldown = PLAYER_DAMAGE_COOLDOWN;
        }
    }

    // Next wave
    if (activeGhosts == 0 && game->screen == SCREEN_PLAYING) {
        game->level++;
        SpawnWave(game);
    }

    UpdateCameraFollow(game);
}

static void DrawTitleScreen(const GameAssets* assets) {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    if (assets->startScreen.id != 0) {
        Rectangle src = { 0.0f, 0.0f, (float)assets->startScreen.width, (float)assets->startScreen.height };
        Rectangle dst = { 0.0f, 0.0f, (float)screenW, (float)screenH };
        DrawTexturePro(assets->startScreen, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    }

    const char* title  = "GHOST RUSH";
    const char* prompt = "Press ENTER to start";

    DrawText(title, screenW / 2 - MeasureText(title, 50) / 2, screenH / 2 - 60, 50, WHITE);
    DrawText(prompt, screenW / 2 - MeasureText(prompt, 24) / 2, screenH / 2 + 10, 24, LIGHTGRAY);
}

static void DrawGameOverScreen(const GameState* game) {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    const char* title       = "GHOST RUSH - GAME OVER";
    const char* scoreText   = TextFormat("Final score: %d", game->score);
    const char* closingText = "Closing...";

    DrawText(title, screenW / 2 - MeasureText(title, 50) / 2, screenH / 2 - 70, 50, RED);
    DrawText(scoreText, screenW / 2 - MeasureText(scoreText, 24) / 2, screenH / 2, 24, WHITE);
    DrawText(closingText, screenW / 2 - MeasureText(closingText, 20) / 2, screenH / 2 + 40, 20, LIGHTGRAY);
}

static void DrawWorld(const GameState* game, const GameAssets* assets) {
    // Map background
    if (assets->map.id != 0) {
        Rectangle src = { 0.0f, 0.0f, (float)assets->map.width, (float)assets->map.height };
        Rectangle dst = { 0.0f, 0.0f, MAP_WIDTH, MAP_HEIGHT };
        DrawTexturePro(assets->map, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    }
    else {
        Color groundColor = { 95, 125, 75, 255 };
        Color gridColor   = { 105, 135, 85, 255 };
        DrawRectangle(0, 0, (int)MAP_WIDTH, (int)MAP_HEIGHT, groundColor);
        for (int x = 0; x <= (int)MAP_WIDTH; x += (int)MAP_TILE_SIZE) {
            DrawLine(x, 0, x, (int)MAP_HEIGHT, gridColor);
        }
        for (int y = 0; y <= (int)MAP_HEIGHT; y += (int)MAP_TILE_SIZE) {
            DrawLine(0, y, (int)MAP_WIDTH, y, gridColor);
        }
    }

    // Player & shadow
    float playerHalfW = 0.0f;
    float playerHalfH = 0.0f;
    GetPlayerHalfSize(assets, &playerHalfW, &playerHalfH);

    Color shadowColor = { 30, 40, 25, 100 };
    DrawEllipse((int)game->playerPos.x, (int)(game->playerPos.y + playerHalfH * 0.35f),
                playerHalfW * 0.55f, playerHalfH * 0.25f, shadowColor);

    if (assets->player.id != 0) {
        Rectangle src = { 0.0f, 0.0f, (float)assets->player.width, (float)assets->player.height };
        Rectangle dst = {
            game->playerPos.x - playerHalfW,
            game->playerPos.y - playerHalfH,
            playerHalfW * 2.0f,
            playerHalfH * 2.0f
        };
        DrawTexturePro(assets->player, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    }
    else {
        DrawCircleV(game->playerPos, PLAYER_SIZE / 2.0f, RED);
    }

    // Ghosts
    for (int i = 0; i < game->ghostCount; i++) {
        if (!game->ghostActive[i]) continue;

        Texture2D ghost = assets->ghosts[i % MAX_GHOSTS];
        if (ghost.id != 0) {
            float drawW = ghost.width * GHOST_SCALE;
            float drawH = ghost.height * GHOST_SCALE;
            Rectangle src = { 0.0f, 0.0f, (float)ghost.width, (float)ghost.height };
            Rectangle dst = {
                game->ghostPos[i].x - drawW / 2.0f,
                game->ghostPos[i].y - drawH / 2.0f,
                drawW,
                drawH
            };
            DrawTexturePro(ghost, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else {
            DrawCircleV(game->ghostPos[i], GHOST_RADIUS, PURPLE);
        }
    }

    // Bullet
    if (game->bulletActive) {
        DrawCircleV(game->bulletPos, BULLET_RADIUS, YELLOW);
    }
}

static void DrawHUD(const GameState* game) {
    int panelX = GetScreenWidth() - 230;

    // Reload bar
    float reloadProgress = 1.0f - (game->reloadTimer / RELOAD_DURATION);
    DrawRectangle(20, GetScreenHeight() - 40, 200, 16, DARKGRAY);
    DrawRectangle(20, GetScreenHeight() - 40, (int)(200 * reloadProgress), 16, YELLOW);

    // Stats panel
    DrawRectangle(panelX, 10, 220, 120, BLACK);
    DrawText(TextFormat("Health: %d", game->health), panelX + 10, 20, 20, WHITE);
    DrawText(TextFormat("Level: %d", game->level), panelX + 10, 50, 20, WHITE);
    DrawText(TextFormat("Ghosts: %d", game->ghostCount), panelX + 10, 80, 20, WHITE);
    DrawText(TextFormat("Score: %d", game->score), panelX + 10, 105, 20, WHITE);

    // Debug info (offset below FPS so text doesn't overlap)
    DrawFPS(10, 10);
    DrawText(TextFormat("Player Position: (%.2f, %.2f)", game->playerPos.x, game->playerPos.y),
             10, 35, 20, WHITE);
}

void DrawGame(const GameState* game, const GameAssets* assets) {
    BeginDrawing();
    ClearBackground(BLACK);

    switch (game->screen) {
        case SCREEN_TITLE:
            DrawTitleScreen(assets);
            break;
        case SCREEN_PLAYING:
            BeginMode2D(game->camera);
            DrawWorld(game, assets);
            EndMode2D();
            DrawHUD(game);
            break;
        case SCREEN_GAME_OVER:
            DrawGameOverScreen(game);
            break;
    }

    EndDrawing();
}
