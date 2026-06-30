#include "entities/item.h"

void Item::use(Character& target) {
    // TODO: 实现物品使用逻辑
    (void)target;
}

void Item::inspect() const {
    // TODO: 实现查看物品逻辑
}

const std::string& Item::getDescription() const {
    return m_description;
}

void Item::setDescription(const std::string& desc) {
    m_description = desc;
}
