#include "core/scene.h"
#include "core/node_2d.h"
#include <algorithm>

// ============================================================
// 场景栈行为
// ============================================================

bool Scene::isOverlay() const           { return m_overlay; }
void Scene::setOverlay(bool v)          { m_overlay = v; }
bool Scene::getPausesBelow() const       { return m_pausesBelow; }
void Scene::setPausesBelow(bool v)      { m_pausesBelow = v; }

bool Scene::isActive() const            { return m_active; }
void Scene::setActive(bool v)           { m_active = v; }

// ============================================================
// 生命周期
// ============================================================

void Scene::onEnter()  { m_active = true; }
void Scene::onExit()   { m_active = false; }

// ============================================================
// 渲染
// ============================================================

void Scene::onRender(SDL_Renderer* renderer) {
    std::vector<Node2D*> renderables;
    collectRenderables(renderables);

    std::stable_sort(renderables.begin(), renderables.end(),
        [](const Node2D* a, const Node2D* b) {
            return a->getGlobalLayer() < b->getGlobalLayer();
        });

    for (auto* node : renderables)
        node->draw(renderer);
}

void Scene::collectRenderables(std::vector<Node2D*>& out) const {
    auto* self = const_cast<Scene*>(this);
    collectRenderablesRecursive(self, out);
}

void Scene::collectRenderablesRecursive(Node* node, std::vector<Node2D*>& out) {
    if (!node->isActive() || !node->isVisible()) return;
    if (auto* n2d = dynamic_cast<Node2D*>(node))
        out.push_back(n2d);
    for (auto* child : node->getChildren())
        collectRenderablesRecursive(child, out);
}
