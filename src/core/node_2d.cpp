#include "core/node_2d.h"
#include <algorithm>

// ============================================================
// 构造（兼容旧 Project API）
// ============================================================

Node2D::Node2D(const std::string& name, float x, float y, int layer)
    : Node(name)
    , m_x(x)
    , m_y(y)
    , m_layer(layer) {
}

// ============================================================
// 坐标
// ============================================================

float Node2D::getX() const {
    return m_x;
}

void Node2D::setX(float x) {
    m_x = x;
}

float Node2D::getY() const {
    return m_y;
}

void Node2D::setY(float y) {
    m_y = y;
}

void Node2D::setPosition(float x, float y) {
    m_x = x;
    m_y = y;
}

// ============================================================
// 全局坐标
// ============================================================

float Node2D::getGlobalX() const {
    float x = m_x;
    for (const Node2D* p = dynamic_cast<const Node2D*>(getParent());
         p; p = dynamic_cast<const Node2D*>(p->getParent())) {
        x += p->m_x;
    }
    return x;
}

float Node2D::getGlobalY() const {
    float y = m_y;
    for (const Node2D* p = dynamic_cast<const Node2D*>(getParent());
         p; p = dynamic_cast<const Node2D*>(p->getParent())) {
        y += p->m_y;
    }
    return y;
}

// ============================================================
// 图层
// ============================================================

int Node2D::getLayer() const {
    return m_layer;
}

void Node2D::setLayer(int layer) {
    m_layer = layer;
}

int Node2D::getGlobalLayer() const {
    int layer = m_layer;
    for (const Node* p = getParent(); p; p = p->getParent()) {
        if (auto* n2d = dynamic_cast<const Node2D*>(p)) {
            layer = std::max(layer, n2d->m_layer);
        }
    }
    return layer;
}

// ============================================================
// 绘制（默认空，Sprite 子类重写）
// ============================================================

void Node2D::draw(SDL_Renderer* /*renderer*/) {
    // 默认无绘制，Sprite 子类重写此方法
}
