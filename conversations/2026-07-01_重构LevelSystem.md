---
date: 2026-07-01
summary: LevelSystem 从独立工具类重构为混入基类，Character 可升级，Enemy 锁死等级
---

## 变更原因
原设计 LevelSystem 是独立工具类（`void gainExp(Character&, int)`），Character 升级需要借助外部类操作自己，绕了一圈。实际上等级是角色/敌人自身的属性，应该直接内置。

## 完成内容

### LevelSystem 迁移到 core/ 并继承 Sprite
- 新位置：`include/core/level_system.h`（原 `include/systems/level_system.h` 已删除）
- 继承链：`Project → Sprite → LevelSystem`
- 包含：m_level, m_exp, m_expToNext, gainExp(), levelUp(), calcExpToNext()
- 经验曲线：Lv.N → N+1 需要 100×N 经验

### Character 改为继承 LevelSystem
- 旧：`class Character : public Sprite`
- 新：`class Character : public LevelSystem`
- 移除了自己的 m_level 字段（现在从 LevelSystem 继承）
- 正常获得经验、自动升级

### Enemy 改为继承 LevelSystem，锁死等级
- 旧：`class Enemy : public Sprite`（自己管理 m_level）
- 新：`class Enemy : public LevelSystem`
- `gainExp()` override 为空操作 —— 无法获取经验
- `levelUp()` override 为空操作 —— 无法升级
- 等级通过构造时 `setLevel()` 或 `LevelSystem(initialLevel)` 锁定

### 继承关系变化
之前：
  Sprite → Character (自己管 m_level)
  Sprite → Enemy   (自己管 m_level)
  独立: LevelSystem (外部工具)

现在：
  Sprite → LevelSystem → Character (可升级)
                       → Enemy    (锁死等级)
