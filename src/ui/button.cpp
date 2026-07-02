#include "ui/button.h"

Button::Button(const std::string& text)
    : m_text(text) {
}

// ============================================================
// 外观
// ============================================================

void Button::setSize(float width, float height) {
    m_width  = width;
    m_height = height;
}

float Button::getWidth() const {
    return m_width;
}

float Button::getHeight() const {
    return m_height;
}

void Button::setText(const std::string& text) {
    m_text = text;
}

const std::string& Button::getText() const {
    return m_text;
}

// ============================================================
// Sprite 接口
// ============================================================

void Button::update(float deltaTime) {
    // TODO: 悬停/按下动画插值
    (void)deltaTime;
}

void Button::draw(SDL_Renderer* renderer) {
    // TODO: SDL3 渲染 — SDL_RenderFillRect 背景 + SDL_RenderRect 边框 + SDL_RenderDebugText 文字
    //   三态颜色：默认灰蓝 → 悬停亮蓝 → 按下深蓝
    (void)renderer;
}

bool Button::handleEvent(const SDL_Event& event) {
    // TODO: SDL_EVENT_MOUSE_MOTION → m_isHovered
    //       SDL_EVENT_MOUSE_BUTTON_DOWN → m_isPressed + press()
    (void)event;
    return false;
}

// ============================================================
// 点击判断
// ============================================================

bool Button::containsPoint(float px, float py) const {
    float x = getX();
    float y = getY();
    return (px >= x && px <= x + m_width &&
            py >= y && py <= y + m_height);
}

void Button::press() {
    if (onClick) {
        onClick();
    }
}
