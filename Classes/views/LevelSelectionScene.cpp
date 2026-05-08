/**
 * LevelSelectionScene.cpp
 * 
 * LevelSelectionScene 类的实现
 */

#include "LevelSelectionScene.h"
#include "managers/AudioManager.h"

USING_NS_CC;

// ==================== 创建和初始化方法 ====================

LevelSelectionScene* LevelSelectionScene::create()
{
    LevelSelectionScene* scene = new (std::nothrow) LevelSelectionScene();
    if (scene && scene->init()) {
        scene->autorelease();
        return scene;
    }
    CC_SAFE_DELETE(scene);
    return nullptr;
}

bool LevelSelectionScene::init()
{
    if (!Scene::init()) {
        return false;
    }
    
    // Initialize member variables
    _backgroundSprite = nullptr;
    _audioManager = nullptr;
    for (int i = 0; i < 3; i++) {
        _levelButtons[i] = nullptr;
        _levelLabels[i] = nullptr;
        _statusLabels[i] = nullptr;
    }
    _titleLabel = nullptr;
    _backButton = nullptr;
    
    // Create background first (lowest z-order)
    createBackground();
    
    // Create UI elements
    createUI();
    
    // Layout buttons
    layoutButtons();
    
    CCLOG("LevelSelectionScene::init() - Level selection scene initialization complete");
    return true;
}

void LevelSelectionScene::onEnter()
{
    Scene::onEnter();
    
    // 播放关卡选择场景的背景音乐
    if (_audioManager) {
        _audioManager->playBackgroundMusic("level_selection.mp3");
        CCLOG("LevelSelectionScene::onEnter() - Playing level selection music");
    } else {
        CCLOG("LevelSelectionScene::onEnter() - Warning: AudioManager not set");
    }
}

// ==================== 回调设置方法 ====================

void LevelSelectionScene::setOnLevelClickCallback(const std::function<void(int)>& callback)
{
    _onLevelClickCallback = callback;
}

void LevelSelectionScene::setOnBackClickCallback(const std::function<void()>& callback)
{
    _onBackClickCallback = callback;
}

// ==================== 视图更新方法 ====================

void LevelSelectionScene::updateLevelButton(int levelId, bool isCompleted, bool isUnlocked, const std::string& difficulty)
{
    // Check if levelId is valid
    if (levelId < 1 || levelId > 3) {
        CCLOG("LevelSelectionScene::updateLevelButton() - Warning: levelId out of range: %d", levelId);
        return;
    }
    
    int index = levelId - 1;
    
    // Check if button exists
    if (!_levelButtons[index] || !_levelLabels[index] || !_statusLabels[index]) {
        CCLOG("LevelSelectionScene::updateLevelButton() - Warning: UI elements for level %d do not exist", levelId);
        return;
    }
    
    // Update level label (show level number)
    std::string levelText;
    switch (levelId) {
        case 1:
            levelText = "Level 1";
            break;
        case 2:
            levelText = "Level 2";
            break;
        case 3:
            levelText = "Level 3";
            break;
        default:
            levelText = "Level " + std::to_string(levelId);
            break;
    }
    
    std::string difficultyText = getDifficultyText(difficulty);
    std::string labelText = levelText + " - " + difficultyText;
    _levelLabels[index]->setString(labelText);
    _levelLabels[index]->setTextColor(Color4B(getDifficultyColor(difficulty)));
    
    // Update status label and button state
    if (isCompleted) {
        // Completed: green background + checkmark icon
        _statusLabels[index]->setString("Completed");
        _statusLabels[index]->setTextColor(Color4B(0, 255, 0, 255));  // Green
        _levelButtons[index]->setEnabled(true);
        _levelButtons[index]->setBright(true);
        _levelButtons[index]->setColor(Color3B(200, 255, 200));  // Light green background
    } else if (isUnlocked) {
        // Unlocked: blue background + unlocked icon
        _statusLabels[index]->setString("Unlocked");
        _statusLabels[index]->setTextColor(Color4B(100, 150, 255, 255));  // Blue
        _levelButtons[index]->setEnabled(true);
        _levelButtons[index]->setBright(true);
        _levelButtons[index]->setColor(Color3B(200, 220, 255));  // Light blue background
    } else {
        // Locked: gray background + locked icon + disable click
        _statusLabels[index]->setString("Locked");
        _statusLabels[index]->setTextColor(Color4B(150, 150, 150, 255));  // Gray
        _levelButtons[index]->setEnabled(false);
        _levelButtons[index]->setBright(false);
        _levelButtons[index]->setColor(Color3B(180, 180, 180));  // Gray background
    }
    
    CCLOG("LevelSelectionScene::updateLevelButton() - Level %d update complete: %s, %s, %s",
          levelId,
          isCompleted ? "completed" : "incomplete",
          isUnlocked ? "unlocked" : "locked",
          difficultyText.c_str());
}

