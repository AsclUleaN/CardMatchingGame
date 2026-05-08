/**
 * GameController.cpp
 * 
 * 游戏主控制器实现
 */

#include "GameController.h"
#include "LevelSelectionController.h"
#include "cocos2d.h"

USING_NS_CC;

// ==================== 构造函数和析构函数 ====================

GameController::GameController()
    : _gameModel(nullptr)
    , _playfieldController(nullptr)
    , _stackController(nullptr)
    , _undoManager(nullptr)
    , _gameView(nullptr)
    , _cardResConfig(nullptr)
    , _currentLevelId(0)
    , _levelSelectionController(nullptr)
    , _audioManager(nullptr)
{
    CCLOG("GameController::GameController() - 游戏主控制器已创建");
}

GameController::~GameController()
{
    CCLOG("GameController::~GameController() - 开始清理游戏资源");
    cleanup();
    CCLOG("GameController::~GameController() - 游戏资源清理完成");
}

// ==================== 游戏生命周期方法 ====================

void GameController::startGame(int levelId)
{
    CCLOG("GameController::startGame() - 开始游戏，关卡编号: %d", levelId);
    
    // 1. 保存关卡编号
    _currentLevelId = levelId;
    
    // 2. 加载关卡配置
    CCLOG("GameController::startGame() - 加载关卡配置...");
    LevelConfig* levelConfig = LevelConfigLoader::loadLevelConfig(levelId);
    if (!levelConfig) {
        CCLOG("GameController::startGame() - 错误：关卡配置加载失败，关卡编号: %d", levelId);
        CCLOG("GameController::startGame() - 可能原因：配置文件不存在或格式错误");
        CCLOG("GameController::startGame() - 预期文件路径: Resources/configs/level_%d.json", levelId);
        
        // 显示错误提示给用户
        auto scene = Director::getInstance()->getRunningScene();
        if (scene) {
            auto label = Label::createWithSystemFont(
                "Failed to load level " + std::to_string(levelId) + " configuration!",
                "Arial", 40);
            label->setTextColor(Color4B(255, 0, 0, 255));
            Size visibleSize = Director::getInstance()->getVisibleSize();
            Vec2 origin = Director::getInstance()->getVisibleOrigin();
            label->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                   origin.y + visibleSize.height / 2));
            scene->addChild(label, 100);
            
            // 2秒后自动移除
            auto delay = DelayTime::create(2.0f);
            auto remove = RemoveSelf::create();
            auto sequence = Sequence::create(delay, remove, nullptr);
            label->runAction(sequence);
        }
        return;
    }
    CCLOG("GameController::startGame() - 关卡配置加载成功");
    
    // 3. 生成游戏模型
    CCLOG("GameController::startGame() - 生成游戏模型...");
    _gameModel = GameModelFromLevelGenerator::generateGameModel(*levelConfig);
    if (!_gameModel) {
        CCLOG("GameController::startGame() - 错误：游戏模型生成失败");
        delete levelConfig;
        return;
    }
    CCLOG("GameController::startGame() - 游戏模型生成成功");
    CCLOG("  - 桌面牌数量: %zu", _gameModel->getPlayfieldCards().size());
    CCLOG("  - 手牌数量: %zu", _gameModel->getStackCards().size());
    CCLOG("  - 顶部牌索引: %d", _gameModel->getTopCardIndex());
    
    // 4. 创建卡牌资源配置
    CCLOG("GameController::startGame() - 创建卡牌资源配置...");
    _cardResConfig = new CardResConfig();
    CCLOG("GameController::startGame() - 卡牌资源配置创建成功");
    
    // 5. 初始化子控制器
    CCLOG("GameController::startGame() - 初始化子控制器...");
    initControllers();
    CCLOG("GameController::startGame() - 子控制器初始化完成");
    
    // 6. 创建游戏视图并运行场景
    CCLOG("GameController::startGame() - 创建游戏视图...");
    _gameView = GameView::create();
    if (!_gameView) {
        CCLOG("GameController::startGame() - 错误：游戏视图创建失败");
        delete levelConfig;
        return;
    }
    CCLOG("GameController::startGame() - 游戏视图创建成功");
    
    // 7. 切换到游戏场景
    CCLOG("GameController::startGame() - 切换到游戏场景...");
    Director::getInstance()->replaceScene(_gameView);
    CCLOG("GameController::startGame() - 游戏场景切换成功");
    
    // 8. 初始化视图
    CCLOG("GameController::startGame() - 初始化视图...");
    initViews(_gameView);
    CCLOG("GameController::startGame() - 视图初始化完成");
    
    // 9. 释放关卡配置（不再需要）
    delete levelConfig;
    
    CCLOG("GameController::startGame() - 游戏启动完成，准备就绪");
}

