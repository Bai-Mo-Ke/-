#ifndef SPRITE_H
#define SPRITE_H

#include <SDL3/SDL.h>
#include "core/node_2d.h"
#include <string>

/**
 * Sprite 类 —— 继承 Node2D，所有可视对象的基类
 *
 * 提供：
 *   - 纹理加载（SDL3_image：PNG/JPG/BMP 等）
 *   - 纹理渲染（draw）
 *   - 尺寸管理（width/height）
 *   - 事件处理（handleEvent）
 *
 * 用法：
 *   auto spr = std::make_unique<Sprite>("Player");
 *   spr->loadTexture(renderer, "assets/textures/characters/player.png");
 *   spr->setPosition(400, 300);
 *   spr->setLayer(5);
 *   parent->addChild(std::move(spr));
 */
class Sprite : public Node2D
{
public:
    Sprite() = default;
    explicit Sprite(const std::string& name);
    ~Sprite() override;

    // === 纹理 ===
    /// 从文件加载纹理（支持 PNG/JPG/BMP，需 SDL3_image）
    bool loadTexture(SDL_Renderer* renderer, const std::string& path);

    /// 直接设置已创建的纹理（不接管所有权时设置 owns=false）
    void setTexture(SDL_Texture* texture, float width, float height, bool owns = true);

    /// 获取当前纹理（可能为 nullptr）
    SDL_Texture* getTexture() const;

    /// 是否有纹理
    bool hasTexture() const;

    // === 尺寸 ===
    void  setSize(float w, float h);
    float getWidth()  const;
    float getHeight() const;

    // === 每帧调用 ===
    void onUpdate(float deltaTime) override;              // Node 生命周期 → 调用 update()
    virtual void update(float deltaTime);                 // 逻辑更新（子类重写）
    void draw(SDL_Renderer* renderer) override;           // 绘制
    bool handleEvent(const SDL_Event& event) override;    // 事件处理

private:
    SDL_Texture* m_texture = nullptr;
    float m_width  = 32.0f;
    float m_height = 32.0f;
    bool m_ownsTexture = false;
};

#endif // SPRITE_H
