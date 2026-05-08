# 配置层 (Config Layer)

## 概述

配置层负责存储和加载游戏的静态配置数据。所有配置在游戏运行时都是只读的，不会被修改。

## 目录结构

```
configs/
├── models/              # 配置数据模型
│   ├── LevelConfig.h/.cpp      # 关卡配置
│   └── CardResConfig.h/.cpp    # 卡牌资源配置
└── loaders/             # 配置加载器
    └── LevelConfigLoader.h/.cpp # 关卡配置加载器
```

## 组件说明

### 1. LevelConfig（关卡配置）

**文件**: `models/LevelConfig.h/.cpp`

**职责**:
- 存储关卡的静态配置数据
- 定义桌面牌区域（Playfield）的卡牌配置
- 定义手牌堆区域（Stack）的卡牌配置

**数据结构**:
```cpp
struct CardConfig {
    CardSuitType suit;      // 花色
    CardFaceType face;      // 点数
    cocos2d::Vec2 position; // 初始位置
};

class LevelConfig {
    int _levelId;                           // 关卡编号
    std::vector<CardConfig> _playfieldCards; // 桌面牌配置
    std::vector<CardConfig> _stackCards;     // 手牌堆配置
};
```

**主要方法**:
- `getLevelId()` - 获取关卡编号
- `getPlayfieldCards()` - 获取桌面牌配置数组
- `getStackCards()` - 获取手牌堆配置数组
- `addPlayfieldCard()` - 添加桌面牌配置
- `addStackCard()` - 添加手牌堆配置

### 2. LevelConfigLoader（关卡配置加载器）

**文件**: `loaders/LevelConfigLoader.h/.cpp`

**职责**:
- 从 JSON 配置文件加载关卡配置
- 解析 JSON 格式并转换为 LevelConfig 对象
- 提供静态方法供外部调用

**JSON 配置格式**:
```json
{
  "levelId": 1,
  "playfield": [
    {
      "suit": "hearts",
      "face": "A",
      "position": { "x": 100, "y": 200 }
    }
  ],
  "stack": [
    {
      "suit": "clubs",
      "face": "2",
      "position": { "x": 300, "y": 400 }
    }
  ]
}
```

**主要方法**:
- `loadLevelConfig(int levelId)` - 加载指定关卡的配置

**配置文件路径规则**:
- 文件位置: `Resources/configs/level_{levelId}.json`
- 示例: `Resources/configs/level_1.json`

### 3. CardResConfig（卡牌资源配置）

**文件**: `models/CardResConfig.h/.cpp`

**职责**:
- 定义卡牌资源的配置信息（图片路径、尺寸等）
- 提供根据花色和点数获取纹理路径的方法
- 管理卡牌的显示尺寸

**默认配置**:
- 卡牌宽度: 120 像素
- 卡牌高度: 168 像素
- 资源目录: `cards/`

**资源路径规则**:
- 卡牌图片存放在 `Resources/cards/` 目录下
- 命名格式: `{suit}_{face}.png`
- 示例:
  - `clubs_A.png` - 梅花A
  - `hearts_2.png` - 红桃2
  - `spades_K.png` - 黑桃K

**主要方法**:
- `getCardTexturePath(suit, face)` - 获取卡牌纹理路径
- `getCardBackTexturePath()` - 获取卡牌背面纹理路径
- `getCardSize()` - 获取卡牌尺寸

## 使用示例

### 加载关卡配置

```cpp
// 加载关卡1的配置
LevelConfig* config = LevelConfigLoader::loadLevelConfig(1);

if (config != nullptr) {
    // 获取桌面牌配置
    const std::vector<CardConfig>& playfieldCards = config->getPlayfieldCards();
    
    // 获取手牌堆配置
    const std::vector<CardConfig>& stackCards = config->getStackCards();
    
    // 使用配置...
    
    // 释放内存
    delete config;
}
```

### 使用卡牌资源配置

```cpp
// 创建卡牌资源配置
CardResConfig resConfig;

// 获取红桃A的纹理路径
std::string texturePath = resConfig.getCardTexturePath(CST_HEARTS, CFT_ACE);
// 返回: "cards/hearts_A.png"

// 获取卡牌尺寸
cocos2d::Size cardSize = resConfig.getCardSize();
// 返回: Size(120, 168)
```

## 扩展性

### 添加新的配置字段

如果需要在关卡配置中添加新的字段，只需：

1. 在 `LevelConfig` 类中添加新的成员变量和访问方法
2. 在 `LevelConfigLoader::parseJsonDocument()` 中添加解析逻辑
3. 在 JSON 配置文件中添加对应的字段

### 自定义资源路径

如果需要使用不同的资源路径规则：

```cpp
// 创建自定义配置
CardResConfig customConfig(150.0f, 210.0f, "custom_cards/");

// 获取纹理路径
std::string path = customConfig.getCardTexturePath(CST_CLUBS, CFT_KING);
// 返回: "custom_cards/clubs_K.png"
```

## 注意事项

1. **内存管理**: `LevelConfigLoader::loadLevelConfig()` 返回的指针需要调用者手动释放
2. **错误处理**: 如果配置文件不存在或格式错误，`loadLevelConfig()` 返回 `nullptr`
3. **只读性**: 配置数据在游戏运行时应保持只读，不应被修改
4. **路径规则**: 所有资源路径都是相对于 `Resources` 目录的相对路径

## 依赖关系

```
LevelConfigLoader
    ↓
LevelConfig ← CardConfig
    ↓
CardModel (CardSuitType, CardFaceType)

CardResConfig
    ↓
CardModel (CardSuitType, CardFaceType)
```
