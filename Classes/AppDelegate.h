#ifndef  _APP_DELEGATE_H_
#define  _APP_DELEGATE_H_

#include "cocos2d.h"

// 前向声明
class AudioManager;

/**
 * @class AppDelegate
 * @brief 应用程序委托类，负责应用程序的生命周期管理和初始化
 * 
 * AppDelegate 是 Cocos2d-x 应用程序的入口点，负责：
 * - 初始化 OpenGL 视图和设计分辨率
 * - 配置游戏窗口大小和缩放
 * - 启动游戏场景和控制器
 * - 处理应用程序的生命周期事件（启动、进入后台、进入前台）
 * - 管理全局的 AudioManager 实例
 */
class AppDelegate : private cocos2d::Application
{
public:
    /**
     * @brief 构造函数
     */
    AppDelegate();
    
    /**
     * @brief 析构函数
     */
    virtual ~AppDelegate();

    /**
     * @brief 初始化 OpenGL 上下文属性
     * 在 applicationDidFinishLaunching 之前调用
     */
    virtual void initGLContextAttrs();

    /**
     * @brief 应用程序启动完成回调
     * 在此方法中初始化导演、设置设计分辨率、启动游戏场景
     * @return true 表示初始化成功，false 表示失败
     */
    virtual bool applicationDidFinishLaunching();

    /**
     * @brief 应用程序进入后台回调
     * 当应用程序失去焦点或被最小化时调用
     */
    virtual void applicationDidEnterBackground();

    /**
     * @brief 应用程序进入前台回调
     * 当应用程序重新获得焦点时调用
     */
    virtual void applicationWillEnterForeground();
    
    /**
     * @brief 获取 AudioManager 实例
     * @return AudioManager 指针
     */
    AudioManager* getAudioManager() const;

private:
    /**
     * 音频管理器实例
     * 负责管理游戏中的背景音乐
     */
    AudioManager* _audioManager;
};

#endif // _APP_DELEGATE_H_
