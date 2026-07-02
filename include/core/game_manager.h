#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <string>
#include <memory>
#include <SDL3/SDL.h>
#include "core/scene_tree.h"

class Scene;

/**
 * GameManager 类 —— 游戏管理单例
 *
 * 职责：
 *   - SDL 初始化（窗口 + 渲染器）
 *   - 持有 SceneTree，委托场景栈管理
 *   - 主循环（固定步长 60FPS）
 *
 * 用法：
 *   auto& gm = GameManager::getInstance();
 *   gm.init("RPG Adventure", 1024, 768);
 *   gm.changeScene(std::make_unique<MainMenuScene>());
 *   gm.run();
 */
class GameManager {
public:
    static GameManager& getInstance();

    ~GameManager();

    // === 初始化 / 退出 ===
    bool init(const std::string& title, int width, int height);
    void exit();

    // === 主循环 ===
    void run();

    // === SDL 资源 ===
    SDL_Window*   getWindow() const;
    SDL_Renderer* getRenderer() const;
    int getWindowWidth()  const;
    int getWindowHeight() const;

    // === 场景管理（委托给 SceneTree） ===
    SceneTree& getSceneTree();

    void pushScene(std::unique_ptr<Scene> scene);
    void popScene();
    void changeScene(std::unique_ptr<Scene> scene);

    // 禁止拷贝
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

private:
    GameManager() = default;

    SDL_Window*   m_window       = nullptr;
    SDL_Renderer* m_renderer     = nullptr;
    int m_windowWidth  = 800;
    int m_windowHeight = 600;
    SceneTree m_sceneTree;
    bool m_running = false;
};

#endif // GAME_MANAGER_H
