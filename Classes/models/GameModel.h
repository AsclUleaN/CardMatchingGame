/**
 * GameModel.h
 * 
 * 游戏运行时状态数据模型类
 * 
 * 职责：
 * - 管理游戏的核心运行时状态（桌面牌、手牌堆、顶部牌索引）
 * - 提供状态查询接口（获取卡牌、判断可选性、判断可匹配性）
 * - 提供状态修改接口（替换顶部牌、移除桌面牌）
 * - 支持序列化和反序列化（用于存档功能）
 * 
 * 使用场景：
 * - 在 Controller 层管理游戏状态
 * - 在 View 层查询显示数据
 * - 在 Service 层进行状态转换
 * 
 * 注意事项：
 * - 不包含复杂业务逻辑，业务逻辑由 Controller 处理
 * - 支持拷贝构造，用于回退功能的状态快照
 */

#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include "CardModel.h"
#include "cocos2d.h"
#include <vector>

/**
 * GameModel 类
 * 
 * 管理游戏运行时的所有状态数据
 * 包括桌面牌区域、手牌堆区域和当前顶部牌索引
 */
class GameModel {
private:
    /**
     * 桌面牌列表
     * 存储当前桌面上所有可供匹配的卡牌
     */
    std::vector<CardModel> _playfieldCards;
    
    /**
     * 桌面牌位置列表
     * 存储每张桌面牌的显示位置（与 _playfieldCards 一一对应）
     * 用于动画和布局计算
     */
    std::vector<cocos2d::Vec2> _playfieldPositions;
    
    /**
     * 手牌堆列表
     * 存储玩家手牌区域的所有卡牌
     */
    std::vector<CardModel> _stackCards;
    
    /**
     * 顶部牌索引
     * 指向 _stackCards 中当前作为顶部牌的卡牌索引
     * 顶部牌用于与桌面牌进行匹配
     */
    int _topCardIndex;
    
    /**
     * 牌堆列表
     * 存储堆叠显示的备选手牌（背面朝上）
     * 索引 0：牌堆底部
     * 索引 N-1：牌堆顶部（最先被翻开）
     */
    std::vector<CardModel> _deckCards;

public:
    /**
     * 默认构造函数
     * 
     * 创建一个空的游戏模型
     * 顶部牌索引初始化为 -1（表示无效状态）
     */
    GameModel();
    
    /**
     * 拷贝构造函数
     * 
     * 创建游戏模型的深拷贝
     * 用于回退功能的状态快照
     * 
     * @param other 要拷贝的游戏模型对象
     */
    GameModel(const GameModel& other);
    
    /**
     * 赋值运算符
     * 
     * @param other 要赋值的游戏模型对象
     * @return 当前对象的引用
     */
    GameModel& operator=(const GameModel& other);
    
    /**
     * 析构函数
     */
    ~GameModel();
    
    // ==================== 查询方法 ====================
    
    /**
     * 获取当前顶部牌
     * 
     * 顶部牌是手牌堆中用于与桌面牌匹配的卡牌
     * 
     * @return 顶部牌的指针，如果索引无效则返回 nullptr
     */
    CardModel* getTopCard();
    
    /**
     * 获取当前顶部牌（const 版本）
     * 
     * @return 顶部牌的 const 指针，如果索引无效则返回 nullptr
     */
    const CardModel* getTopCard() const;
    
    /**
     * 获取指定索引的桌面牌
     * 
     * @param index 桌面牌索引（0 到 playfieldCards.size()-1）
     * @return 桌面牌的指针，如果索引无效则返回 nullptr
     */
    CardModel* getPlayfieldCard(int index);
    
    /**
     * 获取指定索引的桌面牌（const 版本）
     * 
     * @param index 桌面牌索引
     * @return 桌面牌的 const 指针，如果索引无效则返回 nullptr
     */
    const CardModel* getPlayfieldCard(int index) const;
    
    /**
     * 获取指定索引的手牌
     * 
     * @param index 手牌索引（0 到 stackCards.size()-1）
     * @return 手牌的指针，如果索引无效则返回 nullptr
     */
    CardModel* getStackCard(int index);
    
    /**
     * 获取指定索引的手牌（const 版本）
     * 
     * @param index 手牌索引
     * @return 手牌的 const 指针，如果索引无效则返回 nullptr
     */
    const CardModel* getStackCard(int index) const;
    
    /**
     * 获取桌面牌列表的引用
     * 
     * @return 桌面牌列表的 const 引用
     */
    const std::vector<CardModel>& getPlayfieldCards() const;
    
    /**
     * 获取桌面牌位置列表的引用
     * 
     * @return 桌面牌位置列表的 const 引用
     */
    const std::vector<cocos2d::Vec2>& getPlayfieldPositions() const;
    
    /**
     * 获取手牌堆列表的引用
     * 
     * @return 手牌堆列表的 const 引用
     */
    const std::vector<CardModel>& getStackCards() const;
    
    /**
     * 获取当前顶部牌索引
     * 
     * @return 顶部牌索引，-1 表示无效
     */
    int getTopCardIndex() const;
    
    /**
     * 获取桌面牌堆顶牌索引
     * 
     * 顶牌是 playfield 数组中的最后一张牌
     * 
     * @return 顶牌索引，如果没有牌则返回 -1
     */
    int getTopPlayfieldCardIndex() const;
    
    // ==================== 牌堆操作方法 ====================
    
