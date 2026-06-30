#include "core/sprite.h"

void Sprite::update(float deltaTime) {
    (void)deltaTime;
}

void Sprite::draw(SDL_Renderer* renderer) {
    (void)renderer;
    // 子类重写
}

void Sprite::handleEvent(const SDL_Event& event) {
    (void)event;
    // 子类重写（碰撞检测 / 交互检测 / 点击检测）
}
