#ifndef DEMO_SCENE_H
#define DEMO_SCENE_H

#include "core/scene.h"
#include <unordered_map>
#include <SDL3/SDL.h>

class Sprite;

/**
 * DemoScene —— 演示场景
 *
 * 背景 + 玩家角色，WASD/方向键移动，ESC 退出。
 * 演示 Godot 风格场景组合：在 onEnter() 中用 addChild() 拼装。
 *
 * 用法（main.cpp）：
 *   gm.changeScene(std::make_unique<DemoScene>());
 */
class DemoScene : public Scene {
public:
    DemoScene();
    ~DemoScene() override = default;

    void onEnter() override;
    void onUpdate(float dt) override;
    bool handleEvent(const SDL_Event& event) override;

private:
    void createBackground();
    void createPlayer();
    void handleMovement(float dt);
    bool isKeyDown(SDL_Keycode key) const;

    Sprite* m_background = nullptr;
    Sprite* m_player     = nullptr;

    std::unordered_map<SDL_Keycode, bool> m_keysDown;
};

#endif // DEMO_SCENE_H
