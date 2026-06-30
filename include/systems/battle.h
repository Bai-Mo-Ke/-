#ifndef BATTLE_H
#define BATTLE_H

#include <memory>

class Character;
class Enemy;

/**
 * 战斗系统 —— 管理回合制战斗流程
 */
class BattleSystem {
public:
    BattleSystem() = default;
    ~BattleSystem() = default;

    // TODO: 开始战斗（角色 vs 敌人）
    // void startBattle(Character& player, Enemy& enemy);

    // TODO: 回合逻辑
    // TODO: 计算伤害
    // TODO: 战斗结算（经验、掉落、任务进度）
};

#endif // BATTLE_H
