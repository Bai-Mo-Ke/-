#ifndef SPRITE_H
#define SPRITE_H

#include <SDL3/SDL.h>
#include "core/node_2d.h"

/**
 * Sprite 类 —— 继承 Node2D，所有可视对象的基类
 *
 * 提供标准接口：
 *   - update(dt)          — 每帧逻辑更新
 *   - draw(renderer)      — SDL3 绘制
 *   - handleEvent(event)  — SDL3 事件处理（返回 true = 已消费）
 */
class Sprite : public Node2D
{
public:
    Sprite() = default;
    virtual ~Sprite() = default;

    // === 每帧调用 ===
    virtual void update(float deltaTime);                   // 逻辑更新
    virtual void draw(SDL_Renderer* renderer);              // SDL3 绘制
    virtual bool handleEvent(const SDL_Event& event);       // SDL3 事件处理

    // === 数据 ===
    // TODO: 原始图片路径/资源（SDL_Texture*）
    // TODO: 原始大小
    // TODO: 缩放后大小（? 待确认是否实现）
};

#endif // SPRITE_H
