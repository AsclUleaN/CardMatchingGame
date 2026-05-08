/**
 * CardResConfig.h
 * 
 * 卡牌资源配置类
 * 
 * 职责：
 * - 定义卡牌资源的配置信息（图片路径、尺寸等）
 * - 提供根据花色和点数获取纹理路径的方法
 * - 管理卡牌的显示尺寸和布局参数
 * 
 * 使用场景：
 * - 在 CardView 中加载卡牌纹理
 * - 在布局计算中使用卡牌尺寸
 * 
 * 资源路径规则：
 * - 卡牌图片存放在 Resources/cards/ 目录下
 * - 命名格式：{suit}_{face}.png
 * - 示例：clubs_A.png, hearts_2.png, spades_K.png
 * 
 * 花色映射：
 * - CST_CLUBS    -> "clubs"
 * - CST_DIAMONDS -> "diamonds"
 * - CST_HEARTS   -> "hearts"
 * - CST_SPADES   -> "spades"
 * 
 * 点数映射：
 * - CFT_ACE   -> "A"
 * - CFT_TWO   -> "2"
 * - ...
 * - CFT_TEN   -> "10"
 * - CFT_JACK  -> "J"
 * - CFT_QUEEN -> "Q"
 * - CFT_KING  -> "K"
 */

#ifndef __CARD_RES_CONFIG_H__
#define __CARD_RES_CONFIG_H__

#include "../../models/CardModel.h"
#include "cocos2d.h"
#include <string>

/**
 * CardResConfig 类
 * 
 * 卡牌资源配置管理类
 * 提供卡牌纹理路径和尺寸信息
 */
class CardResConfig {
private:
    float _cardWidth;       // 卡牌宽度（像素）
    float _cardHeight;      // 卡牌高度（像素）
    std::string _cardDir;   // 卡牌资源目录路径

public:
    /**
     * 默认构造函数
     * 
     * 使用默认配置：
     * - 卡牌宽度：120 像素
     * - 卡牌高度：168 像素
     * - 资源目录：cards/
     */
    CardResConfig();
    
    /**
     * 带参数的构造函数
     * 
     * @param cardWidth 卡牌宽度（像素）
     * @param cardHeight 卡牌高度（像素）
     * @param cardDir 卡牌资源目录路径（相对于 Resources 目录）
     */
    CardResConfig(float cardWidth, float cardHeight, const std::string& cardDir);
    
    /**
     * 拷贝构造函数
     * 
     * @param other 要拷贝的配置对象
     */
    CardResConfig(const CardResConfig& other);
    
    /**
     * 赋值运算符
     * 
     * @param other 要赋值的配置对象
     * @return 当前对象的引用
     */
    CardResConfig& operator=(const CardResConfig& other);
    
    /**
     * 析构函数
     */
    ~CardResConfig();
    
    /**
     * 获取卡牌宽度
     * 
     * @return 卡牌宽度（像素）
     */
    float getCardWidth() const;
    
    /**
     * 获取卡牌高度
     * 
     * @return 卡牌高度（像素）
     */
    float getCardHeight() const;
    
    /**
     * 获取卡牌尺寸
     * 
     * @return 卡牌尺寸（宽度 x 高度）
     */
    cocos2d::Size getCardSize() const;
    
    /**
     * 获取卡牌纹理路径
     * 
     * 根据花色和点数生成对应的纹理文件路径
     * 
     * 路径格式：cards/{suit}_{face}.png
     * 
     * 示例：
     * - getCardTexturePath(CST_HEARTS, CFT_ACE) -> "cards/hearts_A.png"
     * - getCardTexturePath(CST_SPADES, CFT_KING) -> "cards/spades_K.png"
     * 
     * @param suit 花色
     * @param face 点数
     * @return 纹理文件的相对路径（相对于 Resources 目录）
     */
    std::string getCardTexturePath(CardSuitType suit, CardFaceType face) const;
    
    /**
     * 获取卡牌背面纹理路径
     * 
     * @return 卡牌背面纹理的相对路径
     */
    std::string getCardBackTexturePath() const;
    
    /**
     * 设置卡牌宽度
     * 
     * @param width 卡牌宽度（像素）
     */
    void setCardWidth(float width);
    
    /**
     * 设置卡牌高度
     * 
     * @param height 卡牌高度（像素）
     */
    void setCardHeight(float height);
    
    /**
     * 设置卡牌资源目录
     * 
     * @param cardDir 资源目录路径（相对于 Resources 目录）
     */
    void setCardDir(const std::string& cardDir);

private:
    /**
     * 将花色枚举转换为字符串
     * 
     * @param suit 花色枚举值
     * @return 花色字符串（小写）
     */
    std::string suitToString(CardSuitType suit) const;
    
    /**
     * 将点数枚举转换为字符串
     * 
     * @param face 点数枚举值
     * @return 点数字符串
     */
    std::string faceToString(CardFaceType face) const;
};

#endif // __CARD_RES_CONFIG_H__