    /**
     * 获取牌堆顶牌
     * 
     * 牌堆顶牌是 _deckCards 数组中的最后一张牌
     * 
     * @return 牌堆顶牌的指针，如果牌堆为空则返回 nullptr
     */
    CardModel* getDeckTopCard();
    
    /**
     * 获取牌堆顶牌（const 版本）
     * 
     * @return 牌堆顶牌的 const 指针，如果牌堆为空则返回 nullptr
     */
    const CardModel* getDeckTopCard() const;
    
    /**
     * 移除牌堆顶牌
     * 
     * 从牌堆中移除最后一张牌（顶牌）
     * 用于翻牌操作
     * 
     * @return true 如果移除成功，false 如果牌堆为空
     */
    bool removeDeckTopCard();
    
    /**
     * 添加牌到牌堆顶部
     * 
     * 将指定的卡牌添加到牌堆末尾（顶部）
     * 用于回退操作
     * 
     * @param card 要添加的卡牌
     */
    void addCardToDeckTop(const CardModel& card);
    
    /**
     * 获取牌堆卡牌数量
     * 
     * @return 牌堆中的卡牌数量
     */
    int getDeckCardCount() const;
    
    /**
     * 获取牌堆卡牌列表的引用
     * 
     * @return 牌堆卡牌列表的 const 引用
     */
    const std::vector<CardModel>& getDeckCards() const;
    
    // ==================== 状态判断方法 ====================
    
    /**
     * 判断指定索引的手牌是否可选择
     * 
     * 可选择条件：
     * - 索引有效（0 到 stackCards.size()-1）
     * - 不是当前顶部牌（index != topCardIndex）
     * 
     * @param index 手牌索引
     * @return true 如果可选择，false 否则
     */
    bool isStackCardSelectable(int index) const;
    
    /**
     * 判断指定索引的桌面牌是否可匹配
     * 
     * 可匹配条件：
     * - 索引有效（0 到 playfieldCards.size()-1）
     * - 桌面牌与顶部牌的点数差为 1
     * 
     * @param index 桌面牌索引
     * @return true 如果可匹配，false 否则
     */
    bool isPlayfieldCardMatchable(int index) const;
    
    // ==================== 状态修改方法 ====================
    
    /**
     * 替换顶部牌
     * 
     * 将指定的卡牌设置为新的顶部牌
     * 用于手牌选择和桌面牌匹配操作
     * 
     * 操作流程：
     * 1. 将新卡牌添加到手牌堆末尾
     * 2. 更新顶部牌索引为新卡牌的索引
     * 
     * @param newCard 新的顶部牌
     */
    void replaceTopCard(const CardModel& newCard);
    
    /**
     * 移除指定索引的桌面牌
     * 
     * 从桌面牌列表中移除指定索引的卡牌
     * 同时移除对应的位置信息
     * 用于桌面牌匹配操作
     * 
     * @param index 要移除的桌面牌索引
     * @return true 如果移除成功，false 如果索引无效
     */
    bool removePlayfieldCard(int index);
    
    /**
     * 设置顶部牌索引
     * 
     * 直接设置顶部牌索引
     * 用于手牌选择操作
     * 
     * @param index 新的顶部牌索引
     */
    void setTopCardIndex(int index);
    
    /**
     * 添加桌面牌
     * 
     * 向桌面牌列表添加一张卡牌及其位置
     * 用于初始化和回退操作
     * 
     * @param card 要添加的卡牌
     * @param position 卡牌的显示位置
     */
    void addPlayfieldCard(const CardModel& card, const cocos2d::Vec2& position);
    
    /**
     * 在指定索引位置插入桌面牌
     * 
     * 用于回退操作，将卡牌恢复到原来的位置
     * 
     * @param index 插入位置索引
     * @param card 要插入的卡牌
     * @param position 卡牌的显示位置
     */
    void insertPlayfieldCard(int index, const CardModel& card, const cocos2d::Vec2& position);
    
    /**
     * 添加手牌
     * 
     * 向手牌堆添加一张卡牌
     * 用于初始化操作
     * 
     * @param card 要添加的卡牌
     */
    void addStackCard(const CardModel& card);
    
    /**
     * 移除最后一张手牌
     * 
     * 从手牌堆末尾移除一张卡牌
     * 用于回退操作
     * 
     * @return true 如果移除成功，false 如果手牌堆为空
     */
    bool removeLastStackCard();
    
    /**
     * 替换指定索引的手牌
     * 
     * 用新卡牌替换指定索引位置的手牌
     * 用于翻牌替换操作
     * 
     * @param index 要替换的手牌索引
     * @param newCard 新的卡牌
     * @return true 如果替换成功，false 如果索引无效
     */
    bool replaceStackCard(int index, const CardModel& newCard);
    
    /**
     * 清空所有数据
     * 
     * 清空桌面牌、手牌堆和位置信息
     * 重置顶部牌索引为 -1
     * 用于重新开始游戏
     */
    void clear();
    
    // ==================== 序列化支持（预留接口）====================
    
    /**
     * 序列化为 JSON 字符串
     * 
     * 将游戏状态序列化为 JSON 格式
     * 用于存档功能
     * 
     * @return JSON 字符串
     */
    std::string toJson() const;
    
    /**
     * 从 JSON 字符串反序列化
     * 
     * 从 JSON 格式恢复游戏状态
     * 用于读档功能
     * 
     * @param json JSON 字符串
     * @return true 如果反序列化成功，false 否则
     */
    bool fromJson(const std::string& json);
};

#endif // __GAME_MODEL_H__
