#include <math.h>
#include "raylib.h"

#define PLAYER_SPEED 400.0f
#define PLAYER_SIZE 64.0f
#define MAP_WIDTH 4000.0f
#define MAP_HEIGHT 3000.0f
#define MAP_TILE_SIZE 100.0f
// "C:\Users\nickm\Desktop\game project 2026\game\Project1\assets\game.image.png"

int main(void) {
	const int windowWidth = 800;
	const int windowHeight = 450;

	SetConfigFlags(FLAG_FULLSCREEN_MODE);
	InitWindow(windowWidth, windowHeight, "GAME");
	SetTargetFPS(240);

	int health = 100;
	int level = 1;
	int panelX = GetScreenWidth() - 230;
	bool gameStarted = false;

	const float screenWidth = (float)GetScreenWidth();
	const float screenHeight = (float)GetScreenHeight();
	Vector2 playerPosition = { MAP_WIDTH / 2.0f, MAP_HEIGHT / 2.0f };

	Texture2D mapTexture = { 0 };

	if (FileExists("assets\game.image.png")) {
		mapTexture = LoadTexture("assets\game.image.png");
	}
	else {
		TraceLog(LOG_WARNING, "Map image not found: add your image atassets\game.image.png");
	}

	Texture2D playerTexture = { 0 };
	if (FileExists("assets/player.png")) {
		playerTexture = LoadTexture("assets/player.png");
	}
	else {
		TraceLog(LOG_WARNING, "Sprite not found: add your image at assets/player.png");
	}



	Camera2D camera = { 0 };
	camera.offset = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
	camera.rotation = 0.0f;
	camera.zoom = 1.0f;

	while (WindowShouldClose() == false) {
		Vector2 direction = { 0.0f, 0.0f };
		if (IsKeyDown(KEY_D)) direction.x += 1.0f;
		if (IsKeyDown(KEY_A)) direction.x -= 1.0f;
		if (IsKeyDown(KEY_S)) direction.y += 1.0f;
		if (IsKeyDown(KEY_W)) direction.y -= 1.0f;
		if (!gameStarted && IsKeyPressed(KEY_ENTER)) {
			gameStarted = true;
		}

		if (direction.x != 0.0f || direction.y != 0.0f) {
			float directionLength = sqrtf(direction.x * direction.x + direction.y * direction.y);
			direction.x /= directionLength;
			direction.y /= directionLength;
			playerPosition.x += direction.x * PLAYER_SPEED * GetFrameTime();
			playerPosition.y += direction.y * PLAYER_SPEED * GetFrameTime();
		}

		float playerHalfWidth = playerTexture.id != 0 ? playerTexture.width / 2.0f : PLAYER_SIZE / 2.0f;
		float playerHalfHeight = playerTexture.id != 0 ? playerTexture.height / 2.0f : PLAYER_SIZE / 2.0f;
		if (playerPosition.x < playerHalfWidth) playerPosition.x = playerHalfWidth;
		if (playerPosition.x > MAP_WIDTH - playerHalfWidth) playerPosition.x = MAP_WIDTH - playerHalfWidth;
		if (playerPosition.y < playerHalfHeight) playerPosition.y = playerHalfHeight;
		if (playerPosition.y > MAP_HEIGHT - playerHalfHeight) playerPosition.y = MAP_HEIGHT - playerHalfHeight;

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

			const char* title = "MY GAME";
			const char* prompt = "Press ENTER to start";

			DrawText(title,
				GetScreenWidth() / 2 - MeasureText(title, 50) / 2,
				GetScreenHeight() / 2 - 60, 50, WHITE);

			DrawText(prompt,
				GetScreenWidth() / 2 - MeasureText(prompt, 24) / 2,
				GetScreenHeight() / 2 + 10, 24, LIGHTGRAY);
		}
		else {
			BeginMode2D(camera);

			if (mapTexture.id != 0) {
				Rectangle source = { 0.0f, 0.0f, (float)mapTexture.width, (float)mapTexture.height };
				Rectangle destination = { 0.0f, 0.0f, MAP_WIDTH, MAP_HEIGHT };
				DrawTexturePro(mapTexture, source, destination, (Vector2) { 0.0f, 0.0f }, 0.0f, WHITE);
			}
			else {
				DrawRectangle(0, 0, (int)MAP_WIDTH, (int)MAP_HEIGHT, (Color) { 95, 125, 75, 255 });
				for (int x = 0; x <= (int)MAP_WIDTH; x += (int)MAP_TILE_SIZE) {
					DrawLine(x, 0, x, (int)MAP_HEIGHT, (Color) { 105, 135, 85, 255 });
				}
				for (int y = 0; y <= (int)MAP_HEIGHT; y += (int)MAP_TILE_SIZE) {
					DrawLine(0, y, (int)MAP_WIDTH, y, (Color) { 105, 135, 85, 255 });
				}
			}

			DrawEllipse((int)playerPosition.x, (int)(playerPosition.y + playerHalfHeight * 0.35f),
				playerHalfWidth * 0.55f, playerHalfHeight * 0.25f, (Color) { 30, 40, 25, 100 });
			if (playerTexture.id != 0) {
				DrawTexture(playerTexture, (int)(playerPosition.x - playerHalfWidth),
					(int)(playerPosition.y - playerHalfHeight), WHITE);
			}
			else {
				DrawCircleV(playerPosition, PLAYER_SIZE / 2.0f, RED);
			}


			EndMode2D();

			DrawRectangle(panelX, 10, 220, 80, BLACK);
			DrawText(TextFormat("Health: %d", health), panelX + 10, 20, 20, WHITE);
			DrawText(TextFormat("Level: %d", level), panelX + 10, 50, 20, WHITE);


			DrawFPS(10, 10);
		}

		EndDrawing();
	}

	if (mapTexture.id != 0) UnloadTexture(mapTexture);
	if (playerTexture.id != 0) UnloadTexture(playerTexture);
	CloseWindow();
	return 0;
}