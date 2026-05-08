/**
 * PlayFieldView.h
 * 
 * 桌面牌区域视图类
 * 
 * 职责：
 * - 管理桌面牌区域的显示（1080x1500 像素）
 * - 渲染所有桌面牌的视图
 * - 处理桌面牌的点击事件
 * - 播放匹配动画和回退动画
 * - 通过回调接口与 Controller 层通信
 * 
 * 使用场景：
 * - 在 GameView 中作为桌面区域的子视图
 * - 由 PlayFieldController 控制和更新
 * 
 * 布局规则：
 * - 区域尺寸：1080x1500 像素
 * - 卡牌按照配置的位置信息进行布局
 * - 支持动态更新卡牌显示
 * 
 * 设计原则：
 * - View 层只负责显示和接收用户输入，不包含业务逻辑
 * - 持有 const 指针，保证只读访问 GameModel
 * - 使用回调函数与 Controller 通信，避免直接依赖
 */

#ifndef __PLAYFIELD_VIEW_H__
#define __PLAYFIELD_VIEW_H__

#include "cocos2d.h"
#include "CardView.h"
#include "../models/GameModel.h"
#include "../configs/models/CardResConfig.h"
#include <vector>
#include <functional>

/**
 * PlayFieldView 类
 * 
 * 继承自 cocos2d::Layer，表示桌面牌区域的视图
 * 负责桌面牌的显示、布局和交互
 */
class PlayFieldView : public cocos2d::Layer {
private:
    const GameModel* _gameModel;                        // 游戏数据模型（只读）
    const CardResConfig* _resConfig;                    // 资源配置（只读）
    std::vector<CardView*> _cardViews;                  // 卡牌视图列表
    std::function<void(int)> _onCardClickCallback;      // 卡牌点击回调函数
    
    // 叠放布局相关属性
    cocos2d::Vec2 _stackBasePosition;                   // 叠放基准位置
    int _topCardIndex;                                  // 顶牌索引
    float _verticalOffset;                              // 垂直偏移量

public:
    /**
     * 创建 PlayFieldView 实例
     * 
     * 使用 Cocos2d-x 的工厂模式创建桌面牌区域视图
     * 
     * @param model 游戏数据模型（const 指针，只读）
     * @param config 资源配置（const 指针，只读）
     * @return PlayFieldView* 创建的视图实例，如果创建失败返回 nullptr
     * 
     * @note 返回的对象由 Cocos2d-x 引擎管理内存（autorelease）
     */
    static PlayFieldView* create(const GameModel* model, const CardResConfig* config);
    
    /**
     * 初始化 PlayFieldView
     * 
     * 设置视图尺寸并初始化卡牌显示
     * 
     * @param model 游戏数据模型（const 指针，只读）
     * @param config 资源配置（const 指针，只读）
     * @return bool 初始化成功返回 true，失败返回 false
     * 
     * @note 该方法在 create() 方法内部调用，通常不需要手动调用
     */
    bool init(const GameModel* model, const CardResConfig* config);
    
    /**
     * 更新卡牌显示
     * 
     * 根据 GameModel 的当前状态更新所有卡牌的显示
     * 会移除已消除的卡牌视图，添加新的卡牌视图
     * 
     * @note 该方法应在 GameModel 状态改变后由 Controller 调用
     * 
     * 使用示例：
     * @code
     * // 在 Controller 中更新 Model 后
     * gameModel->removePlayfieldCard(index);
     * playfieldView->updateCards();
     * @endcode
     */
    void updateCards();
    
    /**
     * 播放匹配动画
     * 
     * 将指定索引的桌面牌移动到目标位置（手牌区顶部）
     * 动画完成后调用回调函数
     * 
     * @param cardIndex 桌面牌索引
     * @param targetPos 目标位置（世界坐标）
     * @param callback 动画完成时的回调函数
     * 
     * @note 动画期间会禁用所有卡牌的触摸响应
     * @note 动画时长为 200 毫秒
     * 
     * 使用示例：
     * @code
     * playfieldView->playMatchAnimation(cardIndex, topCardPos, [this]() {
     *     // 动画完成后更新 Model 和 View
     *     gameModel->removePlayfieldCard(cardIndex);
     *     playfieldView->updateCards();
     * });
     * @endcode
     */
    void playMatchAnimation(int cardIndex, const cocos2d::Vec2& targetPos, const std::function<void()>& callback);
    
