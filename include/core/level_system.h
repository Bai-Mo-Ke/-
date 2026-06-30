#ifndef LEVEL_SYSTEM_H
#define LEVEL_SYSTEM_H

/**
 * LevelSystem 类 —— 独立混入基类，提供等级成长能力
 *
 * 不继承任何图形类，只负责等级/经验的纯数据与逻辑。
 * Character 通过多重继承同时获得 Sprite（图形）和 LevelSystem（等级）。
 * Enemy  重写 gainExp / levelUp 为空操作，锁死等级。
 */
class LevelSystem {
public:
    LevelSystem() = default;
    explicit LevelSystem(int initialLevel);
    virtual ~LevelSystem() = default;

    // === 等级 ===
    int  getLevel() const;
    void setLevel(int level);           // Enemy 用于初始设定

    // === 经验 ===
    int  getExp() const;
    int  getExpToNext() const;
    virtual void gainExp(int exp);      // Enemy 重写为空

    // === 升级 ===
    virtual void levelUp();             // Enemy 重写为空

protected:
    static int calcExpToNext(int level);  // 经验曲线

private:
    int m_level     = 1;
    int m_exp       = 0;
    int m_expToNext = 100;  // Lv.1 → Lv.2
};

#endif // LEVEL_SYSTEM_H
