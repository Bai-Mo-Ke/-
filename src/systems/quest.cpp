#include "systems/quest.h"
#include "entities/character.h"

void Quest::complete(Character& completer) {
    // TODO: 标记任务完成，调用 giveReward
    (void)completer;
}

void Quest::giveReward(Character& completer) {
    // TODO: 给予奖励
    (void)completer;
}

const std::string& Quest::getTarget() const {
    return m_target;
}

void Quest::setTarget(const std::string& target) {
    m_target = target;
}

int Quest::getRequiredCount() const {
    return m_requiredCount;
}

void Quest::setRequiredCount(int count) {
    m_requiredCount = count;
}
