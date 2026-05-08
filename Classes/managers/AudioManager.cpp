/**
 * AudioManager.cpp
 * 
 * AudioManager类的实现
 */

#include "AudioManager.h"

USING_NS_CC;
using namespace cocos2d::experimental;

// ==================== 构造和析构函数 ====================

AudioManager::AudioManager()
    : _currentMusicId(AudioEngine::INVALID_AUDIO_ID)
    , _currentVolume(1.0f)
    , _musicState(MusicState::Stopped)
    , _currentMusicFile("")
    , _wasPlayingBeforeBackground(false)
{
    CCLOG("AudioManager: Initialized");
}

AudioManager::~AudioManager() {
    stopBackgroundMusic();
    CCLOG("AudioManager: Destroyed");
}

// ==================== 播放控制方法 ====================

void AudioManager::playBackgroundMusic(const std::string& filename, bool loop) {
    // 停止当前播放的音乐
    stopBackgroundMusic();
    
    // 构建完整路径
    std::string fullPath = "audio/" + filename;
    
    // 播放音乐
    _currentMusicId = AudioEngine::play2d(fullPath, loop);
    
    // 检查是否播放成功
    if (_currentMusicId == AudioEngine::INVALID_AUDIO_ID) {
        CCLOG("AudioManager: Failed to load audio file: %s", fullPath.c_str());
        _musicState = MusicState::Stopped;
        _currentMusicFile = "";
        return;
    }
    
    // 设置音量
    AudioEngine::setVolume(_currentMusicId, _currentVolume);
    
    // 更新状态
    _musicState = MusicState::Playing;
    _currentMusicFile = filename;
    
    CCLOG("AudioManager: Playing background music: %s (loop: %s)", 
          filename.c_str(), loop ? "true" : "false");
}

void AudioManager::pauseBackgroundMusic() {
    // 检查当前状态是否为Playing
    if (_musicState != MusicState::Playing) {
        CCLOG("AudioManager: Cannot pause - music is not playing");
        return;
    }
    
    // 检查音乐ID是否有效
    if (_currentMusicId == AudioEngine::INVALID_AUDIO_ID) {
        CCLOG("AudioManager: Cannot pause - invalid music ID");
        return;
    }
    
    // 暂停音乐
    AudioEngine::pause(_currentMusicId);
    
    // 更新状态
    _musicState = MusicState::Paused;
    
    CCLOG("AudioManager: Background music paused");
}

void AudioManager::resumeBackgroundMusic() {
    // 检查当前状态
    if (_musicState == MusicState::Playing) {
        CCLOG("AudioManager: Music is already playing");
        return;
    }
    
    if (_musicState == MusicState::Paused) {
        // 从暂停位置恢复播放
        if (_currentMusicId != AudioEngine::INVALID_AUDIO_ID) {
            AudioEngine::resume(_currentMusicId);
            _musicState = MusicState::Playing;
            CCLOG("AudioManager: Background music resumed");
        } else {
            CCLOG("AudioManager: Cannot resume - invalid music ID");
        }
    } else if (_musicState == MusicState::Stopped) {
        // 从头开始播放
        if (!_currentMusicFile.empty()) {
            playBackgroundMusic(_currentMusicFile, true);
            CCLOG("AudioManager: Background music restarted from beginning");
        } else {
            CCLOG("AudioManager: Cannot resume - no music file specified");
        }
    }
}

void AudioManager::stopBackgroundMusic() {
    // 检查音乐ID是否有效
    if (_currentMusicId != AudioEngine::INVALID_AUDIO_ID) {
        // 停止音乐
        AudioEngine::stop(_currentMusicId);
        
        // 重置音乐ID
        _currentMusicId = AudioEngine::INVALID_AUDIO_ID;
        
        CCLOG("AudioManager: Background music stopped");
    }
    
    // 更新状态
    _musicState = MusicState::Stopped;
    _currentMusicFile = "";
}

// ==================== 音量控制方法 ====================

void AudioManager::setBackgroundMusicVolume(float volume) {
    // 限制音量在0.0到1.0范围内
    float clampedVolume = volume;
    if (volume < 0.0f) {
        clampedVolume = 0.0f;
        CCLOG("AudioManager: Volume clamped to 0.0 (was %.2f)", volume);
    } else if (volume > 1.0f) {
        clampedVolume = 1.0f;
        CCLOG("AudioManager: Volume clamped to 1.0 (was %.2f)", volume);
    }
    
    // 保存音量值
    _currentVolume = clampedVolume;
    
    // 如果当前有音乐在播放，应用新音量
    if (_currentMusicId != AudioEngine::INVALID_AUDIO_ID) {
        AudioEngine::setVolume(_currentMusicId, _currentVolume);
    }
    
    CCLOG("AudioManager: Volume set to %.2f", _currentVolume);
}

float AudioManager::getBackgroundMusicVolume() const {
    return _currentVolume;
}

// ==================== 状态查询方法 ====================

MusicState AudioManager::getMusicState() const {
    return _musicState;
}

std::string AudioManager::getCurrentMusicFile() const {
    return _currentMusicFile;
}

// ==================== 应用生命周期管理 ====================

void AudioManager::onEnterBackground() {
    // 检查当前状态是否为Playing
    if (_musicState == MusicState::Playing) {
        // 保存状态
        _wasPlayingBeforeBackground = true;
        
        // 暂停音乐
        pauseBackgroundMusic();
        
        CCLOG("AudioManager: Application entered background - music paused");
    } else {
        _wasPlayingBeforeBackground = false;
        CCLOG("AudioManager: Application entered background - music was not playing");
    }
}

void AudioManager::onEnterForeground() {
    // 检查是否需要恢复播放
    if (_wasPlayingBeforeBackground && _musicState == MusicState::Paused) {
        // 恢复播放
        resumeBackgroundMusic();
        
        CCLOG("AudioManager: Application entered foreground - music resumed");
    } else {
        CCLOG("AudioManager: Application entered foreground - music state unchanged");
    }
    
    // 重置标志
    _wasPlayingBeforeBackground = false;
}
