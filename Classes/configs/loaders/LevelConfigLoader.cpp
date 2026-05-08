/**
 * LevelConfigLoader.cpp
 * 
 * LevelConfigLoader 类的实现
 */

#include "LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/document.h"
#include "json/stringbuffer.h"
#include <sstream>
#include <map>
#include <cmath>

USING_NS_CC;

std::string LevelConfigLoader::getConfigFilePath(int levelId) {
    std::ostringstream oss;
    oss << "configs/level_" << levelId << ".json";
    return oss.str();
}

LevelConfig* LevelConfigLoader::loadLevelConfig(int levelId) {
    // 获取配置文件路径
    std::string filePath = getConfigFilePath(levelId);
    
    // 读取文件内容
    std::string fileContent = FileUtils::getInstance()->getStringFromFile(filePath);
    
    if (fileContent.empty()) {
        CCLOG("LevelConfigLoader::loadLevelConfig - Failed to load file: %s", filePath.c_str());
        return nullptr;
    }
    
    // 解析 JSON
    rapidjson::Document document;
    document.Parse(fileContent.c_str());
    
    if (document.HasParseError()) {
        CCLOG("LevelConfigLoader::loadLevelConfig - JSON parse error at offset %zu: %d",
              document.GetErrorOffset(),
              document.GetParseError());
        return nullptr;
    }
    
    // 解析 JSON 文档并生成 LevelConfig
    LevelConfig* config = parseJsonDocument(document);
    
    if (config == nullptr) {
        CCLOG("LevelConfigLoader::loadLevelConfig - Failed to parse JSON document");
        return nullptr;
    }
    
    // 验证叠放位置的有效性
    if (!validateStackPositions(*config)) {
        CCLOG("LevelConfigLoader::loadLevelConfig - Stack position validation failed");
        delete config;
        return nullptr;
    }
    
    CCLOG("LevelConfigLoader::loadLevelConfig - Successfully loaded level %d", levelId);
    return config;
}

