#include "ui/button.h"
#include <algorithm>

Button::Button(const std::string& text)
    : m_text(text) {
}

// === 外观 ===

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

// === Sprite 接口 ===

void Button::update(float deltaTime) {
    // 悬停/按下颜色平滑过渡
    float target = m_isPressed ? 1.0f : (m_isHovered ? 0.5f : 0.0f);
    float speed  = 8.0f;
    if (m_animState < target) {
        m_animState = std::min(m_animState + speed * deltaTime, target);
    } else if (m_animState > target) {
        m_animState = std::max(m_animState - speed * deltaTime, target);
    }
}

void Button::draw(SDL_Renderer* renderer) {
    if (!renderer) return;

    float x = getX();
    float y = getY();

    SDL_FRect rect = { x, y, m_width, m_height };

    // 背景色：动画插值（默认 → 悬停 → 按下）
    Uint8 r = static_cast<Uint8>(50  + m_animState * 30);
    Uint8 g = static_cast<Uint8>(50  + m_animState * 30);
    Uint8 b = static_cast<Uint8>(70  + m_animState * 50);
    SDL_SetRenderDrawColor(renderer, r, g, b, 255);
    SDL_RenderFillRect(renderer, &rect);

    // 边框（按下时加亮）
    if (m_animState > 0.4f) {
        SDL_SetRenderDrawColor(renderer, 220, 220, 255, 255);
    } else {
        SDL_SetRenderDrawColor(renderer, 180, 180, 200, 255);
    }
    SDL_RenderRect(renderer, &rect);

    // 文字（SDL3 debug text，后续换 SDL_ttf）
    if (!m_text.empty()) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDebugText(renderer,
                            x + m_width  / 2.0f - (m_text.size() * 4.0f),
                            y + m_height / 2.0f - 6.0f,
                            m_text.c_str());
    }
}

void Button::handleEvent(const SDL_Event& event) {
    float mx = 0.0f, my = 0.0f;

    switch (event.type) {
        case SDL_EVENT_MOUSE_MOTION:
            mx = event.motion.x;
            my = event.motion.y;
            m_isHovered = containsPoint(mx, my);
            break;

        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (event.button.button == SDL_BUTTON_LEFT) {
                mx = event.button.x;
                my = event.button.y;
                if (containsPoint(mx, my)) {
                    m_isPressed = true;
                }
            }
            break;

        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (event.button.button == SDL_BUTTON_LEFT && m_isPressed) {
                mx = event.button.x;
                my = event.button.y;
                if (containsPoint(mx, my)) {
                    press();  // 在按钮内释放 → 触发回调
                }
                m_isPressed = false;
            }
            break;

        default:
            break;
    }
}

// === 点击判断 ===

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
