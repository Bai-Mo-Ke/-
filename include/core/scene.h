#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <memory>
#include <algorithm>
#include <SDL3/SDL.h>
#include "core/project.h"

class Sprite;

/**
 * Scene 类 —— 继承 Project，所有界面的基类
 *
 * 管理对象列表，每帧由 GameManager 驱动：
 *   1. handleEvent() → SDL 事件分发
 *   2. onUpdate()     → 逻辑更新
 *   3. onRender()     → 按图层排序后 SDL3 绘制
 *
 * 子类通常只需 addObject() 填充列表即可。
 */
class Scene : public Project {
public:
    Scene() = default;
    explicit Scene(const std::string& name);
    virtual ~Scene() = default;

    // === 生命周期 ===
    virtual void onEnter();
    virtual void onExit();
    virtual void onUpdate(float deltaTime);
    virtual void onRender(SDL_Renderer* renderer);

    // === SDL 事件 ===
    virtual void handleEvent(const SDL_Event& event);

    // === 对象管理 ===
    void addObject(std::shared_ptr<Sprite> obj);
    void removeObject(std::shared_ptr<Sprite> obj);
    void clearObjects();

    // === 状态 ===
    bool isActive() const;
    void setActive(bool active);

protected:
    std::vector<std::shared_ptr<Sprite>> m_objects;

private:
    bool m_active = false;
};

#endif // SCENE_H