LevelConfig* LevelConfigLoader::parseJsonDocument(const rapidjson::Document& document) {
    // 检查必需字段
    if (!document.HasMember("levelId") || !document["levelId"].IsInt()) {
        CCLOG("LevelConfigLoader::parseJsonDocument - Missing or invalid 'levelId' field");
        return nullptr;
    }
    
    int levelId = document["levelId"].GetInt();
    LevelConfig* config = new LevelConfig(levelId);
    
    // 解析 playfield 数组
    if (document.HasMember("playfield") && document["playfield"].IsArray()) {
        if (!parseCardsArray(document["playfield"], *config, true)) {
            delete config;
            return nullptr;
        }
    } else {
        CCLOG("LevelConfigLoader::parseJsonDocument - Warning: 'playfield' array not found or invalid");
    }
    
    // 解析 stack 数组
    if (document.HasMember("stack") && document["stack"].IsArray()) {
        if (!parseCardsArray(document["stack"], *config, false)) {
            delete config;
            return nullptr;
        }
    } else {
        CCLOG("LevelConfigLoader::parseJsonDocument - Warning: 'stack' array not found or invalid");
    }
    
    // 解析 deck 数组（可选）
    if (document.HasMember("deck") && document["deck"].IsArray()) {
        const rapidjson::Value& deckArray = document["deck"];
        for (rapidjson::SizeType i = 0; i < deckArray.Size(); i++) {
            const rapidjson::Value& cardObj = deckArray[i];
            
            if (!cardObj.IsObject()) {
                CCLOG("LevelConfigLoader::parseJsonDocument - Warning: Deck card at index %u is not an object", i);
                continue;
            }
            
            if (!cardObj.HasMember("suit") || !cardObj["suit"].IsString() ||
                !cardObj.HasMember("face") || !cardObj["face"].IsString() ||
                !cardObj.HasMember("position") || !cardObj["position"].IsObject()) {
                CCLOG("LevelConfigLoader::parseJsonDocument - Warning: Deck card at index %u has invalid fields", i);
                continue;
            }
            
            std::string suitStr = cardObj["suit"].GetString();
            CardSuitType suit = parseSuit(suitStr);
            if (suit == CST_NONE) {
                CCLOG("LevelConfigLoader::parseJsonDocument - Warning: Invalid suit '%s' in deck at index %u", suitStr.c_str(), i);
                continue;
            }
            
            std::string faceStr = cardObj["face"].GetString();
            CardFaceType face = parseFace(faceStr);
            if (face == CFT_NONE) {
                CCLOG("LevelConfigLoader::parseJsonDocument - Warning: Invalid face '%s' in deck at index %u", faceStr.c_str(), i);
                continue;
            }
            
            const rapidjson::Value& posObj = cardObj["position"];
            if (!posObj.HasMember("x") || !posObj["x"].IsNumber() ||
                !posObj.HasMember("y") || !posObj["y"].IsNumber()) {
                CCLOG("LevelConfigLoader::parseJsonDocument - Warning: Invalid position in deck at index %u", i);
                continue;
            }
            
            float x = static_cast<float>(posObj["x"].GetDouble());
            float y = static_cast<float>(posObj["y"].GetDouble());
            Vec2 position(x, y);
            
            CardConfig cardConfig(suit, face, position);
            config->addDeckCard(cardConfig);
        }
        CCLOG("LevelConfigLoader::parseJsonDocument - Parsed %zu deck cards", config->getDeckCardCount());
    } else {
        CCLOG("LevelConfigLoader::parseJsonDocument - Info: 'deck' array not found (optional)");
    }
    
    // 解析 difficulty 字段
    if (document.HasMember("difficulty") && document["difficulty"].IsString()) {
        std::string difficulty = document["difficulty"].GetString();
        
        // 验证 difficulty 字段的有效性
        if (difficulty == "easy" || difficulty == "medium" || difficulty == "hard") {
            config->setDifficulty(difficulty);
            CCLOG("LevelConfigLoader::parseJsonDocument - Difficulty set to: %s", difficulty.c_str());
        } else {
            CCLOG("LevelConfigLoader::parseJsonDocument - Warning: Invalid difficulty '%s', using default 'medium'", 
                  difficulty.c_str());
            config->setDifficulty("medium");
        }
    } else {
        CCLOG("LevelConfigLoader::parseJsonDocument - Warning: 'difficulty' field not found, using default 'medium'");
        config->setDifficulty("medium");
    }
    
    return config;
}

bool LevelConfigLoader::parseCardsArray(
    const rapidjson::Value& cardsArray,
    LevelConfig& config,
    bool isPlayfield
) {
    for (rapidjson::SizeType i = 0; i < cardsArray.Size(); i++) {
        const rapidjson::Value& cardObj = cardsArray[i];
        
        // 检查必需字段
        if (!cardObj.IsObject()) {
            CCLOG("LevelConfigLoader::parseCardsArray - Card at index %u is not an object", i);
            return false;
        }
        
        if (!cardObj.HasMember("suit") || !cardObj["suit"].IsString()) {
            CCLOG("LevelConfigLoader::parseCardsArray - Card at index %u missing 'suit' field", i);
            return false;
        }
        
        if (!cardObj.HasMember("face") || !cardObj["face"].IsString()) {
            CCLOG("LevelConfigLoader::parseCardsArray - Card at index %u missing 'face' field", i);
            return false;
        }
        
        if (!cardObj.HasMember("position") || !cardObj["position"].IsObject()) {
            CCLOG("LevelConfigLoader::parseCardsArray - Card at index %u missing 'position' field", i);
            return false;
        }
        
        // 解析花色
        std::string suitStr = cardObj["suit"].GetString();
        CardSuitType suit = parseSuit(suitStr);
        if (suit == CST_NONE) {
            CCLOG("LevelConfigLoader::parseCardsArray - Invalid suit '%s' at index %u", suitStr.c_str(), i);
            return false;
        }
        
        // 解析点数
        std::string faceStr = cardObj["face"].GetString();
        CardFaceType face = parseFace(faceStr);
        if (face == CFT_NONE) {
            CCLOG("LevelConfigLoader::parseCardsArray - Invalid face '%s' at index %u", faceStr.c_str(), i);
            return false;
        }
        
        // 解析位置
        const rapidjson::Value& posObj = cardObj["position"];
        if (!posObj.HasMember("x") || !posObj["x"].IsNumber() ||
            !posObj.HasMember("y") || !posObj["y"].IsNumber()) {
            CCLOG("LevelConfigLoader::parseCardsArray - Invalid position at index %u", i);
            return false;
        }
        
        float x = static_cast<float>(posObj["x"].GetDouble());
        float y = static_cast<float>(posObj["y"].GetDouble());
        Vec2 position(x, y);
        
        // 创建卡牌配置并添加到 LevelConfig
        CardConfig cardConfig(suit, face, position);
        
        if (isPlayfield) {
            config.addPlayfieldCard(cardConfig);
        } else {
            config.addStackCard(cardConfig);
        }
    }
    
    return true;
}

