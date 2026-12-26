#include "background.hpp"

void InitBackground(Background& bg, const char* path, float speed) {
    bg.image = LoadTexture(path);
    bg.scroll = 0.0f;
    bg.speed = speed;
}

void UpdateBackground(Background& bg) {
    bg.scroll -= bg.speed * GetFrameTime();
    if (bg.image.width > 0 && bg.scroll <= -(float)(bg.image.width * 2)) {
        bg.scroll = 0.0f;
    }
}

void DrawBackground(const Background& bg) {
    if (bg.image.id == 0) return;
    DrawTextureEx(bg.image, { bg.scroll, 20.0f }, 0.0f, 2.0f, WHITE);
    DrawTextureEx(bg.image, { (float)(bg.image.width * 2) + bg.scroll, 20.0f }, 0.0f, 2.0f, WHITE);
}

void UnloadBackground(Background& bg) {
    if (bg.image.id != 0) UnloadTexture(bg.image);
}
