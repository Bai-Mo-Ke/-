#ifndef NODE_2D_H
#define NODE_2D_H

#include "core/node.h"

/**
 * Node2D 类 —— 2D 空间节点，替代原 Project 类
 *
 * 继承 Node，增加坐标 (x, y) 和渲染图层 (layer)。
 * getGlobalX/Y() 沿父链累加坐标，getGlobalLayer() 取祖先最大 layer。
 */
class Node2D : public Node {
public:
    using Node::Node;

    // === 兼容旧 Project 构造 ===
    // 单参数构造由 using Node::Node 继承，此处仅新增三参数版本
    Node2D() = default;
    Node2D(const std::string& name, float x, float y, int layer = 0);

    // === 坐标 ===
    float getX() const;
    void  setX(float x);
    float getY() const;
    void  setY(float y);
    void  setPosition(float x, float y);

    // === 全局坐标（沿父链累加） ===
    float getGlobalX() const;
    float getGlobalY() const;

    // === 图层 ===
    int  getLayer() const;
    void setLayer(int layer);

    // === 全局图层（取祖先链中最大值） ===
    int  getGlobalLayer() const;

    // === 绘制（默认空，Sprite 子类重写） ===
    virtual void draw(SDL_Renderer* renderer);

private:
    float m_x = 0.0f;
    float m_y = 0.0f;
    int   m_layer = 0;
};

#endif // NODE_2D_H
