/**
 * GameView.cpp
 * 
 * 游戏主视图类的实现
 */

#include "GameView.h"
#include "managers/AudioManager.h"

USING_NS_CC;

// 常量定义
static const float kDesignWidth = 1080.0f;      // 设计分辨率宽度
static const float kDesignHeight = 2080.0f;     // 设计分辨率高度
static const float kPlayFieldHeight = 1500.0f;  // 桌面牌区域高度
static const float kStackHeight = 580.0f;       // 手牌区域高度

// 退出按钮常量
static const float kExitButtonWidth = 120.0f;   // 退出按钮宽度
static const float kExitButtonHeight = 70.0f;   // 退出按钮高度
static const float kExitButtonX = 80.0f;        // 退出按钮 X 坐标
static const float kExitButtonY = 2000.0f;      // 退出按钮 Y 坐标
static const int kExitButtonZOrder = 100;       // 退出按钮 z-order

GameView* GameView::create() {
    GameView* ret = new (std::nothrow) GameView();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    } else {
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
}

bool GameView::init() {
    // 调用父类的初始化方法
    if (!Scene::init()) {
        return false;
    }
    
    // 初始化成员变量
    _backgroundSprite = nullptr;
    _playfieldView = nullptr;
    _stackView = nullptr;
    _deckView = nullptr;
    _audioManager = nullptr;
    _exitButton = nullptr;
    _onExitClickCallback = nullptr;
    
    // 设置场景的内容尺寸
    this->setContentSize(Size(kDesignWidth, kDesignHeight));
    
    // 创建并添加背景精灵
    _backgroundSprite = Sprite::create("background_1_00.png");
    if (_backgroundSprite != nullptr) {
        // 获取图片原始尺寸
        Size imageSize = _backgroundSprite->getContentSize();
        
        // 计算缩放比例以覆盖整个场景
        float scaleX = kDesignWidth / imageSize.width;
        float scaleY = kDesignHeight / imageSize.height;
        float scale = std::max(scaleX, scaleY);  // 使用最大值确保完全覆盖
        
        // 设置缩放和位置
        _backgroundSprite->setScale(scale);
        _backgroundSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
        _backgroundSprite->setPosition(Vec2(kDesignWidth / 2, kDesignHeight / 2));
        
        // 添加到场景，z-order 为 -1，确保在最底层
        this->addChild(_backgroundSprite, -1);
    } else {
        // 如果图片加载失败，使用备用的纯色背景
        auto fallbackLayer = LayerColor::create(Color4B(34, 139, 34, 255), kDesignWidth, kDesignHeight);
        fallbackLayer->setAnchorPoint(Vec2(0, 0));
        fallbackLayer->setPosition(Vec2(0, 0));
        this->addChild(fallbackLayer, -1);
    }
    
    // 播放游戏场景的背景音乐将在 setAudioManager 后调用
    
    // 创建退出按钮
    createExitButton();
    
    return true;
}

PlayFieldView* GameView::getPlayFieldView() {
    return _playfieldView;
}

StackView* GameView::getStackView() {
    return _stackView;
}

DeckView* GameView::getDeckView() {
    return _deckView;
}

void GameView::setPlayFieldView(PlayFieldView* playfieldView) {
    // 如果已存在旧的视图，先移除
    if (_playfieldView != nullptr) {
        this->removeChild(_playfieldView);
    }
    
    // 设置新的视图
    _playfieldView = playfieldView;
    
    // 添加到场景中
    if (_playfieldView != nullptr) {
        this->addChild(_playfieldView);
        
        // 布局子视图
        layoutSubviews();
    }
}

void GameView::setStackView(StackView* stackView) {
    // 如果已存在旧的视图，先移除
    if (_stackView != nullptr) {
        this->removeChild(_stackView);
    }
    
    // 设置新的视图
    _stackView = stackView;
    
    // 添加到场景中
    if (_stackView != nullptr) {
        this->addChild(_stackView);
        
        // 布局子视图
        layoutSubviews();
    }
}

void GameView::setDeckView(DeckView* deckView) {
    // 如果已存在旧的视图，先移除
    if (_deckView != nullptr) {
        this->removeChild(_deckView);
    }
    
    // 设置新的视图
    _deckView = deckView;
    
    // 添加到场景中
    if (_deckView != nullptr) {
        this->addChild(_deckView);
        
        // 布局子视图
        layoutSubviews();
    }
}

