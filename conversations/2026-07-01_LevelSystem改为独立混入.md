---
date: 2026-07-01
summary: LevelSystem 取消继承 Sprite，改为独立混入类；Character/Enemy 使用多重继承
---

## 变更原因
上一版 LevelSystem 继承 Sprite，导致语义错误——"等级系统是一个精灵"。实际上 LevelSystem 只负责等级/经验的纯数据与逻辑，与图形无关。

## 完成内容

### LevelSystem 不再继承任何类
- 旧：`class LevelSystem : public Sprite`（链式继承：LevelSystem → Sprite → Project）
- 新：`class LevelSystem`（独立混入，无基类）
- 依然包含：m_level, m_exp, m_expToNext, gainExp(), levelUp(), calcExpToNext()

### Character 和 Enemy 改为多重继承
- Character：`class Character : public Sprite, public LevelSystem`
- Enemy：`class Enemy : public Sprite, public LevelSystem`
- 无菱形问题：LevelSystem 不继承 Project，两条继承链独立
- Enemy 依然重写 gainExp/levelUp 为空，锁死等级

### 当前继承图
```
Project → Sprite ──┐
                    ├→ Character  (图形 + 可升级)
LevelSystem ────────┘

Project → Sprite ──┐
                    ├→ Enemy      (图形 + 锁死等级)
LevelSystem ────────┘
```
