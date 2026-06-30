#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <memory>
#include <vector>
#include <string>
#include <SDL3/SDL.h>

class Scene;

/**
 * GameManager 类 —— 游戏管理类（单例）
 * 持有 SDL_Window / SDL_Renderer，驱动游戏主循环、场景切换
 */
class GameManager {
public:
    static GameManager& getInstance();

    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    // === 生命周期 ===
    bool init(const std::string& title, int width, int height);
    void run();   // SDL 主循环
    void quit();

    // === 场景管理 ===
    void pushScene(std::shared_ptr<Scene> scene);
    void popScene();
    void changeScene(std::shared_ptr<Scene> scene);
    std::shared_ptr<Scene> getCurrentScene() const;

    // === SDL 访问 ===
    SDL_Renderer* getRenderer() const;

    // === 全局状态 ===
    bool isRunning() const;
    int  getWindowWidth()  const;
    int  getWindowHeight() const;

private:
    GameManager() = default;
    ~GameManager();

    SDL_Window*   m_window   = nullptr;
    SDL_Renderer* m_renderer = nullptr;
    int m_windowWidth  = 1280;
    int m_windowHeight = 720;

    std::vector<std::shared_ptr<Scene>> m_sceneStack;
    bool m_running = false;
};

#endif // GAME_MANAGER_H
