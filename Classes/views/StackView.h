/**
 * StackView.h
 * 
 * 手牌堆区域视图类
 * 
 * 职责：
 * - 管理手牌堆区域的显示（1080x580 像素）
 * - 渲染所有手牌和顶部牌的视图
 * - 处理手牌的点击事件
 * - 管理回退按钮的显示和交互
 * - 播放手牌选择动画和回退动画
 * - 通过回调接口与 Controller 层通信
 * 
 * 使用场景：
 * - 在 GameView 中作为手牌区域的子视图
 * - 由 StackController 控制和更新
 * 
 * 布局规则：
 * - 区域尺寸：1080x580 像素
 * - 手牌区域：显示玩家持有的多张牌，水平排列
 * - 顶部牌位置：位于手牌区域上方的中心位置，用于与桌面牌匹配
 * - 回退按钮：位于手牌区域的右下角
 * 
 * 设计原则：
 * - View 层只负责显示和接收用户输入，不包含业务逻辑
 * - 持有 const 指针，保证只读访问 GameModel
 * - 使用回调函数与 Controller 通信，避免直接依赖
 */

#ifndef __STACK_VIEW_H__
#define __STACK_VIEW_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include "CardView.h"
#include "../models/GameModel.h"
#include "../configs/models/CardResConfig.h"
#include <vector>
#include <functional>

/**
 * StackView 类
 * 
 * 继承自 cocos2d::Layer，表示手牌堆区域的视图
 * 负责手牌的显示、布局、交互和回退按钮管理
 */
class StackView : public cocos2d::Layer {
private:
    const GameModel* _gameModel;                        // 游戏数据模型（只读）
    const CardResConfig* _resConfig;                    // 资源配置（只读）
    std::vector<CardView*> _cardViews;                  // 手牌视图列表
    CardView* _topCardView;                             // 顶部牌视图
    cocos2d::ui::Button* _undoButton;                   // 回退按钮
    std::function<void(int)> _onCardClickCallback;      // 手牌点击回调函数
    std::function<void()> _onUndoClickCallback;         // 回退按钮点击回调函数

public:
    /**
     * 创建 StackView 实例
     * 
     * 使用 Cocos2d-x 的工厂模式创建手牌堆区域视图
     * 
     * @param model 游戏数据模型（const 指针，只读）
     * @param config 资源配置（const 指针，只读）
     * @return StackView* 创建的视图实例，如果创建失败返回 nullptr
     * 
     * @note 返回的对象由 Cocos2d-x 引擎管理内存（autorelease）
     */
    static StackView* create(const GameModel* model, const CardResConfig* config);
    
    /**
     * 初始化 StackView
     * 
     * 设置视图尺寸、初始化手牌显示和回退按钮
     * 
     * @param model 游戏数据模型（const 指针，只读）
     * @param config 资源配置（const 指针，只读）
     * @return bool 初始化成功返回 true，失败返回 false
     * 
     * @note 该方法在 create() 方法内部调用，通常不需要手动调用
     */
    bool init(const GameModel* model, const CardResConfig* config);
    
    /**
     * 更新手牌显示
     * 
     * 根据 GameModel 的当前状态更新所有手牌和顶部牌的显示
     * 会重新创建所有卡牌视图以反映最新状态
     * 
     * @note 该方法应在 GameModel 状态改变后由 Controller 调用
     * 
     * 使用示例：
     * @code
     * // 在 Controller 中更新 Model 后
     * gameModel->setTopCardIndex(newIndex);
     * stackView->updateCards();
     * @endcode
     */
    void updateCards();
    
    /**
     * 播放手牌选择动画
     * 
     * 将指定索引的手牌移动到顶部牌位置
     * 动画完成后调用回调函数
     * 
     * @param cardIndex 手牌索引
     * @param targetPos 目标位置（顶部牌位置，世界坐标）
     * @param callback 动画完成时的回调函数
     * 
     * @note 动画期间会禁用所有卡牌和回退按钮的触摸响应
     * @note 动画时长为 200 毫秒
     * 
     * 使用示例：
     * @code
     * stackView->playSelectionAnimation(cardIndex, topCardPos, [this]() {
     *     // 动画完成后更新 Model 和 View
     *     gameModel->setTopCardIndex(cardIndex);
     *     stackView->updateCards();
     * });
     * @endcode
     */
    void playSelectionAnimation(int cardIndex, const cocos2d::Vec2& targetPos, const std::function<void()>& callback);
    
    /**
     * 播放回退动画
     * 
     * 将顶部牌移动回原来的手牌位置
     * 用于撤销手牌选择操作
     * 
     * @param previousTopCardIndex 之前的顶部牌索引（回退后的位置）
     * @param callback 动画完成时的回调函数
     * 
     * @note 动画期间会禁用所有卡牌和回退按钮的触摸响应
     * @note 动画时长为 200 毫秒
     * 
     * 使用示例：
     * @code
     * stackView->playUndoAnimation(previousIndex, [this]() {
     *     // 动画完成后更新 Model 和 View
     *     gameModel->setTopCardIndex(previousIndex);
     *     stackView->updateCards();
     * });
     * @endcode
     */
    void playUndoAnimation(int previousTopCardIndex, const std::function<void()>& callback);
    
