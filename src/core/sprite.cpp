#include "core/sprite.h"
#include "utils/log.h"
#include <SDL3_image/SDL_image.h>

Sprite::Sprite(const std::string& name) : Node2D(name) {}

Sprite::~Sprite() {
    if (m_texture && m_ownsTexture) {
        SDL_DestroyTexture(m_texture);
    }
}

// ============================================================
// 纹理
// ============================================================

bool Sprite::loadTexture(SDL_Renderer* renderer, const std::string& path) {
    if (!renderer) return false;

    Log::getInstance().log(2, "loadTexture: \"" + getName() + "\" <- " + path);

    if (m_texture && m_ownsTexture) {
        SDL_DestroyTexture(m_texture);
        m_texture = nullptr;
    }

    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface) {
        Log::getInstance().log(1, "ERROR: IMG_Load failed [" + path + "] — " + SDL_GetError());
        return false;
    }

    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surface);
    if (!tex) {
        Log::getInstance().log(1, std::string("ERROR: CreateTextureFromSurface failed — ") + SDL_GetError());
        SDL_DestroySurface(surface);
        return false;
    }

    m_width  = static_cast<float>(surface->w);
    m_height = static_cast<float>(surface->h);
    SDL_DestroySurface(surface);

    m_texture     = tex;
    m_ownsTexture = true;

    Log::getInstance().log(1, "texture loaded: \"" + getName() + "\" " +
             std::to_string(int(m_width)) + "x" + std::to_string(int(m_height)));
    return true;
}

void Sprite::setTexture(SDL_Texture* texture, float w, float h, bool owns) {
    if (m_texture && m_ownsTexture) SDL_DestroyTexture(m_texture);
    m_texture = texture;
    m_width = w;
    m_height = h;
    m_ownsTexture = owns;
}

SDL_Texture* Sprite::getTexture() const { return m_texture; }
bool Sprite::hasTexture()         const { return m_texture != nullptr; }

void  Sprite::setSize(float w, float h) { m_width = w; m_height = h; }
float Sprite::getWidth()  const          { return m_width; }
float Sprite::getHeight() const          { return m_height; }

// ============================================================
// 每帧
// ============================================================

void Sprite::onUpdate(float dt) { update(dt); }
void Sprite::update(float)      {}

void Sprite::draw(SDL_Renderer* renderer) {
    if (!m_texture) {
        SDL_FRect r{getGlobalX(), getGlobalY(), m_width, m_height};
        SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
        SDL_RenderFillRect(renderer, &r);
        return;
    }

    SDL_FRect dst{getGlobalX(), getGlobalY(), m_width, m_height};
    SDL_RenderTexture(renderer, m_texture, nullptr, &dst);
}

bool Sprite::handleEvent(const SDL_Event&) { return false; }
