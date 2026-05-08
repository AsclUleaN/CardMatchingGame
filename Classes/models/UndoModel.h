/**
 * UndoModel.h
 * 
 * 回退操作数据模型类
 * 
 * 职责：
 * - 定义操作接口和具体操作类型
 * - 存储回退操作所需的数据
 * - 支持扩展新的操作类型
 * 
 * 使用场景：
 * - 在 UndoManager 中记录操作历史
 * - 在回退时恢复游戏状态
 * - 在动画回退时提供必要的数据
 */

#ifndef __UNDO_MODEL_H__
#define __UNDO_MODEL_H__

#include "CardModel.h"
#include "cocos2d.h"
#include <string>

/**
 * 操作类型枚举
 * 定义可回退的操作类型
 */
enum OperationType {
    OT_NONE = -1,
    OT_HAND_CARD_SELECTION,     // 手牌选择操作
    OT_TABLE_CARD_MATCH,        // 桌面牌匹配操作
    OT_FLIP,                    // 翻牌操作
    OT_NUM_OPERATION_TYPES
};

/**
 * IOperation 接口
 * 
 * 所有可回退操作的基类
 * 定义操作的通用接口，支持多态
 */
class IOperation {
public:
    /**
     * 虚析构函数
     * 确保派生类对象能够正确析构
     */
    virtual ~IOperation() {}
    
    /**
     * 获取操作类型
     * 
     * @return 操作类型枚举值
     */
    virtual OperationType getType() const = 0;
    
    /**
     * 获取操作描述
     * 
     * 用于调试和日志记录
     * 
     * @return 操作的字符串描述
     */
    virtual std::string getDescription() const = 0;
};

/**
 * HandCardSelectionOperation 类
 * 
 * 手牌选择操作的数据模型
 * 
 * 数据结构：
 * - previousTopCardIndex: 操作前的顶部牌索引
 * - newTopCardIndex: 操作后的顶部牌索引
 * - previousTopCard: 操作前的顶部牌（用于动画回退）
 * 
 * 回退逻辑：
 * - 将顶部牌索引恢复为 previousTopCardIndex
 * - 播放从当前顶部牌到原顶部牌位置的反向动画
 */
class HandCardSelectionOperation : public IOperation {
private:
    int _previousTopCardIndex;      // 操作前的顶部牌索引
    int _newTopCardIndex;           // 操作后的顶部牌索引（被选中的牌）
    CardModel _previousTopCard;     // 操作前的顶部牌（用于动画回退）
    
public:
    /**
     * 构造函数
     * 
     * @param previousTopCardIndex 操作前的顶部牌索引
     * @param newTopCardIndex 操作后的顶部牌索引
     * @param previousTopCard 操作前的顶部牌
     */
    HandCardSelectionOperation(
        int previousTopCardIndex,
        int newTopCardIndex,
        const CardModel& previousTopCard
    );
    
    /**
     * 拷贝构造函数
     * 
     * @param other 要拷贝的操作对象
     */
    HandCardSelectionOperation(const HandCardSelectionOperation& other);
    
    /**
     * 赋值运算符
     * 
     * @param other 要赋值的操作对象
     * @return 当前对象的引用
     */
    HandCardSelectionOperation& operator=(const HandCardSelectionOperation& other);
    
    /**
     * 析构函数
     */
    virtual ~HandCardSelectionOperation();
    
    /**
     * 获取操作类型
     * 
     * @return OT_HAND_CARD_SELECTION
     */
    virtual OperationType getType() const override;
    
    /**
     * 获取操作描述
     * 
     * @return 操作的字符串描述，格式：
     *         "HandCardSelection: index 2 -> 5"
     */
    virtual std::string getDescription() const override;
    
    /**
     * 获取操作前的顶部牌索引
     * 
     * @return 顶部牌索引
     */
    int getPreviousTopCardIndex() const;
    
    /**
     * 获取操作后的顶部牌索引
     * 
     * @return 顶部牌索引
     */
    int getNewTopCardIndex() const;
    
    /**
     * 获取操作前的顶部牌
     * 
     * @return 顶部牌的引用
     */
    const CardModel& getPreviousTopCard() const;
};

/**
 * TableCardMatchOperation 类
 * 
 * 桌面牌匹配操作的数据模型
 * 
 * 数据结构：
 * - matchedCard: 被匹配的桌面牌
 * - matchedCardIndex: 被匹配的桌面牌在桌面牌列表中的索引
 * - matchedCardPosition: 被匹配的桌面牌的原始位置（用于动画回退）
 * - previousTopCard: 操作前的顶部牌
 * 
 * 回退逻辑：
 * - 将匹配的牌从手牌区移除
 * - 将匹配的牌放回桌面的原位置
 * - 恢复之前的顶部牌
 * - 播放从手牌区到桌面原位置的反向动画
 */
