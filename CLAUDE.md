# Godot 风格节点树核心

## 项目概述
C++17 Godot 风格节点树核心库，提供 Node/Node2D/Scene/SceneTree 基础架构，SDL3 渲染/输入，CMake 构建。

## 技术栈
- C++17
- CMake 3.16+
- SDL3（渲染 + 输入）

## 项目结构
```
swork/
├── CLAUDE.md                # 项目文档（本文件）
├── CMakeLists.txt           # 构建配置
├── include/
│   ├── core/                # Node, Node2D, Sprite, Scene, SceneTree, GameManager
│   ├── ui/                  # Button
│   └── utils/               # Log
└── src/                     # 源文件（与 include 一一对应）
```

## 类继承关系
```
Node (名称 / parent-children 树 / 生命周期)
  ├── Node2D (x, y / layer / 全局坐标 / draw 虚函数)
  │     └── Sprite (update / draw / handleEvent)
  │           └── Button (UI 按钮，onClick 回调)
  └── Scene (节点树根 / overlay / pausesBelow / layer 排序渲染)

独立类:
  SceneTree  — 场景栈管理器（pushScene / popScene / changeScene / queueFree）
  GameManager — SDL 单例（init / run / getRenderer）
  Log        — 日志单例（分级输出）
```

## SDL3 驱动流程
```
GameManager::run()
  ├── SceneTree::processEvents()
  │     └── SDL_PollEvent → 栈顶优先分发 → Node::propagateEvent()
  ├── SceneTree::update(dt)
  │     └── 栈顶优先更新 → pausesBelow 阻断 → Node::propagateUpdate()
  ├── SceneTree::processQueue()
  │     └── 执行 queueFree() 延迟删除
  └── SceneTree::render()
        └── SDL_RenderClear → 从底到顶渲染 → Scene::onRender()
              └── 收集 Node2D 子孙 → 按 layer 排序 → 逐个 draw(renderer)
```

## Node 核心接口
```cpp
// 树结构
void addChild(unique_ptr<Node> child);
unique_ptr<Node> removeChild(Node* child);
Node* findNode(const string& path);   // "HUD/HPBar"
Node* getChild(const string& name);
vector<Node*> getChildren();

// 生命周期（子类重写）
virtual void onEnter();                  // 进入场景树
virtual void onExit();                   // 离开场景树
virtual void onUpdate(float deltaTime);  // 每帧逻辑
virtual void onRender(SDL_Renderer*);    // 绘制
virtual bool handleEvent(const SDL_Event&); // 事件（true=已消费）

// 其他
void queueFree();         // 延迟删除（帧末执行）
void setActive(bool);
```

## Node2D（2D 空间节点）
- `setPosition(x, y)` / `getX()` / `getY()`
- `setLayer(int)` / `getLayer()`
- `getGlobalX()` / `getGlobalY()` — 沿父链累加
- `getGlobalLayer()` — 取祖先最大 layer
- `virtual void draw(SDL_Renderer*)` — 默认空，Sprite 重写

## Scene（场景 = 节点树根）
- 继承 Node，在 `onEnter()` 中通过 `addChild()` 构建内容
- `setOverlay(true)` — 叠加模式（不暂停下层）
- `setPausesBelow(true)` — 阻断下层 update
- `onRender()` — 自动收集 Node2D 子孙按 layer 排序绘制

## SceneTree（场景栈）
```cpp
void pushScene(unique_ptr<Scene>);     // 压入场景
unique_ptr<Scene> popScene();          // 弹出栈顶
void changeScene(unique_ptr<Scene>);   // 替换所有场景

// 每帧
void processEvents();  // 栈顶优先分发
void update(float dt); // pausesBelow 阻断
void render();         // 从底到顶叠加
void processQueue();   // queueFree 清理
```

## 场景叠加示例
```cpp
// 世界 + HUD 叠加
sceneTree.pushScene(worldScene);
auto hud = make_unique<HUDScene>();
hud->setOverlay(true);
sceneTree.pushScene(move(hud));

// 模态暂停
auto pause = make_unique<PauseScene>();
pause->setOverlay(true);
pause->setPausesBelow(true);
sceneTree.pushScene(move(pause));
```

## Button
- 继承 Sprite，`handleEvent()` 监听鼠标事件
- `onClick`（std::function）公开成员，赋值 lambda
- `draw()` 用 SDL_RenderFillRect + SDL_RenderDebugText

## GameManager 用法
```cpp
auto& gm = GameManager::getInstance();
gm.init("Title", 1024, 768);
gm.changeScene(make_unique<MyScene>());
gm.run();
```

## 构建命令
```bash
# 需要先安装 SDL3
mkdir build && cd build
cmake ..
cmake --build .
```
