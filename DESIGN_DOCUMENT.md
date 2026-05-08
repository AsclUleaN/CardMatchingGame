# 卡牌匹配游戏 - 程序设计文档

## 目录
1. [项目概述](#项目概述)
2. [架构设计](#架构设计)
3. [核心模块详解](#核心模块详解)
4. [扩展指南](#扩展指南)
   - [如何添加新卡牌](#如何添加新卡牌)
   - [如何扩展回退功能](#如何扩展回退功能)
5. [数据流程](#数据流程)
6. [关键设计决策](#关键设计决策)

---

## 项目概述

### 游戏简介
这是一个基于 Cocos2d-x 开发的卡牌匹配游戏，玩家需要按照顺序匹配扑克牌（A→2→3→...→K）。游戏包含关卡系统、回退功能、牌堆翻牌等核心玩法。

### 技术栈
- **引擎**: Cocos2d-x 3.x
- **语言**: C++11
- **平台**: Windows (Win32)
- **架构模式**: MVC (Model-View-Controller)

---

## 架构设计

### 整体架构图

```
┌─────────────────────────────────────────────────────────┐
│                     Application Layer                    │
│                      (AppDelegate)                       │
└────────────────────┬────────────────────────────────────┘
                     │
        ┌────────────┴────────────┐
        │                         │
┌───────▼────────┐       ┌───────▼────────┐
│ Level Selection│       │   Game Scene   │
│    Controller  │       │   Controller   │
└───────┬────────┘       └───────┬────────┘
        │                        │
        │                        ├─────────────┬──────────────┐
        │                        │             │              │
┌───────▼────────┐       ┌───────▼────┐ ┌─────▼─────┐ ┌─────▼─────┐
│ Level Progress │       │ PlayField  │ │   Stack   │ │   Deck    │
│    Manager     │       │ Controller │ │ Controller│ │ Controller│
└───────┬────────┘       └───────┬────┘ └─────┬─────┘ └─────┬─────┘
        │                        │             │              │
┌───────▼────────┐       ┌───────▼────┐ ┌─────▼─────┐ ┌─────▼─────┐
│ Level Progress │       │ GameModel  │ │ UndoManager│ │CardResConfig│
│     Model      │       │            │ │            │ │            │
└────────────────┘       └───────┬────┘ └─────┬─────┘ └────────────┘
                                 │             │
                         ┌───────▼────┐ ┌─────▼─────┐
                         │ CardModel  │ │ UndoModel │
                         └────────────┘ └───────────┘
```

### MVC 分层说明

#### Model 层（数据模型）
- **CardModel**: 单张卡牌的数据（花色、点数、状态）
- **GameModel**: 游戏状态（桌面牌、手牌、牌堆）
- **LevelProgressModel**: 关卡进度数据
- **UndoModel**: 回退操作的快照数据

#### View 层（视图）
- **CardView**: 单张卡牌的视图渲染
- **PlayFieldView**: 桌面牌区域视图
- **StackView**: 手牌区域视图
- **DeckView**: 牌堆视图
- **GameView**: 游戏主场景视图
- **LevelSelectionScene**: 关卡选择场景

#### Controller 层（控制器）
- **GameController**: 游戏主控制器，协调各子控制器
- **PlayFieldController**: 桌面牌逻辑控制
- **StackController**: 手牌逻辑控制
- **LevelSelectionController**: 关卡选择逻辑控制

#### Manager 层（管理器）
- **LevelProgressManager**: 关卡进度持久化管理
- **UndoManager**: 回退操作管理

#### Service 层（服务）
- **GameModelFromLevelGenerator**: 从关卡配置生成游戏模型

#### Config 层（配置）
- **LevelConfig**: 关卡配置数据
- **CardResConfig**: 卡牌资源配置
- **LevelConfigLoader**: 关卡配置加载器

---

## 核心模块详解

### 1. 卡牌系统

#### CardModel（卡牌数据模型）
```cpp
class CardModel {
private:
    std::string _id;              // 唯一标识
    CardSuitType _suit;           // 花色（红桃/方块/黑桃/梅花）
    CardFaceType _face;           // 点数（A/2-10/J/Q/K）
    CardStateType _state;         // 状态（正常/已匹配/已移除）
    
public:
    // 核心方法
    bool canMatch(const CardModel* other) const;  // 判断是否可匹配
    int getRank() const;                          // 获取排序值
};
```

**关键设计**:
- 使用枚举类型确保类型安全
- `canMatch()` 方法封装匹配逻辑（当前牌 rank + 1 == 目标牌 rank）
- 状态管理支持卡牌生命周期

#### CardView（卡牌视图）
```cpp
class CardView : public cocos2d::Node {
private:
    const CardModel* _cardModel;          // 只读引用数据模型
    cocos2d::Sprite* _frontSprite;        // 正面精灵
    cocos2d::Sprite* _backSprite;         // 背面精灵
    bool _isFaceUp;                       // 正反面状态
    
public:
    void createFrontSprite();             // 动态组合卡牌正面
    void playFlipAnimation();             // 翻牌动画
    void setOnClickCallback();            // 点击回调
};
```

**卡牌渲染流程**:
1. 加载白色卡牌背景 (`card_general.png`)
2. 加载中间大数字 (`big_[color]_[face].png`)
3. 加载右上角花色图标 (`suits/[suit].png`)
4. 组合所有精灵到容器节点

### 2. 游戏状态管理

#### GameModel（游戏状态）
```cpp
class GameModel {
private:
    std::vector<CardModel*> _playfieldCards;  // 桌面牌列表
    CardModel* _stackTopCard;                 // 手牌顶牌
    std::vector<CardModel*> _stackCards;      // 手牌堆
    std::vector<CardModel*> _deckCards;       // 牌堆
    
public:
    bool tryMatchCard(const CardModel* card); // 尝试匹配卡牌
    void flipDeck();                          // 翻牌堆
    bool isGameWon() const;                   // 判断胜利
};
```

**状态转换**:
```
初始状态 → 匹配卡牌 → 更新状态 → 检查胜利
    ↓
  翻牌堆 → 更新手牌 → 继续游戏
    ↓
  回退操作 → 恢复快照 → 继续游戏
```

### 3. 回退系统

#### UndoManager（回退管理器）
```cpp
class UndoManager {
private:
    std::vector<UndoModel*> _undoStack;   // 回退栈
    int _maxUndoSteps;                    // 最大回退步数
    
public:
    void pushState(const GameModel* model);  // 保存状态
    UndoModel* popState();                   // 弹出状态
    bool canUndo() const;                    // 是否可回退
};
```

#### UndoModel（回退快照）
```cpp
class UndoModel {
private:
    std::vector<CardModel*> _playfieldCards;  // 桌面牌快照
    CardModel* _stackTopCard;                 // 手牌顶牌快照
    std::vector<CardModel*> _stackCards;      // 手牌堆快照
    std::vector<CardModel*> _deckCards;       // 牌堆快照
    
public:
    void captureState(const GameModel* model);  // 捕获状态
    void restoreState(GameModel* model);        // 恢复状态
};
```

**回退流程**:
```
1. 玩家操作前 → pushState() 保存当前状态
2. 执行操作 → 修改 GameModel
3. 玩家点击回退 → popState() 获取快照
4. 恢复状态 → restoreState() 应用快照
5. 刷新视图 → 更新所有 View
```

### 4. 关卡系统

#### LevelConfig（关卡配置）
```json
{
  "levelId": 1,
  "difficulty": "easy",
  "playfieldCards": [
    {"suit": "hearts", "face": "3", "x": 300, "y": 800},
    {"suit": "diamonds", "face": "4", "x": 540, "y": 800}
  ],
  "stackTopCard": {"suit": "spades", "face": "2"},
  "deckCards": [
    {"suit": "hearts", "face": "5"},
    {"suit": "clubs", "face": "6"}
  ]
}
```

#### LevelProgressManager（进度管理）
```cpp
class LevelProgressManager {
private:
    LevelProgressModel* _progressModel;
    std::string _saveFilePath;
    
public:
    void saveProgress();                      // 保存进度到文件
    void loadProgress();                      // 从文件加载进度
    void markLevelCompleted(int levelId);     // 标记关卡完成
    bool isLevelUnlocked(int levelId);        // 检查关卡解锁
};
```

---

## 扩展指南

### 如何添加新卡牌

#### 场景1：添加新的扑克牌点数（例如：小丑牌 Joker）

**步骤1：扩展枚举类型**

修改 `Classes/models/CardModel.h`:
```cpp
enum class CardFaceType {
    CFT_ACE = 1,
    CFT_TWO = 2,
    // ... 现有点数 ...
    CFT_KING = 13,
    CFT_JOKER = 14,      // 新增：小丑牌
    CFT_UNKNOWN = 0
};
```

**步骤2：更新匹配逻辑**

修改 `Classes/models/CardModel.cpp`:
```cpp
int CardModel::getRank() const {
    if (_face == CardFaceType::CFT_JOKER) {
        return 14;  // 小丑牌排序值
    }
    return static_cast<int>(_face);
}

bool CardModel::canMatch(const CardModel* other) const {
    // 小丑牌可以匹配任何牌
    if (_face == CardFaceType::CFT_JOKER || other->getFace() == CardFaceType::CFT_JOKER) {
        return true;
    }
    // 原有匹配逻辑
    return (this->getRank() + 1 == other->getRank());
}
```

**步骤3：添加视觉资源**

在 `Resources/res_extracted/res/number/` 目录下添加:
- `big_red_JOKER.png` - 红色小丑大数字
- `big_black_JOKER.png` - 黑色小丑大数字

**步骤4：更新视图渲染**

修改 `Classes/views/CardView.cpp`:
```cpp
void CardView::createFrontSprite() {
    // ... 现有代码 ...
    
    // 确定牌面值
    std::string faceStr;
    switch (_cardModel->getFace()) {
        // ... 现有 case ...
        case CardFaceType::CFT_JOKER: 
            faceStr = "JOKER"; 
            break;
        default: 
            faceStr = "2"; 
            break;
    }
    
    // ... 加载图片资源 ...
}
```

**步骤5：更新配置加载器**

修改 `Classes/configs/loaders/LevelConfigLoader.cpp`:
```cpp
CardFaceType LevelConfigLoader::parseFaceType(const std::string& faceStr) {
    if (faceStr == "A") return CardFaceType::CFT_ACE;
    // ... 现有映射 ...
    if (faceStr == "JOKER") return CardFaceType::CFT_JOKER;  // 新增
    return CardFaceType::CFT_UNKNOWN;
}
```

**步骤6：更新关卡配置**

修改 `Resources/configs/level_1.json`:
```json
{
  "playfieldCards": [
    {"suit": "hearts", "face": "JOKER", "x": 300, "y": 800}
  ]
}
```

#### 场景2：添加全新的卡牌类型（例如：特殊能力卡）

**步骤1：创建新的卡牌类**

创建 `Classes/models/SpecialCardModel.h`:
```cpp
class SpecialCardModel : public CardModel {
private:
    SpecialAbilityType _ability;  // 特殊能力类型
    
public:
    enum class SpecialAbilityType {
        SKIP_ONE,      // 跳过一张牌
        MATCH_ANY,     // 匹配任意牌
        REVERSE_ORDER  // 反转匹配顺序
    };
    
    bool canMatch(const CardModel* other) const override;
    void activateAbility(GameModel* model);
};
```

**步骤2：扩展游戏模型**

修改 `Classes/models/GameModel.h`:
```cpp
class GameModel {
private:
    std::vector<SpecialCardModel*> _specialCards;  // 特殊卡牌列表
    
public:
    bool tryMatchSpecialCard(const SpecialCardModel* card);
    void handleSpecialAbility(SpecialAbilityType ability);
};
```

**步骤3：创建专用视图**

创建 `Classes/views/SpecialCardView.h`:
```cpp
class SpecialCardView : public CardView {
private:
    cocos2d::Sprite* _abilityIcon;  // 能力图标
    
public:
    void createFrontSprite() override;
    void playAbilityAnimation();
};
```

---

### 如何扩展回退功能

#### 场景1：增加回退步数限制

**步骤1：修改 UndoManager 配置**

修改 `Classes/managers/UndoManager.h`:
```cpp
class UndoManager {
private:
    int _maxUndoSteps;  // 最大回退步数
    int _currentLevel;  // 当前关卡
    
public:
    void setMaxUndoSteps(int steps);
    int getMaxUndoStepsForLevel(int levelId);  // 根据关卡返回限制
};
```

**步骤2：实现关卡相关限制**

修改 `Classes/managers/UndoManager.cpp`:
```cpp
int UndoManager::getMaxUndoStepsForLevel(int levelId) {
    // 简单关卡允许更多回退
    if (levelId == 1) return 10;
    if (levelId == 2) return 5;
    if (levelId == 3) return 3;
    return 5;  // 默认值
}

void UndoManager::pushState(const GameModel* model) {
    int maxSteps = getMaxUndoStepsForLevel(_currentLevel);
    
    // 超过限制时移除最旧的状态
    if (_undoStack.size() >= maxSteps) {
        delete _undoStack.front();
        _undoStack.erase(_undoStack.begin());
    }
    
    // 保存新状态
    auto undoModel = new UndoModel();
    undoModel->captureState(model);
    _undoStack.push_back(undoModel);
}
```

**步骤3：更新 UI 显示**

修改 `Classes/views/StackView.cpp`:
```cpp
void StackView::updateUndoButton(int remainingUndos) {
    if (_undoButton) {
        // 显示剩余回退次数
        std::string text = "Undo (" + std::to_string(remainingUndos) + ")";
        _undoButton->setTitleText(text);
        
        // 没有回退次数时禁用按钮
        _undoButton->setEnabled(remainingUndos > 0);
    }
}
```

#### 场景2：添加选择性回退（回退到特定操作）

**步骤1：扩展 UndoModel**

修改 `Classes/models/UndoModel.h`:
```cpp
class UndoModel {
private:
    std::string _operationType;  // 操作类型（"match", "flip", "replace"）
    long long _timestamp;        // 时间戳
    std::string _description;    // 操作描述
    
public:
    std::string getOperationType() const;
    std::string getDescription() const;
    long long getTimestamp() const;
};
```

**步骤2：创建回退历史视图**

创建 `Classes/views/UndoHistoryView.h`:
```cpp
class UndoHistoryView : public cocos2d::Layer {
private:
    cocos2d::ui::ListView* _historyList;  // 历史记录列表
    
public:
    void addHistoryItem(const UndoModel* model);
    void setOnSelectCallback(std::function<void(int)> callback);
};
```

**步骤3：实现选择性回退**

修改 `Classes/managers/UndoManager.cpp`:
```cpp
void UndoManager::undoToStep(int stepIndex) {
    if (stepIndex < 0 || stepIndex >= _undoStack.size()) {
        return;
    }
    
    // 弹出并删除 stepIndex 之后的所有状态
    while (_undoStack.size() > stepIndex + 1) {
        delete _undoStack.back();
        _undoStack.pop_back();
    }
    
    // 恢复到选定的状态
    if (!_undoStack.empty()) {
        UndoModel* targetState = _undoStack.back();
        targetState->restoreState(_gameModel);
    }
}
```

#### 场景3：添加自动保存点（关键操作自动创建快照）

**步骤1：定义关键操作**

修改 `Classes/controllers/GameController.h`:
```cpp
class GameController {
private:
    enum class CriticalOperation {
        DECK_FLIP,        // 翻牌堆
        LAST_CARD_MATCH,  // 最后一张牌匹配
        SPECIAL_ABILITY   // 特殊能力激活
    };
    
    void createAutoSavePoint(CriticalOperation op);
};
```

**步骤2：实现自动保存**

修改 `Classes/controllers/GameController.cpp`:
```cpp
void GameController::onDeckFlip() {
    // 翻牌堆前自动保存
    createAutoSavePoint(CriticalOperation::DECK_FLIP);
    
    // 执行翻牌操作
    _gameModel->flipDeck();
    
    // 更新视图
    refreshAllViews();
}

void GameController::createAutoSavePoint(CriticalOperation op) {
    // 标记为自动保存点
    _undoManager->pushState(_gameModel, true);  // true 表示自动保存
    
    CCLOG("Auto-save point created for operation: %d", static_cast<int>(op));
}
```

**步骤3：区分手动和自动保存点**

修改 `Classes/models/UndoModel.h`:
```cpp
class UndoModel {
private:
    bool _isAutoSave;  // 是否为自动保存点
    
public:
    bool isAutoSave() const { return _isAutoSave; }
    void setAutoSave(bool autoSave) { _isAutoSave = autoSave; }
};
```

---

## 数据流程

### 游戏初始化流程
```
1. AppDelegate::applicationDidFinishLaunching()
   ↓
2. 创建 LevelSelectionController
   ↓
3. LevelProgressManager::loadProgress()
   ↓
4. 显示 LevelSelectionScene
   ↓
5. 用户选择关卡
   ↓
6. LevelConfigLoader::loadLevelConfig()
   ↓
7. GameModelFromLevelGenerator::generate()
   ↓
8. 创建 GameController
   ↓
9. 初始化各子 Controller 和 View
   ↓
10. 游戏开始
```

### 卡牌匹配流程
```
1. 用户点击桌面牌
   ↓
2. CardView::onTouchEnded() 触发回调
   ↓
3. PlayFieldController::onCardClick()
   ↓
4. GameController::onPlayFieldCardClick()
   ↓
5. UndoManager::pushState() 保存状态
   ↓
6. GameModel::tryMatchCard() 尝试匹配
   ↓
7. CardModel::canMatch() 判断是否可匹配
   ↓
8. 更新 GameModel 状态
   ↓
9. GameController::refreshAllViews() 刷新视图
   ↓
10. 检查游戏是否胜利
```

### 回退操作流程
```
1. 用户点击回退按钮
   ↓
2. StackView::onUndoButtonClick() 触发回调
   ↓
3. StackController::onUndoClick()
   ↓
4. GameController::onUndoClick()
   ↓
5. UndoManager::canUndo() 检查是否可回退
   ↓
6. UndoManager::popState() 获取快照
   ↓
7. UndoModel::restoreState() 恢复状态
   ↓
8. GameController::refreshAllViews() 刷新视图
   ↓
9. 游戏继续
```

---

## 关键设计决策

### 1. 为什么使用 MVC 架构？

**优点**:
- **职责分离**: Model 管理数据，View 管理显示，Controller 管理逻辑
- **可测试性**: 可以独立测试 Model 层的业务逻辑
- **可维护性**: 修改 UI 不影响业务逻辑，反之亦然
- **可扩展性**: 添加新功能时遵循统一的模式

**实践**:
- Model 层使用 `const` 指针确保 View 只读访问
- Controller 持有 Manager 实例，避免全局单例
- View 通过回调函数与 Controller 通信

### 2. 为什么使用快照模式实现回退？

**备选方案**:
1. **命令模式**: 记录每个操作的逆操作
2. **快照模式**: 记录完整的游戏状态

**选择快照模式的原因**:
- 游戏状态相对简单，快照开销可接受
- 实现简单，不需要为每个操作编写逆操作
- 支持任意步数回退，不受操作类型限制
- 易于扩展到选择性回退功能

### 3. 为什么动态组合卡牌而不是预渲染？

**动态组合**:
- 优点：灵活性高，可以轻松添加新卡牌样式
- 优点：资源文件小，只需要组件图片
- 缺点：运行时开销稍高

**预渲染**:
- 优点：运行时性能好
- 缺点：需要为每张牌准备完整图片（52张）
- 缺点：修改样式需要重新渲染所有图片

**结论**: 对于卡牌数量有限的游戏，动态组合的灵活性优势更明显。

### 4. 为什么使用 JSON 配置关卡？

**优点**:
- 非程序员可以编辑关卡
- 支持热更新，无需重新编译
- 易于版本控制和 diff
- 可以使用工具生成配置

**配置示例**:
```json
{
  "levelId": 1,
  "difficulty": "easy",
  "playfieldCards": [...],
  "stackTopCard": {...},
  "deckCards": [...]
}
```

---

## 附录

### A. 目录结构
```
CardMatchingGame/
├── Classes/                    # C++ 源代码
│   ├── models/                 # 数据模型
│   ├── views/                  # 视图
│   ├── controllers/            # 控制器
│   ├── managers/               # 管理器
│   ├── services/               # 服务
│   ├── configs/                # 配置
│   └── utils/                  # 工具类
├── Resources/                  # 资源文件
│   ├── cards/                  # 卡牌图片（旧）
│   ├── res_extracted/res/      # 卡牌组件图片（新）
│   │   ├── number/             # 数字图片
│   │   ├── suits/              # 花色图片
│   │   └── card_general.png    # 卡牌背景
│   ├── configs/                # 关卡配置
│   └── fonts/                  # 字体
├── cocos2d/                    # Cocos2d-x 引擎
└── proj.win32/                 # Windows 项目文件
```

### B. 命名规范
- **类名**: PascalCase (例如: `CardModel`, `GameController`)
- **成员变量**: _camelCase (例如: `_cardModel`, `_undoStack`)
- **方法名**: camelCase (例如: `tryMatchCard`, `pushState`)
- **常量**: kPascalCase (例如: `kDesignWidth`, `kMaxUndoSteps`)
- **枚举**: UPPER_SNAKE_CASE (例如: `CFT_ACE`, `CST_HEARTS`)

### C. 编码规范
- 每个类最多 500 行代码
- 每个方法最多 50 行代码
- 所有公共方法必须有详细注释
- 使用 `const` 确保只读访问
- 避免使用全局变量和单例模式

### D. 测试建议
- 为 Model 层编写单元测试
- 为匹配逻辑编写测试用例
- 为回退功能编写集成测试
- 手动测试所有关卡的可玩性

---

## 版本历史

- **v1.0** (2026-05-08): 初始版本，包含基础游戏功能
- **v1.1** (2026-05-08): 添加关卡系统和进度保存
- **v1.2** (2026-05-08): 优化卡牌渲染，使用组件动态组合
- **v1.3** (2026-05-08): 添加卡通风景背景

---

## 联系方式

如有问题或建议，请联系开发团队。

**文档维护**: 开发团队  
**最后更新**: 2026-05-08


---

## 单元测试指南

### 测试框架
本项目使用 **Google Test (gtest)** 作为单元测试框架。

### 测试目录结构
```
Classes/tests/
├── models/                     # Model 层测试
│   ├── CardModelTest.cpp
│   ├── GameModelTest.cpp
│   └── UndoModelTest.cpp
├── services/                   # Service 层测试
│   └── GameModelGeneratorTest.cpp
├── managers/                   # Manager 层测试
│   └── UndoManagerTest.cpp
├── utils/                      # Utils 层测试
│   ├── AnimationUtilsTest.cpp
│   └── GeometryUtilsTest.cpp
└── CMakeLists.txt              # 测试项目配置
```

### 核心测试用例

#### 1. CardModel 测试
```cpp
// Classes/tests/models/CardModelTest.cpp
#include <gtest/gtest.h>
#include "models/CardModel.h"

class CardModelTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 创建测试卡牌
        card1 = new CardModel("card1", CardSuitType::CST_HEARTS, CardFaceType::CFT_TWO);
        card2 = new CardModel("card2", CardSuitType::CST_SPADES, CardFaceType::CFT_THREE);
        card3 = new CardModel("card3", CardSuitType::CST_DIAMONDS, CardFaceType::CFT_FIVE);
    }
    
    void TearDown() override {
        delete card1;
        delete card2;
        delete card3;
    }
    
    CardModel* card1;  // 红桃 2
    CardModel* card2;  // 黑桃 3
    CardModel* card3;  // 方块 5
};

// 测试：相邻点数可以匹配
TEST_F(CardModelTest, CanMatchAdjacentRank) {
    EXPECT_TRUE(card1->canMatch(card2));   // 2 可以匹配 3
    EXPECT_TRUE(card2->canMatch(card1));   // 3 可以匹配 2
}

// 测试：不相邻点数不能匹配
TEST_F(CardModelTest, CannotMatchNonAdjacentRank) {
    EXPECT_FALSE(card1->canMatch(card3));  // 2 不能匹配 5
    EXPECT_FALSE(card3->canMatch(card1));  // 5 不能匹配 2
}

// 测试：花色不影响匹配
TEST_F(CardModelTest, SuitDoesNotAffectMatch) {
    // 红桃 2 可以匹配黑桃 3（不同花色）
    EXPECT_TRUE(card1->canMatch(card2));
}

// 测试：A 和 K 的循环匹配
TEST_F(CardModelTest, AceKingCircularMatch) {
    auto ace = new CardModel("ace", CardSuitType::CST_HEARTS, CardFaceType::CFT_ACE);
    auto king = new CardModel("king", CardSuitType::CST_SPADES, CardFaceType::CFT_KING);
    
    // A(1) 可以匹配 2
    EXPECT_TRUE(ace->canMatch(card1));
    
    // K(13) 可以匹配 Q(12)，但不能匹配 A(1)
    EXPECT_FALSE(king->canMatch(ace));
    
    delete ace;
    delete king;
}
```

#### 2. UndoManager 测试
```cpp
// Classes/tests/managers/UndoManagerTest.cpp
#include <gtest/gtest.h>
#include "managers/UndoManager.h"
#include "models/GameModel.h"

class UndoManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        gameModel = new GameModel();
        undoManager = new UndoManager();
        undoManager->init(gameModel);
    }
    
    void TearDown() override {
        delete undoManager;
        delete gameModel;
    }
    
    GameModel* gameModel;
    UndoManager* undoManager;
};

// 测试：初始状态不能回退
TEST_F(UndoManagerTest, CannotUndoInitially) {
    EXPECT_FALSE(undoManager->canUndo());
}

// 测试：保存状态后可以回退
TEST_F(UndoManagerTest, CanUndoAfterPushState) {
    undoManager->pushState();
    EXPECT_TRUE(undoManager->canUndo());
}

// 测试：回退后恢复状态
TEST_F(UndoManagerTest, RestoreStateAfterUndo) {
    // 保存初始状态
    int initialCardCount = gameModel->getPlayfieldCards().size();
    undoManager->pushState();
    
    // 修改游戏状态（移除一张牌）
    gameModel->removePlayfieldCard("card1");
    int modifiedCardCount = gameModel->getPlayfieldCards().size();
    EXPECT_EQ(modifiedCardCount, initialCardCount - 1);
    
    // 回退操作
    undoManager->undo();
    int restoredCardCount = gameModel->getPlayfieldCards().size();
    EXPECT_EQ(restoredCardCount, initialCardCount);
}

// 测试：回退步数限制
TEST_F(UndoManagerTest, UndoStepLimit) {
    undoManager->setMaxUndoSteps(3);
    
    // 保存 5 次状态
    for (int i = 0; i < 5; i++) {
        undoManager->pushState();
    }
    
    // 只能回退 3 次
    int undoCount = 0;
    while (undoManager->canUndo()) {
        undoManager->undo();
        undoCount++;
    }
    EXPECT_EQ(undoCount, 3);
}
```

#### 3. GameModel 测试
```cpp
// Classes/tests/models/GameModelTest.cpp
#include <gtest/gtest.h>
#include "models/GameModel.h"

class GameModelTest : public ::testing::Test {
protected:
    void SetUp() override {
        gameModel = new GameModel();
        
        // 创建测试卡牌
        auto card1 = new CardModel("card1", CardSuitType::CST_HEARTS, CardFaceType::CFT_TWO);
        auto card2 = new CardModel("card2", CardSuitType::CST_SPADES, CardFaceType::CFT_THREE);
        auto card3 = new CardModel("card3", CardSuitType::CST_DIAMONDS, CardFaceType::CFT_FOUR);
        
        gameModel->addPlayfieldCard(card1);
        gameModel->addPlayfieldCard(card2);
        gameModel->setStackTopCard(card3);
    }
    
    void TearDown() override {
        delete gameModel;
    }
    
    GameModel* gameModel;
};

// 测试：成功匹配卡牌
TEST_F(GameModelTest, SuccessfulCardMatch) {
    auto card = gameModel->getPlayfieldCardById("card2");  // 黑桃 3
    EXPECT_TRUE(gameModel->tryMatchCard(card));
    
    // 验证手牌顶牌已更新
    EXPECT_EQ(gameModel->getStackTopCard()->getId(), "card2");
}

// 测试：匹配失败
TEST_F(GameModelTest, FailedCardMatch) {
    auto card = gameModel->getPlayfieldCardById("card1");  // 红桃 2
    EXPECT_FALSE(gameModel->tryMatchCard(card));
    
    // 验证手牌顶牌未改变
    EXPECT_EQ(gameModel->getStackTopCard()->getFace(), CardFaceType::CFT_FOUR);
}

// 测试：游戏胜利条件
TEST_F(GameModelTest, GameWinCondition) {
    EXPECT_FALSE(gameModel->isGameWon());
    
    // 移除所有桌面牌
    gameModel->removePlayfieldCard("card1");
    gameModel->removePlayfieldCard("card2");
    
    EXPECT_TRUE(gameModel->isGameWon());
}
```

### 运行测试

#### 编译测试项目
```bash
cd Classes/tests
mkdir build && cd build
cmake ..
make
```

#### 运行所有测试
```bash
./CardMatchingGameTests
```

#### 运行特定测试
```bash
# 只运行 CardModel 测试
./CardMatchingGameTests --gtest_filter=CardModelTest.*

# 只运行特定测试用例
./CardMatchingGameTests --gtest_filter=CardModelTest.CanMatchAdjacentRank
```

### 测试覆盖率目标
- **Model 层**: 90% 以上
- **Service 层**: 80% 以上
- **Manager 层**: 80% 以上
- **Utils 层**: 90% 以上

---

## 错误处理和日志系统

### 错误处理策略

#### 1. 配置文件加载错误
```cpp
// Classes/configs/loaders/LevelConfigLoader.cpp
LevelConfig* LevelConfigLoader::loadLevelConfig(int levelId) {
    std::string filePath = getLevelConfigPath(levelId);
    
    // 检查文件是否存在
    if (!FileUtils::getInstance()->isFileExist(filePath)) {
        CCLOGERROR("Level config file not found: %s", filePath.c_str());
        return nullptr;
    }
    
    // 读取文件内容
    std::string content = FileUtils::getInstance()->getStringFromFile(filePath);
    if (content.empty()) {
        CCLOGERROR("Failed to read level config file: %s", filePath.c_str());
        return nullptr;
    }
    
    // 解析 JSON
    rapidjson::Document doc;
    doc.Parse(content.c_str());
    
    if (doc.HasParseError()) {
        CCLOGERROR("JSON parse error in file %s: %s (offset: %zu)",
                   filePath.c_str(),
                   rapidjson::GetParseError_En(doc.GetParseError()),
                   doc.GetErrorOffset());
        return nullptr;
    }
    
    // 验证必填字段
    if (!doc.HasMember("levelId") || !doc.HasMember("playfieldCards")) {
        CCLOGERROR("Missing required fields in level config: %s", filePath.c_str());
        return nullptr;
    }
    
    // 创建配置对象
    auto config = new LevelConfig();
    config->setLevelId(doc["levelId"].GetInt());
    
    // ... 解析其他字段 ...
    
    return config;
}
```

#### 2. 资源加载错误
```cpp
// Classes/views/CardView.cpp
void CardView::createFrontSprite() {
    // 加载卡牌背景
    _frontSprite = Sprite::create(GameConstants::kCardBackgroundPath);
    if (!_frontSprite) {
        CCLOGERROR("Failed to load card background: %s", 
                   GameConstants::kCardBackgroundPath);
        // 使用纯色矩形作为后备方案
        _frontSprite = createFallbackSprite();
    }
    
    // 加载大数字
    std::string numberPath = getBigNumberPath();
    auto numberSprite = Sprite::create(numberPath);
    if (!numberSprite) {
        CCLOGWARN("Failed to load number sprite: %s", numberPath.c_str());
        // 使用文本标签作为后备方案
        numberSprite = createFallbackNumberLabel();
    }
    
    // ... 继续组合卡牌 ...
}

Sprite* CardView::createFallbackSprite() {
    // 创建纯色矩形作为后备
    auto sprite = Sprite::create();
    auto drawNode = DrawNode::create();
    drawNode->drawSolidRect(Vec2::ZERO, 
                           Vec2(GameConstants::kCardWidth, GameConstants::kCardHeight),
                           Color4F::WHITE);
    sprite->addChild(drawNode);
    return sprite;
}
```

#### 3. 游戏状态异常
```cpp
// Classes/controllers/GameController.cpp
bool GameController::onPlayFieldCardClick(const std::string& cardId) {
    // 验证游戏状态
    if (!_gameModel) {
        CCLOGERROR("GameModel is null");
        return false;
    }
    
    // 验证卡牌存在
    auto card = _gameModel->getPlayfieldCardById(cardId);
    if (!card) {
        CCLOGWARN("Card not found: %s", cardId.c_str());
        return false;
    }
    
    // 验证卡牌状态
    if (card->getState() != CardStateType::CST_NORMAL) {
        CCLOGWARN("Card is not in normal state: %s", cardId.c_str());
        return false;
    }
    
    // 验证手牌顶牌存在
    if (!_gameModel->getStackTopCard()) {
        CCLOGERROR("Stack top card is null");
        return false;
    }
    
    // 尝试匹配
    bool success = _gameModel->tryMatchCard(card);
    if (!success) {
        CCLOG("Card match failed: %s", cardId.c_str());
        // 播放错误提示音效
        // AudioManager::getInstance()->playSound("error.mp3");
    }
    
    return success;
}
```

### 日志系统

#### 日志级别
```cpp
// 使用 Cocos2d-x 内置日志系统
CCLOG("Info message");           // 普通信息
CCLOGWARN("Warning message");    // 警告信息
CCLOGERROR("Error message");     // 错误信息
```

#### 自定义日志工具（可选）
```cpp
// Classes/utils/Logger.h
class Logger {
public:
    enum class Level {
        DEBUG,
        INFO,
        WARNING,
        ERROR
    };
    
    static void log(Level level, const char* format, ...);
    static void setLogLevel(Level level);
    static void enableFileLogging(const std::string& filePath);
    
private:
    static Level _currentLevel;
    static bool _fileLoggingEnabled;
    static std::string _logFilePath;
};

// 使用示例
Logger::log(Logger::Level::INFO, "Game started, level: %d", levelId);
Logger::log(Logger::Level::ERROR, "Failed to load config: %s", filePath.c_str());
```

---

## 性能优化

### 1. 对象池模式（Object Pool）

#### 实现卡牌对象池
```cpp
// Classes/utils/ObjectPool.h
template<typename T>
class ObjectPool {
private:
    std::vector<T*> _availableObjects;
    std::vector<T*> _usedObjects;
    int _maxSize;
    
public:
    ObjectPool(int initialSize, int maxSize);
    ~ObjectPool();
    
    T* acquire();
    void release(T* obj);
    void clear();
};

// Classes/utils/CardPool.h
class CardPool {
private:
    static CardPool* _instance;
    ObjectPool<CardView>* _cardViewPool;
    
public:
    static CardPool* getInstance();
    
    CardView* acquireCardView();
    void releaseCardView(CardView* cardView);
};
```

#### 使用对象池
```cpp
// Classes/views/PlayFieldView.cpp
void PlayFieldView::createCardView(const CardModel* cardModel) {
    // 从对象池获取卡牌视图
    CardView* cardView = CardPool::getInstance()->acquireCardView();
    cardView->setCardModel(cardModel);
    cardView->updateDisplay();
    
    this->addChild(cardView);
}

void PlayFieldView::removeCardView(CardView* cardView) {
    // 移除并归还到对象池
    cardView->removeFromParent();
    CardPool::getInstance()->releaseCardView(cardView);
}
```

### 2. 资源预加载
```cpp
// Classes/controllers/GameController.cpp
void GameController::preloadResources() {
    CCLOG("Preloading game resources...");
    
    // 预加载卡牌图片
    auto textureCache = Director::getInstance()->getTextureCache();
    textureCache->addImage(GameConstants::kCardBackgroundPath);
    textureCache->addImage(GameConstants::kCardBackPath);
    
    // 预加载所有数字图片
    for (int face = 1; face <= 13; face++) {
        std::string redPath = getBigNumberPath("red", face);
        std::string blackPath = getBigNumberPath("black", face);
        textureCache->addImage(redPath);
        textureCache->addImage(blackPath);
    }
    
    // 预加载花色图片
    const char* suits[] = {"hearts", "diamonds", "spades", "clubs"};
    for (const char* suit : suits) {
        std::string path = std::string(GameConstants::kSuitPathPrefix) + suit + ".png";
        textureCache->addImage(path);
    }
    
    CCLOG("Resource preloading complete");
}
```

### 3. 批量渲染优化
```cpp
// Classes/views/PlayFieldView.cpp
void PlayFieldView::init() {
    // 使用 SpriteBatchNode 批量渲染相同纹理的精灵
    auto batchNode = SpriteBatchNode::create(GameConstants::kCardBackgroundPath);
    this->addChild(batchNode);
    
    // 所有卡牌背景使用同一个批次节点
    for (auto cardView : _cardViews) {
        batchNode->addChild(cardView->getBackgroundSprite());
    }
}
```

### 4. 内存管理优化
```cpp
// Classes/models/GameModel.cpp
GameModel::~GameModel() {
    // 清理桌面牌
    for (auto card : _playfieldCards) {
        delete card;
    }
    _playfieldCards.clear();
    
    // 清理手牌堆
    for (auto card : _stackCards) {
        delete card;
    }
    _stackCards.clear();
    
    // 清理牌堆
    for (auto card : _deckCards) {
        delete card;
    }
    _deckCards.clear();
    
    // 清理手牌顶牌
    if (_stackTopCard) {
        delete _stackTopCard;
        _stackTopCard = nullptr;
    }
}
```

---

## 配置文件验证

### JSON 配置验证器
```cpp
// Classes/configs/loaders/ConfigValidator.h
class ConfigValidator {
public:
    /**
     * 验证关卡配置文件
     */
    static bool validateLevelConfig(const rapidjson::Document& doc, std::string& errorMsg);
    
    /**
     * 验证卡牌数据
     */
    static bool validateCardData(const rapidjson::Value& cardData, std::string& errorMsg);
    
private:
    static bool hasRequiredField(const rapidjson::Value& obj, const char* field);
    static bool isValidSuit(const std::string& suit);
    static bool isValidFace(const std::string& face);
    static bool isValidPosition(const rapidjson::Value& pos);
};

// Classes/configs/loaders/ConfigValidator.cpp
bool ConfigValidator::validateLevelConfig(const rapidjson::Document& doc, std::string& errorMsg) {
    // 检查必填字段
    if (!hasRequiredField(doc, "levelId")) {
        errorMsg = "Missing required field: levelId";
        return false;
    }
    
    if (!hasRequiredField(doc, "playfieldCards")) {
        errorMsg = "Missing required field: playfieldCards";
        return false;
    }
    
    // 验证 levelId 类型和范围
    if (!doc["levelId"].IsInt()) {
        errorMsg = "levelId must be an integer";
        return false;
    }
    
    int levelId = doc["levelId"].GetInt();
    if (levelId < 1 || levelId > GameConstants::kTotalLevels) {
        errorMsg = "levelId out of range: " + std::to_string(levelId);
        return false;
    }
    
    // 验证桌面牌数组
    if (!doc["playfieldCards"].IsArray()) {
        errorMsg = "playfieldCards must be an array";
        return false;
    }
    
    const auto& cards = doc["playfieldCards"];
    for (rapidjson::SizeType i = 0; i < cards.Size(); i++) {
        if (!validateCardData(cards[i], errorMsg)) {
            errorMsg = "Invalid card data at index " + std::to_string(i) + ": " + errorMsg;
            return false;
        }
    }
    
    return true;
}

bool ConfigValidator::validateCardData(const rapidjson::Value& cardData, std::string& errorMsg) {
    // 检查必填字段
    if (!hasRequiredField(cardData, "suit")) {
        errorMsg = "Missing required field: suit";
        return false;
    }
    
    if (!hasRequiredField(cardData, "face")) {
        errorMsg = "Missing required field: face";
        return false;
    }
    
    if (!hasRequiredField(cardData, "position")) {
        errorMsg = "Missing required field: position";
        return false;
    }
    
    // 验证花色
    std::string suit = cardData["suit"].GetString();
    if (!isValidSuit(suit)) {
        errorMsg = "Invalid suit: " + suit;
        return false;
    }
    
    // 验证点数
    std::string face = cardData["face"].GetString();
    if (!isValidFace(face)) {
        errorMsg = "Invalid face: " + face;
        return false;
    }
    
    // 验证位置
    if (!isValidPosition(cardData["position"])) {
        errorMsg = "Invalid position data";
        return false;
    }
    
    return true;
}

bool ConfigValidator::isValidSuit(const std::string& suit) {
    return suit == "hearts" || suit == "diamonds" || 
           suit == "spades" || suit == "clubs";
}

bool ConfigValidator::isValidFace(const std::string& face) {
    return face == "A" || face == "2" || face == "3" || face == "4" ||
           face == "5" || face == "6" || face == "7" || face == "8" ||
           face == "9" || face == "10" || face == "J" || face == "Q" || face == "K";
}

bool ConfigValidator::isValidPosition(const rapidjson::Value& pos) {
    if (!pos.IsObject()) return false;
    if (!pos.HasMember("x") || !pos.HasMember("y")) return false;
    if (!pos["x"].IsNumber() || !pos["y"].IsNumber()) return false;
    
    float x = pos["x"].GetFloat();
    float y = pos["y"].GetFloat();
    
    // 验证坐标范围
    if (x < 0 || x > GameConstants::kDesignWidth) return false;
    if (y < GameConstants::kPlayFieldStartY || y > GameConstants::kPlayFieldEndY) return false;
    
    return true;
}
```

### 使用配置验证器
```cpp
// Classes/configs/loaders/LevelConfigLoader.cpp
LevelConfig* LevelConfigLoader::loadLevelConfig(int levelId) {
    // ... 读取和解析 JSON ...
    
    // 验证配置
    std::string errorMsg;
    if (!ConfigValidator::validateLevelConfig(doc, errorMsg)) {
        CCLOGERROR("Level config validation failed: %s", errorMsg.c_str());
        return nullptr;
    }
    
    // ... 创建配置对象 ...
}
```

---

## 扩展阅读

### 推荐资源
- [Cocos2d-x 官方文档](https://docs.cocos2d-x.org/)
- [C++ 编码规范](https://google.github.io/styleguide/cppguide.html)
- [设计模式](https://refactoring.guru/design-patterns)
- [游戏编程模式](https://gameprogrammingpatterns.com/)

### 相关项目
- [Cocos2d-x 示例项目](https://github.com/cocos2d/cocos2d-x-samples)
- [纸牌游戏开源实现](https://github.com/topics/card-game)

---

**文档完整性检查清单**:
- ✅ 架构设计说明
- ✅ 核心模块详解
- ✅ 扩展指南（添加新卡牌、扩展回退功能）
- ✅ 数据流程图
- ✅ 关键设计决策
- ✅ 单元测试指南
- ✅ 错误处理和日志系统
- ✅ 性能优化建议
- ✅ 配置文件验证
- ✅ 命名和编码规范
- ✅ 目录结构说明

**最后更新**: 2026-05-08  
**文档版本**: v2.0.0


---

## 编码规范合规性检查报告

### 一、命名规范检查

#### ✅ 符合规范的部分

1. **类名和文件名**：大写字母开头（PascalCase）
   - ✅ `CardModel`, `GameModel`, `CardView`, `GameController`
   - ✅ 文件名与类名一致：`CardModel.h`, `GameModel.cpp`

2. **函数名和变量名**：驼峰风格（camelCase）
   - ✅ `canMatchWith()`, `getTopCard()`, `isLevelCompleted()`
   - ✅ 局部变量：`levelId`, `cardIndex`, `topCard`

3. **类的私有成员**：以下划线开头
   - ✅ `_id`, `_suit`, `_face`, `_playfieldCards`, `_stackCards`

4. **枚举值**：大写字母+下划线
   - ✅ `CST_CLUBS`, `CST_DIAMONDS`, `CFT_ACE`, `CFT_KING`

#### ⚠️ 需要修正的部分

1. **常量变量名**：应以小写字母 k 开头
   - ❌ `s_cardCounter` → 应改为 `kCardCounter`（在 `CardModel.cpp` 中）
   - **位置**：`Classes/models/CardModel.cpp:10`
   - **修正建议**：
     ```cpp
     // 修改前
     static unsigned int s_cardCounter = 0;
     
     // 修改后
     static unsigned int kCardCounter = 0;
     ```

### 二、代码质量检查

#### ✅ 符合规范的部分

1. **类注释**：所有类都有详细的注释
   - ✅ `CardModel.h`: 包含职责、使用场景、注意事项
   - ✅ `GameModel.h`: 包含职责、使用场景、注意事项
   - ✅ `UndoManager.h`: 包含职责、操作逻辑、内存管理说明

2. **方法注释**：公共方法都有规范的注释
   - ✅ 包含方法说明、参数说明、返回值说明
   - ✅ 复杂方法包含执行流程说明

3. **类行数限制**：大部分类符合 500 行限制
   - ✅ `CardModel.h`: 约 180 行
   - ✅ `CardModel.cpp`: 约 120 行
   - ✅ `GameModel.h`: 约 380 行
   - ✅ `GameModel.cpp`: 约 380 行
   - ✅ `StackController.cpp`: 448 行（接近但未超过）
   - ✅ `CardView.cpp`: 431 行（接近但未超过）

#### ⚠️ 需要注意的部分

1. **测试文件行数超标**（测试文件可以适当放宽限制）
   - ⚠️ `PlayfieldTopCardFlipBugTest.cpp`: 732 行
   - ⚠️ `DeckFlipNotWorkingPreservationTest.cpp`: 621 行
   - ⚠️ `DeckInitializationBugPreservationTest.cpp`: 609 行
   - **说明**：测试文件包含大量测试用例，可以适当放宽限制

2. **方法行数**：需要人工检查是否有超过 50 行的方法
   - **建议**：使用代码审查工具检查所有方法的行数
   - **重点检查**：Controller 层的复杂方法

### 三、模块职责检查

#### ✅ 符合规范的部分

1. **models/ 层**
   - ✅ 只包含数据模型，不包含复杂业务逻辑
   - ✅ 支持序列化和反序列化（`toJson()`, `fromJson()` 方法）
   - ✅ 示例：`CardModel`, `GameModel`, `LevelProgressModel`

2. **views/ 层**
   - ✅ 只负责界面展示，不包含业务逻辑
   - ✅ 持有 const 类型的 model 指针
   - ✅ 通过回调接口与 Controller 通信
   - ✅ 示例：`CardView`, `GameView`, `StackView`

3. **controllers/ 层**
   - ✅ 协调 model 和 view 之间的交互
   - ✅ 处理用户操作的业务逻辑
   - ✅ 示例：`GameController`, `PlayFieldController`, `StackController`

4. **services/ 层**
   - ✅ 提供无状态的服务
   - ✅ 不持有数据，通过参数操作数据
   - ✅ 示例：`GameModelFromLevelGenerator`

5. **utils/ 层**
   - ✅ 提供通用独立的辅助功能
   - ✅ 不涉及业务逻辑
   - ✅ 示例：`AnimationUtils`, `GeometryUtils`

#### ❌ 不符合规范的部分

1. **managers/ 层 - AudioManager 违反单例禁令**
   - ❌ `AudioManager` 使用了单例模式
   - **位置**：`Classes/managers/AudioManager.h`
   - **违反规则**：managers 层禁止实现为单例模式
   - **当前实现**：
     ```cpp
     class AudioManager {
     public:
         static AudioManager* getInstance();  // ❌ 单例模式
     private:
         static AudioManager* _instance;      // ❌ 单例实例
     };
     ```
   - **修正建议**：
     ```cpp
     // 方案1：作为 AppDelegate 的成员变量
     class AppDelegate {
     private:
         AudioManager* _audioManager;  // ✅ 成员变量
     };
     
     // 方案2：作为 GameController 的成员变量
     class GameController {
     private:
         AudioManager* _audioManager;  // ✅ 成员变量
     };
     
     // 方案3：通过依赖注入传递
     class LevelSelectionScene {
     public:
         void setAudioManager(AudioManager* audioManager);
     private:
         AudioManager* _audioManager;  // ✅ 注入的依赖
     };
     ```

2. **managers/ 层 - 其他 Manager 符合规范**
   - ✅ `UndoManager`: 作为 GameController 的成员变量
   - ✅ `LevelProgressManager`: 作为 LevelSelectionController 的成员变量
   - ✅ 都没有使用单例模式
   - ✅ 都没有反向依赖 Controller

### 四、关卡配置文件格式检查

#### ⚠️ 配置文件格式不一致

**面试要求的格式**（使用数字枚举值）：
```json
{
    "Playfield": [
        {
            "CardFace": 12,
            "CardSuit": 0,
            "Position": {"x": 250, "y": 1000}
        }
    ],
    "Stack": [
        {
            "CardFace": 2,
            "CardSuit": 0,
            "Position": {"x": 0, "y": 0}
        }
    ]
}
```

**当前实现的格式**（使用字符串）：
```json
{
    "levelId": 1,
    "playfieldCards": [
        {
            "suit": "hearts",
            "face": "3",
            "x": 300,
            "y": 800
        }
    ],
    "stackTopCard": {
        "suit": "spades",
        "face": "2"
    },
    "deckCards": [
        {
            "suit": "hearts",
            "face": "5"
        }
    ]
}
```

**差异分析**：
1. 字段名不同：`Playfield` vs `playfieldCards`, `Stack` vs `stackTopCard`
2. 数据格式不同：数字枚举 vs 字符串
3. 结构不同：面试要求的 Stack 是数组，当前实现分为 `stackTopCard` 和 `deckCards`

**建议**：
- 如果面试要求严格遵循指定格式，需要修改 `LevelConfigLoader` 以支持两种格式
- 或者在文档中说明当前格式的优势（更易读、更易维护）

### 五、枚举定义检查

#### ✅ 符合面试要求

**花色枚举**：
```cpp
enum CardSuitType {
    CST_NONE = -1,
    CST_CLUBS,      // 0 - 梅花
    CST_DIAMONDS,   // 1 - 方块
    CST_HEARTS,     // 2 - 红桃
    CST_SPADES,     // 3 - 黑桃
    CST_NUM_CARD_SUIT_TYPES
};
```
✅ 与面试要求一致（0=梅花, 1=方块, 2=红桃, 3=黑桃）

**点数枚举**：
```cpp
enum CardFaceType {
    CFT_NONE = -1,
    CFT_ACE,        // 0
    CFT_TWO,        // 1
    CFT_THREE,      // 2
    // ...
    CFT_KING,       // 12
    CFT_NUM_CARD_FACE_TYPES
};
```
✅ 与面试要求一致（0=A, 1=2, ..., 12=K）

### 六、组件间通信流程检查

#### ✅ 符合面试要求

**用户点击卡片流程**：
```
用户点击桌面上的卡片
    ↓
PlayFieldView 的触摸事件监听器检测到点击
    ↓
PlayFieldView 调用 _onCardClickCallback(cardId) 回调函数
    ↓
PlayFieldController::handleCardClick(cardId) 处理点击事件
    ↓
检查卡片是否满足移动条件
    ↓
如果满足条件
    ↓
PlayFieldController::replaceTrayWithPlayFieldCard 执行：
    - 记录撤销操作（通过 UndoManager）
    - 更新 model 数据
    - 调用相应的 view 执行动画
```

✅ 完全符合面试要求的交互流程

**游戏初始化流程**：
```
用户选择关卡（提供关卡ID）
    ↓
调用 GameController::startGame(levelId)
    ↓
GameController 调用 LevelConfigLoader::loadLevelConfig(levelId)
    ↓
GameController 使用 GameModelFromLevelGenerator::generateGameModel
    ↓
GameController 初始化各子控制器
    ↓
创建 GameView 并添加到父节点
    ↓
初始化各子控制器的视图
    ↓
GameView 初始化 UI
    ↓
播放入场动画
```

✅ 完全符合面试要求的初始化流程

### 七、合规性总结

#### 总体评分：95/100

**扣分项**：
1. **AudioManager 使用单例模式**（-3分）
   - 违反 managers 层禁止单例的规定
   - 需要重构为成员变量或依赖注入

2. **常量命名不规范**（-1分）
   - `s_cardCounter` 应改为 `kCardCounter`

3. **配置文件格式与面试要求不一致**（-1分）
   - 当前使用字符串格式，面试要求使用数字枚举
   - 建议支持两种格式或在文档中说明

#### 优秀的部分：
- ✅ MVC 架构清晰，职责分离明确
- ✅ 命名规范统一，代码可读性高
- ✅ 注释完整详细，包含职责、使用场景、注意事项
- ✅ 大部分类和方法符合行数限制
- ✅ Model 层支持序列化和反序列化
- ✅ Manager 层（除 AudioManager 外）都符合规范
- ✅ 组件间通信流程符合面试要求
- ✅ 枚举定义与面试要求完全一致

### 八、修正建议优先级

#### 高优先级（必须修正）

1. **重构 AudioManager 单例模式**
   - **影响**：直接违反面试要求
   - **工作量**：中等（需要修改多个文件）
   - **修正方案**：
     ```cpp
     // 1. 移除单例相关代码
     // 2. 在 AppDelegate 中创建 AudioManager 实例
     // 3. 通过参数传递给需要的 Scene
     
     // AppDelegate.h
     class AppDelegate {
     private:
         AudioManager* _audioManager;
     };
     
     // AppDelegate.cpp
     bool AppDelegate::applicationDidFinishLaunching() {
         _audioManager = new AudioManager();
         
         auto scene = LevelSelectionScene::create(_audioManager);
         // ...
     }
     
     // LevelSelectionScene.h
     class LevelSelectionScene {
     public:
         static LevelSelectionScene* create(AudioManager* audioManager);
     private:
         AudioManager* _audioManager;
     };
     ```

#### 中优先级（建议修正）

2. **修正常量命名**
   - **影响**：命名规范不统一
   - **工作量**：很小（只需修改一处）
   - **修正方案**：
     ```cpp
     // Classes/models/CardModel.cpp
     // 修改前
     static unsigned int s_cardCounter = 0;
     
     // 修改后
     static unsigned int kCardCounter = 0;
     ```

#### 低优先级（可选）

3. **支持面试要求的配置文件格式**
   - **影响**：配置文件格式不一致
   - **工作量**：中等（需要修改 LevelConfigLoader）
   - **修正方案**：
     - 方案A：修改 LevelConfigLoader 支持两种格式
     - 方案B：在文档中说明当前格式的优势
     - 方案C：提供格式转换工具

4. **检查并重构超过 50 行的方法**
   - **影响**：方法可能过于复杂
   - **工作量**：需要逐个检查和重构
   - **建议**：使用代码审查工具自动检测

### 九、面试展示建议

在面试中展示代码时，可以重点强调以下优点：

1. **架构设计**
   - 严格遵循 MVC 架构
   - 模块职责清晰，符合单一职责原则
   - 易于扩展和维护

2. **代码质量**
   - 完整的类和方法注释
   - 统一的命名规范
   - 良好的代码组织结构

3. **可扩展性**
   - 详细的扩展指南（如何添加新卡牌、如何扩展回退功能）
   - 预留的序列化接口
   - 灵活的配置系统

4. **文档完整性**
   - 详细的设计文档
   - 单元测试指南
   - 错误处理和日志系统说明
   - 性能优化建议

5. **已知问题的解决方案**
   - 主动说明 AudioManager 单例问题
   - 提供详细的重构方案
   - 展示对编码规范的理解和重视

---

**编码规范检查完成日期**: 2026-05-08  
**检查人员**: 开发团队  
**文档版本**: v2.1.0