class TableCardMatchOperation : public IOperation {
private:
    CardModel _matchedCard;             // 被匹配的桌面牌
    int _matchedCardIndex;              // 被匹配的桌面牌在桌面牌列表中的索引
    cocos2d::Vec2 _matchedCardPosition; // 被匹配的桌面牌的原始位置（用于动画回退）
    CardModel _previousTopCard;         // 操作前的顶部牌
    
public:
    /**
     * 构造函数
     * 
     * @param matchedCard 被匹配的桌面牌
     * @param matchedCardIndex 被匹配的桌面牌索引
     * @param matchedCardPosition 被匹配的桌面牌原始位置
     * @param previousTopCard 操作前的顶部牌
     */
    TableCardMatchOperation(
        const CardModel& matchedCard,
        int matchedCardIndex,
        const cocos2d::Vec2& matchedCardPosition,
        const CardModel& previousTopCard
    );
    
    /**
     * 拷贝构造函数
     * 
     * @param other 要拷贝的操作对象
     */
    TableCardMatchOperation(const TableCardMatchOperation& other);
    
    /**
     * 赋值运算符
     * 
     * @param other 要赋值的操作对象
     * @return 当前对象的引用
     */
    TableCardMatchOperation& operator=(const TableCardMatchOperation& other);
    
    /**
     * 析构函数
     */
    virtual ~TableCardMatchOperation();
    
    /**
     * 获取操作类型
     * 
     * @return OT_TABLE_CARD_MATCH
     */
    virtual OperationType getType() const override;
    
    /**
     * 获取操作描述
     * 
     * @return 操作的字符串描述，格式：
     *         "TableCardMatch: ♥5 at index 3"
     */
    virtual std::string getDescription() const override;
    
    /**
     * 获取被匹配的桌面牌
     * 
     * @return 桌面牌的引用
     */
    const CardModel& getMatchedCard() const;
    
    /**
     * 获取被匹配的桌面牌索引
     * 
     * @return 桌面牌索引
     */
    int getMatchedCardIndex() const;
    
    /**
     * 获取被匹配的桌面牌原始位置
     * 
     * @return 位置坐标
     */
    cocos2d::Vec2 getMatchedCardPosition() const;
    
    /**
     * 获取操作前的顶部牌
     * 
     * @return 顶部牌的引用
     */
    const CardModel& getPreviousTopCard() const;
};

/**
 * FlipOperation 类
 * 
 * 翻牌操作的数据模型
 * 
 * 数据结构：
 * - previousTopCardIndex: 操作前的顶部牌索引
 * - previousTopCard: 操作前的顶部牌数据
 * - flippedCard: 翻开的牌数据
 * - deckPosition: 牌堆位置（用于回退动画）
 * 
 * 回退逻辑：
 * - 将当前顶部牌移回牌堆位置
 * - 将牌翻转到背面
 * - 恢复之前的顶部牌
 * - 将翻开的牌放回牌堆顶部
 */
class FlipOperation : public IOperation {
private:
    int _previousTopCardIndex;          // 操作前的顶部牌索引
    CardModel _previousTopCard;         // 操作前的顶部牌数据
    CardModel _flippedCard;             // 翻开的牌数据
    cocos2d::Vec2 _deckPosition;        // 牌堆位置（用于回退动画）
    
public:
    /**
     * 构造函数
     * 
     * @param previousTopCardIndex 操作前的顶部牌索引
     * @param previousTopCard 操作前的顶部牌数据
     * @param flippedCard 翻开的牌数据
     * @param deckPosition 牌堆位置
     */
    FlipOperation(
        int previousTopCardIndex,
        const CardModel& previousTopCard,
        const CardModel& flippedCard,
        const cocos2d::Vec2& deckPosition
    );
    
    /**
     * 拷贝构造函数
     * 
     * @param other 要拷贝的操作对象
     */
    FlipOperation(const FlipOperation& other);
    
    /**
     * 赋值运算符
     * 
     * @param other 要赋值的操作对象
     * @return 当前对象的引用
     */
    FlipOperation& operator=(const FlipOperation& other);
    
    /**
     * 析构函数
     */
    virtual ~FlipOperation();
    
    /**
     * 获取操作类型
     * 
     * @return OT_FLIP
     */
    virtual OperationType getType() const override;
    
    /**
     * 获取操作描述
     * 
     * @return 操作的字符串描述
     */
    virtual std::string getDescription() const override;
    
    /**
     * 获取操作前的顶部牌索引
     * 
     * @return 顶部牌索引
     */
    int getPreviousTopCardIndex() const;
    
    /**
     * 获取操作前的顶部牌
     * 
     * @return 顶部牌的引用
     */
    const CardModel& getPreviousTopCard() const;
    
    /**
     * 获取翻开的牌
     * 
     * @return 翻开的牌的引用
     */
    const CardModel& getFlippedCard() const;
    
    /**
     * 获取牌堆位置
     * 
     * @return 牌堆位置坐标
     */
    const cocos2d::Vec2& getDeckPosition() const;
};

#endif // __UNDO_MODEL_H__
