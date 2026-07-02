#ifndef NODE_H
#define NODE_H

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <SDL3/SDL.h>

class SceneTree;

/**
 * Node 类 - Godot 风格节点树基类
 *
 * 所有对象的最终基类，提供：
 *   - 树结构：parent / children / addChild / removeChild / findNode
 *   - 生命周期：onEnter / onExit / onUpdate / onRender / handleEvent
 *   - 延迟删除：queueFree()
 *
 * 禁止拷贝（树节点唯一），禁止移动（parent 指针需保持同步，仅通过树 API 转移）。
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

    // === 树结构 ===
    Node* getParent() const;
    int   getIndex() const;                          // 在父节点 children 中的位置

    void addChild(std::unique_ptr<Node> child);
    std::unique_ptr<Node> removeChild(Node* child);
    std::unique_ptr<Node> removeChild(const std::string& name);
    void clearChildren();

    Node* getChild(int index) const;
    Node* getChild(const std::string& name) const;
    std::vector<Node*> getChildren() const;          // 返回裸指针视图
    int   getChildCount() const;

    Node* findNode(const std::string& path) const;   // "HUD/HPBar" 路径查找
    std::vector<Node*> findNodes(const std::string& name) const; // 按名称收集所有匹配

    // === 场景树 ===
    SceneTree* getSceneTree() const;

    // === 生命周期（对应 Godot _ready / _process / _input） ===
    virtual void onEnter();
    virtual void onExit();
    virtual void onUpdate(float deltaTime);
    virtual void onRender(SDL_Renderer* renderer);
    virtual bool handleEvent(const SDL_Event& event);   // 返回 true = 事件已消费

    // === 状态 ===
    bool isActive() const;
    void setActive(bool active);

    // === 延迟删除 ===
    void queueFree();                    // 标记，帧末由 SceneTree::processQueue() 真正删除
    bool isQueuedForFree() const;

protected:
    // === 子类可重写的钩子 ===
    virtual void onChildAdded(Node* child);
    virtual void onChildRemoved(Node* child);

    // === 传播引擎（由 SceneTree / 父节点调用） ===
    void propagateEnter(SceneTree* tree);
    void propagateExit();
    void propagateUpdate(float deltaTime);
    void propagateRender(SDL_Renderer* renderer);
    void propagateEvent(const SDL_Event& event, bool& consumed);

    friend class SceneTree;  // SceneTree 需要调用 propagate 方法

    std::string m_name;
    Node* m_parent = nullptr;
    std::vector<std::unique_ptr<Node>> m_children;
    SceneTree* m_sceneTree = nullptr;

private:
    bool m_active = true;
    bool m_queuedFree = false;

    // 检查 child 是否是 this 的祖先（防止循环引用）
    bool isAncestorOf(const Node* other) const;
};

#endif // NODE_H