    /**
     * 播放回退动画
     * 
     * 将卡牌从目标位置（手牌区顶部）移动回桌面指定位置
     * 用于撤销匹配操作
     * 
     * @param cardIndex 桌面牌索引（回退后的位置）
     * @param targetPos 目标位置（桌面位置，世界坐标）
     * @param callback 动画完成时的回调函数
     * 
     * @note 动画期间会禁用所有卡牌的触摸响应
     * @note 动画时长为 200 毫秒
     * 
     * 使用示例：
     * @code
     * playfieldView->playUndoAnimation(cardIndex, originalPos, [this]() {
     *     // 动画完成后更新 Model 和 View
     *     gameModel->insertPlayfieldCard(cardIndex, card, originalPos);
     *     playfieldView->updateCards();
     * });
     * @endcode
     */
    void playUndoAnimation(int cardIndex, const cocos2d::Vec2& targetPos, const std::function<void()>& callback);
    
    /**
     * 设置卡牌点击回调函数
     * 
     * 当桌面牌被点击时，会调用此回调函数
     * 回调函数接收被点击的卡牌索引作为参数
     * 
     * @param callback 点击回调函数，参数为卡牌索引（int）
     * 
     * 使用示例：
     * @code
     * playfieldView->setOnCardClickCallback([this](int cardIndex) {
     *     // 处理卡牌点击事件
     *     playfieldController->handleCardClick(cardIndex);
     * });
     * @endcode
     */
    void setOnCardClickCallback(const std::function<void(int)>& callback);
    
    /**
     * 获取游戏数据模型
     * 
     * @return const GameModel* 游戏数据模型（只读）
     */
    const GameModel* getGameModel() const;
    
    /**
     * 获取资源配置
     * 
     * @return const CardResConfig* 资源配置（只读）
     */
    const CardResConfig* getResConfig() const;
    
    /**
     * 获取卡牌视图列表
     * 
     * @return const std::vector<CardView*>& 卡牌视图列表的引用
     */
    const std::vector<CardView*>& getCardViews() const;
    
    /**
     * 播放顶牌移除后的翻牌动画
     * 
     * 将同一牌堆中被点击牌下方的下一张牌翻到正面
     * 
     * @param clickedCardIndex 被点击牌在_playfieldCards数组中的索引
     * @param callback 动画完成回调
     * 
     * @note 该方法会根据被点击牌的位置，查找同一牌堆（相同x坐标）中
     *       y坐标更小且最接近的下一张牌，并播放翻牌动画
     * @note 如果没有找到下一张牌（被点击的是牌堆最后一张），则直接调用回调
     */
    void playTopCardFlipAnimation(int clickedCardIndex, const std::function<void()>& callback);

private:
    /**
     * 根据 CardModel 查找对应的 CardView
     * 
     * 通过 CardModel ID 在 _cardViews 数组中查找匹配的 CardView
     * 
     * @param cardModel 要查找的卡牌模型
     * @return CardView* 找到的卡牌视图，如果未找到返回 nullptr
     * 
     * @note 该方法用于 ID-based lookup，避免 index-based access 的问题
     */
    CardView* findCardViewByCardModel(const CardModel* cardModel);
    /**
     * 计算叠放布局
     * 
     * 根据牌的数量动态调整垂直偏移量
     */
    void calculateStackLayout();
    
    /**
     * 创建所有卡牌视图
     * 
     * 根据 GameModel 中的桌面牌数据创建对应的 CardView
     * 并设置卡牌的位置和点击回调
     * 
     * @note 该方法在 init() 和 updateCards() 中调用
     */
    void createCardViews();
    
    /**
     * 清除所有卡牌视图
     * 
     * 从场景中移除所有卡牌视图并清空列表
     * 
     * @note 该方法在 updateCards() 中调用
     */
    void clearCardViews();
    
    /**
     * 处理卡牌点击事件
     * 
     * 当某张卡牌被点击时，查找其索引并调用回调函数
     * 
     * @param cardModel 被点击的卡牌模型
     */
    void handleCardClick(const CardModel* cardModel);
    
    /**
     * 查找卡牌在桌面牌列表中的索引
     * 
     * @param cardModel 要查找的卡牌模型
     * @return int 卡牌索引，如果未找到返回 -1
     */
    int findCardIndex(const CardModel* cardModel) const;
    
    /**
     * 设置所有卡牌的触摸响应状态
     * 
     * @param enabled true 启用触摸响应，false 禁用触摸响应
     * 
     * @note 在播放动画期间应禁用触摸，避免用户重复点击
     */
    void setAllCardsTouchEnabled(bool enabled);
    
    /**
     * Determine if a card is the top card of its stack
     * 
     * @param cardIndex The GameModel index of the card to check
     * @return true if the card is the top card of its stack, false otherwise
     */
    bool isTopCardInStack(int cardIndex) const;
};

#endif // __PLAYFIELD_VIEW_H__
