#include "AppDelegate.h"
#include "controllers/GameController.h"
#include "controllers/LevelSelectionController.h"
#include "managers/AudioManager.h"

USING_NS_CC;

AppDelegate::AppDelegate()
    : _audioManager(nullptr)
{
}

AppDelegate::~AppDelegate()
{
    // 释放 AudioManager
    if (_audioManager) {
        delete _audioManager;
        _audioManager = nullptr;
    }
}

void AppDelegate::initGLContextAttrs()
{
    // 设置 OpenGL 上下文属性：红、绿、蓝、透明度、深度、模板
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8};
    GLView::setGLContextAttrs(glContextAttrs);
}

bool AppDelegate::applicationDidFinishLaunching()
{
    // 获取导演实例
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();
    
    // 如果 OpenGL 视图不存在，创建一个新的视图
    if (!glview)
    {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32) || (CC_TARGET_PLATFORM == CC_PLATFORM_MAC) || (CC_TARGET_PLATFORM == CC_PLATFORM_LINUX)
        // 桌面平台：创建窗口，尺寸为 1080x2080，缩放比例为 0.5
        glview = GLViewImpl::createWithRect("Card Matching Game", 
                                           cocos2d::Rect(0, 0, 1080, 2080), 
                                           0.5);
#else
        // 移动平台：创建全屏视图
        glview = GLViewImpl::create("Card Matching Game");
#endif
        director->setOpenGLView(glview);
    }

    // 设置设计分辨率为 1080x2080，使用 FIXED_WIDTH 策略
    // FIXED_WIDTH 策略：保持宽度固定，高度根据屏幕比例调整
    glview->setDesignResolutionSize(1080, 2080, ResolutionPolicy::FIXED_WIDTH);

    // 显示 FPS 统计信息（开发模式）
    // 注释掉以避免被任务栏遮挡
    // director->setDisplayStats(true);

    // 设置 FPS 为 60 帧每秒
    director->setAnimationInterval(1.0f / 60.0f);

    // 创建 AudioManager 实例
    _audioManager = new AudioManager();
    CCLOG("AppDelegate: AudioManager created");

    // 创建游戏控制器
    auto gameController = new GameController();
    
    // 创建关卡选择控制器
    auto levelSelectionController = new LevelSelectionController();
    levelSelectionController->init(gameController);
    
    // 设置双向引用
    gameController->setLevelSelectionController(levelSelectionController);
    
    // 将 AudioManager 传递给控制器
    levelSelectionController->setAudioManager(_audioManager);
    gameController->setAudioManager(_audioManager);
    
    // 显示关卡选择场景
    levelSelectionController->showLevelSelectionScene();

    return true;
}

void AppDelegate::applicationDidEnterBackground()
{
    // 当应用程序进入后台时，暂停导演
    Director::getInstance()->stopAnimation();

    // 应用进入后台时暂停背景音乐
    if (_audioManager) {
        _audioManager->onEnterBackground();
    }
}

void AppDelegate::applicationWillEnterForeground()
{
    // 当应用程序进入前台时，恢复导演
    Director::getInstance()->startAnimation();

    // 应用恢复前台时恢复背景音乐（如果之前在播放）
    if (_audioManager) {
        _audioManager->onEnterForeground();
    }
}

AudioManager* AppDelegate::getAudioManager() const
{
    return _audioManager;
}
