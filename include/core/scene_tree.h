#ifndef SCENE_TREE_H
#define SCENE_TREE_H

#include <vector>
#include <memory>
#include <SDL3/SDL.h>

class Scene;
class Node;

/**
 * SceneTree 类 —— Godot 风格场景树管理器
 *
 * 管理场景栈（支持叠加 overlay），驱动每帧：
 *   1. processEvents() —— SDL 事件分发（栈顶优先）
 *   2. update(dt)       —— 更新活跃场景（pausesBelow 可阻断）
 *   3. render()          —— 从底到顶叠加渲染
 *
 * 负责 queueFree() 延迟删除。
 */
class SceneTree {
public:
    SceneTree();
    ~SceneTree();

    // === 禁止拷贝和移动 ===
    SceneTree(const SceneTree&) = delete;
    SceneTree& operator=(const SceneTree&) = delete;
    SceneTree(SceneTree&&) = delete;
    SceneTree& operator=(SceneTree&&) = delete;

    // === 渲染器 ===
    void setRenderer(SDL_Renderer* renderer);
    SDL_Renderer* getRenderer() const;

    // === 场景栈 ===
    void pushScene(std::unique_ptr<Scene> scene);
    std::unique_ptr<Scene> popScene();
    void changeScene(std::unique_ptr<Scene> scene);

    Scene* getTopScene() const;
    Scene* getSceneAt(int index) const;
    int    getSceneCount() const;

    // === 每帧驱动 ===
    void processEvents();    // SDL_PollEvent 循环 + 分发（栈顶优先）
    void update(float dt);   // 更新活跃场景（遇到 pausesBelow 停止向下）
    void render();           // 从底到顶渲染所有活跃场景

    // === 延迟删除 ===
    void queueFree(Node* node);
    void processQueue();     // 帧末执行真正删除

    // === 节点搜索 ===
    Node* findNode(const std::string& path) const; // 在所有场景根中搜索

    // === 退出 ===
    bool isQuitRequested() const;
    void requestQuit();

private:
    SDL_Renderer* m_renderer = nullptr;
    std::vector<std::unique_ptr<Scene>> m_sceneStack;
    std::vector<Node*> m_deferredFree;
    bool m_quitRequested = false;

    void collectFreeNodes(Node* node);
};

#endif // SCENE_TREE_H
