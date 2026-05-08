#ifndef __ANIMATION_UTILS_H__
#define __ANIMATION_UTILS_H__

#include "cocos2d.h"
#include <functional>

/**
 * @class AnimationUtils
 * @brief 提供动画相关的辅助功能
 * 
 * AnimationUtils 是一个工具类，提供创建 Cocos2d-x 动画的静态方法。
 * 该类完全独立，不涉及任何业务逻辑，可在任何需要动画的场景中复用。
 */
class AnimationUtils {
public:
    /**
     * @brief 创建移动到指定位置的动画
     * 
     * @param duration 动画持续时间（秒）
     * @param position 目标位置
     * @return cocos2d::MoveTo* 移动动画对象
     * 
     * @note 返回的动画对象由 Cocos2d-x 引擎管理内存，调用者无需手动释放
     */
    static cocos2d::MoveTo* createMoveTo(float duration, const cocos2d::Vec2& position);
    
    /**
     * @brief 创建回调函数动画
     * 
     * @param callback 动画完成时执行的回调函数
     * @return cocos2d::CallFunc* 回调动画对象
     * 
     * @note 返回的动画对象由 Cocos2d-x 引擎管理内存，调用者无需手动释放
     */
    static cocos2d::CallFunc* createCallback(const std::function<void()>& callback);
    
    /**
     * @brief 创建移动序列动画（移动 + 回调）
     * 
     * 该方法创建一个包含移动动画和完成回调的序列动画。
     * 动画执行顺序：先移动到目标位置，然后执行回调函数。
     * 
     * @param duration 移动动画持续时间（秒）
     * @param position 目标位置
     * @param callback 动画完成时执行的回调函数
     * @return cocos2d::Sequence* 序列动画对象
     * 
     * @note 返回的动画对象由 Cocos2d-x 引擎管理内存，调用者无需手动释放
     */
    static cocos2d::Sequence* createMoveSequence(
        float duration, 
        const cocos2d::Vec2& position, 
        const std::function<void()>& callback
    );
    
    /**
     * @brief 创建移动序列动画（仅移动，无回调）
     * 
     * 该方法创建一个只包含移动动画的序列。
     * 
     * @param duration 移动动画持续时间（秒）
     * @param position 目标位置
     * @return cocos2d::Sequence* 序列动画对象
     * 
     * @note 返回的动画对象由 Cocos2d-x 引擎管理内存，调用者无需手动释放
     */
    static cocos2d::Sequence* createMoveSequence(
        float duration, 
        const cocos2d::Vec2& position
    );

private:
    // 禁止实例化
    AnimationUtils() = delete;
    ~AnimationUtils() = delete;
    AnimationUtils(const AnimationUtils&) = delete;
    AnimationUtils& operator=(const AnimationUtils&) = delete;
};

#endif // __ANIMATION_UTILS_H__
