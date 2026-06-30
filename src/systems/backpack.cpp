#include "systems/backpack.h"
#include "entities/item.h"

Backpack::Backpack(int capacity)
    : m_capacity(capacity)
    , m_pageCount(1) {
}

bool Backpack::addItem(std::shared_ptr<Item> item, int count) {
    // TODO: 实现添加物品，检查容量
    (void)item;
    (void)count;
    return false;
}

bool Backpack::removeItem(std::shared_ptr<Item> item, int count) {
    // TODO: 实现删除物品
    (void)item;
    (void)count;
    return false;
}

int Backpack::getCapacity() const {
    return m_capacity;
}

int Backpack::getPageCount() const {
    return m_pageCount;
}