void LevelSelectionScene::refreshAllButtons()
{
    CCLOG("LevelSelectionScene::refreshAllButtons() - Refreshing all buttons");
    // This method is called by controller, controller will iterate through all levels and call updateLevelButton
}

// ==================== 私有方法 ====================

void LevelSelectionScene::createBackground()
{
    CCLOG("LevelSelectionScene::createBackground() - Creating cartoon landscape background");
    
    // Get screen size
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    // Create background sprite from image
    _backgroundSprite = Sprite::create("background_1_00.png");
    if (_backgroundSprite) {
        // Get original image size
        Size imageSize = _backgroundSprite->getContentSize();
        
        // Calculate scale to cover the entire screen
        float scaleX = visibleSize.width / imageSize.width;
        float scaleY = visibleSize.height / imageSize.height;
        float scale = std::max(scaleX, scaleY);  // Use max to ensure full coverage
        
        // Set scale and position
        _backgroundSprite->setScale(scale);
        _backgroundSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
        _backgroundSprite->setPosition(Vec2(origin.x + visibleSize.width / 2, 
                                            origin.y + visibleSize.height / 2));
        
        // Add to scene with lowest z-order
        this->addChild(_backgroundSprite, -2);
        
        CCLOG("LevelSelectionScene::createBackground() - Background sprite created and scaled to fit screen");
    } else {
        CCLOG("LevelSelectionScene::createBackground() - Warning: Failed to load background_1_00.png");
        
        // Fallback: create colored background if image fails to load
        auto fallbackLayer = LayerColor::create(Color4B(135, 206, 250, 255), 
                                                visibleSize.width, visibleSize.height);
        fallbackLayer->setPosition(origin);
        this->addChild(fallbackLayer, -2);
        CCLOG("LevelSelectionScene::createBackground() - Using fallback colored background");
    }
    
    CCLOG("LevelSelectionScene::createBackground() - Background creation complete");
}

void LevelSelectionScene::createUI()
{
    CCLOG("LevelSelectionScene::createUI() - Starting UI element creation");
    
    // Get screen size
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    // Create title label
    _titleLabel = Label::createWithSystemFont("Level Selection", "Arial", 60);
    _titleLabel->setTextColor(Color4B(255, 255, 255, 255));
    this->addChild(_titleLabel, 1);
    CCLOG("LevelSelectionScene::createUI() - Title label created");
    
    // Create 3 level buttons
    for (int i = 0; i < 3; i++) {
        int levelId = i + 1;
        
        // Create button
        _levelButtons[i] = ui::Button::create();
        _levelButtons[i]->setTitleText("");
        _levelButtons[i]->setTitleFontSize(40);
        _levelButtons[i]->setContentSize(Size(800, 150));
        _levelButtons[i]->setScale9Enabled(true);
        _levelButtons[i]->setCapInsets(Rect(10, 10, 10, 10));
        _levelButtons[i]->setColor(Color3B(200, 220, 255));  // Default light blue
        
        // Set click callback
        _levelButtons[i]->addClickEventListener([this, levelId](Ref* sender) {
            this->onLevelButtonClicked(levelId);
        });
        
        this->addChild(_levelButtons[i], 1);
        
        // Create level label (show level number)
        std::string levelText;
        switch (levelId) {
            case 1:
                levelText = "Level 1";
                break;
            case 2:
                levelText = "Level 2";
                break;
            case 3:
                levelText = "Level 3";
                break;
            default:
                levelText = "Level " + std::to_string(levelId);
                break;
        }
        _levelLabels[i] = Label::createWithSystemFont(levelText, "Arial", 40);
        _levelLabels[i]->setTextColor(Color4B(0, 0, 0, 255));
        _levelButtons[i]->addChild(_levelLabels[i]);
        
        // Create status label (show completed/unlocked/locked status)
        _statusLabels[i] = Label::createWithSystemFont("", "Arial", 30);
        _statusLabels[i]->setTextColor(Color4B(100, 150, 255, 255));
        _levelButtons[i]->addChild(_statusLabels[i]);
        
        CCLOG("LevelSelectionScene::createUI() - Level %d button created", levelId);
    }
    
    // Create back button
    _backButton = ui::Button::create();
    _backButton->setTitleText("Back");
    _backButton->setTitleFontSize(40);
    _backButton->setContentSize(Size(300, 100));
    _backButton->setScale9Enabled(true);
    _backButton->setCapInsets(Rect(10, 10, 10, 10));
    _backButton->setColor(Color3B(255, 200, 200));  // Light red
    
    // Set click callback
    _backButton->addClickEventListener([this](Ref* sender) {
        this->onBackButtonClicked();
    });
    
    this->addChild(_backButton, 1);
    CCLOG("LevelSelectionScene::createUI() - Back button created");
    
    CCLOG("LevelSelectionScene::createUI() - UI element creation complete");
}

