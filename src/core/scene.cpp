#include "core/scene.h"
#include "core/sprite.h"

Scene::Scene(const std::string& name)
    : Project(name)
    , m_active(false) {
}

// === 生命周期 ===

void Scene::onEnter() {
    m_active = true;
}

void Scene::onExit() {
    m_active = false;
}

void Scene::onUpdate(float deltaTime) {
    for (auto& obj : m_objects) {
        if (obj) {
            obj->update(deltaTime);
        }
    }
}

void Scene::onRender(SDL_Renderer* renderer) {
    if (!renderer) return;

    // 按图层排序（layer 大的在后 → 渲染在上层）
    std::stable_sort(m_objects.begin(), m_objects.end(),
        [](const std::shared_ptr<Sprite>& a, const std::shared_ptr<Sprite>& b) {
            if (!a || !b) return false;
            return a->getLayer() < b->getLayer();
        });

    for (auto& obj : m_objects) {
        if (obj) {
            obj->draw(renderer);
        }
    }
}

// === SDL 事件 ===

void Scene::handleEvent(const SDL_Event& event) {
    for (auto& obj : m_objects) {
        if (obj) {
            obj->handleEvent(event);
        }
    }
}

// === 对象管理 ===

void Scene::addObject(std::shared_ptr<Sprite> obj) {
    if (obj) {
        m_objects.push_back(obj);
    }
}

void Scene::removeObject(std::shared_ptr<Sprite> obj) {
    m_objects.erase(
        std::remove(m_objects.begin(), m_objects.end(), obj),
        m_objects.end());
}

void Scene::clearObjects() {
    m_objects.clear();
}

// === 状态 ===

bool Scene::isActive() const {
    return m_active;
}

void Scene::setActive(bool active) {
    m_active = active;
}