    /**
     * 设置回退按钮的启用状态
     * 
     * 根据是否有可回退的操作来启用或禁用回退按钮
     * 
     * @param enabled true 启用回退按钮，false 禁用回退按钮
     * 
     * @note 当操作历史为空时应禁用回退按钮
     * 
     * 使用示例：
     * @code
     * // 在 Controller 中根据 UndoManager 状态更新按钮
     * stackView->setUndoButtonEnabled(undoManager->canUndo());
     * @endcode
     */
    void setUndoButtonEnabled(bool enabled);
    
    /**
     * 设置手牌点击回调函数
     * 
     * 当手牌被点击时，会调用此回调函数
     * 回调函数接收被点击的手牌索引作为参数
     * 
     * @param callback 点击回调函数，参数为手牌索引（int）
     * 
     * 使用示例：
     * @code
     * stackView->setOnCardClickCallback([this](int cardIndex) {
     *     // 处理手牌点击事件
     *     stackController->handleCardClick(cardIndex);
     * });
     * @endcode
     */
    void setOnCardClickCallback(const std::function<void(int)>& callback);
    
    /**
     * 设置回退按钮点击回调函数
     * 
     * 当回退按钮被点击时，会调用此回调函数
     * 
     * @param callback 点击回调函数
     * 
     * 使用示例：
     * @code
     * stackView->setOnUndoClickCallback([this]() {
     *     // 处理回退按钮点击事件
     *     stackController->handleUndoClick();
     * });
     * @endcode
     */
    void setOnUndoClickCallback(const std::function<void()>& callback);
    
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
     * 获取手牌视图列表
     * 
     * @return const std::vector<CardView*>& 手牌视图列表的引用
     */
    const std::vector<CardView*>& getCardViews() const;
    
    /**
     * 获取顶部牌视图
     * 
     * @return CardView* 顶部牌视图指针，如果不存在返回 nullptr
     */
    CardView* getTopCardView() const;
    
    /**
     * 获取回退按钮
     * 
     * @return cocos2d::ui::Button* 回退按钮指针
     */
    cocos2d::ui::Button* getUndoButton() const;
    
    /**
     * 设置所有交互元素的启用状态
     * 
     * 包括所有手牌和回退按钮
     * 
     * @param enabled true 启用交互，false 禁用交互
     * 
     * @note 在播放动画期间应禁用所有交互
     */
    void setAllInteractionEnabled(bool enabled);

private:
    /**
     * 创建所有手牌视图
     * 
     * 根据 GameModel 中的手牌数据创建对应的 CardView
     * 并设置手牌的位置和点击回调
     * 
     * @note 该方法在 init() 和 updateCards() 中调用
     */
    void createCardViews();
    
    /**
     * 创建顶部牌视图
     * 
     * 根据 GameModel 中的顶部牌索引创建顶部牌视图
     * 并设置顶部牌的位置
     * 
     * @note 该方法在 init() 和 updateCards() 中调用
     */
    void createTopCardView();
    
    /**
     * 创建回退按钮
     * 
     * 创建回退按钮并设置其位置和点击回调
     * 
     * @note 该方法在 init() 中调用
     */
    void createUndoButton();
    
    /**
     * 清除所有手牌视图
     * 
     * 从场景中移除所有手牌视图并清空列表
     * 
     * @note 该方法在 updateCards() 中调用
     */
    void clearCardViews();
    
    /**
     * 清除顶部牌视图
     * 
     * 从场景中移除顶部牌视图
     * 
     * @note 该方法在 updateCards() 中调用
     */
    void clearTopCardView();
    
    /**
     * 处理手牌点击事件
     * 
     * 当某张手牌被点击时，查找其索引并调用回调函数
     * 
     * @param cardModel 被点击的卡牌模型
     */
    void handleCardClick(const CardModel* cardModel);
    
    /**
     * 查找手牌在手牌列表中的索引
     * 
     * @param cardModel 要查找的卡牌模型
     * @return int 手牌索引，如果未找到返回 -1
     */
    int findCardIndex(const CardModel* cardModel) const;
    
    /**
     * 计算手牌的显示位置
     * 
     * 根据手牌索引和总数计算手牌的水平排列位置
     * 
     * @param index 手牌索引
     * @param totalCount 手牌总数
     * @return cocos2d::Vec2 手牌的显示位置（本地坐标）
     */
    cocos2d::Vec2 calculateCardPosition(int index, int totalCount) const;
    
    /**
     * 获取顶部牌的显示位置
     * 
     * 顶部牌位于手牌区域上方的中心位置
     * 
     * @return cocos2d::Vec2 顶部牌的显示位置（本地坐标）
     */
    cocos2d::Vec2 getTopCardPosition() const;
    
    /**
     * 设置所有手牌的触摸响应状态
     * 
     * @param enabled true 启用触摸响应，false 禁用触摸响应
     * 
     * @note 在播放动画期间应禁用触摸，避免用户重复点击
     */
    void setAllCardsTouchEnabled(bool enabled);
};

#endif // __STACK_VIEW_H__
