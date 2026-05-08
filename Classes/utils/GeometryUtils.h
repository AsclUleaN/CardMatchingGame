#ifndef __GEOMETRY_UTILS_H__
#define __GEOMETRY_UTILS_H__

#include "cocos2d.h"

/**
 * @class GeometryUtils
 * @brief 提供几何计算辅助功能
 * 
 * 该工具类提供常用的几何计算方法，包括点与矩形的碰撞检测、
 * 两点之间的距离计算等。所有方法都是静态方法，不涉及业务逻辑。
 */
class GeometryUtils
{
public:
    /**
     * @brief 判断点是否在矩形内
     * 
     * @param point 待检测的点坐标
     * @param rect 矩形区域
     * @return true 点在矩形内（包含边界）
     * @return false 点在矩形外
     */
    static bool pointInRect(const cocos2d::Vec2& point, const cocos2d::Rect& rect);
    
    /**
     * @brief 计算两点之间的欧几里得距离
     * 
     * @param p1 第一个点的坐标
     * @param p2 第二个点的坐标
     * @return float 两点之间的距离
     */
    static float distance(const cocos2d::Vec2& p1, const cocos2d::Vec2& p2);

private:
    // 禁止实例化
    GeometryUtils() = delete;
    ~GeometryUtils() = delete;
    GeometryUtils(const GeometryUtils&) = delete;
    GeometryUtils& operator=(const GeometryUtils&) = delete;
};

#endif // __GEOMETRY_UTILS_H__
