#include "core/scene_tree.h"
#include "core/scene.h"
#include "core/node.h"
#include <algorithm>

// ============================================================
// 构造 / 析构
// ============================================================

SceneTree::SceneTree() = default;

SceneTree::~SceneTree() {
    // 退出所有场景
    while (!m_sceneStack.empty()) {
        popScene();
    }
    processQueue();
}

// ============================================================
// 渲染器
// ============================================================

void SceneTree::setRenderer(SDL_Renderer* renderer) {
    m_renderer = renderer;
}

SDL_Renderer* SceneTree::getRenderer() const {
    return m_renderer;
}

// ============================================================
// 场景栈
// ============================================================

void SceneTree::pushScene(std::unique_ptr<Scene> scene) {
    if (!scene) return;

    // 暂停当前栈顶场景（如果存在且新场景非 overlay）
    if (!m_sceneStack.empty() && !scene->isOverlay()) {
        if (auto* top = m_sceneStack.back().get()) {
            top->setActive(false);
        }
    }

    m_sceneStack.push_back(std::move(scene));
    auto* top = m_sceneStack.back().get();
    top->propagateEnter(this);
    top->setActive(true);
}

std::unique_ptr<Scene> SceneTree::popScene() {
    if (m_sceneStack.empty()) return nullptr;

    auto scene = std::move(m_sceneStack.back());
    m_sceneStack.pop_back();

    scene->setActive(false);
    scene->propagateExit();

    // 恢复下一层场景（如果存在且未被 overlay 标记）
    if (!m_sceneStack.empty()) {
        auto* newTop = m_sceneStack.back().get();
        newTop->setActive(true);
    }

    return scene;
}

void SceneTree::changeScene(std::unique_ptr<Scene> scene) {
    // 退出所有场景
    while (!m_sceneStack.empty()) {
        auto s = std::move(m_sceneStack.back());
        m_sceneStack.pop_back();
        s->setActive(false);
        s->propagateExit();
    }
    processQueue();

    // 压入新场景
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
        if (event.type == SDL_EVENT_QUIT) {
            requestQuit();
            return;
        }

        // 栈顶优先分发事件
        bool consumed = false;
        for (int i = int(m_sceneStack.size()) - 1; i >= 0 && !consumed; --i) {
            if (m_sceneStack[i]->isActive()) {
                m_sceneStack[i]->propagateEvent(event, consumed);
            }
        }
    }
}

void SceneTree::update(float dt) {
    // 栈顶优先更新（遇到 pausesBelow 阻断下层）
    for (int i = int(m_sceneStack.size()) - 1; i >= 0; --i) {
        auto& scene = m_sceneStack[i];
        if (scene->isActive()) {
            scene->propagateUpdate(dt);
        }
        if (scene->getPausesBelow()) {
            break;
        }
    }
    // 处理延迟删除
    processQueue();
}

void SceneTree::render() {
    if (!m_renderer) return;

    SDL_RenderClear(m_renderer);

    // 从底到顶渲染：底层的场景先画，顶层的覆盖在上面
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
    // 避免重复添加
    if (std::find(m_deferredFree.begin(), m_deferredFree.end(), node) != m_deferredFree.end()) {
        return;
    }
    m_deferredFree.push_back(node);
}

void SceneTree::processQueue() {
    if (m_deferredFree.empty()) return;

    // 收集所有需要删除的节点（包括被标记节点的子节点）
    std::vector<Node*> allFree;
    for (auto* node : m_deferredFree) {
        collectFreeNodes(node);
    }

    // 逆序删除（子节点先删）
    for (auto* node : m_deferredFree) {
        if (node->getParent()) {
            node->getParent()->removeChild(node);
        }
    }

    m_deferredFree.clear();
}

// ============================================================
// 节点搜索
// ============================================================

Node* SceneTree::findNode(const std::string& path) const {
    for (const auto& scene : m_sceneStack) {
        if (Node* found = scene->findNode(path)) {
            return found;
        }
    }
    return nullptr;
}

// ============================================================
// 退出
// ============================================================

bool SceneTree::isQuitRequested() const {
    return m_quitRequested;
}

void SceneTree::requestQuit() {
    m_quitRequested = true;
}

// ============================================================
// 私有辅助
// ============================================================

void SceneTree::collectFreeNodes(Node* node) {
    if (!node) return;
    for (auto* child : node->getChildren()) {
        collectFreeNodes(child);
    }
}
