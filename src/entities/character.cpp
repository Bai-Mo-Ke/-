#include "entities/character.h"

void Character::obtainItem(std::shared_ptr<Item> item, int count) {
    // TODO: 实现获得物品
    m_backpack.addItem(item, count);
}

void Character::discardItem(std::shared_ptr<Item> item, int count) {
    // TODO: 实现丢弃物品
    m_backpack.removeItem(item, count);
}

void Character::attack(Enemy& target, int skillId) {
    // TODO: 实现攻击逻辑
    (void)target;
    (void)skillId;
}

Backpack& Character::getBackpack() {
    return m_backpack;
}
