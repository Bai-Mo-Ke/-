#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <memory>
#include <algorithm>
#include <SDL3/SDL.h>
#include "core/node.h"

class Node2D;

/**
 * Scene 类 —— 继承 Node，Godot 风格场景（节点树根）
 *
 * 不再使用扁平 m_objects 列表，改用 Node 的树结构。
 * 子类在 onEnter() 中通过 addChild() 构建场景内容。
 *
 * 支持叠加：
 *   - m_overlay     : true 时不暂停下层场景
 *   - m_pausesBelow : true 时阻断下层场景 update
 *
 * 典型用法（暂停菜单）：
 *   pauseScene->setOverlay(true);
 *   pauseScene->setPausesBelow(true);
 *   sceneTree->pushScene(std::move(pauseScene));
 */
class Scene : public Node {
public:
    using Node::Node;

    // === 场景栈行为 ===
    bool isOverlay() const;
    void setOverlay(bool overlay);

    bool getPausesBelow() const;
    void setPausesBelow(bool pauses);

    // === 生命周期 ===
    void onEnter() override;
    void onExit() override;

    // === 渲染（按 layer 排序绘制所有 Node2D 子孙） ===
    void onRender(SDL_Renderer* renderer) override;

    // === 状态 ===
    bool isActive() const;
    void setActive(bool active);

private:
    bool m_overlay     = false;
    bool m_pausesBelow = false;
    bool m_active      = false;

    // 收集所有 Node2D 子孙节点
    void collectRenderables(std::vector<Node2D*>& out) const;
    static void collectRenderablesRecursive(Node* node, std::vector<Node2D*>& out);
};

#endif // SCENE_H
