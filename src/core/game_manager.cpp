#include "core/game_manager.h"
#include "core/scene.h"

GameManager& GameManager::getInstance() {
    static GameManager instance;
    return instance;
}

GameManager::~GameManager() {
    quit();
}

// === 生命周期 ===

bool GameManager::init(const std::string& title, int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    m_windowWidth  = width;
    m_windowHeight = height;

    m_window = SDL_CreateWindow(title.c_str(), width, height,
                                SDL_WINDOW_RESIZABLE);
    if (!m_window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (!m_renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }

    m_running = true;
    return true;
}

void GameManager::run() {
    if (!m_running) return;

    Uint64 lastTime = SDL_GetTicks();
    const float FIXED_DT = 1.0f / 60.0f;   // 固定 60 FPS 步长
    float accumulator = 0.0f;

    while (m_running) {
        // --- 时间 ---
        Uint64 now    = SDL_GetTicks();
        float  rawDt  = (now - lastTime) / 1000.0f;
        lastTime = now;

        // 防止螺旋（暂停后恢复不会跳帧）
        if (rawDt > 0.25f) rawDt = 0.25f;
        accumulator += rawDt;

        // --- 事件 ---
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                m_running = false;
                break;
            }

            // 分发给当前场景
            auto scene = getCurrentScene();
            if (scene) {
                scene->handleEvent(event);
            }
        }

        if (!m_running) break;

        // --- 固定步长更新 ---
        while (accumulator >= FIXED_DT) {
            auto scene = getCurrentScene();
            if (scene && scene->isActive()) {
                scene->onUpdate(FIXED_DT);
            }
            accumulator -= FIXED_DT;
        }

        // --- 渲染 ---
        SDL_SetRenderDrawColor(m_renderer, 30, 30, 30, 255);  // 深灰背景
        SDL_RenderClear(m_renderer);

        auto scene = getCurrentScene();
        if (scene && scene->isActive()) {
            scene->onRender(m_renderer);
        }

        SDL_RenderPresent(m_renderer);
    }
}

void GameManager::quit() {
    m_running = false;

    // 弹出所有场景
    while (!m_sceneStack.empty()) {
        m_sceneStack.back()->onExit();
        m_sceneStack.pop_back();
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

// === 场景管理 ===

void GameManager::pushScene(std::shared_ptr<Scene> scene) {
    if (!scene) return;

    if (!m_sceneStack.empty()) {
        m_sceneStack.back()->setActive(false);
    }
    m_sceneStack.push_back(scene);
    scene->onEnter();
}

void GameManager::popScene() {
    if (m_sceneStack.empty()) return;

    m_sceneStack.back()->onExit();
    m_sceneStack.pop_back();

    if (!m_sceneStack.empty()) {
        m_sceneStack.back()->setActive(true);
    } else {
        quit();
    }
}

void GameManager::changeScene(std::shared_ptr<Scene> scene) {
    if (!m_sceneStack.empty()) {
        m_sceneStack.back()->onExit();
        m_sceneStack.pop_back();
    }
    pushScene(scene);
}

std::shared_ptr<Scene> GameManager::getCurrentScene() const {
    if (m_sceneStack.empty()) return nullptr;
    return m_sceneStack.back();
}

// === SDL 访问 ===

SDL_Renderer* GameManager::getRenderer() const {
    return m_renderer;
}

bool GameManager::isRunning() const {
    return m_running;
}

int GameManager::getWindowWidth() const {
    return m_windowWidth;
}

int GameManager::getWindowHeight() const {
    return m_windowHeight;
}
