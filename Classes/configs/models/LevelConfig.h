/**
 * LevelConfig.h
 * 
 * 关卡配置数据结构类
 * 
 * 职责：
 * - 存储关卡的静态配置数据（只读）
 * - 定义桌面牌区域（Playfield）的卡牌配置
 * - 定义手牌堆区域（Stack）的卡牌配置
 * - 每张牌包含：花色（CardSuit）、点数（CardFace）、位置（Position）
 * 
 * 使用场景：
 * - 由 LevelConfigLoader 从 JSON 文件加载
 * - 传递给 GameModelFromLevelGenerator 生成游戏运行时数据
 * - 游戏运行时不可修改（只读配置）
 * 
 * 配置结构：
 * - levelId: 关卡编号
 * - playfieldCards: 桌面牌配置数组
 * - stackCards: 手牌堆配置数组
 */

#ifndef __LEVEL_CONFIG_H__
#define __LEVEL_CONFIG_H__

#include <vector>
#include "cocos2d.h"
#include "../../models/CardModel.h"

/**
 * 卡牌配置结构
 * 
 * 定义单张卡牌的静态配置信息
 * 包含花色、点数和初始位置
 */
struct CardConfig {
    CardSuitType suit;          // 花色（梅花、方块、红桃、黑桃）
    CardFaceType face;          // 点数（A-K）
    cocos2d::Vec2 position;     // 初始位置（屏幕坐标）
    
    /**
     * 默认构造函数
     */
    CardConfig()
        : suit(CST_NONE)
        , face(CFT_NONE)
        , position(cocos2d::Vec2::ZERO)
    {
    }
    
    /**
     * 带参数的构造函数
     * 
     * @param s 花色
     * @param f 点数
     * @param pos 位置
     */
    CardConfig(CardSuitType s, CardFaceType f, const cocos2d::Vec2& pos)
        : suit(s)
        , face(f)
        , position(pos)
    {
    }
};

/**
 * LevelConfig 类
 * 
 * 关卡配置数据容器
 * 存储关卡的所有静态配置信息
 */
class LevelConfig {
private:
    int _levelId;                               // 关卡编号
    std::vector<CardConfig> _playfieldCards;    // 桌面牌配置数组
    std::vector<CardConfig> _stackCards;        // 手牌堆配置数组
    std::vector<CardConfig> _deckCards;         // 牌堆配置数组
    std::string _difficulty;                    // 关卡难度（easy, medium, hard）

public:
    /**
     * 默认构造函数
     */
    LevelConfig();
    
    /**
     * 带参数的构造函数
     * 
     * @param levelId 关卡编号
     */
    explicit LevelConfig(int levelId);
    
    /**
     * 拷贝构造函数
     * 
     * @param other 要拷贝的配置对象
     */
    LevelConfig(const LevelConfig& other);
    
    /**
     * 赋值运算符
     * 
     * @param other 要赋值的配置对象
     * @return 当前对象的引用
     */
    LevelConfig& operator=(const LevelConfig& other);
    
    /**
     * 析构函数
     */
    ~LevelConfig();
    
    /**
     * 获取关卡编号
     * 
     * @return 关卡ID
     */
    int getLevelId() const;
    
    /**
     * 设置关卡编号
     * 
     * @param levelId 关卡ID
     */
    void setLevelId(int levelId);
    
    /**
     * 获取桌面牌配置数组（只读）
     * 
     * @return 桌面牌配置的常量引用
     */
    const std::vector<CardConfig>& getPlayfieldCards() const;
    
    /**
     * 获取手牌堆配置数组（只读）
     * 
     * @return 手牌堆配置的常量引用
     */
    const std::vector<CardConfig>& getStackCards() const;
    
    /**
     * 获取牌堆配置数组（只读）
     * 
     * @return 牌堆配置的常量引用
     */
    const std::vector<CardConfig>& getDeckCards() const;
    
    /**
     * 添加桌面牌配置
     * 
     * @param cardConfig 要添加的卡牌配置
     */
    void addPlayfieldCard(const CardConfig& cardConfig);
    
    /**
     * 添加手牌堆配置
     * 
     * @param cardConfig 要添加的卡牌配置
     */
    void addStackCard(const CardConfig& cardConfig);
    
    /**
     * 添加牌堆配置
     * 
     * @param cardConfig 要添加的卡牌配置
     */
    void addDeckCard(const CardConfig& cardConfig);
    
    /**
     * 清空所有配置
     */
    void clear();
    
    /**
     * 获取桌面牌数量
     * 
     * @return 桌面牌配置的数量
     */
    size_t getPlayfieldCardCount() const;
    
    /**
     * 获取手牌堆数量
     * 
     * @return 手牌堆配置的数量
     */
    size_t getStackCardCount() const;
    
    /**
     * 获取牌堆数量
     * 
     * @return 牌堆配置的数量
     */
    size_t getDeckCardCount() const;
    
    /**
     * 获取关卡难度
     * 
     * @return 关卡难度字符串（"easy", "medium", "hard"）
     */
    std::string getDifficulty() const;
    
    /**
     * 设置关卡难度
     * 
     * @param difficulty 关卡难度字符串（"easy", "medium", "hard"）
     */
    void setDifficulty(const std::string& difficulty);
};

#endif // __LEVEL_CONFIG_H__
