/**
 * LevelProgressModel.h
 * 
 * 关卡进度数据模型类
 * 
 * 职责：
 * - 存储3个关卡的完成状态
 * - 支持JSON序列化和反序列化
 * - 提供关卡状态查询接口
 * - 实现关卡解锁逻辑
 * 
 * 使用场景：
 * - 由 LevelProgressManager 持有和管理
 * - 用于保存和加载玩家的关卡进度
 * 
 * 关卡解锁规则：
 * - 关卡1始终解锁
 * - 关卡N+1在关卡N完成后解锁
 * 
 * JSON格式：
 * {
 *   "completedLevels": [true, false, false]
 * }
 */

#ifndef __LEVEL_PROGRESS_MODEL_H__
#define __LEVEL_PROGRESS_MODEL_H__

#include <vector>
#include <string>

/**
 * LevelProgressModel 类
 * 
 * 关卡进度数据容器
 * 存储关卡的完成状态和提供查询接口
 */
class LevelProgressModel {
private:
    /**
     * 关卡完成状态数组
     * 索引0对应关卡1，索引1对应关卡2，索引2对应关卡3
     */
    std::vector<bool> _completedLevels;

public:
    /**
     * 默认构造函数
     * 
     * 初始化3个关卡，所有关卡标记为未完成
     */
    LevelProgressModel();
    
    /**
     * 析构函数
     */
    ~LevelProgressModel();
    
    // ==================== 查询方法 ====================
    
    /**
     * 检查关卡是否已完成
     * 
     * @param levelId 关卡编号（1-3）
     * @return true 表示关卡已完成，false 表示未完成
     * 
     * 注意：
     * - 如果 levelId 超出范围（< 1 或 > 3），返回 false
     */
    bool isLevelCompleted(int levelId) const;
    
    /**
     * 检查关卡是否已解锁
     * 
     * 解锁规则：
     * - 关卡1始终解锁
     * - 关卡N+1在关卡N完成后解锁
     * 
     * @param levelId 关卡编号（1-3）
     * @return true 表示关卡已解锁，false 表示未解锁
     * 
     * 注意：
     * - 如果 levelId 超出范围（< 1 或 > 3），返回 false
     */
    bool isLevelUnlocked(int levelId) const;
    
    /**
     * 获取最大已解锁关卡编号
     * 
     * @return 最大已解锁关卡编号（1-3）
     * 
     * 示例：
     * - 如果关卡1未完成，返回1
     * - 如果关卡1已完成，关卡2未完成，返回2
     * - 如果关卡1和2都已完成，返回3
     */
    int getMaxUnlockedLevel() const;
    
    // ==================== 修改方法 ====================
    
    /**
     * 设置关卡完成状态
     * 
     * @param levelId 关卡编号（1-3）
     * @param completed true 表示已完成，false 表示未完成
     * 
     * 注意：
     * - 如果 levelId 超出范围（< 1 或 > 3），不执行任何操作
     */
    void setLevelCompleted(int levelId, bool completed);
    
    /**
     * 重置所有关卡进度
     * 
     * 将所有关卡标记为未完成
     */
    void reset();
    
    // ==================== 序列化方法 ====================
    
    /**
     * 将进度数据序列化为JSON字符串
     * 
     * JSON格式：
     * {
     *   "completedLevels": [true, false, false]
     * }
     * 
     * @return JSON字符串
     */
    std::string toJson() const;
    
    /**
     * 从JSON字符串反序列化进度数据
     * 
     * @param json JSON字符串
     * @return true 表示解析成功，false 表示解析失败
     * 
     * 注意：
     * - 如果JSON格式错误，返回false并保持当前状态不变
     * - 如果completedLevels数组长度不是3，返回false
     */
    bool fromJson(const std::string& json);
};

#endif // __LEVEL_PROGRESS_MODEL_H__
