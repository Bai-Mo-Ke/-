#ifndef ITEM_H
#define ITEM_H

#include <string>
#include "core/sprite.h"

/**
 * 物品类 —— 继承 Project、Sprite
 * 数据：描述，效果
 * 函数：使用物品（对象），查看物品（）
 */
class Item : public Sprite {
public:
    Item() = default;
    virtual ~Item() = default;

    // === 函数 ===
    virtual void use(class Character& target);   // 使用物品（对象）
    virtual void inspect() const;                 // 查看物品（）

    // === 数据 ===
    const std::string& getDescription() const;
    void setDescription(const std::string& desc);

    // TODO: 效果（属性加成/回复等）

private:
    std::string m_description;
    // TODO: 效果数据(根据游戏设计，可能是属性加成、回复量等)
};

#endif // ITEM_H
