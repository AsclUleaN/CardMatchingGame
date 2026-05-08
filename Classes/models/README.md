# CardModel - C++ / Cocos2d-x 实现

## 文件说明

- **CardModel.h**: CardModel 类的头文件声明
- **CardModel.cpp**: CardModel 类的实现文件

## 功能特性

### 枚举类型

1. **Suit（花色）**
   - HEARTS（红桃）
   - DIAMONDS（方片）
   - CLUBS（梅花）
   - SPADES（黑桃）

2. **Rank（点数）**
   - ACE = 1
   - TWO = 2
   - ... 
   - KING = 13

### CardModel 类

#### 构造函数
```cpp
CardModel(Suit suit, Rank rank);
```

#### 主要方法

- `std::string getId() const` - 获取卡牌唯一标识符
- `Suit getSuit() const` - 获取卡牌花色
- `Rank getRank() const` - 获取卡牌点数
- `bool canMatchWith(const CardModel& other) const` - 判断是否能与另一张牌匹配
- `bool equals(const CardModel& other) const` - 判断两张牌是否相等（基于 ID）
- `CardModel clone() const` - 克隆卡牌（保持相同 ID）

#### 静态辅助方法

- `static std::string suitToString(Suit suit)` - 将花色转换为字符串
- `static std::string rankToString(Rank rank)` - 将点数转换为字符串

## 匹配规则

两张卡牌能够匹配当且仅当：
- 点数差的绝对值等于 1
- 花色不影响匹配判断

### 示例

```cpp
// 创建卡牌
CardModel card1(Suit::HEARTS, Rank::FIVE);
CardModel card2(Suit::DIAMONDS, Rank::SIX);

// 检查匹配
if (card1.canMatchWith(card2)) {
    // 点数 5 和 6 可以匹配
}

// 边界情况
CardModel ace(Suit::HEARTS, Rank::ACE);
CardModel two(Suit::SPADES, Rank::TWO);
ace.canMatchWith(two);  // true (|1 - 2| = 1)

CardModel king(Suit::CLUBS, Rank::KING);
CardModel queen(Suit::DIAMONDS, Rank::QUEEN);
king.canMatchWith(queen);  // true (|13 - 12| = 1)
```

## 集成到 Cocos2d-x 项目

### 1. 将文件添加到项目

将 `CardModel.h` 和 `CardModel.cpp` 添加到您的 Cocos2d-x 项目的 `Classes/models/` 目录。

### 2. 在 CMakeLists.txt 中添加（如果使用 CMake）

```cmake
list(APPEND GAME_SOURCE
     Classes/models/CardModel.cpp
     # ... 其他源文件
)

list(APPEND GAME_HEADER
     Classes/models/CardModel.h
     # ... 其他头文件
)
```

### 3. 在代码中使用

```cpp
#include "models/CardModel.h"

// 在您的游戏代码中
void YourClass::someMethod() {
    CardModel card(Suit::HEARTS, Rank::ACE);
    
    // 使用卡牌...
}
```

## 测试

测试文件位于 `Classes/tests/CardModelTest.cpp`。

### 编译测试（示例）

```bash
# 需要根据您的环境调整路径
g++ -std=c++11 \
    Classes/tests/CardModelTest.cpp \
    Classes/models/CardModel.cpp \
    -I/path/to/cocos2d-x/cocos \
    -o cardmodel_test

# 运行测试
./cardmodel_test
```

### 测试覆盖

- ✅ 构造函数和属性访问
- ✅ 唯一 ID 生成
- ✅ 匹配规则（点数差为 1）
- ✅ 边界情况（A-2, K-Q, A-K）
- ✅ 花色无关性
- ✅ equals 方法
- ✅ clone 方法
- ✅ 匹配规则对称性
- ✅ 辅助函数

## 设计特点

### 不可变性

虽然 C++ 不像某些语言那样强制不可变性，但 CardModel 的设计遵循不可变原则：
- 所有成员变量都是私有的
- 只提供 const getter 方法
- 修改操作返回新实例（如 clone）

### 内存管理

- 使用值语义，不需要手动内存管理
- 可以安全地在栈上创建实例
- 支持拷贝构造和赋值操作

### Cocos2d-x 兼容性

- 使用标准 C++11 特性
- 包含 `cocos2d.h` 以便与 Cocos2d-x 框架集成
- 可以轻松扩展为 Cocos2d-x 的 Ref 对象（如需要）

## 需求验证

此实现满足以下需求：
- **需求 2.2**: 匹配规则基于点数差值
- **需求 2.7**: 花色不影响匹配判断
- **需求 4.1**: 定义了标准的花色和点数枚举

## 注意事项

1. **线程安全**: 当前实现不是线程安全的。如果在多线程环境中使用，需要添加适当的同步机制。

2. **ID 生成**: 使用时间戳和计数器生成唯一 ID。在高频创建场景下，可能需要更强的唯一性保证。

3. **性能**: 所有操作都是 O(1) 时间复杂度，适合游戏实时使用。

## 后续扩展

如果需要与 Cocos2d-x 的引用计数系统集成，可以这样扩展：

```cpp
class CardModel : public cocos2d::Ref {
    // ... 现有代码
    
    // 添加 create 静态方法
    static CardModel* create(Suit suit, Rank rank) {
        CardModel* card = new (std::nothrow) CardModel(suit, rank);
        if (card) {
            card->autorelease();
            return card;
        }
        CC_SAFE_DELETE(card);
        return nullptr;
    }
};
```
