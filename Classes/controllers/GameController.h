/**
 * GameController.h
 * 
 * 游戏主控制器类
 * 
 * 职责：
 * - 管理游戏的整体生命周期（初始化、开始、重置）
 * - 协调所有子控制器（PlayFieldController、StackController）
 * - 管理游戏核心组件（GameModel、UndoManager）
 * - 协调 Model 和 View 之间的交互
 * - 处理游戏级别的业务逻辑（回退操作）
 * 
 * 使用场景：
 * - 作为游戏的入口点，由 AppDelegate 创建和启动
 * - 管理整个游戏的状态和流程
 * 
 * 游戏初始化流程：
 * 1. 调用 startGame(levelId) 开始游戏
 * 2. 使用 LevelConfigLoader 加载关卡配置
 * 3. 使用 GameModelFromLevelGenerator 生成 GameModel
 * 4. 创建 UndoManager 并关联 GameModel
 * 5. 调用 initControllers() 初始化子控制器
 * 6. 创建 GameView 并添加到场景
 * 7. 调用 initViews(gameView) 初始化视图
 * 8. 子控制器注册回调到视图
 * 9. 游戏准备就绪，等待用户输入
 * 
 * 控制流程：
 * - 用户点击卡牌 → View 触发回调 → Controller 处理业务逻辑 → 更新 Model → 更新 View
 * - 用户点击回退 → StackController 通知 GameController → executeUndo() → UndoManager 执行回退 → 更新 View
 * 
 * 设计原则：
 * - 作为顶层控制器，协调所有子系统
 * - 不直接处理用户输入，委托给子控制器
 * - 管理所有核心组件的生命周期
 * - 类代码不超过 500 行
 */

#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "../models/GameModel.h"
#include "../views/GameView.h"
#include "../configs/loaders/LevelConfigLoader.h"
#include "../configs/models/LevelConfig.h"
#include "../configs/models/CardResConfig.h"
#include "../services/GameModelFromLevelGenerator.h"
#include "../managers/UndoManager.h"
#include "PlayFieldController.h"
#include "StackController.h"
#include "cocos2d.h"

// 前向声明
class LevelSelectionController;
class AudioManager;

/**
 * GameController 类
 * 
 * 游戏主控制器，负责协调整个游戏的运行
 * 管理游戏模型、视图和所有子控制器
 */
class GameController {
private:
    /**
     * 游戏模型指针
     * 存储游戏的运行时状态（桌面牌、手牌堆、顶部牌索引）
     * GameController 拥有 GameModel 的所有权
     */
    GameModel* _gameModel;
    
    /**
     * 桌面牌控制器指针
     * 处理桌面牌区域的业务逻辑
     * GameController 拥有 PlayFieldController 的所有权
     */
    PlayFieldController* _playfieldController;
    
    /**
     * 手牌堆控制器指针
     * 处理手牌堆区域的业务逻辑
     * GameController 拥有 StackController 的所有权
     */
    StackController* _stackController;
    
    /**
     * 回退管理器指针
     * 管理操作历史和回退功能
     * GameController 拥有 UndoManager 的所有权
     * 注意：作为成员变量，禁止使用单例模式
     */
    UndoManager* _undoManager;
    
    /**
     * 游戏视图指针
     * 游戏的主视图场景
     * 注意：不拥有 GameView 的所有权（由 Cocos2d-x 引擎管理）
     */
    GameView* _gameView;
    
    /**
     * 卡牌资源配置指针
     * 存储卡牌的资源路径和尺寸信息
     * GameController 拥有 CardResConfig 的所有权
     */
    CardResConfig* _cardResConfig;
    
    /**
     * 当前关卡编号
     * 用于重新开始游戏时重新加载配置
     */
    int _currentLevelId;
    
    /**
     * 关卡选择控制器指针
     * 用于通知关卡完成和返回关卡选择场景
     * 注意：不拥有 LevelSelectionController 的所有权
     */
    LevelSelectionController* _levelSelectionController;
    
    /**
     * 音频管理器指针
     * 用于播放背景音乐
     * 注意：不拥有 AudioManager 的所有权
     */
    AudioManager* _audioManager;

public:
    /**
     * 构造函数
     * 
     * 创建游戏主控制器
     * 初始化所有成员变量为 nullptr
     */
    GameController();
    
    /**
     * 析构函数
     * 
     * 清理所有资源：
     * - 释放 GameModel
     * - 释放 PlayFieldController
     * - 释放 StackController
     * - 释放 UndoManager
     * - 释放 CardResConfig
     * 
     * 注意：
     * - GameView 由 Cocos2d-x 引擎管理，不需要手动释放
     */
    ~GameController();
    
    // 禁止拷贝和赋值
    GameController(const GameController&) = delete;
    GameController& operator=(const GameController&) = delete;
    
    // ==================== 游戏生命周期方法 ====================
    