void GameController::restartGame()
{
    CCLOG("GameController::restartGame() - 重新开始游戏，关卡编号: %d", _currentLevelId);
    
    // 清理当前游戏状态
    cleanup();
    
    // 重新开始当前关卡
    startGame(_currentLevelId);
}

void GameController::executeUndo()
{
    CCLOG("GameController::executeUndo() - 执行回退操作");
    
    // 检查是否可以回退
    if (!_undoManager || !_undoManager->canUndo()) {
        CCLOG("GameController::executeUndo() - 无法回退：操作历史为空");
        return;
    }
    
    // 委托给 StackController 处理回退
    if (_stackController) {
        CCLOG("GameController::executeUndo() - 委托给 StackController 处理回退");
        _stackController->handleUndoClick();
    } else {
        CCLOG("GameController::executeUndo() - 错误：StackController 不存在");
    }
}

// ==================== 初始化方法 ====================

void GameController::initControllers()
{
    CCLOG("GameController::initControllers() - 开始初始化子控制器");
    
    // 1. 创建 UndoManager
    CCLOG("GameController::initControllers() - 创建 UndoManager...");
    _undoManager = new UndoManager(_gameModel);
    if (_undoManager) {
        CCLOG("GameController::initControllers() - UndoManager 创建成功");
    } else {
        CCLOG("GameController::initControllers() - 错误：UndoManager 创建失败");
        return;
    }
    
    // 2. 创建 PlayFieldController
    CCLOG("GameController::initControllers() - 创建 PlayFieldController...");
    _playfieldController = new PlayFieldController(_gameModel, _undoManager);
    if (_playfieldController) {
        CCLOG("GameController::initControllers() - PlayFieldController 创建成功");
    } else {
        CCLOG("GameController::initControllers() - 错误：PlayFieldController 创建失败");
        return;
    }
    
    // 3. 创建 StackController
    CCLOG("GameController::initControllers() - 创建 StackController...");
    _stackController = new StackController(_gameModel, _undoManager);
    if (_stackController) {
        CCLOG("GameController::initControllers() - StackController 创建成功");
    } else {
        CCLOG("GameController::initControllers() - 错误：StackController 创建失败");
        return;
    }
    
    // 4. 设置控制器之间的相互引用
    CCLOG("GameController::initControllers() - 设置控制器之间的引用...");
    _playfieldController->setStackController(_stackController);
    _playfieldController->setGameController(this);
    _stackController->setPlayFieldController(_playfieldController);
    CCLOG("GameController::initControllers() - 控制器引用设置完成");
    
    CCLOG("GameController::initControllers() - 所有子控制器初始化完成");
}

void GameController::initViews(GameView* gameView)
{
    CCLOG("GameController::initViews() - 开始初始化视图");
    
    if (!gameView) {
        CCLOG("GameController::initViews() - 错误：gameView 为 nullptr");
        return;
    }
    
    if (!_gameModel) {
        CCLOG("GameController::initViews() - 错误：_gameModel 为 nullptr");
        return;
    }
    
    if (!_cardResConfig) {
        CCLOG("GameController::initViews() - 错误：_cardResConfig 为 nullptr");
        return;
    }
    
    // 1. 保存 GameView 引用
    _gameView = gameView;
    
    // 1.5. 将 AudioManager 传递给 GameView
    if (_audioManager) {
        gameView->setAudioManager(_audioManager);
        CCLOG("GameController::initViews() - AudioManager 已传递给 GameView");
    }
    
    // 2. 创建 PlayFieldView
    CCLOG("GameController::initViews() - 创建 PlayFieldView...");
    PlayFieldView* playfieldView = PlayFieldView::create(_gameModel, _cardResConfig);
    if (!playfieldView) {
        CCLOG("GameController::initViews() - 错误：PlayFieldView 创建失败");
        return;
    }
    CCLOG("GameController::initViews() - PlayFieldView 创建成功");
    
    // 3. 将 PlayFieldView 添加到 GameView
    gameView->setPlayFieldView(playfieldView);
    CCLOG("GameController::initViews() - PlayFieldView 已添加到 GameView");
    
    // 4. 创建 StackView
    CCLOG("GameController::initViews() - 创建 StackView...");
    StackView* stackView = StackView::create(_gameModel, _cardResConfig);
    if (!stackView) {
        CCLOG("GameController::initViews() - 错误：StackView 创建失败");
        return;
    }
    CCLOG("GameController::initViews() - StackView 创建成功");
    
    // 5. 将 StackView 添加到 GameView
    gameView->setStackView(stackView);
    CCLOG("GameController::initViews() - StackView 已添加到 GameView");
    
    // 6. 创建 DeckView
    CCLOG("GameController::initViews() - 创建 DeckView...");
    DeckView* deckView = DeckView::create(_gameModel, _cardResConfig);
    if (!deckView) {
        CCLOG("GameController::initViews() - 错误：DeckView 创建失败");
        return;
    }
    CCLOG("GameController::initViews() - DeckView 创建成功");
    
    // 7. 将 DeckView 添加到 GameView
    gameView->setDeckView(deckView);
    CCLOG("GameController::initViews() - DeckView 已添加到 GameView");
    
    // 8. 初始化 PlayFieldController 的视图
    if (_playfieldController) {
        CCLOG("GameController::initViews() - 初始化 PlayFieldController 的视图...");
        _playfieldController->initView(playfieldView);
        CCLOG("GameController::initViews() - PlayFieldController 视图初始化完成");
    } else {
        CCLOG("GameController::initViews() - 警告：_playfieldController 为 nullptr");
    }
    
    // 9. 初始化 StackController 的视图
    if (_stackController) {
        CCLOG("GameController::initViews() - 初始化 StackController 的视图...");
        _stackController->initView(stackView);
        CCLOG("GameController::initViews() - StackController 视图初始化完成");
        
        // 10. 初始化 StackController 的 DeckView
        CCLOG("GameController::initViews() - 初始化 StackController 的 DeckView...");
        _stackController->initDeckView(deckView);
        CCLOG("GameController::initViews() - StackController DeckView 初始化完成");
    } else {
        CCLOG("GameController::initViews() - 警告：_stackController 为 nullptr");
    }
    
    // 11. 注册退出按钮回调
    CCLOG("GameController::initViews() - 注册退出按钮回调...");
    gameView->setOnExitClickCallback([this]() {
        CCLOG("GameController - 退出按钮回调触发");
        this->returnToLevelSelection();
    });
    CCLOG("GameController::initViews() - 退出按钮回调注册完成");
    
    CCLOG("GameController::initViews() - 所有视图初始化完成");
}

