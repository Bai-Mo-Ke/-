#ifndef ENEMY_H
#define ENEMY_H

#include <vector>
#include <memory>
#include "core/sprite.h"
#include "core/level_system.h"
#include "systems/backpack.h"

class Item;

/**
 * 敌人类 —— 多重继承 Sprite + LevelSystem
 *   Sprite      → 名称、图形绘制
 *   LevelSystem → 等级（锁死），gainExp / levelUp 重写为空
 */
class Enemy : public Sprite, public LevelSystem {
public:
    Enemy() = default;
    virtual ~Enemy() = default;

    // === 函数 ===
    std::vector<std::shared_ptr<Item>> dropItems();  // 掉落物品

    // === 锁死等级 ===
    void gainExp(int exp) override { (void)exp; /* 敌人不获取经验 */ }
    void levelUp()    override { /* 敌人不升级 */ }

    // TODO: 各项属性
    // TODO: 掉落表

private:
    // TODO: 各项属性
    Backpack m_backpack;
    // TODO: 掉落物品表
};

#endif // ENEMY_H