void LevelSelectionScene::layoutButtons()
{
    CCLOG("LevelSelectionScene::layoutButtons() - Starting button layout");
    
    // Get screen size
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    // Layout title (top center)
    if (_titleLabel) {
        _titleLabel->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                      origin.y + visibleSize.height - 150));
    }
    
    // Layout level buttons (vertically centered)
    float startY = origin.y + visibleSize.height - 400;
    float spacing = 200;
    
    for (int i = 0; i < 3; i++) {
        if (_levelButtons[i]) {
            float y = startY - i * spacing;
            _levelButtons[i]->setPosition(Vec2(origin.x + visibleSize.width / 2, y));
            
            // Layout level label (inside button, top)
            if (_levelLabels[i]) {
                Size buttonSize = _levelButtons[i]->getContentSize();
                _levelLabels[i]->setPosition(Vec2(buttonSize.width / 2, buttonSize.height - 40));
            }
            
            // Layout status label (inside button, bottom)
            if (_statusLabels[i]) {
                Size buttonSize = _levelButtons[i]->getContentSize();
                _statusLabels[i]->setPosition(Vec2(buttonSize.width / 2, 40));
            }
        }
    }
    
    // Layout back button (bottom center)
    if (_backButton) {
        _backButton->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                     origin.y + 150));
    }
    
    CCLOG("LevelSelectionScene::layoutButtons() - Button layout complete");
}

void LevelSelectionScene::onLevelButtonClicked(int levelId)
{
    CCLOG("LevelSelectionScene::onLevelButtonClicked() - Level %d button clicked", levelId);
    
    // Trigger callback
    if (_onLevelClickCallback) {
        _onLevelClickCallback(levelId);
    } else {
        CCLOG("LevelSelectionScene::onLevelButtonClicked() - Warning: callback function not set");
    }
}

void LevelSelectionScene::onBackButtonClicked()
{
    CCLOG("LevelSelectionScene::onBackButtonClicked() - Back button clicked");
    
    // Trigger callback
    if (_onBackClickCallback) {
        _onBackClickCallback();
    } else {
        CCLOG("LevelSelectionScene::onBackButtonClicked() - Warning: callback function not set");
    }
}

std::string LevelSelectionScene::getDifficultyText(const std::string& difficulty) const
{
    if (difficulty == "easy") {
        return "Easy";
    } else if (difficulty == "medium") {
        return "Medium";
    } else if (difficulty == "hard") {
        return "Hard";
    } else {
        return "Unknown";
    }
}

Color3B LevelSelectionScene::getDifficultyColor(const std::string& difficulty) const
{
    if (difficulty == "easy") {
        return Color3B(0, 200, 0);  // 绿色
    } else if (difficulty == "medium") {
        return Color3B(255, 165, 0);  // 橙色
    } else if (difficulty == "hard") {
        return Color3B(255, 0, 0);  // 红色
    } else {
        return Color3B(128, 128, 128);  // 灰色
    }
}


void LevelSelectionScene::setAudioManager(AudioManager* audioManager)
{
    _audioManager = audioManager;
    CCLOG("LevelSelectionScene::setAudioManager() - AudioManager set");
}
