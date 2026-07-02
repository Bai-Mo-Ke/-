#include "core/game_manager.h"
#include "core/scene.h"
#include "utils/log.h"
#include <SDL3/SDL.h>

// ============================================================
// 单例
// ============================================================

GameManager& GameManager::getInstance() {
    static GameManager instance;
    return instance;
}

// ============================================================
// 析构
// ============================================================

GameManager::~GameManager() {
    exit();
}

// ============================================================
// 初始化 / 退出
// ============================================================

bool GameManager::init(const std::string& title, int width, int height) {
    m_windowWidth  = width;
    m_windowHeight = height;

    // SDL3 初始化
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        Log::getInstance().error("SDL_Init failed: " + std::string(SDL_GetError()));
        return false;
    }

    // 创建窗口
    m_window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if (!m_window) {
        Log::getInstance().error("SDL_CreateWindow failed: " + std::string(SDL_GetError()));
        SDL_Quit();
        return false;
    }

    // 创建渲染器
    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (!m_renderer) {
        Log::getInstance().error("SDL_CreateRenderer failed: " + std::string(SDL_GetError()));
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
        SDL_Quit();
        return false;
    }

    // 将渲染器传给 SceneTree
    m_sceneTree.setRenderer(m_renderer);

    Log::getInstance().info("GameManager initialized: " + title +
                            " (" + std::to_string(width) + "x" + std::to_string(height) + ")");
    return true;
}

void GameManager::exit() {
    m_running = false;

    // 清空场景栈
    while (m_sceneTree.getSceneCount() > 0) {
        m_sceneTree.popScene();
    }

    // 销毁 SDL 资源
    if (m_renderer) {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
    SDL_Quit();

    Log::getInstance().info("GameManager exited");
}

// ============================================================
// 主循环
// ============================================================

void GameManager::run() {
    if (!m_window || !m_renderer) {
        Log::getInstance().error("GameManager::run() called before init()");
        return;
    }

    m_running = true;

    uint64_t lastTime = SDL_GetTicks();
    const float fixedDt = 1.0f / 60.0f;

    while (m_running && !m_sceneTree.isQuitRequested()) {
        uint64_t now = SDL_GetTicks();
        float dt = static_cast<float>(now - lastTime) / 1000.0f;
        lastTime = now;

        // 防止螺旋（长时间卡顿后跳过过多帧）
        if (dt > 0.1f) dt = fixedDt;

        m_sceneTree.processEvents();
        m_sceneTree.update(dt);
        m_sceneTree.render();
    }

    exit();
}

// ============================================================
// SDL 资源
// ============================================================

SDL_Window* GameManager::getWindow() const {
    return m_window;
}

SDL_Renderer* GameManager::getRenderer() const {
    return m_renderer;
}

int GameManager::getWindowWidth() const {
    return m_windowWidth;
}

int GameManager::getWindowHeight() const {
    return m_windowHeight;
}

// ============================================================
// 场景管理（委托给 SceneTree）
// ============================================================

SceneTree& GameManager::getSceneTree() {
    return m_sceneTree;
}

void GameManager::pushScene(std::unique_ptr<Scene> scene) {
    m_sceneTree.pushScene(std::move(scene));
}

void GameManager::popScene() {
    m_sceneTree.popScene();
}

void GameManager::changeScene(std::unique_ptr<Scene> scene) {
    m_sceneTree.changeScene(std::move(scene));
}
