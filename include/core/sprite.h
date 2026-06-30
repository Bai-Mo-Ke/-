#ifndef SPRITE_H
#define SPRITE_H

#include <SDL3/SDL.h>
#include "core/project.h"

/**
 * Sprite 类 —— 继承 Project，所有可视对象的基类
 * 提供标准接口：update（更新）、draw（SDL3 实现绘制）、check 事件处理（）
 */
class Sprite : public Project
{
public:
    Sprite() = default;
    virtual ~Sprite() = default;

    // === 每帧调用 ===
    virtual void update(float deltaTime);             // 逻辑更新
    virtual void draw(int viewWidth, int viewHeight); // SDL3 绘制
    virtual void check();                             // SDL3 事件处理

    // === 数据 ===
    // TODO: 原始图片路径/资源（SDL_Texture*）
    // TODO: 原始大小
    // TODO: 缩放后大小（? 待确认是否实现）
};

#endif // SPRITE_H
