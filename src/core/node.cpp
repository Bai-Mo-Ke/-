#include "core/node.h"
#include "core/scene_tree.h"
#include <algorithm>

// ============================================================
// 构造 / 析构
// ============================================================

Node::Node(std::string name)
    : m_name(std::move(name)) {
}

Node::~Node() {
    // 子节点 unique_ptr 自动析构（递归）
    // 如果还在场景树中，通知退出
    if (m_sceneTree) {
        propagateExit();
    }
}

// ============================================================
// 名称
// ============================================================

const std::string& Node::getName() const {
    return m_name;
}

void Node::setName(const std::string& name) {
    m_name = name;
}

// ============================================================
// 树结构
// ============================================================

Node* Node::getParent() const {
    return m_parent;
}

int Node::getIndex() const {
    if (!m_parent) return -1;
    const auto& siblings = m_parent->m_children;
    for (size_t i = 0; i < siblings.size(); ++i) {
        if (siblings[i].get() == this) return int(i);
    }
    return -1;
}

void Node::addChild(std::unique_ptr<Node> child) {
    if (!child) return;
    // 防止把自己加为子节点
    if (child.get() == this) return;
    // 防止把祖先加为子节点（循环引用）
    if (child->isAncestorOf(this)) return;

    // 如果 child 已有父节点，先从旧父节点移除
    if (child->m_parent) {
        child->m_parent->removeChild(child.get());
    }

    // 如果 child 已在场景树中，先退出
    if (child->m_sceneTree) {
        child->propagateExit();
    }

    child->m_parent = this;

    // 继承场景树
    if (m_sceneTree) {
        child->propagateEnter(m_sceneTree);
    }

    onChildAdded(child.get());
    m_children.push_back(std::move(child));
}

std::unique_ptr<Node> Node::removeChild(Node* child) {
    if (!child || child->m_parent != this) return nullptr;

    auto it = std::find_if(m_children.begin(), m_children.end(),
        [child](const std::unique_ptr<Node>& p) { return p.get() == child; });

    if (it == m_children.end()) return nullptr;

    // 退出场景树
    if (child->m_sceneTree) {
        child->propagateExit();
    }

    child->m_parent = nullptr;
    onChildRemoved(child);

    auto result = std::move(*it);
    m_children.erase(it);
    return result;
}

std::unique_ptr<Node> Node::removeChild(const std::string& name) {
    auto* child = getChild(name);
    return child ? removeChild(child) : nullptr;
}

void Node::clearChildren() {
    while (!m_children.empty()) {
        removeChild(m_children.back().get());
    }
}

Node* Node::getChild(int index) const {
    if (index < 0 || index >= int(m_children.size())) return nullptr;
    return m_children[index].get();
}

Node* Node::getChild(const std::string& name) const {
    for (const auto& child : m_children) {
        if (child->m_name == name) return child.get();
    }
    return nullptr;
}

std::vector<Node*> Node::getChildren() const {
    std::vector<Node*> result;
    result.reserve(m_children.size());
    for (const auto& child : m_children) {
        result.push_back(child.get());
    }
    return result;
}

int Node::getChildCount() const {
    return int(m_children.size());
}

Node* Node::findNode(const std::string& path) const {
    if (path.empty()) return const_cast<Node*>(this);

    // 按 '/' 分割路径
    size_t pos = path.find('/');
    std::string first = (pos == std::string::npos) ? path : path.substr(0, pos);
    std::string rest  = (pos == std::string::npos) ? ""   : path.substr(pos + 1);

    for (const auto& child : m_children) {
        if (child->m_name == first) {
            return rest.empty() ? child.get() : child->findNode(rest);
        }
    }
    return nullptr;
}

std::vector<Node*> Node::findNodes(const std::string& name) const {
    std::vector<Node*> result;
    for (const auto& child : m_children) {
        if (child->m_name == name) {
            result.push_back(child.get());
        }
        auto sub = child->findNodes(name);
        result.insert(result.end(), sub.begin(), sub.end());
    }
    return result;
}

// ============================================================
// 场景树
// ============================================================

SceneTree* Node::getSceneTree() const {
    return m_sceneTree;
}

// ============================================================
// 生命周期
// ============================================================

void Node::onEnter() {
    // 子类重写：初始化、创建子节点等
}

void Node::onExit() {
    // 子类重写：清理资源
}

void Node::onUpdate(float /*deltaTime*/) {
    // 子类重写：每帧逻辑
}

void Node::onRender(SDL_Renderer* /*renderer*/) {
    // 子类重写：绘制
}

bool Node::handleEvent(const SDL_Event& /*event*/) {
    // 子类重写：事件处理
    // 返回 true = 事件已消费，不再继续传播
    return false;
}

// ============================================================
// 状态
// ============================================================

bool Node::isActive() const {
    return m_active;
}

void Node::setActive(bool active) {
    m_active = active;
}

// ============================================================
// 延迟删除
// ============================================================

void Node::queueFree() {
    if (m_queuedFree) return;
    m_queuedFree = true;
    if (m_sceneTree) {
        m_sceneTree->queueFree(this);
    }
}

bool Node::isQueuedForFree() const {
    return m_queuedFree;
}

// ============================================================
// 子类钩子
// ============================================================

void Node::onChildAdded(Node* /*child*/) {
    // 子类重写
}

void Node::onChildRemoved(Node* /*child*/) {
    // 子类重写
}

// ============================================================
// 传播引擎
// ============================================================

void Node::propagateEnter(SceneTree* tree) {
    m_sceneTree = tree;
    onEnter();
    for (auto& child : m_children) {
        child->propagateEnter(tree);
    }
}

void Node::propagateExit() {
    for (auto& child : m_children) {
        child->propagateExit();
    }
    onExit();
    m_sceneTree = nullptr;
}

void Node::propagateUpdate(float deltaTime) {
    if (!m_active) return;
    onUpdate(deltaTime);
    for (auto& child : m_children) {
        child->propagateUpdate(deltaTime);
    }
}

void Node::propagateRender(SDL_Renderer* renderer) {
    if (!m_active) return;
    onRender(renderer);
    for (auto& child : m_children) {
        child->propagateRender(renderer);
    }
}

void Node::propagateEvent(const SDL_Event& event, bool& consumed) {
    if (!m_active || consumed) return;

    // 子节点先处理（栈顶优先：逆序遍历）
    for (int i = int(m_children.size()) - 1; i >= 0 && !consumed; --i) {
        m_children[i]->propagateEvent(event, consumed);
    }

    // 如果子节点没消费，交给自身
    if (!consumed) {
        consumed = handleEvent(event);
    }
}

// ============================================================
// 私有辅助
// ============================================================

bool Node::isAncestorOf(const Node* other) const {
    for (const Node* p = other; p; p = p->m_parent) {
        if (p == this) return true;
    }
    return false;
}
