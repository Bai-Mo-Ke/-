#include "core/scene_tree.h"
#include "core/scene.h"
#include "core/node.h"
#include "utils/log.h"
#include <algorithm>

SceneTree::SceneTree() = default;

SceneTree::~SceneTree() {
    while (!m_sceneStack.empty()) {
        popScene();
    }
    processQueue();
}

void SceneTree::setRenderer(SDL_Renderer* renderer) { m_renderer = renderer; }
SDL_Renderer* SceneTree::getRenderer() const         { return m_renderer; }

// ============================================================
// 场景栈 —— 全部 level 1（重要事件）
// ============================================================

void SceneTree::pushScene(std::unique_ptr<Scene> scene) {
    if (!scene) return;

    std::string name = scene->getName();

    if (!m_sceneStack.empty() && !scene->isOverlay()) {
        if (auto* top = m_sceneStack.back().get()) {
            top->setActive(false);
        }
    }

    m_sceneStack.push_back(std::move(scene));
    auto* top = m_sceneStack.back().get();
    top->propagateEnter(this);
    top->setActive(true);

    Log::getInstance().log(1, "pushScene: \"" + name + "\" [stack=" +
             std::to_string(m_sceneStack.size()) + "]");
}

std::unique_ptr<Scene> SceneTree::popScene() {
    if (m_sceneStack.empty()) return nullptr;

    auto scene = std::move(m_sceneStack.back());
    m_sceneStack.pop_back();

    std::string name = scene->getName();
    scene->setActive(false);
    scene->propagateExit();

    if (!m_sceneStack.empty()) {
        m_sceneStack.back()->setActive(true);
    }

    Log::getInstance().log(1, "popScene: \"" + name + "\" [stack=" +
             std::to_string(m_sceneStack.size()) + "]");
    return scene;
}

void SceneTree::changeScene(std::unique_ptr<Scene> scene) {
    std::string newName = scene ? scene->getName() : "(none)";

    Log::getInstance().log(1, "changeScene: -> \"" + newName + "\"");

    while (!m_sceneStack.empty()) {
        auto s = std::move(m_sceneStack.back());
        m_sceneStack.pop_back();
        s->setActive(false);
        s->propagateExit();
    }
    processQueue();

    if (scene) {
        m_sceneStack.push_back(std::move(scene));
        auto* top = m_sceneStack.back().get();
        top->propagateEnter(this);
        top->setActive(true);
    }
}

Scene* SceneTree::getTopScene() const {
    return m_sceneStack.empty() ? nullptr : m_sceneStack.back().get();
}

Scene* SceneTree::getSceneAt(int index) const {
    if (index < 0 || index >= int(m_sceneStack.size())) return nullptr;
    return m_sceneStack[index].get();
}

int SceneTree::getSceneCount() const {
    return int(m_sceneStack.size());
}

// ============================================================
// 每帧驱动
// ============================================================

void SceneTree::processEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT ||
            event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
            event.type == SDL_EVENT_WINDOW_DESTROYED) {
            Log::getInstance().log(1, "quit event type=" + std::to_string(event.type));
            requestQuit();
            return;
        }

        bool consumed = false;
        for (int i = int(m_sceneStack.size()) - 1; i >= 0 && !consumed; --i) {
            if (m_sceneStack[i]->isActive()) {
                m_sceneStack[i]->propagateEvent(event, consumed);
            }
        }
    }
}

void SceneTree::update(float dt) {
    for (int i = int(m_sceneStack.size()) - 1; i >= 0; --i) {
        auto& scene = m_sceneStack[i];
        if (scene->isActive()) {
            scene->propagateUpdate(dt);
        }
        if (scene->getPausesBelow()) break;
    }
    processQueue();
}

void SceneTree::render() {
    if (!m_renderer) return;

    SDL_SetRenderDrawColor(m_renderer, 20, 20, 35, 255);
    SDL_RenderClear(m_renderer);

    for (auto& scene : m_sceneStack) {
        if (scene->isActive()) {
            scene->onRender(m_renderer);
        }
    }

    SDL_RenderPresent(m_renderer);
}

// ============================================================
// 延迟删除
// ============================================================

void SceneTree::queueFree(Node* node) {
    if (!node) return;
    if (std::find(m_deferredFree.begin(), m_deferredFree.end(), node) != m_deferredFree.end())
        return;
    m_deferredFree.push_back(node);
}

void SceneTree::processQueue() {
    if (m_deferredFree.empty()) return;

    Log::getInstance().log(2, "processQueue: " + std::to_string(m_deferredFree.size()) + " node(s)");

    for (auto* node : m_deferredFree) {
        collectFreeNodes(node);
    }
    for (auto* node : m_deferredFree) {
        if (node->getParent()) {
            node->getParent()->removeChild(node);
        }
    }
    m_deferredFree.clear();
}

// ============================================================
// 节点搜索 / 退出
// ============================================================

Node* SceneTree::findNode(const std::string& path) const {
    for (const auto& scene : m_sceneStack) {
        if (Node* found = scene->findNode(path)) {
            return found;
        }
    }
    return nullptr;
}

bool SceneTree::isQuitRequested() const  { return m_quitRequested; }
void SceneTree::requestQuit()            { m_quitRequested = true; }

void SceneTree::collectFreeNodes(Node* node) {
    if (!node) return;
    for (auto* child : node->getChildren()) {
        collectFreeNodes(child);
    }
}
