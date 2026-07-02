#include "scenes/demo_scene.h"
#include "core/sprite.h"
#include "core/game_manager.h"
#include "utils/log.h"
#include <memory>
#include <cmath>

DemoScene::DemoScene() : Scene("DemoScene") {}

void DemoScene::onEnter() {
    Scene::onEnter();
    createBackground();
    createPlayer();
    Log::getInstance().log(1, "DemoScene: ready — bg + player");
}

void DemoScene::createBackground() {
    auto* r = GameManager::getInstance().getRenderer();
    int   w = GameManager::getInstance().getWindowWidth();
    int   h = GameManager::getInstance().getWindowHeight();

    auto bg = std::make_unique<Sprite>("Background");
    bg->setLayer(0);
    bg->loadTexture(r, "assets/textures/backgrounds/background.jpg");
    bg->setSize(static_cast<float>(w), static_cast<float>(h));
    bg->setPosition(0, 0);
    m_background = bg.get();
    addChild(std::move(bg));
}

void DemoScene::createPlayer() {
    auto* r = GameManager::getInstance().getRenderer();
    int   w = GameManager::getInstance().getWindowWidth();
    int   h = GameManager::getInstance().getWindowHeight();

    auto player = std::make_unique<Sprite>("Player");
    player->setLayer(10);

    if (player->loadTexture(r, "assets/textures/characters/player.png")) {
        float scale = 80.0f / player->getWidth();
        player->setSize(80.0f, player->getHeight() * scale);
    } else {
        player->setSize(48.0f, 64.0f);
    }

    float px = (static_cast<float>(w) - player->getWidth())  / 2.0f;
    float py = (static_cast<float>(h) - player->getHeight()) / 2.0f;
    player->setPosition(px, py);

    m_player = player.get();
    addChild(std::move(player));
}

// ============================================================
// 每帧
// ============================================================

void DemoScene::onUpdate(float dt) {
    Scene::onUpdate(dt);
    handleMovement(dt);
}

// ============================================================
// 事件
// ============================================================

bool DemoScene::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
        GameManager::getInstance().getSceneTree().requestQuit();
        return true;
    }
    if (event.type == SDL_EVENT_KEY_DOWN) {
        m_keysDown[event.key.key] = true;
        return true;
    }
    if (event.type == SDL_EVENT_KEY_UP) {
        m_keysDown[event.key.key] = false;
        return true;
    }
    return false;
}

// ============================================================
// 移动
// ============================================================

void DemoScene::handleMovement(float dt) {
    if (!m_player) return;

    float speed = 200.0f;
    float dx = 0.0f, dy = 0.0f;

    if (isKeyDown(SDLK_W) || isKeyDown(SDLK_UP))    dy -= 1.0f;
    if (isKeyDown(SDLK_S) || isKeyDown(SDLK_DOWN))  dy += 1.0f;
    if (isKeyDown(SDLK_A) || isKeyDown(SDLK_LEFT))  dx -= 1.0f;
    if (isKeyDown(SDLK_D) || isKeyDown(SDLK_RIGHT)) dx += 1.0f;

    if (dx == 0.0f && dy == 0.0f) return;

    if (dx != 0.0f && dy != 0.0f) {
        float inv = 1.0f / std::sqrt(dx * dx + dy * dy);
        dx *= inv;
        dy *= inv;
    }

    float newX = m_player->getX() + dx * speed * dt;
    float newY = m_player->getY() + dy * speed * dt;

    int   winW = GameManager::getInstance().getWindowWidth();
    int   winH = GameManager::getInstance().getWindowHeight();
    float pw   = m_player->getWidth();
    float ph   = m_player->getHeight();

    if (newX < 0) newX = 0;
    if (newY < 0) newY = 0;
    if (newX + pw > static_cast<float>(winW)) newX = static_cast<float>(winW) - pw;
    if (newY + ph > static_cast<float>(winH)) newY = static_cast<float>(winH) - ph;

    m_player->setPosition(newX, newY);
}

bool DemoScene::isKeyDown(SDL_Keycode key) const {
    auto it = m_keysDown.find(key);
    return it != m_keysDown.end() && it->second;
}
