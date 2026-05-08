/**
 * LevelProgressModel.cpp
 * 
 * LevelProgressModel 类的实现
 */

#include "LevelProgressModel.h"
#include "cocos2d.h"
#include "json/document.h"
#include "json/writer.h"
#include "json/stringbuffer.h"

USING_NS_CC;

// ==================== 构造函数和析构函数 ====================

LevelProgressModel::LevelProgressModel()
    : _completedLevels(3, false)  // Initialize 3 levels, all marked as incomplete
{
    CCLOG("LevelProgressModel::LevelProgressModel() - Level progress model created");
}

LevelProgressModel::~LevelProgressModel()
{
    CCLOG("LevelProgressModel::~LevelProgressModel() - Level progress model destroyed");
}

// ==================== 查询方法 ====================

bool LevelProgressModel::isLevelCompleted(int levelId) const
{
    // Check if levelId is within valid range (1-3)
    if (levelId < 1 || levelId > 3) {
        CCLOG("LevelProgressModel::isLevelCompleted() - Warning: levelId out of range: %d", levelId);
        return false;
    }
    
    // Convert levelId to array index (levelId 1 corresponds to index 0)
    int index = levelId - 1;
    return _completedLevels[index];
}

bool LevelProgressModel::isLevelUnlocked(int levelId) const
{
    // Check if levelId is within valid range (1-3)
    if (levelId < 1 || levelId > 3) {
        CCLOG("LevelProgressModel::isLevelUnlocked() - Warning: levelId out of range: %d", levelId);
        return false;
    }
    
    // TEMPORARY: Unlock all levels for testing
    // TODO: Remove this after testing and restore original logic
    return true;
    
    // Original logic (commented out for testing):
    // // Level 1 is always unlocked
    // if (levelId == 1) {
    //     return true;
    // }
    // 
    // // Level N+1 is unlocked after level N is completed
    // return isLevelCompleted(levelId - 1);
}

int LevelProgressModel::getMaxUnlockedLevel() const
{
    // Check starting from level 1
    for (int levelId = 1; levelId <= 3; levelId++) {
        // If current level is not unlocked, return previous level number
        if (!isLevelUnlocked(levelId)) {
            return levelId - 1;
        }
    }
    
    // All levels are unlocked, return 3
    return 3;
}

// ==================== 修改方法 ====================

void LevelProgressModel::setLevelCompleted(int levelId, bool completed)
{
    // Check if levelId is within valid range (1-3)
    if (levelId < 1 || levelId > 3) {
        CCLOG("LevelProgressModel::setLevelCompleted() - Warning: levelId out of range: %d", levelId);
        return;
    }
    
    // Convert levelId to array index (levelId 1 corresponds to index 0)
    int index = levelId - 1;
    _completedLevels[index] = completed;
    
    CCLOG("LevelProgressModel::setLevelCompleted() - Level %d completion status set to: %s", 
          levelId, completed ? "completed" : "incomplete");
}

void LevelProgressModel::reset()
{
    // Mark all levels as incomplete
    for (size_t i = 0; i < _completedLevels.size(); i++) {
        _completedLevels[i] = false;
    }
    
    CCLOG("LevelProgressModel::reset() - All level progress has been reset");
}

// ==================== 序列化方法 ====================

std::string LevelProgressModel::toJson() const
{
    // Create JSON document
    rapidjson::Document document;
    document.SetObject();
    rapidjson::Document::AllocatorType& allocator = document.GetAllocator();
    
    // Create completedLevels array
    rapidjson::Value completedLevelsArray(rapidjson::kArrayType);
    for (size_t i = 0; i < _completedLevels.size(); i++) {
        completedLevelsArray.PushBack(_completedLevels[i], allocator);
    }
    
    // Add completedLevels field to document
    document.AddMember("completedLevels", completedLevelsArray, allocator);
    
    // Convert JSON document to string
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    document.Accept(writer);
    
    std::string jsonString = buffer.GetString();
    CCLOG("LevelProgressModel::toJson() - JSON serialization successful: %s", jsonString.c_str());
    
    return jsonString;
}

bool LevelProgressModel::fromJson(const std::string& json)
{
    CCLOG("LevelProgressModel::fromJson() - Starting JSON parsing: %s", json.c_str());
    
    // Parse JSON string
    rapidjson::Document document;
    document.Parse(json.c_str());
    
    // Check if parsing was successful
    if (document.HasParseError()) {
        CCLOG("LevelProgressModel::fromJson() - JSON parse error, offset: %zu, error code: %d",
              document.GetErrorOffset(),
              document.GetParseError());
        return false;
    }
    
    // Check if completedLevels field exists and is an array
    if (!document.HasMember("completedLevels") || !document["completedLevels"].IsArray()) {
        CCLOG("LevelProgressModel::fromJson() - Error: missing 'completedLevels' field or field is not an array");
        return false;
    }
    
    const rapidjson::Value& completedLevelsArray = document["completedLevels"];
    
    // Check if array length is 3
    if (completedLevelsArray.Size() != 3) {
        CCLOG("LevelProgressModel::fromJson() - Error: completedLevels array length is not 3, actual length: %u",
              completedLevelsArray.Size());
        return false;
    }
    
    // Parse array elements
    std::vector<bool> tempCompletedLevels;
    for (rapidjson::SizeType i = 0; i < completedLevelsArray.Size(); i++) {
        if (!completedLevelsArray[i].IsBool()) {
            CCLOG("LevelProgressModel::fromJson() - Error: completedLevels[%u] is not a boolean", i);
            return false;
        }
        tempCompletedLevels.push_back(completedLevelsArray[i].GetBool());
    }
    
    // Parsing successful, update member variables
    _completedLevels = tempCompletedLevels;
    
    CCLOG("LevelProgressModel::fromJson() - JSON parsing successful");
    CCLOG("  - Level 1: %s", _completedLevels[0] ? "completed" : "incomplete");
    CCLOG("  - Level 2: %s", _completedLevels[1] ? "completed" : "incomplete");
    CCLOG("  - Level 3: %s", _completedLevels[2] ? "completed" : "incomplete");
    
    return true;
}