// ==================== 查询方法 ====================

GameModel* GameController::getGameModel() const
{
    return _gameModel;
}

PlayFieldController* GameController::getPlayFieldController() const
{
    return _playfieldController;
}

StackController* GameController::getStackController() const
{
    return _stackController;
}

UndoManager* GameController::getUndoManager() const
{
    return _undoManager;
}

GameView* GameController::getGameView() const
{
    return _gameView;
}

int GameController::getCurrentLevelId() const
{
    return _currentLevelId;
}

// ==================== 关卡选择系统集成方法 ====================

void GameController::setLevelSelectionController(LevelSelectionController* controller)
{
    CCLOG("GameController::setLevelSelectionController() - 设置关卡选择控制器");
    _levelSelectionController = controller;
}

void GameController::returnToLevelSelection()
{
    CCLOG("GameController::returnToLevelSelection() - 返回关卡选择场景");
    
    if (!_levelSelectionController) {
        CCLOG("GameController::returnToLevelSelection() - 错误：_levelSelectionController 为 nullptr");
        return;
    }
    
    // 调用关卡选择控制器显示场景
    _levelSelectionController->showLevelSelectionScene();
}

void GameController::notifyLevelCompleted(int levelId)
{
    CCLOG("GameController::notifyLevelCompleted() - 通知关卡 %d 已完成", levelId);
    
    if (!_levelSelectionController) {
        CCLOG("GameController::notifyLevelCompleted() - 错误：_levelSelectionController 为 nullptr");
        return;
    }
    
    // 通知关卡选择控制器
    _levelSelectionController->notifyLevelCompleted(levelId);
}

// ==================== 私有方法 ====================

void GameController::cleanup()
{
    CCLOG("GameController::cleanup() - 开始清理资源");
    
    // 释放 PlayFieldController
    if (_playfieldController) {
        CCLOG("GameController::cleanup() - 释放 PlayFieldController");
        delete _playfieldController;
        _playfieldController = nullptr;
    }
    
    // 释放 StackController
    if (_stackController) {
        CCLOG("GameController::cleanup() - 释放 StackController");
        delete _stackController;
        _stackController = nullptr;
    }
    
    // 释放 UndoManager
    if (_undoManager) {
        CCLOG("GameController::cleanup() - 释放 UndoManager");
        delete _undoManager;
        _undoManager = nullptr;
    }
    
    // 释放 GameModel
    if (_gameModel) {
        CCLOG("GameController::cleanup() - 释放 GameModel");
        delete _gameModel;
        _gameModel = nullptr;
    }
    
    // 释放 CardResConfig
    if (_cardResConfig) {
        CCLOG("GameController::cleanup() - 释放 CardResConfig");
        delete _cardResConfig;
        _cardResConfig = nullptr;
    }
    
    // GameView 由 Cocos2d-x 引擎管理，不需要手动释放
    _gameView = nullptr;
    
    CCLOG("GameController::cleanup() - 资源清理完成");
}


void GameController::setAudioManager(AudioManager* audioManager)
{
    _audioManager = audioManager;
    
    // 将 AudioManager 传递给 GameView
    if (_gameView) {
        _gameView->setAudioManager(_audioManager);
    }
    
    CCLOG("GameController::setAudioManager() - AudioManager set");
}
