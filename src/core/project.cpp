#include "core/project.h"

Project::Project(const std::string& name)
    : m_name(name)
    , m_x(0.0f)
    , m_y(0.0f)
    , m_layer(0) {
}

Project::Project(const std::string& name, float x, float y, int layer)
    : m_name(name)
    , m_x(x)
    , m_y(y)
    , m_layer(layer) {
}

// === 名称 ===

const std::string& Project::getName() const {
    return m_name;
}

void Project::setName(const std::string& name) {
    m_name = name;
}

// === 坐标 ===

float Project::getX() const {
    return m_x;
}

void Project::setX(float x) {
    m_x = x;
}

float Project::getY() const {
    return m_y;
}

void Project::setY(float y) {
    m_y = y;
}

void Project::setPosition(float x, float y) {
    m_x = x;
    m_y = y;
}

// === 图层 ===

int Project::getLayer() const {
    return m_layer;
}

void Project::setLayer(int layer) {
    m_layer = layer;
}
