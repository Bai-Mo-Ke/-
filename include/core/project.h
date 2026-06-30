#ifndef PROJECT_H
#define PROJECT_H

#include <string>

/**
 * Project 类 —— 所有类的基类
 * 提供最基础的数据：名称、坐标、图层
 */
class Project {
public:
    Project() = default;
    explicit Project(const std::string& name);
    Project(const std::string& name, float x, float y, int layer = 0);
    virtual ~Project() = default;

    // === 名称 ===
    const std::string& getName() const;
    void setName(const std::string& name);

    // === 坐标 ===
    float getX() const;
    void  setX(float x);
    float getY() const;
    void  setY(float y);
    void  setPosition(float x, float y);

    // === 图层 ===
    int  getLayer() const;
    void setLayer(int layer);

private:
    std::string m_name;
    float m_x     = 0.0f;
    float m_y     = 0.0f;
    int   m_layer = 0;   // 渲染层级，值越大越靠前
};

#endif // PROJECT_H
