#ifndef CONFIG_H
#define CONFIG_H

// Window settings
#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 450
#define TARGET_FPS    240

// Map dimensions
#define MAP_WIDTH     3000.0f
#define MAP_HEIGHT    1500.0f
#define MAP_TILE_SIZE 100.0f

// Playable area bounds
#define PLAY_AREA_TOP    484.0f
#define PLAY_AREA_BOTTOM 968.0f
#define SPAWN_MARGIN_X   31.0f

// Player settings
#define PLAYER_SPEED           400.0f
#define PLAYER_SIZE            30.0f
#define PLAYER_SCALE           0.5f
#define PLAYER_START_X         1500.0f
#define PLAYER_START_Y         525.0f
#define PLAYER_MAX_HEALTH      100
#define PLAYER_DAMAGE_PER_HIT  5
#define PLAYER_DAMAGE_COOLDOWN 0.5f

// Ghost / wave settings
#define MAX_GHOSTS            8
#define GHOST_BASE_COUNT      2
#define GHOST_START_SPEED     80.0f
#define GHOST_SPEED_PER_LEVEL 12.0f
#define GHOST_RADIUS          24.0f
#define GHOST_SCALE           0.5f
#define GHOST_SCORE_VALUE     10

// Bullet / weapon settings
#define BULLET_SPEED    1400.0f
#define BULLET_RADIUS   6.0f
#define RELOAD_DURATION 1.0f

// Game flow
#define GAME_OVER_DURATION 3.0f

#endif
