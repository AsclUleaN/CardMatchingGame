/**
 * LevelSelectionController.cpp
 * 
 * LevelSelectionController 类的实现
 */

#include "LevelSelectionController.h"
#include "GameController.h"
#include "cocos2d.h"

USING_NS_CC;

// ==================== 构造函数和析构函数 ====================

LevelSelectionController::LevelSelectionController()
    : _progressManager(nullptr)
    , _scene(nullptr)
    , _gameController(nullptr)
    , _audioManager(nullptr)
{
    CCLOG("LevelSelectionController::LevelSelectionController() - Level selection controller created");
}

LevelSelectionController::~LevelSelectionController()
{
    CCLOG("LevelSelectionController::~LevelSelectionController() - Starting resource cleanup");
    
    // Release progress manager
    if (_progressManager) {
        delete _progressManager;
        _progressManager = nullptr;
    }
    
    // Clear config cache
    clearConfigCache();
    
    // Scene is managed by Cocos2d-x engine, no need to manually release
    _scene = nullptr;
    _gameController = nullptr;
    
    CCLOG("LevelSelectionController::~LevelSelectionController() - Resource cleanup complete");
}

// ==================== 初始化方法 ====================

bool LevelSelectionController::init(GameController* gameController)
{
    CCLOG("LevelSelectionController::init() - Starting controller initialization");
    
    if (!gameController) {
        CCLOG("LevelSelectionController::init() - Error: gameController is nullptr");
        return false;
    }
    
    // 1. Save GameController reference
    _gameController = gameController;
    
    // 2. Create LevelProgressManager
    _progressManager = new LevelProgressManager();
    if (!_progressManager) {
        CCLOG("LevelSelectionController::init() - Error: LevelProgressManager creation failed");
        return false;
    }
    
    // 3. Call _progressManager->init()
    bool initSuccess = _progressManager->init();
    if (!initSuccess) {
        CCLOG("LevelSelectionController::init() - Error: LevelProgressManager initialization failed");
        return false;
    }
    
    // 4. Create LevelSelectionScene
    _scene = LevelSelectionScene::create();
    if (!_scene) {
        CCLOG("LevelSelectionController::init() - Error: LevelSelectionScene creation failed");
        return false;
    }
    _scene->retain();  // Retain scene reference to avoid auto-release
    
    // 5. Set callback functions
    _scene->setOnLevelClickCallback([this](int levelId) {
        this->handleLevelClick(levelId);
    });
    
    _scene->setOnBackClickCallback([this]() {
        this->handleBackClick();
    });
    
    // 6. 如果 AudioManager 已设置，传递给 Scene
    if (_audioManager) {
        _scene->setAudioManager(_audioManager);
        CCLOG("LevelSelectionController::init() - AudioManager passed to scene");
    }
    
    CCLOG("LevelSelectionController::init() - Controller initialization complete");
    return true;
}

// ==================== 场景管理方法 ====================

void LevelSelectionController::showLevelSelectionScene()
{
    CCLOG("LevelSelectionController::showLevelSelectionScene() - Showing level selection scene");
    
    if (!_scene) {
        CCLOG("LevelSelectionController::showLevelSelectionScene() - Error: _scene is nullptr");
        return;
    }
    
    // Refresh scene display
    refreshScene();
    
    // Switch to level selection scene
    Director::getInstance()->replaceScene(_scene);
    
    CCLOG("LevelSelectionController::showLevelSelectionScene() - Scene switch complete");
}

void LevelSelectionController::refreshScene()
{
    CCLOG("LevelSelectionController::refreshScene() - Starting scene refresh");
    
    if (!_scene || !_progressManager) {
        CCLOG("LevelSelectionController::refreshScene() - Error: _scene or _progressManager is nullptr");
        return;
    }
    
    // Iterate through 3 levels
    for (int levelId = 1; levelId <= 3; levelId++) {
        // Query progress
        bool isCompleted = _progressManager->isLevelCompleted(levelId);
        bool isUnlocked = _progressManager->isLevelUnlocked(levelId);
        
        CCLOG("LevelSelectionController::refreshScene() - Level %d BEFORE update: completed=%s, unlocked=%s",
              levelId,
              isCompleted ? "YES" : "NO",
              isUnlocked ? "YES" : "NO");
        
        // Load config (get difficulty)
        std::string difficulty = "medium";  // Default difficulty
        loadLevelDifficulty(levelId, difficulty);
        
        // Update button
        _scene->updateLevelButton(levelId, isCompleted, isUnlocked, difficulty);
        
        CCLOG("LevelSelectionController::refreshScene() - Level %d AFTER update: %s, %s, %s",
              levelId,
              isCompleted ? "completed" : "incomplete",
              isUnlocked ? "unlocked" : "locked",
              difficulty.c_str());
    }
    
    CCLOG("LevelSelectionController::refreshScene() - Scene refresh complete");
}