CardSuitType LevelConfigLoader::parseSuit(const std::string& suitStr) {
    if (suitStr == "clubs") {
        return CST_CLUBS;
    } else if (suitStr == "diamonds") {
        return CST_DIAMONDS;
    } else if (suitStr == "hearts") {
        return CST_HEARTS;
    } else if (suitStr == "spades") {
        return CST_SPADES;
    } else {
        return CST_NONE;
    }
}

CardFaceType LevelConfigLoader::parseFace(const std::string& faceStr) {
    if (faceStr == "A") {
        return CFT_ACE;
    } else if (faceStr == "2") {
        return CFT_TWO;
    } else if (faceStr == "3") {
        return CFT_THREE;
    } else if (faceStr == "4") {
        return CFT_FOUR;
    } else if (faceStr == "5") {
        return CFT_FIVE;
    } else if (faceStr == "6") {
        return CFT_SIX;
    } else if (faceStr == "7") {
        return CFT_SEVEN;
    } else if (faceStr == "8") {
        return CFT_EIGHT;
    } else if (faceStr == "9") {
        return CFT_NINE;
    } else if (faceStr == "10") {
        return CFT_TEN;
    } else if (faceStr == "J") {
        return CFT_JACK;
    } else if (faceStr == "Q") {
        return CFT_QUEEN;
    } else if (faceStr == "K") {
        return CFT_KING;
    } else {
        return CFT_NONE;
    }
}

bool LevelConfigLoader::validateStackPositions(const LevelConfig& config) {
    const std::vector<CardConfig>& playfieldCards = config.getPlayfieldCards();
    
    // 使用 map 存储每个 X 坐标对应的 Y 坐标
    // key: X 坐标, value: pair<Y 坐标, 第一次出现的索引>
    std::map<float, std::pair<float, size_t>> xToYMap;
    
    for (size_t i = 0; i < playfieldCards.size(); ++i) {
        const CardConfig& card = playfieldCards[i];
        float x = card.position.x;
        float y = card.position.y;
        
        // 检查这个 X 坐标是否已经出现过
        auto it = xToYMap.find(x);
        if (it != xToYMap.end()) {
            // 如果已经出现过，检查 Y 坐标是否一致
            float existingY = it->second.first;
            size_t firstIndex = it->second.second;
            
            if (std::abs(y - existingY) > 0.01f) {  // 使用浮点数比较容差
                CCLOG("LevelConfigLoader::validateStackPositions - Invalid stack at position (%.1f, %.1f): "
                      "card at index %zu has mismatched Y coordinate %.1f (first card at index %zu has Y=%.1f)",
                      x, existingY, i, y, firstIndex, existingY);
                return false;
            }
        } else {
            // 第一次出现这个 X 坐标，记录它的 Y 坐标和索引
            xToYMap[x] = std::make_pair(y, i);
        }
    }
    
    return true;
}
