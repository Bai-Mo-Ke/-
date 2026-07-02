#include "core/sprite.h"

void Sprite::update(float deltaTime) {
    // TODO: 子类重写 — 逻辑更新
    (void)deltaTime;
}

void Sprite::draw(SDL_Renderer* renderer) {
    // TODO: 子类重写 — SDL3 绘制
    (void)renderer;
}

bool Sprite::handleEvent(const SDL_Event& event) {
    // TODO: 子类重写 — SDL3 事件处理
    // 返回 true = 事件已消费
    (void)event;
    return false;
}
