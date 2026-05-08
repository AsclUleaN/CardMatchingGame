#include "GeometryUtils.h"
#include <cmath>

bool GeometryUtils::pointInRect(const cocos2d::Vec2& point, const cocos2d::Rect& rect)
{
    return point.x >= rect.origin.x &&
           point.x <= rect.origin.x + rect.size.width &&
           point.y >= rect.origin.y &&
           point.y <= rect.origin.y + rect.size.height;
}

float GeometryUtils::distance(const cocos2d::Vec2& p1, const cocos2d::Vec2& p2)
{
    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;
    return std::sqrt(dx * dx + dy * dy);
}
