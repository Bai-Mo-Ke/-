#include "core/level_system.h"

LevelSystem::LevelSystem(int initialLevel)
    : m_level(initialLevel)
    , m_exp(0)
    , m_expToNext(calcExpToNext(initialLevel)) {
}

// === 等级 ===

int LevelSystem::getLevel() const {
    return m_level;
}

void LevelSystem::setLevel(int level) {
    m_level = level;
    m_expToNext = calcExpToNext(level);
}

// === 经验 ===

int LevelSystem::getExp() const {
    return m_exp;
}

int LevelSystem::getExpToNext() const {
    return m_expToNext;
}

void LevelSystem::gainExp(int exp) {
    m_exp += exp;
    while (m_exp >= m_expToNext) {
        m_exp -= m_expToNext;
        levelUp();
    }
}

// === 升级 ===

void LevelSystem::levelUp() {
    ++m_level;
    m_expToNext = calcExpToNext(m_level);
    // TODO: 属性成长（HP/MP/攻击力等提升）
}

// === 经验曲线 ===

int LevelSystem::calcExpToNext(int level) {
    return 100 * level;
}
