#ifndef NODE_H
#define NODE_H

#include <string>
#include <vector>
#include <memory>
#include <SDL3/SDL.h>

class SceneTree;

/**
 * Node 类 - Godot 风格节点树基类
 *
 * 提供：
 *   - 树结构：parent / children / addChild / removeChild / findNode
 *   - 生命周期：onEnter / onExit / onUpdate / onRender / handleEvent
 *   - 状态控制：active（完全启停）/ visible（仅控制渲染）
 *   - 延迟删除：queueFree()
 *
 * 禁止拷贝和移动（节点仅通过 unique_ptr 在树 API 间转移）。
 */
class Node {
public:
    Node() = default;
    explicit Node(std::string name);
    virtual ~Node();

    // === 禁止拷贝和移动 ===
    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;
    Node(Node&&) = delete;
    Node& operator=(Node&&) = delete;

    // === 名称 ===
    const std::string& getName() const;
    void setName(const std::string& name);

    // === 路径 ===
    std::string getPath() const;   // "/root/Scene/Player"

    // === 树结构 ===
    Node* getParent() const;
    int   getIndex() const;

    void addChild(std::unique_ptr<Node> child);
    std::unique_ptr<Node> removeChild(Node* child);
    std::unique_ptr<Node> removeChild(const std::string& name);
    void clearChildren();

    Node* getChild(int index) const;
    Node* getChild(const std::string& name) const;
    std::vector<Node*> getChildren() const;
    int   getChildCount() const;

    // 路径查找（非 const 版返回可修改指针）
    Node* findNode(const std::string& path);
    const Node* findNode(const std::string& path) const;
    std::vector<Node*> findNodes(const std::string& name) const;

    // === 场景树 ===
    SceneTree* getSceneTree() const;

    // === 生命周期 ===
    virtual void onEnter();
    virtual void onExit();
    virtual void onUpdate(float deltaTime);
    virtual void onRender(SDL_Renderer* renderer);
    virtual bool handleEvent(const SDL_Event& event);

    // === 状态 ===
    bool isActive() const;
    void setActive(bool active);

    bool isVisible() const;
    void setVisible(bool visible);
    void show();               // setVisible(true)
    void hide();               // setVisible(false)

    // === 延迟删除 ===
    void queueFree();
    bool isQueuedForFree() const;

protected:
    // === 子类钩子 ===
    virtual void onChildAdded(Node* child);
    virtual void onChildRemoved(Node* child);

    // === 传播引擎（由 SceneTree / 父节点调用） ===
    void propagateEnter(SceneTree* tree);
    void propagateExit();
    void propagateUpdate(float deltaTime);
    void propagateRender(SDL_Renderer* renderer);
    void propagateEvent(const SDL_Event& event, bool& consumed);

    friend class SceneTree;

    std::string m_name;
    Node* m_parent = nullptr;
    std::vector<std::unique_ptr<Node>> m_children;
    SceneTree* m_sceneTree = nullptr;

private:
    bool m_active  = true;
    bool m_visible = true;
    bool m_queuedFree = false;

    bool isAncestorOf(const Node* other) const;
};

#endif // NODE_H
