#include <math.h>
#include "raylib.h"

#define PLAYER_SPEED 400.0f
#define PLAYER_SIZE 30.0f
#define PLAYER_SCALE 0.5f
#define MAP_WIDTH 3000.0f
#define MAP_HEIGHT 1500.0f
#define MAP_TILE_SIZE 100.0f
// C:\Users\nickm\Desktop\game project 2026\fighters\assets






int main(void) {
	const int windowWidth = 800;
	const int windowHeight = 450;
	
	SetConfigFlags(FLAG_FULLSCREEN_MODE);
	InitWindow(windowWidth, windowHeight, "Ghost Rush");
	SetTargetFPS(240);

	//player stats
	int health = 100;
	int score = 0;
	float damageCooldown = 0.0f;

    //levels/ghost
	int level = 1;
	const float ghostStartSpeed = 80.0f;
	const float ghostSpeedPerLevel = 12.0f;
	float ghostSpeed = ghostStartSpeed + (level - 1) * ghostSpeedPerLevel;
	int ghostCount = 2 + level;
	if (ghostCount > 8) ghostCount = 8;
	bool ghostActive[8] = { true, true, true, true, true, true, true, true };

	//bullets/reload
	const float bulletSpeed = 1400.0f;
	bool bulletActive = false;
	const float reloadDuration = 1.0f;
	float reloadTimer = 0.0f;
	
	int panelX = GetScreenWidth() - 230;

	bool gameStarted = false;
	bool gameended = false;
	float gameOverTimer = 3.0f;
	const float screenWidth = (float)GetScreenWidth();
	const float screenHeight = (float)GetScreenHeight();

	// vector2 for player position, aim direction, bullet position, bullet direction, and ghost positions
	Vector2 playerPosition = { 1500, 525 };
	Vector2 aimDirection = { 1.0f, 0.0f }; 
	Vector2 bulletPosition = { 0.0f, 0.0f };
	Vector2 bulletDirection = { 1.0f, 0.0f };
	Vector2 ghostPosition[8] = { 0 };

	//textures
	Texture2D mapTexture = { 0 };


	//assets
	if (FileExists("assets/game.image.png")) {
		mapTexture = LoadTexture("assets/game.image.png");
	}
	else {
		TraceLog(LOG_WARNING, "Map image not found: add your image at assets/game.image.png");
	}


	//ghosts
	Texture2D ghostTextures[8] = { 0 };

	const char* ghostFiles[8] = {
	"assets/ghost1.png", "assets/ghost2.png",
	"assets/ghost3.png", "assets/ghost4.png",
	"assets/ghost5.png", "assets/ghost6.png",
	"assets/ghost7.png", "assets/ghost8.png"
	};
	for (int i = 0; i < 8; i++) {
		if (FileExists(ghostFiles[i])) {
			ghostTextures[i] = LoadTexture(ghostFiles[i]);
		}
		else {
			TraceLog(LOG_WARNING, "Missing ghost image: %s", ghostFiles[i]);
		}
		if (i % 2 == 0) {
			ghostPosition[i].x = 31.0f;
		}
		else {
			ghostPosition[i].x = MAP_WIDTH - 31.0f;
		}
		ghostPosition[i].y = (float)GetRandomValue(484, 968);
	}

	Texture2D startScreenTexture = { 0 };
	if (FileExists("assets/startscreen.png")) {
		startScreenTexture = LoadTexture("assets/startscreen.png");
	}
	else {
		TraceLog(LOG_WARNING, "Start screen image not found: add your image at assets/startscreen.png");
	}


	Texture2D playerTexture = { 0 };
	if (FileExists("assets/player.png")) {
		playerTexture = LoadTexture("assets/player.png");
	}
	else {
		TraceLog(LOG_WARNING, "Sprite not found: add your image at assets/player.png");
	}



	Camera2D camera = { 0 };
	camera.offset.x = screenWidth / 2.0f;
	camera.offset.y = screenHeight / 2.0f;
	camera.rotation = 0.0f;
	camera.zoom = 1.0f;

	while (WindowShouldClose() == false) {
		if (gameended) {
			gameOverTimer -= GetFrameTime();
			if (gameOverTimer <= 0.0f) break;
		}

		if (gameStarted && !gameended) {
			float dt = GetFrameTime();

			for (int i = 0; i < ghostCount; i++) {
				if (!ghostActive[i]) continue;

				float dx = playerPosition.x - ghostPosition[i].x;
				float dy = playerPosition.y - ghostPosition[i].y;
				float distance = sqrtf(dx * dx + dy * dy);

				if (distance > 0.0f) {
					ghostPosition[i].x += dx / distance * ghostSpeed * dt;
					ghostPosition[i].y += dy / distance * ghostSpeed * dt;
				}
			}

			if (damageCooldown > 0.0f) {
				damageCooldown -= dt;
			}
		}

		//controls
		Vector2 direction = { 0.0f, 0.0f };
		if (IsKeyDown(KEY_D)) direction.x += 1.0f;
		if (IsKeyDown(KEY_A)) direction.x -= 1.0f;
		if (IsKeyDown(KEY_S)) direction.y += 1.0f;
		if (IsKeyDown(KEY_W)) direction.y -= 1.0f;
		if (!gameStarted && IsKeyPressed(KEY_ENTER)) {
			gameStarted = true;
		}
		

		//shooting
		

		if (direction.x != 0.0f || direction.y != 0.0f) {
			float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
			direction.x /= length;
			direction.y /= length;

			aimDirection = direction;
		}

		if (bulletActive && !gameended) {
			bulletPosition.x += bulletDirection.x * bulletSpeed * GetFrameTime();
			bulletPosition.y += bulletDirection.y * bulletSpeed * GetFrameTime();

			for (int j = 0; j < ghostCount && bulletActive; j++) {
				if (ghostActive[j] &&
					CheckCollisionCircles(bulletPosition, 6.0f, ghostPosition[j], 24.0f)) {
					bulletActive = false;
					ghostActive[j] = false;
					score += 10;
				}
			}

			if (bulletPosition.x < 0 || bulletPosition.x > MAP_WIDTH ||
				bulletPosition.y < 0 || bulletPosition.y > MAP_HEIGHT) {
				bulletActive = false;
			}
		}




		if (!gameended && (direction.x != 0.0f || direction.y != 0.0f)) {
			float directionLength = sqrtf(direction.x * direction.x + direction.y * direction.y);
			direction.x /= directionLength;
			direction.y /= directionLength;
			playerPosition.x += direction.x * PLAYER_SPEED * GetFrameTime();
			playerPosition.y += direction.y * PLAYER_SPEED * GetFrameTime();
		}
		//player boundary checks
		float playerHalfWidth = playerTexture.id != 0
			? playerTexture.width * PLAYER_SCALE / 2.0f : PLAYER_SIZE / 2.0f;
		float playerHalfHeight = playerTexture.id != 0
			? playerTexture.height * PLAYER_SCALE / 2.0f : PLAYER_SIZE / 2.0f;
		if (playerPosition.y < 484.0f) playerPosition.y = 484.0f;
		if (playerPosition.y > 968.0f) playerPosition.y = 968.0f;
		if (playerPosition.y < playerHalfHeight) playerPosition.y = playerHalfHeight;
		if (playerPosition.y > MAP_HEIGHT - playerHalfHeight) playerPosition.y = MAP_HEIGHT - playerHalfHeight;
		if (playerPosition.x < 31) playerPosition.x = 31;
		if (playerPosition.x > MAP_WIDTH - playerHalfWidth) playerPosition.x = MAP_WIDTH - playerHalfWidth;
		if (playerPosition.x < playerHalfHeight) playerPosition.x = playerHalfHeight;

		//ghost boundary checks
		for (int j = 0; j < 8; j++) {
			if (ghostPosition[j].y < 484.0f) ghostPosition[j].y = 484.0f;
			if (ghostPosition[j].y > 968.0f) ghostPosition[j].y = 968.0f;
			if (ghostPosition[j].y < playerHalfHeight) ghostPosition[j].y = playerHalfHeight;
			if (ghostPosition[j].y > MAP_HEIGHT - playerHalfHeight) ghostPosition[j].y = MAP_HEIGHT - playerHalfHeight;
			if (ghostPosition[j].x < 31) ghostPosition[j].x = 31;
			if (ghostPosition[j].x > MAP_WIDTH - playerHalfWidth) ghostPosition[j].x = MAP_WIDTH - playerHalfWidth;
			if (ghostPosition[j].x < playerHalfHeight) ghostPosition[j].x = playerHalfHeight;
		}




		//camera
		camera.target = playerPosition;

		float halfViewWidth = screenWidth / (2.0f * camera.zoom);
		float halfViewHeight = screenHeight / (2.0f * camera.zoom);

		if (MAP_WIDTH > halfViewWidth * 2.0f) {
			if (camera.target.x < halfViewWidth) camera.target.x = halfViewWidth;
			if (camera.target.x > MAP_WIDTH - halfViewWidth) camera.target.x = MAP_WIDTH - halfViewWidth;
		}

		else camera.target.x = MAP_WIDTH / 2.0f;
		if (MAP_HEIGHT > halfViewHeight * 2.0f) {
			if (camera.target.y < halfViewHeight) camera.target.y = halfViewHeight;
			if (camera.target.y > MAP_HEIGHT - halfViewHeight) camera.target.y = MAP_HEIGHT - halfViewHeight;
		}

		else camera.target.y = MAP_HEIGHT / 2.0f;

BeginDrawing();
	ClearBackground(BLACK);

		if (!gameStarted) {
			if (startScreenTexture.id != 0) {
				Rectangle source = {
					0.0f, 0.0f,
					(float)startScreenTexture.width,
					(float)startScreenTexture.height
				};
				Rectangle destination = {
					0.0f, 0.0f,
					(float)GetScreenWidth(),
					(float)GetScreenHeight()
				};
				Vector2 origin = { 0.0f, 0.0f };

				DrawTexturePro(startScreenTexture, source, destination, origin, 0.0f, WHITE);
			}
			const char* title = "GHOST RUSH";
			const char* prompt = "Press ENTER to start";

			DrawText(title,
				GetScreenWidth() / 2 - MeasureText(title, 50) / 2,
				GetScreenHeight() / 2 - 60, 50, WHITE);

			DrawText(prompt,
				GetScreenWidth() / 2 - MeasureText(prompt, 24) / 2,
				GetScreenHeight() / 2 + 10, 24, LIGHTGRAY);
		}
		else if (gameended) {
			const char* title = "GHOST RUSH - GAME OVER";
			const char* scoreText = TextFormat("Final score: %d", score);
			const char* closingText = "Closing...";

			DrawText(title,
				GetScreenWidth() / 2 - MeasureText(title, 50) / 2,
				GetScreenHeight() / 2 - 70, 50, RED);
			DrawText(scoreText,
				GetScreenWidth() / 2 - MeasureText(scoreText, 24) / 2,
				GetScreenHeight() / 2, 24, WHITE);
			DrawText(closingText,
				GetScreenWidth() / 2 - MeasureText(closingText, 20) / 2,
				GetScreenHeight() / 2 + 40, 20, LIGHTGRAY);
		}
		else {
			BeginMode2D(camera);
			

			if (mapTexture.id != 0) {
				Rectangle source = { 0.0f, 0.0f, (float)mapTexture.width, (float)mapTexture.height };
				Rectangle destination = { 0.0f, 0.0f, MAP_WIDTH, MAP_HEIGHT };
				Vector2 origin = { 0.0f, 0.0f };
				DrawTexturePro(mapTexture, source, destination, origin, 0.0f, WHITE);
			}

			else {
				Color groundColor = { 95, 125, 75, 255 };
				Color gridColor = { 105, 135, 85, 255 };
				DrawRectangle(0, 0, (int)MAP_WIDTH, (int)MAP_HEIGHT, groundColor);
				for (int x = 0; x <= (int)MAP_WIDTH; x += (int)MAP_TILE_SIZE) {
					DrawLine(x, 0, x, (int)MAP_HEIGHT, gridColor);
				}
				for (int y = 0; y <= (int)MAP_HEIGHT; y += (int)MAP_TILE_SIZE) {
					DrawLine(0, y, (int)MAP_WIDTH, y, gridColor);
				}
			}

			Color shadowColor = { 30, 40, 25, 100 };
			DrawEllipse((int)playerPosition.x, (int)(playerPosition.y + playerHalfHeight * 0.35f),
				playerHalfWidth * 0.55f, playerHalfHeight * 0.25f, shadowColor);
			if (playerTexture.id != 0) {
				Rectangle playerSource = {
					0.0f, 0.0f, (float)playerTexture.width, (float)playerTexture.height
				};
				Rectangle playerDestination = {
					playerPosition.x - playerHalfWidth,
					playerPosition.y - playerHalfHeight,
					playerHalfWidth * 2.0f,
					playerHalfHeight * 2.0f
				};
				Vector2 playerOrigin = { 0.0f, 0.0f };
				DrawTexturePro(playerTexture, playerSource, playerDestination,
					playerOrigin, 0.0f, WHITE);
			}
			else {
				DrawCircleV(playerPosition, PLAYER_SIZE / 2.0f, RED);
			}
		

			//ghosts
			for (int i = 0; i < ghostCount; i++) {
				if (!ghostActive[i]) continue;

				Texture2D ghost = ghostTextures[i % 8];
				if (ghost.id != 0) {
					float drawWidth = ghost.width * 0.5f;
					float drawHeight = ghost.height * 0.5f;
					Rectangle source = { 0, 0, (float)ghost.width, (float)ghost.height };
					Rectangle destination = {
						ghostPosition[i].x - drawWidth / 2.0f,
						ghostPosition[i].y - drawHeight / 2.0f,
						drawWidth,
						drawHeight
					};
					Vector2 origin = { 0, 0 };
					DrawTexturePro(ghost, source, destination, origin, 0.0f, WHITE);
				}
			}

			int activeGhosts = 0;
			for (int i = 0; i < ghostCount; i++) {
				if (ghostActive[i]) activeGhosts++;
			}

			if (activeGhosts == 0) {
				level++;

				ghostCount = 2 + level;
				if (ghostCount > 8) ghostCount = 8;

				ghostSpeed = ghostStartSpeed + (level - 1) * ghostSpeedPerLevel;

				for (int i = 0; i < ghostCount; i++) {
					if (i % 2 == 0) {
						ghostPosition[i].x = 31.0f;
					}
					else {
						ghostPosition[i].x = MAP_WIDTH - 31.0f;
					}
					ghostPosition[i].y = (float)GetRandomValue(484, 968);
					ghostActive[i] = true;
				}
			}

			if (gameStarted && damageCooldown <= 0.0f) {
				for (int i = 0; i < ghostCount; i++) {
					float playerCollisionRadius = playerHalfWidth > playerHalfHeight
						? playerHalfWidth : playerHalfHeight;
					if (ghostActive[i] &&
						CheckCollisionCircles(playerPosition, playerCollisionRadius,
							ghostPosition[i], 24.0f)) {
						health -= 5;
						if (health < 0) health = 0;

						if (health == 0) {
							gameended = true;
						}
						damageCooldown = 0.5f;
						break;
					}
				}
			}
			

			//shooting
			if (!gameended && IsKeyPressed(KEY_SPACE) && !bulletActive && reloadTimer <= 0.0f) {
				bulletPosition = playerPosition;
				bulletDirection = aimDirection;
				bulletActive = true;
				reloadTimer = reloadDuration;
			}
			 
			if (bulletActive) {
				DrawCircleV(bulletPosition, 6.0f, YELLOW);
			}

			if (reloadTimer > 0.0f) {
				reloadTimer -= GetFrameTime();
				if (reloadTimer < 0.0f) reloadTimer = 0.0f;
			}

			EndMode2D();

			//reload bar
			float reloadProgress = 1.0f - reloadTimer / reloadDuration;
			DrawRectangle(20, GetScreenHeight() - 40, 200, 16, DARKGRAY);
			DrawRectangle(20, GetScreenHeight() - 40,
				(int)(200 * reloadProgress), 16, YELLOW);

			//stats
			DrawRectangle(panelX, 10, 220, 120, BLACK);
			DrawText(TextFormat("Health: %d", health), panelX + 10, 20, 20, WHITE);
			DrawText(TextFormat("Level: %d", level), panelX + 10, 50, 20, WHITE);
			DrawText(TextFormat("Ghosts: %d", ghostCount), panelX + 10, 80, 20, WHITE);
			DrawText(TextFormat("Score: %d", score), panelX + 10, 105, 20, WHITE);

			//debugging
			DrawText(TextFormat("Player Position: (%.2f, %.2f)", playerPosition.x, playerPosition.y), 10, 10, 20, WHITE);

			DrawFPS(10, 10);
		}

		EndDrawing();
	}

	if (mapTexture.id != 0) UnloadTexture(mapTexture);
	if (startScreenTexture.id != 0) UnloadTexture(startScreenTexture);
	if (playerTexture.id != 0) UnloadTexture(playerTexture);
	CloseWindow();
	return 0;
}