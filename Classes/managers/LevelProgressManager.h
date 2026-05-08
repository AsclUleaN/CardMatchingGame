/**
 * LevelProgressManager.h
 * 
 * 关卡进度管理器类
 * 
 * 职责：
 * - 持有LevelProgressModel数据
 * - 负责进度的文件保存和加载
 * - 提供进度查询和更新接口
 * - 作为LevelSelectionController的成员变量
 * 
 * 使用场景：
 * - 由 LevelSelectionController 创建和管理
 * - 用于保存和加载玩家的关卡进度
 * - 提供关卡解锁状态查询
 * 
 * 存档文件：
 * - 路径：FileUtils::getWritablePath() + "level_progress.json"
 * - 格式：JSON
 */

#ifndef __LEVEL_PROGRESS_MANAGER_H__
#define __LEVEL_PROGRESS_MANAGER_H__

#include "../models/LevelProgressModel.h"
#include <string>

/**
 * LevelProgressManager 类
 * 
 * 关卡进度管理器
 * 负责进度数据的持久化和查询
 */
class LevelProgressManager {
private:
    /**
     * 关卡进度数据模型
     * 存储关卡的完成状态
     */
    LevelProgressModel* _progressModel;
    
    /**
     * 存档文件路径
     * 用于保存和加载进度数据
     */
    std::string _saveFilePath;

public:
    /**
     * 构造函数
     * 
     * 创建关卡进度管理器
     * 初始化成员变量
     */
    LevelProgressManager();
    
    /**
     * 析构函数
     * 
     * 释放 LevelProgressModel 资源
     */
    ~LevelProgressManager();
    
    // 禁止拷贝和赋值
    LevelProgressManager(const LevelProgressManager&) = delete;
    LevelProgressManager& operator=(const LevelProgressManager&) = delete;
    
    // ==================== 初始化方法 ====================
    
    /**
     * 初始化进度管理器
     * 
     * 执行流程：
     * 1. 调用 loadProgress() 加载存档
     * 2. 如果加载失败，创建默认进度（关卡1解锁，其他锁定）
     * 
     * @return true 表示初始化成功，false 表示失败
     */
    bool init();
    
    // ==================== 进度查询方法 ====================
    
    /**
     * 检查关卡是否已完成
     * 
     * @param levelId 关卡编号（1-3）
     * @return true 表示关卡已完成，false 表示未完成
     */
    bool isLevelCompleted(int levelId) const;
    
    /**
     * 检查关卡是否已解锁
     * 
     * @param levelId 关卡编号（1-3）
     * @return true 表示关卡已解锁，false 表示未解锁
     */
    bool isLevelUnlocked(int levelId) const;
    
    /**
     * 获取最大已解锁关卡编号
     * 
     * @return 最大已解锁关卡编号（1-3）
     */
    int getMaxUnlockedLevel() const;
    
    // ==================== 进度更新方法 ====================
    
    /**
     * 标记关卡为已完成
     * 
     * 执行流程：
     * 1. 调用 _progressModel->setLevelCompleted(levelId, true)
     * 2. 自动调用 saveProgress() 保存进度
     * 
     * @param levelId 关卡编号（1-3）
     */
    void markLevelCompleted(int levelId);
    
    /**
     * 重置所有关卡进度
     * 
     * 执行流程：
     * 1. 调用 _progressModel->reset()
     * 2. 自动调用 saveProgress() 保存进度
     */
    void resetProgress();
    
    // ==================== 持久化方法 ====================
    
    /**
     * 保存进度到文件
     * 
     * 执行流程：
     * 1. 调用 _progressModel->toJson() 序列化数据
     * 2. 调用 FileUtils::writeStringToFile() 写入文件
     * 
     * @return true 表示保存成功，false 表示失败
     * 
     * 注意：
     * - 如果保存失败，输出错误日志但保留内存中的进度数据
     */
    bool saveProgress();
    
    /**
     * 从文件加载进度
     * 
     * 执行流程：
     * 1. 检查文件是否存在
     * 2. 如果文件不存在，返回 false
     * 3. 调用 FileUtils::getStringFromFile() 读取文件
     * 4. 调用 _progressModel->fromJson() 反序列化数据
     * 
     * @return true 表示加载成功，false 表示失败
     * 
     * 注意：
     * - 如果文件不存在或解析失败，返回 false
     * - 调用者应该在加载失败时创建默认进度
     */
    bool loadProgress();

private:
    /**
     * 获取存档文件路径
     * 
     * @return 存档文件的完整路径
     */
    std::string getSaveFilePath() const;
    
    /**
     * 检查文件是否存在
     * 
     * @param path 文件路径
     * @return true 表示文件存在，false 表示不存在
     */
    bool fileExists(const std::string& path) const;
};

#endif // __LEVEL_PROGRESS_MANAGER_H__
