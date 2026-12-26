#include "raylib.h"
#include "player.hpp"
#include "obstacle.hpp"
#include "background.hpp"

#include <fstream>

static const int SCREEN_WIDTH = 800;
static const int SCREEN_HEIGHT = 450;

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Descent");
    SetTargetFPS(60);

    Player player;
    InitPlayer(player);

    Obstacle obstacle;
    InitObstacle(obstacle);

    Background back, mid, fore;
    InitBackground(back, "itachi.png", 60.0f);
    InitBackground(mid, "itachi.png", 54.0f);
    InitBackground(fore, "itachi.png", 120.0f);

    int highScore = 0;
    {
        std::ifstream in("highscore.txt");
        if (in) in >> highScore;
    }

    int frames = 0;
    int score = 0;

    enum State { PLAYING, GAME_OVER };
    State state = PLAYING;

    while (!WindowShouldClose()) {
        if (state == PLAYING) {
            UpdateBackground(back);
            UpdateBackground(mid);
            UpdateBackground(fore);
            UpdateObstacle(obstacle, SCREEN_WIDTH);
            UpdatePlayer(player);

            frames++;
            score = frames / 60;

            if (CheckCollisionRecs(player.rect1, obstacle.rect)) {
                state = GAME_OVER;
                if (score > highScore) {
                    highScore = score;
                    std::ofstream out("highscore.txt");
                    if (out) out << highScore;
                }
            }
        } else {
            if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
                player.rect1 = { 100.0f, 350.0f, 64.0f, 64.0f };
                player.speedY = 0.0f;
                player.isJumping = false;

                obstacle.rect = { 800.0f, 350.0f, 64.0f, 64.0f };
                obstacle.speed = 300.0f;

                frames = 0;
                score = 0;
                state = PLAYING;
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawBackground(back);
        DrawBackground(mid);
        DrawBackground(fore);

        DrawRectangle(0, 414, SCREEN_WIDTH, SCREEN_HEIGHT - 414, DARKGRAY);

        DrawObstacle(obstacle);
        DrawPlayer(player);

        DrawText(TextFormat("Score: %d", score), 10, 10, 20, BLACK);
        DrawText(TextFormat("High Score: %d", highScore), 10, 35, 20, DARKGRAY);

        if (state == GAME_OVER) {
            const char* msg = "Game Over";
            DrawText(msg, SCREEN_WIDTH / 2 - MeasureText(msg, 40) / 2,
                     SCREEN_HEIGHT / 2 - 30, 40, RED);
            const char* hint = "Press R or SPACE to restart";
            DrawText(hint, SCREEN_WIDTH / 2 - MeasureText(hint, 20) / 2,
                     SCREEN_HEIGHT / 2 + 20, 20, BLACK);
        }

        EndDrawing();
    }

    UnloadBackground(back);
    UnloadBackground(mid);
    UnloadBackground(fore);
    UnloadPlayer(player);
    UnloadObstacle(obstacle);

    CloseWindow();
    return 0;
}
