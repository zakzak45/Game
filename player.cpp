#include "player.hpp"

static const float GROUND_Y = 350.0f;
static const float GRAVITY = 0.8f;
static const float JUMP_FORCE = -15.0f;

void InitPlayer(Player& p) {
    p.sprite = LoadTexture("GDash.jpeg");
    p.rect1 = { 100.0f, GROUND_Y, 64.0f, 64.0f };
    p.speedY = 0.0f;
    p.isJumping = false;
}

void UpdatePlayer(Player& p) {
    if ((IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_ENTER)) && !p.isJumping) {
        p.speedY = JUMP_FORCE;
        p.isJumping = true;
    }

    p.rect1.y += p.speedY;
    p.speedY += GRAVITY;

    if (p.rect1.y >= GROUND_Y) {
        p.rect1.y = GROUND_Y;
        p.speedY = 0.0f;
        p.isJumping = false;
    }

    if (p.rect1.x < 0.0f) p.rect1.x = 0.0f;
    if (p.rect1.x + p.rect1.width > 800.0f) p.rect1.x = 800.0f - p.rect1.width;
}

void DrawPlayer(const Player& p) {
    if (p.sprite.id != 0 && p.sprite.width > 0) {
        DrawTextureEx(p.sprite, { p.rect1.x, p.rect1.y }, 0.0f,
                      p.rect1.width / (float)p.sprite.width, WHITE);
    } else {
        DrawRectangleRec(p.rect1, BLUE);
    }
}

void UnloadPlayer(Player& p) {
    if (p.sprite.id != 0) UnloadTexture(p.sprite);
}
