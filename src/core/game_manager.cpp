#include "core/game_manager.h"
#include "core/scene.h"
#include "utils/log.h"
#include <SDL3/SDL.h>

GameManager& GameManager::getInstance() {
    static GameManager instance;
    return instance;
}

GameManager::~GameManager() {
    exit();
}

// ============================================================
// 初始化 / 退出
// ============================================================

bool GameManager::init(const std::string& title, int width, int height) {
    m_windowWidth  = width;
    m_windowHeight = height;

    Log::getInstance().log(1, "GameManager::init: " + title +
                           " (" + std::to_string(width) + "x" + std::to_string(height) + ")");

    Log::getInstance().log(2, "SDL_Init...");
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        Log::getInstance().log(1, "ERROR: SDL_Init failed — " + std::string(SDL_GetError()));
        return false;
    }

    Log::getInstance().log(2, "SDL_CreateWindow...");
    m_window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if (!m_window) {
        Log::getInstance().log(1, "ERROR: SDL_CreateWindow failed — " + std::string(SDL_GetError()));
        SDL_Quit();
        return false;
    }

    Log::getInstance().log(2, "SDL_CreateRenderer...");
    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (!m_renderer) {
        Log::getInstance().log(1, "ERROR: SDL_CreateRenderer failed — " + std::string(SDL_GetError()));
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
        SDL_Quit();
        return false;
    }

    SDL_ShowWindow(m_window);
    m_sceneTree.setRenderer(m_renderer);

    Log::getInstance().log(1, "GameManager::init: OK");
    return true;
}

void GameManager::exit() {
    Log::getInstance().log(1, "GameManager::exit");
    m_running = false;

    while (m_sceneTree.getSceneCount() > 0) {
        m_sceneTree.popScene();
    }

    if (m_renderer) {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
    SDL_Quit();
}

// ============================================================
// 主循环
// ============================================================

void GameManager::run() {
    if (!m_window || !m_renderer) {
        Log::getInstance().log(1, "ERROR: run() called before init()");
        return;
    }

    Log::getInstance().log(1, "GameManager::run: main loop start");
    m_running = true;

    uint64_t lastTime   = SDL_GetTicks();
    uint64_t frameCount = 0;
    uint64_t lastLog    = lastTime;
    const float fixedDt = 1.0f / 60.0f;

    while (m_running && !m_sceneTree.isQuitRequested()) {
        uint64_t now = SDL_GetTicks();
        float dt = static_cast<float>(now - lastTime) / 1000.0f;
        lastTime = now;
        ++frameCount;

        if (dt > 0.1f) {
            Log::getInstance().log(2, "frame spike dt=" + std::to_string(int(dt * 1000)) + "ms");
            dt = fixedDt;
        }

        m_sceneTree.processEvents();
        m_sceneTree.update(dt);
        m_sceneTree.render();

        // 每 5 秒心跳
        if (now - lastLog >= 5000) {
            float elapsed = (now - lastLog) / 1000.0f;
            Log::getInstance().log(2, std::to_string(int(frameCount / elapsed)) + " FPS (" +
                     std::to_string(frameCount) + " frames in " +
                     std::to_string(int(elapsed)) + "s)");
            frameCount = 0;
            lastLog    = now;
        }
    }

    Log::getInstance().log(1, "GameManager::run: main loop end");
    exit();
}

// ============================================================
// SDL 资源
// ============================================================

SDL_Window* GameManager::getWindow() const      { return m_window; }
SDL_Renderer* GameManager::getRenderer() const   { return m_renderer; }
int GameManager::getWindowWidth() const          { return m_windowWidth; }
int GameManager::getWindowHeight() const         { return m_windowHeight; }

// ============================================================
// 场景管理
// ============================================================

SceneTree& GameManager::getSceneTree()          { return m_sceneTree; }

void GameManager::pushScene(std::unique_ptr<Scene> scene) {
    m_sceneTree.pushScene(std::move(scene));
}

void GameManager::popScene() {
    m_sceneTree.popScene();
}

void GameManager::changeScene(std::unique_ptr<Scene> scene) {
    m_sceneTree.changeScene(std::move(scene));
}
