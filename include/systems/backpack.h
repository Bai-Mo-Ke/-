#ifndef BACKPACK_H
#define BACKPACK_H

#include <map>
#include <memory>
#include "core/sprite.h"

class Item;

/**
 * 背包类 —— 继承 Project、Sprite
 * 数据：物品列表（map<物品, int>），大小，页数
 * 可选排列方式：字母，数量，稀有度（?）
 * 函数：删除物品（物品，数量），添加物品（物品，数量）
 */
class Backpack : public Sprite {
public:
    Backpack() = default;
    explicit Backpack(int capacity);
    virtual ~Backpack() = default;

    // === 函数 ===
    bool addItem(std::shared_ptr<Item> item, int count);     // 添加物品（物品，数量）
    bool removeItem(std::shared_ptr<Item> item, int count);  // 删除物品（物品，数量）

    // === 数据 ===
    int getCapacity() const;
    int getPageCount() const;

    // TODO: 排列方式 —— 字母/数量/稀有度（?）

private:
    std::map<std::shared_ptr<Item>, int> m_items;  // 物品列表
    int m_capacity;   // 大小
    int m_pageCount;  // 页数
    static constexpr int ITEMS_PER_PAGE = 20;
};

#endif // BACKPACK_H
