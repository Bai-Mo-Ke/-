#ifndef BUTTON_H
#define BUTTON_H

#include <functional>
#include <string>
#include <SDL3/SDL.h>
#include "core/sprite.h"

/**
 * Button 类 —— 继承 Sprite，SDL3 驱动的可点击按钮
 *
 * 生命周期：
 *   MOUSE_MOTION   → 更新 m_isHovered
 *   MOUSE_BUTTON_DOWN（命中） → m_isPressed = true（视觉反馈）
 *   MOUSE_BUTTON_UP（命中）   → 触发 onClick + 复位
 *
 * 用法：
 *   auto btn = std::make_shared<Button>("开始战斗");
 *   btn->setSize(200, 60);
 *   btn->setPosition(400, 300);
 *   btn->setLayer(10);
 *   btn->onClick = [&]() { /* 实例决定功能 */ };
 *   scene->addObject(btn);
 */
class Button : public Sprite {
public:
    using Callback = std::function<void()>;

    Button() = default;
    explicit Button(const std::string& text);
    virtual ~Button() = default;

    // === 外观 ===
    void setSize(float width, float height);
    float getWidth()  const;
    float getHeight() const;

    void setText(const std::string& text);
    const std::string& getText() const;

    // === 回调（具体功能由实例设置） ===
    Callback onClick;

    // === 重写 Sprite 接口 ===
    void update(float deltaTime) override;
    void draw(SDL_Renderer* renderer) override;
    void handleEvent(const SDL_Event& event) override;

    // === 点击判断 ===
    bool containsPoint(float px, float py) const;

private:
    void press();  // 触发 onClick

    float       m_width     = 100.0f;
    float       m_height    = 40.0f;
    std::string m_text;

    bool  m_isHovered = false;
    bool  m_isPressed = false;
    float m_animState = 0.0f;   // 0=默认  0.5=悬停  1.0=按下（插值过渡）
};

#endif // BUTTON_H
