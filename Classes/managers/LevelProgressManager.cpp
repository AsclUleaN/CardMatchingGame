/**
 * LevelProgressManager.cpp
 * 
 * LevelProgressManager 类的实现
 */

#include "LevelProgressManager.h"
#include "cocos2d.h"

USING_NS_CC;

// ==================== 构造函数和析构函数 ====================

LevelProgressManager::LevelProgressManager()
    : _progressModel(nullptr)
    , _saveFilePath("")
{
    CCLOG("LevelProgressManager::LevelProgressManager() - Level progress manager created");
    
    // Create progress data model
    _progressModel = new LevelProgressModel();
    
    // Get save file path
    _saveFilePath = getSaveFilePath();
    CCLOG("LevelProgressManager::LevelProgressManager() - Save file path: %s", _saveFilePath.c_str());
}

LevelProgressManager::~LevelProgressManager()
{
    CCLOG("LevelProgressManager::~LevelProgressManager() - Starting resource cleanup");
    
    // Release progress data model
    if (_progressModel) {
        delete _progressModel;
        _progressModel = nullptr;
    }
    
    CCLOG("LevelProgressManager::~LevelProgressManager() - Resource cleanup complete");
}

// ==================== 初始化方法 ====================

bool LevelProgressManager::init()
{
    CCLOG("LevelProgressManager::init() - Starting progress manager initialization");
    
    // Try to load save file
    bool loadSuccess = loadProgress();
    
    if (!loadSuccess) {
        CCLOG("LevelProgressManager::init() - Save file load failed, creating default progress");
        
        // Create default progress (all levels incomplete, level 1 auto-unlocked)
        _progressModel->reset();
        
        // Save default progress to file
        bool saveSuccess = saveProgress();
        if (!saveSuccess) {
            CCLOG("LevelProgressManager::init() - Warning: default progress save failed");
        }
    }
    
    CCLOG("LevelProgressManager::init() - Progress manager initialization complete");
    CCLOG("  - Level 1: %s, %s", 
          _progressModel->isLevelCompleted(1) ? "completed" : "incomplete",
          _progressModel->isLevelUnlocked(1) ? "unlocked" : "locked");
    CCLOG("  - Level 2: %s, %s", 
          _progressModel->isLevelCompleted(2) ? "completed" : "incomplete",
          _progressModel->isLevelUnlocked(2) ? "unlocked" : "locked");
    CCLOG("  - Level 3: %s, %s", 
          _progressModel->isLevelCompleted(3) ? "completed" : "incomplete",
          _progressModel->isLevelUnlocked(3) ? "unlocked" : "locked");
    
    return true;
}

// ==================== 进度查询方法 ====================

bool LevelProgressManager::isLevelCompleted(int levelId) const
{
    if (!_progressModel) {
        CCLOG("LevelProgressManager::isLevelCompleted() - Error: _progressModel is nullptr");
        return false;
    }
    
    return _progressModel->isLevelCompleted(levelId);
}

bool LevelProgressManager::isLevelUnlocked(int levelId) const
{
    if (!_progressModel) {
        CCLOG("LevelProgressManager::isLevelUnlocked() - Error: _progressModel is nullptr");
        return false;
    }
    
    return _progressModel->isLevelUnlocked(levelId);
}

int LevelProgressManager::getMaxUnlockedLevel() const
{
    if (!_progressModel) {
        CCLOG("LevelProgressManager::getMaxUnlockedLevel() - Error: _progressModel is nullptr");
        return 1;  // Default return level 1
    }
    
    return _progressModel->getMaxUnlockedLevel();
}

// ==================== 进度更新方法 ====================

void LevelProgressManager::markLevelCompleted(int levelId)
{
    CCLOG("LevelProgressManager::markLevelCompleted() - Marking level %d as completed", levelId);
    
    if (!_progressModel) {
        CCLOG("LevelProgressManager::markLevelCompleted() - Error: _progressModel is nullptr");
        return;
    }
    
    // Set level as completed
    _progressModel->setLevelCompleted(levelId, true);
    
    // Auto-save progress
    bool saveSuccess = saveProgress();
    if (!saveSuccess) {
        CCLOG("LevelProgressManager::markLevelCompleted() - Warning: progress save failed");
    }
}

void LevelProgressManager::resetProgress()
{
    CCLOG("LevelProgressManager::resetProgress() - Resetting all level progress");
    
    if (!_progressModel) {
        CCLOG("LevelProgressManager::resetProgress() - Error: _progressModel is nullptr");
        return;
    }
    
    // Reset progress
    _progressModel->reset();
    
    // Auto-save progress
    bool saveSuccess = saveProgress();
    if (!saveSuccess) {
        CCLOG("LevelProgressManager::resetProgress() - Warning: progress save failed");
    }
}

// ==================== 持久化方法 ====================

bool LevelProgressManager::saveProgress()
{
    CCLOG("LevelProgressManager::saveProgress() - Starting progress save");
    
    if (!_progressModel) {
        CCLOG("LevelProgressManager::saveProgress() - Error: _progressModel is nullptr");
        return false;
    }
    
    // Serialize progress data
    std::string jsonString = _progressModel->toJson();
    
    // Write to file
    bool writeSuccess = FileUtils::getInstance()->writeStringToFile(jsonString, _saveFilePath);
    
    if (!writeSuccess) {
        CCLOG("LevelProgressManager::saveProgress() - Error: file write failed, path: %s", _saveFilePath.c_str());
        return false;
    }
    
    CCLOG("LevelProgressManager::saveProgress() - Progress saved successfully, path: %s", _saveFilePath.c_str());
    return true;
}

bool LevelProgressManager::loadProgress()
{
    CCLOG("LevelProgressManager::loadProgress() - Starting progress load");
    
    if (!_progressModel) {
        CCLOG("LevelProgressManager::loadProgress() - Error: _progressModel is nullptr");
        return false;
    }
    
    // Check if file exists
    if (!fileExists(_saveFilePath)) {
        CCLOG("LevelProgressManager::loadProgress() - Save file does not exist, path: %s", _saveFilePath.c_str());
        return false;
    }
    
    // Read file content
    std::string jsonString = FileUtils::getInstance()->getStringFromFile(_saveFilePath);
    
    if (jsonString.empty()) {
        CCLOG("LevelProgressManager::loadProgress() - Error: file read failed or file is empty, path: %s", _saveFilePath.c_str());
        return false;
    }
    
    // Deserialize progress data
    bool parseSuccess = _progressModel->fromJson(jsonString);
    
    if (!parseSuccess) {
        CCLOG("LevelProgressManager::loadProgress() - Error: JSON parsing failed");
        return false;
    }
    
    CCLOG("LevelProgressManager::loadProgress() - Progress loaded successfully");
    return true;
}

// ==================== 私有方法 ====================

std::string LevelProgressManager::getSaveFilePath() const
{
    // 获取可写路径
    std::string writablePath = FileUtils::getInstance()->getWritablePath();
    
    // 拼接文件名
    std::string filePath = writablePath + "level_progress.json";
    
    return filePath;
}

bool LevelProgressManager::fileExists(const std::string& path) const
{
    return FileUtils::getInstance()->isFileExist(path);
}
