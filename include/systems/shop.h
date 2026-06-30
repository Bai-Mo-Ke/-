#ifndef SHOP_H
#define SHOP_H

#include <map>
#include <memory>
#include "core/sprite.h"

class Item;
class Character;

/**
 * 商店类 —— 继承 Project、Sprite
 * 数据：const 物品列表（map<物品, int>），大小，页数
 * 可选排列方式：字母，数量，稀有度（?）
 * 函数：购买物品，卖出物品
 */
class Shop : public Sprite {
public:
    Shop() = default;
    virtual ~Shop() = default;

    // === 函数 ===
    bool buyItem(Character& buyer, std::shared_ptr<Item> item, int count);  // 购买物品（物品，数量）
    bool sellItem(Character& seller, std::shared_ptr<Item> item, int count); // 卖出物品（物品，数量）

    // === 数据 ===
    // TODO: 初始化物品列表
    int getPageCount() const;

private:
    std::map<std::shared_ptr<Item>, int> m_items;  // 物品列表（商店固定库存）
    int m_pageCount;  // 页数
    static constexpr int ITEMS_PER_PAGE = 20;
};

#endif // SHOP_H
