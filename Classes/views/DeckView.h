/**
 * DeckView.h
 * 
 * 牌堆视图类
 * 
 * 职责：
 * - 管理牌堆的堆叠显示（垂直偏移 3 像素）
 * - 处理牌堆点击事件
 * - 播放翻牌动画（180 度旋转，300ms）
 * - 播放替换动画（移动到顶牌位置，200ms）
 * - 显示牌堆计数标签
 * - 管理空牌堆状态
 * 
 * 使用场景：
 * - 在 GameView 中作为手牌区域的子视图
 * - 由 StackController 控制和更新
 * 
 * 布局规则：
 * - 牌堆卡牌垂直堆叠，每张牌之间有 3 像素的偏移量
 * - 所有牌堆卡牌显示背面（Face_Down 状态）
 * - 顶牌在最上层（Z-order 最高）
 * - 计数标签显示剩余牌数量
 * 
 * 设计原则：
 * - View 层只负责显示和接收用户输入，不包含业务逻辑
 * - 持有 const 指针，保证只读访问 GameModel
 * - 使用回调函数与 Controller 通信，避免直接依赖
 */

#ifndef __DECK_VIEW_H__
#define __DECK_VIEW_H__

#include "cocos2d.h"
#include "CardView.h"
#include "../models/GameModel.h"
#include "../configs/models/CardResConfig.h"
#include <vector>
#include <functional>

/**
 * DeckView 类
 * 
 * 继承自 cocos2d::Layer，表示牌堆区域的视图
 * 负责牌堆的显示、布局、交互和动画
 */
class DeckView : public cocos2d::Layer {
private:
    const GameModel* _gameModel;                    // 游戏模型（只读）
    const CardResConfig* _resConfig;                // 资源配置（只读）
    std::vector<CardView*> _deckCardViews;          // 牌堆卡牌视图列表
    cocos2d::Label* _countLabel;                    // 牌堆计数标签
    std::function<void()> _onDeckClickCallback;     // 牌堆点击回调
    bool _touchEnabled;                             // 触摸是否启用
    bool _isAnimating;                              // 是否正在播放动画

public:
    /**
     * 创建 DeckView 实例
     * 
     * 使用 Cocos2d-x 的工厂模式创建牌堆视图
     * 
     * @param model 游戏数据模型（const 指针，只读）
     * @param config 资源配置（const 指针，只读）
     * @return DeckView* 创建的视图实例，如果创建失败返回 nullptr
     * 
     * @note 返回的对象由 Cocos2d-x 引擎管理内存（autorelease）
     */
    static DeckView* create(const GameModel* model, const CardResConfig* config);
    
    /**
     * 初始化 DeckView
     * 
     * 设置视图尺寸、初始化牌堆显示和计数标签
     * 
     * @param model 游戏数据模型（const 指针，只读）
     * @param config 资源配置（const 指针，只读）
     * @return bool 初始化成功返回 true，失败返回 false
     * 
     * @note 该方法在 create() 方法内部调用，通常不需要手动调用
     */
    bool init(const GameModel* model, const CardResConfig* config);
    
    /**
     * 更新牌堆显示
     * 
     * 根据 GameModel 的当前状态更新牌堆显示
     * 会重新创建所有卡牌视图以反映最新状态
     * 
     * @note 该方法应在 GameModel 状态改变后由 Controller 调用
     */
    void updateDeck();
    
    /**
     * 更新计数标签
     * 
     * 根据 GameModel 中的牌堆数量更新计数标签显示
     */
    void updateCountLabel();
    
    /**
     * 播放翻牌和替换动画
     * 
     * 将牌堆顶牌翻转并移动到顶牌位置
     * 动画完成后调用回调函数
     * 
     * @param topCardPos 顶牌位置（世界坐标）
     * @param callback 动画完成时的回调函数
     * 
     * @note 动画期间会禁用触摸响应
     * @note 翻牌动画时长为 300ms，替换动画时长为 200ms
     */
    void playFlipAndReplaceAnimation(
        const cocos2d::Vec2& topCardPos,
        const std::function<void()>& callback
    );
    
    /**
     * 播放反向翻牌动画
     * 
     * 将顶牌移回牌堆位置并翻转到背面
     * 用于撤销翻牌操作
     * 
     * @param deckPos 牌堆位置（世界坐标）
     * @param callback 动画完成时的回调函数
     * 
     * @note 动画期间会禁用触摸响应
     */
    void playReverseFlipAnimation(
        const cocos2d::Vec2& deckPos,
        const std::function<void()>& callback
    );
    
    /**
     * 设置触摸启用状态
     * 
     * @param enabled true 启用触摸响应，false 禁用触摸响应
     */
    void setTouchEnabled(bool enabled);
    
    /**
     * 设置牌堆点击回调函数
     * 
     * 当牌堆被点击时，会调用此回调函数
     * 
     * @param callback 点击回调函数
     */
    void setOnDeckClickCallback(const std::function<void()>& callback);
    
    /**
     * 获取牌堆顶牌视图
     * 
     * @return CardView* 牌堆顶牌视图指针，如果牌堆为空返回 nullptr
     */
    CardView* getDeckTopCardView() const;
    
    /**
     * 获取牌堆位置
     * 
     * @return cocos2d::Vec2 牌堆位置（本地坐标）
     */
    cocos2d::Vec2 getDeckPosition() const;
    
    /**
     * 获取牌堆卡牌数量
     * 
     * @return int 牌堆卡牌数量
     */
    int getDeckCardCount() const;
    
    /**
     * 是否正在播放动画
     * 
     * @return bool true 正在播放动画，false 未播放动画
     */
    bool isAnimating() const;

private:
    /**
     * 创建牌堆卡牌视图
     * 
     * 根据 GameModel 中的牌堆数据创建对应的 CardView
     * 并设置卡牌的位置（垂直堆叠，3 像素偏移）
     * 
     * @note 该方法在 init() 和 updateDeck() 中调用
     */
    void createDeckCardViews();
    
    /**
     * 创建计数标签
     * 
     * 创建显示牌堆数量的标签
     * 
     * @note 该方法在 init() 中调用
     */
    void createCountLabel();
    
    /**
     * 清除牌堆卡牌视图
     * 
     * 从场景中移除所有牌堆卡牌视图并清空列表
     * 
     * @note 该方法在 updateDeck() 中调用
     */
    void clearDeckCardViews();
    
    /**
     * 初始化触摸监听器
     * 
     * 设置触摸事件的回调函数，处理点击事件
     * 
     * @note 该方法在 init() 中调用
     */
    void initTouchListener();
    
    /**
     * 计算卡牌位置
     * 
     * 根据卡牌索引计算其在牌堆中的位置
     * 
     * @param index 卡牌索引（0 为底部，N-1 为顶部）
     * @return cocos2d::Vec2 卡牌的显示位置（本地坐标）
     */
    cocos2d::Vec2 calculateCardPosition(int index) const;
};

#endif // __DECK_VIEW_H__
