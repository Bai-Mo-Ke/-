#ifndef CHARACTER_H
#define CHARACTER_H

#include <vector>
#include <memory>
#include "core/sprite.h"
#include "core/level_system.h"
#include "systems/backpack.h"

class Item;
class Quest;

/**
 * 角色类 —— 多重继承 Sprite + LevelSystem
 *   Sprite      → 名称、图形绘制
 *   LevelSystem → 等级、经验、升级（正常启用）
 */
class Character : public Sprite, public LevelSystem {
public:
    Character() = default;
    virtual ~Character() = default;

    // === 函数 ===
    void obtainItem(std::shared_ptr<Item> item, int count);   // 获得物品
    void discardItem(std::shared_ptr<Item> item, int count);  // 丢弃物品
    virtual void attack(class Enemy& target, int skillId);    // 攻击

    // === 数据 ===
    Backpack& getBackpack();

    // TODO: 各项属性（HP, MP, 攻击力, 防御力, 速度 等）
    // TODO: 技能列表

private:
    // TODO: 各项属性
    Backpack m_backpack;
    std::vector<std::shared_ptr<Quest>> m_quests;  // 任务列表
};

#endif // CHARACTER_H
