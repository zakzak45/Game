#include "obstacle.hpp"

static const float GROUND_Y = 350.0f;

void InitObstacle(Obstacle& o) {
    o.sprite = LoadTexture("enemy.png");
    o.rect = { 800.0f, GROUND_Y, 64.0f, 64.0f };
    o.speed = 300.0f;
}

void UpdateObstacle(Obstacle& o, int screenWidth) {
    o.rect.x -= o.speed * GetFrameTime();

    if (o.rect.x + o.rect.width < 0.0f) {
        o.rect.x = (float)screenWidth;
        int h = GetRandomValue(40, 90);
        o.rect.height = (float)h;
        o.rect.y = GROUND_Y + 64.0f - o.rect.height;
        if (o.speed < 600.0f) o.speed += 5.0f;
    }
}

void DrawObstacle(const Obstacle& o) {
    if (o.sprite.id != 0 && o.sprite.width > 0) {
        DrawTextureEx(o.sprite, { o.rect.x, o.rect.y }, 0.0f,
                      o.rect.width / (float)o.sprite.width, WHITE);
    } else {
        DrawRectangleRec(o.rect, RED);
    }
}

void UnloadObstacle(Obstacle& o) {
    if (o.sprite.id != 0) UnloadTexture(o.sprite);
}
