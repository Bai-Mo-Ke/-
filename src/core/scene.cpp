#include "core/scene.h"
#include "core/node_2d.h"
#include <algorithm>
#include <functional>

// ============================================================
// 场景栈行为
// ============================================================

bool Scene::isOverlay() const {
    return m_overlay;
}

void Scene::setOverlay(bool overlay) {
    m_overlay = overlay;
}

bool Scene::getPausesBelow() const {
    return m_pausesBelow;
}

void Scene::setPausesBelow(bool pauses) {
    m_pausesBelow = pauses;
}

// ============================================================
// 状态
// ============================================================

bool Scene::isActive() const {
    return m_active;
}

void Scene::setActive(bool active) {
    m_active = active;
}

// ============================================================
// 生命周期
// ============================================================

void Scene::onEnter() {
    m_active = true;
    // 子类重写：在这里通过 addChild() 构建场景内容
}

void Scene::onExit() {
    m_active = false;
    // 子类重写：清理场景资源
    // 注意：子节点会由 Node::propagateExit() 自动递归调用 onExit()
}

// ============================================================
// 渲染（按 layer 排序绘制所有 Node2D 子孙）
// ============================================================

void Scene::collectRenderables(std::vector<Node2D*>& out) const {
    std::function<void(const Node*)> collect = [&](const Node* node) {
        if (!node->isActive()) return;

        if (auto* n2d = dynamic_cast<Node2D*>(const_cast<Node*>(node))) {
            out.push_back(n2d);
        }

        for (auto* child : node->getChildren()) {
            collect(child);
        }
    };
    collect(this);
}

void Scene::onRender(SDL_Renderer* renderer) {
    // 收集所有 Node2D 子孙
    std::vector<Node2D*> renderables;
    collectRenderables(renderables);

    // 按全局图层稳定排序
    std::stable_sort(renderables.begin(), renderables.end(),
        [](const Node2D* a, const Node2D* b) {
            return a->getGlobalLayer() < b->getGlobalLayer();
        });

    // 逐一绘制
    for (auto* node : renderables) {
        node->draw(renderer);
    }
}
