#ifndef QUEST_H
#define QUEST_H

#include <string>
#include "core/sprite.h"

class Character;

/**
 * 任务类 —— 继承 Project、Sprite
 * 数据：目标，数量
 * 函数：完成任务（完成者），给予奖励（完成者）
 */
class Quest : public Sprite {
public:
    Quest() = default;
    virtual ~Quest() = default;

    // === 函数 ===
    virtual void complete(Character& completer);   // 完成任务（完成者）
    virtual void giveReward(Character& completer);  // 给予奖励（完成者）

    // === 数据 ===
    const std::string& getTarget() const;
    void setTarget(const std::string& target);
    int getRequiredCount() const;
    void setRequiredCount(int count);

private:
    std::string m_target;   // 目标
    int m_requiredCount;    // 数量
    // TODO: 奖励数据
};

#endif // QUEST_H
