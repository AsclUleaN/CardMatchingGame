/**
 * CardView.h
 * 
 * 卡牌视图类
 * 
 * 职责：
 * - 负责单张卡牌的显示和渲染
 * - 处理卡牌的移动动画
 * - 管理卡牌的触摸响应状态
 * - 通过回调接口与 Controller 层通信
 * 
 * 使用场景：
 * - 在 PlayFieldView 中显示桌面牌
 * - 在 StackView 中显示手牌和顶部牌
 * 
 * 设计原则：
 * - View 层只负责显示，不包含业务逻辑
 * - 持有 const 指针，保证只读访问 Model 和 Config
 * - 使用回调函数与 Controller 通信，避免直接依赖
 */

#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "../models/CardModel.h"
#include "../configs/models/CardResConfig.h"
#include <functional>

/**
 * CardView 类
 * 
 * 继承自 cocos2d::Node，表示单张卡牌的视图
 * 负责卡牌的显示、动画和触摸响应
 */
class CardView : public cocos2d::Node {
private:
    const CardModel* _cardModel;        // 卡牌数据模型（只读）
    const CardResConfig* _resConfig;    // 资源配置（只读）
    bool _touchEnabled;                 // 触摸响应是否启用
    std::function<void(const CardModel*)> _onClickCallback;  // 点击回调函数
    
    // 正反面状态相关属性
    bool _isFaceUp;                     // 是否正面朝上
    cocos2d::Sprite* _frontSprite;      // 正面精灵（花色点数）
    cocos2d::Sprite* _backSprite;       // 背面精灵（卡背图案）
    bool _isFlipping;                   // 是否正在翻牌

public:
    /**
     * 创建 CardView 实例
     * 
     * 使用 Cocos2d-x 的工厂模式创建卡牌视图
     * 
     * @param model 卡牌数据模型（const 指针，只读）
     * @param config 资源配置（const 指针，只读）
     * @return CardView* 创建的卡牌视图实例，如果创建失败返回 nullptr
     * 
     * @note 返回的对象由 Cocos2d-x 引擎管理内存（autorelease）
     */
    static CardView* create(const CardModel* model, const CardResConfig* config);
    
    /**
     * 初始化 CardView
     * 
     * 加载卡牌纹理并初始化视图属性
     * 
     * @param model 卡牌数据模型（const 指针，只读）
     * @param config 资源配置（const 指针，只读）
     * @return bool 初始化成功返回 true，失败返回 false
     * 
     * @note 该方法在 create() 方法内部调用，通常不需要手动调用
     */
    bool init(const CardModel* model, const CardResConfig* config);
    
    /**
     * 播放移动到目标位置的动画
     * 
     * 卡牌将在指定时间内平滑移动到目标位置
     * 动画完成后会调用回调函数
     * 
     * @param targetPos 目标位置（世界坐标）
     * @param duration 动画持续时间（秒）
     * @param callback 动画完成时的回调函数
     * 
     * @note 动画期间建议禁用触摸响应，避免状态冲突
     * 
     * 使用示例：
     * @code
     * cardView->playMoveTo(Vec2(100, 200), 0.2f, []() {
     *     CCLOG("Animation completed");
     * });
     * @endcode
     */
    void playMoveTo(const cocos2d::Vec2& targetPos, float duration, const std::function<void()>& callback);
    
    /**
     * 设置触摸响应状态
     * 
     * 启用或禁用卡牌的触摸响应
     * 
     * @param enabled true 启用触摸响应，false 禁用触摸响应
     * 
     * @note 在动画播放期间应禁用触摸，避免用户重复点击
     * @note 禁用触摸后，卡牌将不再响应点击事件
     */
    void setTouchEnabled(bool enabled);
    
    /**
     * 获取触摸响应状态
     * 
     * @return bool true 表示触摸已启用，false 表示触摸已禁用
     */
    bool isTouchEnabled() const;
    
    /**
     * 设置点击回调函数
     * 
     * 当卡牌被点击时，会调用此回调函数
     * 回调函数接收被点击的卡牌模型作为参数
     * 
     * @param callback 点击回调函数，参数为 const CardModel* 指针
     * 
     * 使用示例：
     * @code
     * cardView->setOnClickCallback([](const CardModel* model) {
     *     CCLOG("Card clicked: %s", model->getId().c_str());
     * });
     * @endcode
     */
    void setOnClickCallback(const std::function<void(const CardModel*)>& callback);
    
    /**
     * 获取卡牌数据模型
     * 
     * @return const CardModel* 卡牌数据模型（只读）
     */
    const CardModel* getCardModel() const;
    
    /**
     * 获取资源配置
     * 
     * @return const CardResConfig* 资源配置（只读）
     */
    const CardResConfig* getResConfig() const;
    
    /**
     * 设置卡牌正反面状态
     * 
     * @param faceUp true 为正面朝上，false 为背面朝上
     * @param animated 是否播放动画
     */
    void setFaceUp(bool faceUp, bool animated = false);
    
    /**
     * 获取卡牌正反面状态
     * 
     * @return true 为正面朝上，false 为背面朝上
     */
    bool isFaceUp() const;
    
    /**
     * 播放翻牌动画（背面→正面）
     * 
     * @param duration 动画时长（秒）
     * @param callback 动画完成回调
     */
    void playFlipAnimation(float duration, const std::function<void()>& callback);
    
    /**
     * 获取是否正在翻牌
     * 
     * @return true 正在翻牌，false 未翻牌
     */
    bool isFlipping() const;

private:
    /**
     * 初始化触摸事件监听器
     * 
     * 设置触摸事件的回调函数，处理点击事件
     * 
     * @note 该方法在 init() 中调用，自动设置触摸监听
     */
    void initTouchListener();
    
    /**
     * 处理触摸开始事件
     * 
     * @param touch 触摸对象
     * @param event 事件对象
     * @return bool true 表示消费该触摸事件，false 表示不消费
     */
    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);
    
    /**
     * 处理触摸结束事件
     * 
     * 如果触摸结束位置仍在卡牌范围内，则触发点击回调
     * 
     * @param touch 触摸对象
     * @param event 事件对象
     */
    void onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event);
    
    /**
     * 创建正面精灵
     * 
     * 创建显示卡牌花色和点数的正面精灵
     * 
     * @note 该方法在 init() 中调用
     */
    void createFrontSprite();
    
    /**
     * 创建背面精灵
     * 
     * 创建显示卡牌背面纹理的背面精灵
     * 从 CardResConfig 加载背面纹理资源
     * 
     * @note 该方法在 init() 中调用
     */
    void createBackSprite();
};

#endif // __CARD_VIEW_H__
