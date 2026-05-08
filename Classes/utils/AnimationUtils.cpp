#include "AnimationUtils.h"

cocos2d::MoveTo* AnimationUtils::createMoveTo(float duration, const cocos2d::Vec2& position) {
    return cocos2d::MoveTo::create(duration, position);
}

cocos2d::CallFunc* AnimationUtils::createCallback(const std::function<void()>& callback) {
    return cocos2d::CallFunc::create(callback);
}

cocos2d::Sequence* AnimationUtils::createMoveSequence(
    float duration, 
    const cocos2d::Vec2& position, 
    const std::function<void()>& callback
) {
    auto moveTo = createMoveTo(duration, position);
    auto callFunc = createCallback(callback);
    return cocos2d::Sequence::create(moveTo, callFunc, nullptr);
}

cocos2d::Sequence* AnimationUtils::createMoveSequence(
    float duration, 
    const cocos2d::Vec2& position
) {
    auto moveTo = createMoveTo(duration, position);
    return cocos2d::Sequence::create(moveTo, nullptr);
}
