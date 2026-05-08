/**
 * LevelSelectionController.h
 * 
 * 关卡选择控制器类
 * 
 * 职责：
 * - 持有LevelProgressManager作为成员变量
 * - 协调LevelSelectionScene和LevelProgressManager
 * - 处理关卡选择逻辑
 * - 调用GameController::startGame启动游戏
 * 
 * 使用场景：
 * - 由 AppDelegate 创建和管理
 * - 管理关卡选择的业务逻辑
 */

#ifndef __LEVEL_SELECTION_CONTROLLER_H__
#define __LEVEL_SELECTION_CONTROLLER_H__

#include "../managers/LevelProgressManager.h"
#include "../views/LevelSelectionScene.h"
#include "../configs/loaders/LevelConfigLoader.h"
#include <map>

// 前向声明
class GameController;
class AudioManager;

/**
 * LevelSelectionController 类
 * 
 * 关卡选择控制器
 * 负责协调关卡选择场景和进度管理器
 */
class LevelSelectionController {
private:
    /**
     * 关卡进度管理器（成员变量）
     * 负责进度的保存和加载
     */
    LevelProgressManager* _progressManager;
    
    /**
     * 关卡选择场景
     * 显示关卡按钮和状态
     */
    LevelSelectionScene* _scene;
    
    /**
     * 游戏控制器引用
     * 用于启动游戏
     */
    GameController* _gameController;
    
    /**
     * 音频管理器引用
     * 用于播放背景音乐
     * 注意：不拥有 AudioManager 的所有权
     */
    AudioManager* _audioManager;
    
    /**
     * 关卡配置缓存
     * 避免重复加载配置文件
     */
    std::map<int, LevelConfig*> _levelConfigCache;

public:
    /**
     * 构造函数
     * 
     * 创建关卡选择控制器
     * 初始化成员变量
     */
    LevelSelectionController();
    
    /**
     * 析构函数
     * 
     * 释放资源
     */
    ~LevelSelectionController();
    
    // 禁止拷贝和赋值
    LevelSelectionController(const LevelSelectionController&) = delete;
    LevelSelectionController& operator=(const LevelSelectionController&) = delete;
    
    // ==================== 初始化方法 ====================
    
    /**
     * 初始化控制器
     * 
     * 执行流程：
     * 1. 保存 GameController 引用
     * 2. 创建 LevelProgressManager
     * 3. 调用 _progressManager->init()
     * 4. 创建 LevelSelectionScene
     * 5. 设置回调函数
     * 
     * @param gameController 游戏控制器指针
     * @return true 表示初始化成功，false 表示失败
     */
    bool init(GameController* gameController);
    
    // ==================== 场景管理方法 ====================
    
    /**
     * 显示关卡选择场景
     * 
     * 复用场景实例，调用 refreshScene() 刷新显示
     */
    void showLevelSelectionScene();
    
    /**
     * 刷新场景显示
     * 
     * 遍历3个关卡，查询进度和配置，调用 _scene->updateLevelButton()
     */
    void refreshScene();
    
    // ==================== 事件处理方法 ====================
    
    /**
     * 处理关卡点击事件
     * 
     * 执行流程：
     * 1. 检查关卡是否解锁
     * 2. 如果未解锁，显示提示消息
     * 3. 如果已解锁，调用 _gameController->startGame(levelId) 并切换场景
     * 
     * @param levelId 关卡编号（1-3）
     */
    void handleLevelClick(int levelId);
    
    /**
     * 处理返回按钮点击事件
     * 
     * 切换到主菜单场景（如果存在）
     */
    void handleBackClick();
    
    // ==================== 进度更新方法 ====================
    
    /**
     * 通知关卡完成
     * 
     * 由 GameController 调用
     * 
     * 执行流程：
     * 1. 调用 _progressManager->markLevelCompleted(levelId)
     * 2. 调用 _progressManager->saveProgress()
     * 
     * @param levelId 关卡编号（1-3）
     */
    void notifyLevelCompleted(int levelId);
    
    // ==================== AudioManager 设置方法 ====================
    
    /**
     * 设置音频管理器
     * 
     * @param audioManager 音频管理器指针
     */
    void setAudioManager(AudioManager* audioManager);

private:
    /**
     * 加载关卡难度
     * 
     * 使用配置缓存，避免重复加载
     * 
     * @param levelId 关卡编号（1-3）
     * @param outDifficulty 输出参数，存储关卡难度
     * @return true 表示加载成功，false 表示失败
     */
    bool loadLevelDifficulty(int levelId, std::string& outDifficulty);
    
    /**
     * 显示锁定关卡提示消息
     */
    void showLockedLevelMessage();
    
    /**
     * 清理配置缓存
     * 
     * 释放所有缓存的 LevelConfig 对象
     */
    void clearConfigCache();
};

#endif // __LEVEL_SELECTION_CONTROLLER_H__