void GameView::layoutSubviews() {
    // 布局 PlayFieldView（桌面牌区域）
    // 位于场景上方，尺寸为 1080x1500
    if (_playfieldView != nullptr) {
        _playfieldView->setContentSize(Size(kDesignWidth, kPlayFieldHeight));
        
        // 设置锚点为左下角
        _playfieldView->setAnchorPoint(Vec2(0, 0));
        
        // 设置位置：左下角对齐，Y 坐标为手牌区域高度（即桌面区域在手牌区域上方）
        _playfieldView->setPosition(Vec2(0, kStackHeight));
    }
    
    // 布局 StackView（手牌区域）
    // 位于场景下方，尺寸为 1080x580
    if (_stackView != nullptr) {
        _stackView->setContentSize(Size(kDesignWidth, kStackHeight));
        
        // 设置锚点为左下角
        _stackView->setAnchorPoint(Vec2(0, 0));
        
        // 设置位置：左下角对齐，Y 坐标为 0（即手牌区域在最下方）
        _stackView->setPosition(Vec2(0, 0));
    }
    
    // 布局 DeckView（牌堆）
    // 位于手牌区域的固定位置（右下角附近）
    if (_deckView != nullptr) {
        // 设置锚点为中心
        _deckView->setAnchorPoint(Vec2(0.5f, 0.5f));
        
        // 设置位置：手牌区域右下角附近
        // X: 距离右边缘 150 像素
        // Y: 距离底部 150 像素
        _deckView->setPosition(Vec2(kDesignWidth - 150.0f, 150.0f));
    }
}


void GameView::setAudioManager(AudioManager* audioManager)
{
    _audioManager = audioManager;
    
    // 播放游戏场景的背景音乐
    if (_audioManager) {
        _audioManager->playBackgroundMusic("game_background.mp3");
        CCLOG("GameView::setAudioManager() - Playing game background music");
    } else {
        CCLOG("GameView::setAudioManager() - Warning: AudioManager is nullptr");
    }
}

void GameView::createExitButton() {
    // 创建退出按钮
    _exitButton = cocos2d::ui::Button::create();
    if (!_exitButton) {
        CCLOG("GameView::createExitButton() - Error: Failed to create exit button");
        return;
    }
    
    // 设置按钮样式 - 使用英文避免中文乱码
    _exitButton->setTitleText("Exit");
    _exitButton->setTitleFontName("Arial");
    _exitButton->setTitleFontSize(36);
    _exitButton->setTitleColor(cocos2d::Color3B(255, 255, 255));
    
    // 设置按钮尺寸
    _exitButton->setContentSize(cocos2d::Size(kExitButtonWidth, kExitButtonHeight));
    _exitButton->setScale9Enabled(true);
    
    // 设置背景色（深灰色）
    _exitButton->setColor(cocos2d::Color3B(100, 100, 100));
    
    // 设置位置（左上角）
    _exitButton->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
    _exitButton->setPosition(cocos2d::Vec2(kExitButtonX, kExitButtonY));
    
    // 设置点击回调
    _exitButton->addClickEventListener([this](cocos2d::Ref* sender) {
        this->onExitButtonClicked();
    });
    
    // 添加到场景，z-order 为 100，确保在最上层
    this->addChild(_exitButton, kExitButtonZOrder);
    
    CCLOG("GameView::createExitButton() - Exit button created successfully");
}

void GameView::onExitButtonClicked() {
    CCLOG("GameView::onExitButtonClicked() - Exit button clicked");
    
    // 提供视觉反馈
    if (_exitButton) {
        _exitButton->setColor(cocos2d::Color3B(70, 70, 70));
        
        // 0.1秒后恢复颜色
        auto delay = cocos2d::DelayTime::create(0.1f);
        auto restore = cocos2d::CallFunc::create([this]() {
            if (_exitButton) {
                _exitButton->setColor(cocos2d::Color3B(100, 100, 100));
            }
        });
        auto sequence = cocos2d::Sequence::create(delay, restore, nullptr);
        _exitButton->runAction(sequence);
    }
    
    // 触发回调
    if (_onExitClickCallback) {
        _onExitClickCallback();
    } else {
        CCLOG("GameView::onExitButtonClicked() - Warning: Exit callback not set");
    }
}

void GameView::setOnExitClickCallback(const std::function<void()>& callback) {
    _onExitClickCallback = callback;
    CCLOG("GameView::setOnExitClickCallback() - Exit callback registered");
}
