#include "core/node.h"
#include "core/scene_tree.h"
#include "utils/log.h"
#include <algorithm>
#include <sstream>
#include <utility>

Node::Node(std::string name)
    : m_name(std::move(name)) {
}

Node::~Node() {
    if (m_sceneTree) {
        propagateExit();
    }
}

// ============================================================
// 名称 / 路径
// ============================================================

const std::string& Node::getName() const { return m_name; }
void Node::setName(const std::string& name) { m_name = name; }

std::string Node::getPath() const {
    if (!m_parent) return "/" + m_name;
    std::vector<const Node*> chain;
    for (const Node* p = this; p; p = p->m_parent) chain.push_back(p);

    std::ostringstream oss;
    for (auto it = chain.rbegin(); it != chain.rend(); ++it)
        oss << "/" << (*it)->m_name;
    return oss.str();
}

// ============================================================
// 树结构
// ============================================================

Node* Node::getParent() const { return m_parent; }

int Node::getIndex() const {
    if (!m_parent) return -1;
    const auto& s = m_parent->m_children;
    for (size_t i = 0; i < s.size(); ++i)
        if (s[i].get() == this) return int(i);
    return -1;
}

void Node::addChild(std::unique_ptr<Node> child) {
    if (!child) return;
    if (child.get() == this) {
        Log::getInstance().log(2, "addChild: self-loop rejected [" + m_name + "]");
        return;
    }
    if (child->isAncestorOf(this)) {
        Log::getInstance().log(2, "addChild: cycle rejected [" + child->m_name + " -> " + m_name + "]");
        return;
    }

    std::string childName = child->m_name;

    if (child->m_parent) {
        child->m_parent->removeChild(child.get());
    }
    if (child->m_sceneTree) {
        child->propagateExit();
    }

    child->m_parent = this;
    if (m_sceneTree) {
        child->propagateEnter(m_sceneTree);
    }

    onChildAdded(child.get());
    m_children.push_back(std::move(child));

    Log::getInstance().log(2, "addChild: \"" + childName + "\" -> \"" + m_name +
             "\" [" + std::to_string(m_children.size()) + " children]");
}

std::unique_ptr<Node> Node::removeChild(Node* child) {
    if (!child || child->m_parent != this) return nullptr;

    auto it = std::find_if(m_children.begin(), m_children.end(),
        [child](const std::unique_ptr<Node>& p) { return p.get() == child; });
    if (it == m_children.end()) return nullptr;

    std::string childName = child->m_name;

    if (child->m_sceneTree) child->propagateExit();
    child->m_parent = nullptr;
    onChildRemoved(child);

    auto result = std::move(*it);
    m_children.erase(it);

    Log::getInstance().log(2, "removeChild: \"" + childName + "\" removed from \"" + m_name + "\"");
    return result;
}

std::unique_ptr<Node> Node::removeChild(const std::string& name) {
    auto* child = getChild(name);
    return child ? removeChild(child) : nullptr;
}

void Node::clearChildren() {
    while (!m_children.empty())
        removeChild(m_children.back().get());
}

Node* Node::getChild(int index) const {
    if (index < 0 || index >= int(m_children.size())) return nullptr;
    return m_children[index].get();
}

Node* Node::getChild(const std::string& name) const {
    for (const auto& c : m_children)
        if (c->m_name == name) return c.get();
    return nullptr;
}

std::vector<Node*> Node::getChildren() const {
    std::vector<Node*> r;
    r.reserve(m_children.size());
    for (const auto& c : m_children) r.push_back(c.get());
    return r;
}

int Node::getChildCount() const { return int(m_children.size()); }

Node* Node::findNode(const std::string& path) {
    return const_cast<Node*>(std::as_const(*this).findNode(path));
}

const Node* Node::findNode(const std::string& path) const {
    if (path.empty()) return this;
    size_t pos = path.find('/');
    std::string first = (pos == std::string::npos) ? path : path.substr(0, pos);
    std::string rest  = (pos == std::string::npos) ? ""   : path.substr(pos + 1);
    for (const auto& c : m_children) {
        if (c->m_name == first)
            return rest.empty() ? c.get() : c->findNode(rest);
    }
    return nullptr;
}

std::vector<Node*> Node::findNodes(const std::string& name) const {
    std::vector<Node*> r;
    for (const auto& c : m_children) {
        if (c->m_name == name) r.push_back(c.get());
        auto sub = c->findNodes(name);
        r.insert(r.end(), sub.begin(), sub.end());
    }
    return r;
}

// ============================================================
// 场景树 / 生命周期 / 状态
// ============================================================

SceneTree* Node::getSceneTree() const  { return m_sceneTree; }
void Node::onEnter()                    {}
void Node::onExit()                     {}
void Node::onUpdate(float)              {}
void Node::onRender(SDL_Renderer*)     {}
bool Node::handleEvent(const SDL_Event&) { return false; }

bool Node::isActive() const            { return m_active; }
void Node::setActive(bool a)           { m_active = a; }

bool Node::isVisible() const           { return m_visible; }
void Node::setVisible(bool v)          { m_visible = v; }
void Node::show()                      { m_visible = true; }
void Node::hide()                      { m_visible = false; }

// ============================================================
// queueFree
// ============================================================

void Node::queueFree() {
    if (m_queuedFree) return;
    m_queuedFree = true;
    Log::getInstance().log(2, "queueFree: \"" + getPath() + "\"");
    if (m_sceneTree) m_sceneTree->queueFree(this);
}

bool Node::isQueuedForFree() const { return m_queuedFree; }

// ============================================================
// 钩子
// ============================================================

void Node::onChildAdded(Node*)   {}
void Node::onChildRemoved(Node*) {}

// ============================================================
// 传播引擎
// ============================================================

void Node::propagateEnter(SceneTree* tree) {
    m_sceneTree = tree;
    Log::getInstance().log(2, "onEnter: " + getPath());
    onEnter();
    for (auto& child : m_children)
        child->propagateEnter(tree);
}

void Node::propagateExit() {
    Log::getInstance().log(2, "onExit: " + getPath());
    for (auto& child : m_children)
        child->propagateExit();
    onExit();
    m_sceneTree = nullptr;
}

void Node::propagateUpdate(float dt) {
    if (!m_active) return;
    onUpdate(dt);
    for (auto& child : m_children)
        child->propagateUpdate(dt);
}

void Node::propagateRender(SDL_Renderer* renderer) {
    if (!m_active || !m_visible) return;
    onRender(renderer);
    for (auto& child : m_children)
        child->propagateRender(renderer);
}

void Node::propagateEvent(const SDL_Event& event, bool& consumed) {
    if (!m_active || consumed) return;
    for (int i = int(m_children.size()) - 1; i >= 0 && !consumed; --i)
        m_children[i]->propagateEvent(event, consumed);
    if (!consumed && handleEvent(event)) {
        consumed = true;
        Log::getInstance().log(2, "handleEvent: \"" + m_name + "\" consumed type=" + std::to_string(event.type));
    }
}

// ============================================================
// 私有
// ============================================================

bool Node::isAncestorOf(const Node* other) const {
    for (const Node* p = other; p; p = p->m_parent)
        if (p == this) return true;
    return false;
}
