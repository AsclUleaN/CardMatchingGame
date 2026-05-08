/**
 * CardModel.h
 * 
 * 卡牌数据模型类
 * 
 * 职责：
 * - 表示单张卡牌的不可变数据
 * - 提供卡牌匹配判断逻辑（点数差为1，无花色限制）
 * - 支持序列化和反序列化（用于存档功能）
 * 
 * 使用场景：
 * - 在 GameModel 中存储卡牌数据
 * - 在 View 层显示卡牌信息
 * - 在 Controller 层进行匹配判断
 */

#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include <string>

/**
 * 花色类型枚举
 * 定义四种标准扑克牌花色
 */
enum CardSuitType {
    CST_NONE = -1,
    CST_CLUBS,      // 梅花 ♣
    CST_DIAMONDS,   // 方块 ♦
    CST_HEARTS,     // 红桃 ♥
    CST_SPADES,     // 黑桃 ♠
    CST_NUM_CARD_SUIT_TYPES
};

/**
 * 正面类型枚举
 * 定义13种标准扑克牌点数（A-K）
 */
enum CardFaceType {
    CFT_NONE = -1,
    CFT_ACE,        // A (1)
    CFT_TWO,        // 2
    CFT_THREE,      // 3
    CFT_FOUR,       // 4
    CFT_FIVE,       // 5
    CFT_SIX,        // 6
    CFT_SEVEN,      // 7
    CFT_EIGHT,      // 8
    CFT_NINE,       // 9
    CFT_TEN,        // 10
    CFT_JACK,       // J (11)
    CFT_QUEEN,      // Q (12)
    CFT_KING,       // K (13)
    CFT_NUM_CARD_FACE_TYPES
};

/**
 * CardModel 类
 * 
 * 表示单张卡牌的不可变数据模型
 * 每张卡牌包含唯一标识符、花色和点数
 */
class CardModel {
private:
    std::string _id;        // 唯一标识符，用于区分不同的卡牌实例
    CardSuitType _suit;     // 花色（梅花、方块、红桃、黑桃）
    CardFaceType _face;     // 点数（A-K）
    
    /**
     * 生成唯一标识符
     * 
     * @param suit 花色
     * @param face 点数
     * @return 唯一的字符串标识符
     */
    static std::string generateId(CardSuitType suit, CardFaceType face);

public:
    /**
     * 构造函数
     * 
     * @param suit 花色
     * @param face 点数
     */
    CardModel(CardSuitType suit, CardFaceType face);
    
    /**
     * 拷贝构造函数
     * 
     * @param other 要拷贝的卡牌对象
     */
    CardModel(const CardModel& other);
    
    /**
     * 赋值运算符
     * 
     * @param other 要赋值的卡牌对象
     * @return 当前对象的引用
     */
    CardModel& operator=(const CardModel& other);
    
    /**
     * 析构函数
     */
    ~CardModel();
    
    /**
     * 获取卡牌的唯一标识符
     * 
     * @return 卡牌ID字符串
     */
    std::string getId() const;
    
    /**
     * 获取卡牌的花色
     * 
     * @return 花色类型
     */
    CardSuitType getSuit() const;
    
    /**
     * 获取卡牌的点数
     * 
     * @return 点数类型
     */
    CardFaceType getFace() const;
    
    /**
     * 判断当前卡牌是否可以与另一张卡牌匹配
     * 
     * 匹配规则：
     * - 两张卡牌的点数差的绝对值为1
     * - 花色不影响匹配判断
     * 
     * 示例：
     * - ♥3 可以匹配 ♠2 或 ♦4
     * - ♣A 可以匹配 ♥2
     * - ♠K 可以匹配 ♦Q
     * 
     * @param other 要匹配的另一张卡牌
     * @return true 如果可以匹配，false 否则
     */
    bool canMatchWith(const CardModel& other) const;
    
    /**
     * 判断两张卡牌是否相等
     * 
     * 相等条件：两张卡牌的ID相同
     * 
     * @param other 要比较的另一张卡牌
     * @return true 如果相等，false 否则
     */
    bool equals(const CardModel& other) const;
    
    /**
     * 克隆当前卡牌
     * 
     * 创建一个新的 CardModel 实例，保持相同的ID、花色和点数
     * 用于创建游戏状态的副本
     * 
     * @return 克隆的卡牌对象
     */
    CardModel clone() const;
    
    /**
     * 将花色枚举转换为字符串
     * 
     * @param suit 花色枚举值
     * @return 花色的字符串表示（如 "clubs", "diamonds"）
     */
    static std::string suitToString(CardSuitType suit);
    
    /**
     * 将点数枚举转换为字符串
     * 
     * @param face 点数枚举值
     * @return 点数的字符串表示（如 "A", "2", "J", "Q", "K"）
     */
    static std::string faceToString(CardFaceType face);
    
    /**
     * 将点数枚举转换为数值
     * 
     * @param face 点数枚举值
     * @return 点数的数值（A=1, 2-10=2-10, J=11, Q=12, K=13）
     */
    static int faceToValue(CardFaceType face);
};

#endif // __CARD_MODEL_H__