    /**
     * 开始游戏
     * 
     * 执行完整的游戏初始化流程：
     * 1. 保存关卡编号
     * 2. 调用 LevelConfigLoader::loadLevelConfig(levelId) 加载关卡配置
     * 3. 验证配置是否加载成功
     * 4. 调用 GameModelFromLevelGenerator::generateGameModel(config) 生成 GameModel
     * 5. 创建 CardResConfig 实例
     * 6. 调用 initControllers() 初始化子控制器
     * 7. 创建 GameView 并运行场景
     * 8. 调用 initViews(gameView) 初始化视图
     * 9. 释放 LevelConfig（不再需要）
     * 
     * 错误处理：
     * - 如果配置加载失败，输出错误日志并返回
     * - 如果 GameModel 生成失败，输出错误日志并返回
     * 
     * @param levelId 关卡编号（例如：1 对应 level_1.json）
     * 
     * 使用示例：
     * @code
     * auto gameController = new GameController();
     * gameController->startGame(1);  // 开始第一关
     * @endcode
     */
    void startGame(int levelId);
    
    /**
     * 重新开始游戏
     * 
     * 重置当前关卡，重新加载配置并初始化游戏状态
     * 
     * 业务流程：
     * 1. 清理当前游戏状态
     * 2. 调用 startGame(_currentLevelId) 重新开始当前关卡
     * 
     * 使用场景：
     * - 用户点击"重新开始"按钮
     * - 游戏失败后重新尝试
     */
    void restartGame();
    
    /**
     * 执行回退操作
     * 
     * 处理游戏级别的回退逻辑
     * 
     * 业务流程：
     * 1. 检查是否可以回退（UndoManager::canUndo()）
     * 2. 如果可以回退，委托给 StackController::handleUndoClick()
     * 3. StackController 会处理回退动画和状态更新
     * 
     * 注意：
     * - 该方法作为游戏级别的回退入口
     * - 实际的回退逻辑由 StackController 和 UndoManager 协作完成
     * 
     * 使用场景：
     * - 用户点击回退按钮（通过 StackController 触发）
     * - 外部系统需要触发回退操作
     */
    void executeUndo();
    
    // ==================== 初始化方法 ====================
    
    /**
     * 初始化子控制器
     * 
     * 创建并初始化所有子控制器：
     * 1. 创建 UndoManager 并关联 GameModel
     * 2. 创建 PlayFieldController 并关联 GameModel 和 UndoManager
     * 3. 创建 StackController 并关联 GameModel 和 UndoManager
     * 
     * 注意：
     * - 该方法在 startGame() 中调用
     * - 必须在 GameModel 创建之后调用
     * - 必须在 initViews() 之前调用
     */
    void initControllers();
    
    /**
     * 初始化视图
     * 
     * 创建并初始化所有视图组件：
     * 1. 保存 GameView 引用
     * 2. 创建 PlayFieldView 并添加到 GameView
     * 3. 创建 StackView 并添加到 GameView
     * 4. 调用 PlayFieldController::initView(playfieldView) 注册回调
     * 5. 调用 StackController::initView(stackView) 注册回调
     * 
     * 注意：
     * - 该方法在 startGame() 中调用
     * - 必须在 initControllers() 之后调用
     * - 必须在 GameView 创建之后调用
     * 
     * @param gameView 游戏主视图指针（不能为 nullptr）
     */
    void initViews(GameView* gameView);
    
    // ==================== 查询方法 ====================
    
    /**
     * 获取游戏模型
     * 
     * @return GameModel* 游戏模型指针
     */
    GameModel* getGameModel() const;
    
    /**
     * 获取桌面牌控制器
     * 
     * @return PlayFieldController* 桌面牌控制器指针
     */
    PlayFieldController* getPlayFieldController() const;
    
    /**
     * 获取手牌堆控制器
     * 
     * @return StackController* 手牌堆控制器指针
     */
    StackController* getStackController() const;
    
    /**
     * 获取回退管理器
     * 
     * @return UndoManager* 回退管理器指针
     */
    UndoManager* getUndoManager() const;
    
    /**
     * 获取游戏视图
     * 
     * @return GameView* 游戏视图指针
     */
    GameView* getGameView() const;
    
    /**
     * 获取当前关卡编号
     * 
     * @return int 当前关卡编号
     */
    int getCurrentLevelId() const;
    
    // ==================== 关卡选择系统集成方法 ====================
    
    /**
     * 设置关卡选择控制器
     * 
     * @param controller 关卡选择控制器指针
     */
    void setLevelSelectionController(LevelSelectionController* controller);
    
    /**
     * 返回关卡选择场景
     * 
     * 调用 _levelSelectionController->showLevelSelectionScene()
     */
    void returnToLevelSelection();
    
    /**
     * 通知关卡完成
     * 
     * 当玩家完成关卡时调用此方法
     * 调用 _levelSelectionController->notifyLevelCompleted(levelId)
     * 
     * @param levelId 完成的关卡编号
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
     * 清理游戏资源
     * 
     * 释放所有动态分配的资源
     * 在析构函数和重新开始游戏时调用
     */
    void cleanup();
};

#endif // __GAME_CONTROLLER_H__