// ==================== 事件处理方法 ====================

void LevelSelectionController::handleLevelClick(int levelId)
{
    CCLOG("LevelSelectionController::handleLevelClick() - Handling level %d click event", levelId);
    
    if (!_progressManager || !_gameController) {
        CCLOG("LevelSelectionController::handleLevelClick() - Error: _progressManager or _gameController is nullptr");
        return;
    }
    
    // Check if level is unlocked
    bool isUnlocked = _progressManager->isLevelUnlocked(levelId);
    
    if (!isUnlocked) {
        // Not unlocked, show message
        CCLOG("LevelSelectionController::handleLevelClick() - Level %d is locked", levelId);
        showLockedLevelMessage();
        return;
    }
    
    // Unlocked, start game
    CCLOG("LevelSelectionController::handleLevelClick() - Starting level %d", levelId);
    _gameController->startGame(levelId);
}

void LevelSelectionController::handleBackClick()
{
    CCLOG("LevelSelectionController::handleBackClick() - Handling back button click event");
    
    // Exit the game
    CCLOG("LevelSelectionController::handleBackClick() - Exiting game");
    Director::getInstance()->end();
    
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    exit(0);
#endif
}

// ==================== 进度更新方法 ====================

void LevelSelectionController::notifyLevelCompleted(int levelId)
{
    CCLOG("LevelSelectionController::notifyLevelCompleted() - Level %d completed", levelId);
    
    if (!_progressManager) {
        CCLOG("LevelSelectionController::notifyLevelCompleted() - Error: _progressManager is nullptr");
        return;
    }
    
    // Mark level as completed
    _progressManager->markLevelCompleted(levelId);
    
    CCLOG("LevelSelectionController::notifyLevelCompleted() - Level %d progress saved", levelId);
}

// ==================== 私有方法 ====================

bool LevelSelectionController::loadLevelDifficulty(int levelId, std::string& outDifficulty)
{
    // Check cache
    auto it = _levelConfigCache.find(levelId);
    if (it != _levelConfigCache.end()) {
        // Cache hit
        outDifficulty = it->second->getDifficulty();
        return true;
    }
    
    // Cache miss, load config
    LevelConfig* config = LevelConfigLoader::loadLevelConfig(levelId);
    if (!config) {
        CCLOG("LevelSelectionController::loadLevelDifficulty() - Warning: level %d config load failed", levelId);
        return false;
    }
    
    // Add to cache
    _levelConfigCache[levelId] = config;
    
    // Get difficulty
    outDifficulty = config->getDifficulty();
    
    return true;
}

void LevelSelectionController::showLockedLevelMessage()
{
    CCLOG("LevelSelectionController::showLockedLevelMessage() - Showing locked level message");
    
    // Create message label
    auto label = Label::createWithSystemFont("Please complete the previous level first!", "Arial", 40);
    label->setTextColor(Color4B(255, 0, 0, 255));  // Red
    
    // Get screen size
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    // Set position (screen center)
    label->setPosition(Vec2(origin.x + visibleSize.width / 2,
                           origin.y + visibleSize.height / 2));
    
    // Add to scene
    if (_scene) {
        _scene->addChild(label, 10);
        
        // Auto-remove after 2 seconds
        auto delay = DelayTime::create(2.0f);
        auto remove = RemoveSelf::create();
        auto sequence = Sequence::create(delay, remove, nullptr);
        label->runAction(sequence);
    }
}

void LevelSelectionController::clearConfigCache()
{
    CCLOG("LevelSelectionController::clearConfigCache() - Clearing config cache");
    
    // Release all cached LevelConfig objects
    for (auto& pair : _levelConfigCache) {
        if (pair.second) {
            delete pair.second;
        }
    }
    
    _levelConfigCache.clear();
    
    CCLOG("LevelSelectionController::clearConfigCache() - Config cache cleared");
}


void LevelSelectionController::setAudioManager(AudioManager* audioManager)
{
    _audioManager = audioManager;
    
    // 将 AudioManager 传递给 Scene
    if (_scene) {
        _scene->setAudioManager(_audioManager);
    }
    
    CCLOG("LevelSelectionController::setAudioManager() - AudioManager set");
}
