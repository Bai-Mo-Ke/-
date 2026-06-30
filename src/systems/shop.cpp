#include "systems/shop.h"
#include "entities/character.h"
#include "entities/item.h"

bool Shop::buyItem(Character& buyer, std::shared_ptr<Item> item, int count) {
    // TODO: 实现购买逻辑（检查金钱、库存）
    (void)buyer;
    (void)item;
    (void)count;
    return false;
}

bool Shop::sellItem(Character& seller, std::shared_ptr<Item> item, int count) {
    // TODO: 实现卖出逻辑
    (void)seller;
    (void)item;
    (void)count;
    return false;
}

int Shop::getPageCount() const {
    return m_pageCount;
}
