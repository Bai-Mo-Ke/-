#ifndef BUTTON_H
#define BUTTON_H

#include <functional>
#include <string>
#include "core/sprite.h"

/// @brief Button 类 —— 继承 Sprite，可点击的 UI 按钮
///
/// 用法：
/// @code
///   auto btn = std::make_shared<Button>("开始战斗");
///   btn->setSize(200, 60);
///   btn->setPosition(400, 300);
///   btn->setLayer(10);  // UI 层
///   btn->onClick = [&]() { /* 具体功能由实例实现 */ };
///   scene->addChild(btn);  // 或通过 unique_ptr
/// @endcode
///
/// Scene 每帧调用 handleEvent() -> 检测点击 -> 触发 onClick.
class Button : public Sprite
{
public:
    using Callback = std::function<void()>;

    Button() = default;
    explicit Button(const std::string &text);
    virtual ~Button() = default;

    // === 外观 ===
    void setSize(float width, float height);
    float getWidth() const;
    float getHeight() const;

    void setText(const std::string &text);
    const std::string &getText() const;

    // === 回调（具体功能由实例设置） ===
    Callback onClick; // 公开，直接赋值 lambda

    // === 重写 Sprite 接口 ===
    void update(float deltaTime) override;
    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& event) override;

    // === 点击判断 ===
    bool containsPoint(float px, float py) const;
    void press(); // 手动触发（handleEvent 内部也会调用）

private:
    float m_width = 100.0f;
    float m_height = 40.0f;
    std::string m_text;
    bool m_isHovered = false;
    bool m_isPressed = false;
};

#endif // BUTTON_H
