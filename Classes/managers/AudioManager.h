/**
 * AudioManager.h
 * 
 * 音频管理器类
 * 
 * 职责：
 * - 管理背景音乐的播放、暂停、停止、音量控制等功能
 * - 处理应用生命周期事件（进入后台/前台）
 * - 维护音乐播放状态
 * 
 * 使用场景：
 * - 作为 AppDelegate 的成员变量（禁止单例模式）
 * - 通过依赖注入传递给需要播放音乐的 Scene
 * 
 * 注意事项：
 * - 禁止使用单例模式，必须作为 AppDelegate 的成员
 * - 通过构造函数参数或 setter 方法传递给其他对象
 */

#ifndef __AUDIO_MANAGER_H__
#define __AUDIO_MANAGER_H__

#include "cocos2d.h"
#include "audio/include/AudioEngine.h"
#include <string>

/**
 * 音乐状态枚举
 */
enum class MusicState {
    Playing,    // 播放中
    Paused,     // 已暂停
    Stopped     // 已停止
};

/**
 * AudioManager 类
 * 
 * 音频管理器，负责管理游戏中的背景音乐
 * 禁止使用单例模式，应作为 AppDelegate 的成员变量
 */
class AudioManager {
public:
    /**
     * 构造函数
     * 
     * 创建音频管理器实例
     */
    AudioManager();
    
    /**
     * 播放背景音乐
     * @param filename 音频文件名（相对于Resources/audio/目录）
     * @param loop 是否循环播放（默认true）
     */
    void playBackgroundMusic(const std::string& filename, bool loop = true);
    
    /**
     * 暂停背景音乐
     */
    void pauseBackgroundMusic();
    
    /**
     * 恢复背景音乐
     */
    void resumeBackgroundMusic();
    
    /**
     * 停止背景音乐
     */
    void stopBackgroundMusic();
    
    /**
     * 设置背景音乐音量
     * @param volume 音量级别（0.0-1.0）
     */
    void setBackgroundMusicVolume(float volume);
    
    /**
     * 获取当前音量
     * @return 当前音量级别（0.0-1.0）
     */
    float getBackgroundMusicVolume() const;
    
    /**
     * 获取当前音乐状态
     * @return 当前音乐状态
     */
    MusicState getMusicState() const;
    
    /**
     * 获取当前播放的音乐文件名
     * @return 当前音乐文件名
     */
    std::string getCurrentMusicFile() const;
    
    /**
     * 析构函数
     * 
     * 停止所有音乐并释放资源
     */
    ~AudioManager();
    
    // 禁止拷贝和赋值
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;
    /**
     * 应用进入后台时调用
     */
    void onEnterBackground();
    
    /**
     * 应用进入前台时调用
     */
    void onEnterForeground();

private:
    // 当前播放的音乐ID（AudioEngine返回）
    int _currentMusicId;
    
    // 当前音量级别（0.0-1.0）
    float _currentVolume;
    
    // 当前音乐状态
    MusicState _musicState;
    
    // 当前播放的音乐文件名
    std::string _currentMusicFile;
    
    // 进入后台前是否在播放
    bool _wasPlayingBeforeBackground;
};

#endif // __AUDIO_MANAGER_H__
