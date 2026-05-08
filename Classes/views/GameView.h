/**
 * GameView.h
 * 
 * 游戏主视图类
 * 
 * 职责：
 * - 管理游戏的整体视图（1080x2080 像素）
 * - 协调和管理所有子视图（PlayFieldView、StackView 和 DeckView）
 * - 作为游戏场景的根节点
 * - 提供子视图的访问接口
 * 
 * 使用场景：
 * - 作为游戏的主场景，由 GameController 创建和管理
 * - 包含桌面牌区域、手牌区域和牌堆区域三个子视图
 * 
 * 整体布局（1080x2080）：
 * ┌─────────────────────────────────────┐
 * │         Game View (1080x2080)       │
 * │                                     │
 * │  ┌───────────────────────────────┐ │
 * │  │   Play Field (1080x1500)      │ │  <- 桌面牌区域（上方）
 * │  │                               │ │
 * │  │   [桌面牌区域]                 │ │
 * │  │   显示可匹配的桌面牌           │ │
 * │  │                               │ │
 * │  └───────────────────────────────┘ │
 * │                                     │
 * │  ┌───────────────────────────────┐ │
 * │  │   Stack Area (1080x580)       │ │  <- 手牌区域（下方）
 * │  │                               │ │
 * │  │   [手牌区域]                   │ │
 * │  │   显示玩家手牌和顶部牌         │ │
 * │  │                               │ │
 * │  │   [回退按钮]  [牌堆]           │ │
 * │  └───────────────────────────────┘ │
 * └─────────────────────────────────────┘
 * 
 * 设计原则：
 * - 继承自 cocos2d::Scene，作为游戏的根场景
 * - 负责子视图的创建、布局和生命周期管理
 * - 不包含业务逻辑，只负责视图的组织和管理
 * - 提供简洁的接口供 Controller 访问子视图
 */

#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include "PlayFieldView.h"
#include "StackView.h"
#include "DeckView.h"
#include <functional>

// 前向声明
class AudioManager;

/**
 * GameView 类
 * 
 * 继承自 cocos2d::Scene，表示游戏的主视图
 * 负责管理桌面牌区域、手牌区域和牌堆区域三个子视图
 */
class GameView : public cocos2d::Scene {
private:
    cocos2d::Sprite* _backgroundSprite;     // 背景精灵
    PlayFieldView* _playfieldView;      // 桌面牌区域视图
    StackView* _stackView;              // 手牌区域视图
    DeckView* _deckView;                // 牌堆视图
    AudioManager* _audioManager;        // 音频管理器（不拥有所有权）
    cocos2d::ui::Button* _exitButton;   // 退出按钮
    std::function<void()> _onExitClickCallback;  // 退出点击回调

public:
    /**
     * 创建 GameView 实例
     * 
     * 使用 Cocos2d-x 的工厂模式创建游戏主视图
     * 
     * @return GameView* 创建的视图实例，如果创建失败返回 nullptr
     * 
     * @note 返回的对象由 Cocos2d-x 引擎管理内存（autorelease）
     * 
     * 使用示例：
     * @code
     * auto gameView = GameView::create();
     * if (gameView) {
     *     Director::getInstance()->runWithScene(gameView);
     * }
     * @endcode
     */
    static GameView* create();
    
    /**
     * 初始化 GameView
     * 
     * 创建并布局所有子视图（PlayFieldView、StackView 和 DeckView）
     * 设置视图的尺寸和位置
     * 
     * @return bool 初始化成功返回 true，失败返回 false
     * 
     * @note 该方法在 create() 方法内部调用，通常不需要手动调用
     * @note 子视图的初始化需要在 Controller 中完成（传入 GameModel 和 CardResConfig）
     */
    bool init();
    
    /**
     * 获取桌面牌区域视图
     * 
     * 供 Controller 访问桌面牌区域视图，用于设置回调和更新显示
     * 
     * @return PlayFieldView* 桌面牌区域视图指针，如果不存在返回 nullptr
     * 
     * 使用示例：
     * @code
     * auto playfieldView = gameView->getPlayFieldView();
     * if (playfieldView) {
     *     playfieldView->setOnCardClickCallback([this](int index) {
     *         // 处理桌面牌点击
     *     });
     * }
     * @endcode
     */
    PlayFieldView* getPlayFieldView();
    
    /**
     * 获取手牌区域视图
     * 
     * 供 Controller 访问手牌区域视图，用于设置回调和更新显示
     * 
     * @return StackView* 手牌区域视图指针，如果不存在返回 nullptr
     * 
     * 使用示例：
     * @code
     * auto stackView = gameView->getStackView();
     * if (stackView) {
     *     stackView->setOnCardClickCallback([this](int index) {
     *         // 处理手牌点击
     *     });
     *     stackView->setOnUndoClickCallback([this]() {
     *         // 处理回退按钮点击
     *     });
     * }
     * @endcode
     */
    StackView* getStackView();
    
    /**
     * 获取牌堆视图
     * 
     * 供 Controller 访问牌堆视图，用于设置回调和更新显示
     * 
     * @return DeckView* 牌堆视图指针，如果不存在返回 nullptr
     */
    DeckView* getDeckView();
    
    /**
     * 设置桌面牌区域视图
     * 
     * 由 Controller 在初始化时调用，设置桌面牌区域视图
     * 
     * @param playfieldView 桌面牌区域视图指针
     * 
     * @note 该方法会将视图添加到场景中并设置正确的位置
     * 
     * 使用示例：
     * @code
     * auto playfieldView = PlayFieldView::create(gameModel, cardResConfig);
     * gameView->setPlayFieldView(playfieldView);
     * @endcode
     */
    void setPlayFieldView(PlayFieldView* playfieldView);
    
    /**
     * 设置手牌区域视图
     * 
     * 由 Controller 在初始化时调用，设置手牌区域视图
     * 
     * @param stackView 手牌区域视图指针
     * 
     * @note 该方法会将视图添加到场景中并设置正确的位置
     * 
     * 使用示例：
     * @code
     * auto stackView = StackView::create(gameModel, cardResConfig);
     * gameView->setStackView(stackView);
     * @endcode
     */
    void setStackView(StackView* stackView);
    
    /**
     * 设置牌堆视图
     * 
     * 由 Controller 在初始化时调用，设置牌堆视图
     * 
     * @param deckView 牌堆视图指针
     * 
     * @note 该方法会将视图添加到场景中并设置正确的位置
     */
    void setDeckView(DeckView* deckView);
    
    // ==================== AudioManager 设置方法 ====================
    
    /**
     * 设置音频管理器
     * 
     * @param audioManager 音频管理器指针
     */
    void setAudioManager(AudioManager* audioManager);
    
    // ==================== 退出按钮方法 ====================
    
    /**
     * 设置退出按钮点击回调
     * 
     * @param callback 回调函数，无参数无返回值
     */
    void setOnExitClickCallback(const std::function<void()>& callback);

private:
    /**
     * 布局子视图
     * 
     * 设置 PlayFieldView、StackView 和 DeckView 的位置
     * PlayFieldView 位于上方（1080x1500）
     * StackView 位于下方（1080x580）
     * DeckView 位于手牌区域的固定位置
     * 
     * @note 该方法在子视图被设置后自动调用
     */
    void layoutSubviews();
    
    /**
     * 创建退出按钮
     * 
     * 创建退出按钮 UI 并设置样式、位置
     */
    void createExitButton();
    
    /**
     * 退出按钮点击事件处理
     * 
     * 触发退出回调函数
     */
    void onExitButtonClicked();
};

#endif // __GAME_VIEW_H__
