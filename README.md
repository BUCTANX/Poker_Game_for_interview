# 🃏 TriPeaks Solitaire (Cocos2d-x C++)

基于 Cocos2d-x 3.17 引擎开发的纸牌消除类游戏（TriPeaks/Golf 玩法变种）。
本项目用于演示 C++ 游戏开发基础、面向对象设计模式 (MVC) 以及内存管理能力。

## 📺 项目演示 (Screenshots)

*(建议在这里放一张游戏运行的截图，你可以把截图放在项目根目录，命名为 screenshot.png)*
![Game Screenshot](screenshot.png)

## 🛠️ 技术栈 (Tech Stack)

*   **Engine**: Cocos2d-x 3.17.2
*   **Language**: C++ 11
*   **IDE**: Visual Studio 2017/2019
*   **Platform**: Windows (可移植至 Android/iOS)
*   **Tools**: Python 2.7 (Build tool)

## 🏗️ 架构设计 (Architecture)

本项目严格遵循 **MVC (Model-View-Controller)** 设计模式，以确保代码的解耦和可维护性。

### 1. Model (数据层) - `Classes/models`
*   **`CardModel`**: 纯数据类。
    *   负责存储纸牌属性（花色 Suit、点数 Rank、正反面状态 `isFaceUp`）。
    *   负责资源路径的拼接逻辑 (`getRankString`, `getNumberImageName`)。
    *   继承自 `cocos2d::Ref`，使用引用计数管理内存。
*   **`GameStep`**: 结构体。
    *   用于记录每一步的操作（操作类型、卡牌对象、起始位置、覆盖关系），服务于**回退 (Undo)** 功能。

### 2. View (视图层) - `Classes/views`
*   **`CardView`**: 组合节点。
    *   继承自 `cocos2d::Node`。
    *   负责将碎片的图片资源（底板、数字、花色）动态拼装成一张完整的扑克牌。
    *   处理触摸点击判定（`convertToNodeSpace` + `containsPoint`）。
*   **`GameScene`**: 游戏主场景。
    *   负责 UI 布局（金字塔排列、备用堆、废弃堆）。
    *   负责粒子特效 (`ParticleExplosion`) 和 动画表现 (`Spawn`, `Sequence`, `EaseBack`).

### 3. Controller/Manager (控制层) - `Classes/managers`
*   **`GameManager`**: 单例模式 (Singleton)。
    *   封装核心游戏规则算法（判定两张牌是否符合 `abs(rank1 - rank2) == 1`）。

## 💡 核心功能与实现细节

### 1. 动态卡牌组装
为了节省纹理内存，未直接使用 52 张整图，而是采用 **"底板 + 数字 + 花色"** 动态拼装的方式。`CardView` 根据 `CardModel` 的数据在 `init` 阶段组装 Sprite。

### 2. 坐标与层级管理
*   实现了金字塔布局算法，自动计算每层卡牌的遮挡关系 (`ZOrder`)。
*   使用物理碰撞检测思想 (`BoundingBox` + `ZOrder` 判定) 来实时计算卡牌是否被“解锁”。

### 3. 回退系统 (Undo System)
*   维护一个 `std::vector<GameStep> _historyStack` 作为操作栈。
*   **命令模式 (Command Pattern)** 的简化应用：每次移动牌时，入栈当前状态；点击回退时，弹栈并执行逆向动画，恢复数据和 UI 状态。

### 4. 内存管理
*   严格遵循 Cocos2d-x 的内存管理机制。
*   Model 与 View 分离，View 持有 Model 的引用 (`retain`)，并在析构时释放 (`release`)，防止悬垂指针。

## 🚀 如何运行 (How to Run)

1.  克隆本项目到本地。
2.  确保已安装 **Visual Studio** (带 C++ 桌面开发组件) 和 **Python 2.7**。
3.  进入 `proj.win32` 目录，打开 `PokerGame.sln`。
4.  如果是首次运行，请右键解决方案 -> **重定目标 (Retarget Solution)** 以匹配本机的 Windows SDK。
5.  按 `Ctrl + F5` 编译运行。

---
*Author: [你的名字]*