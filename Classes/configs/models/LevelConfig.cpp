/**
 * LevelConfig.cpp
 * 
 * LevelConfig 类的实现
 */

#include "LevelConfig.h"

LevelConfig::LevelConfig()
    : _levelId(0)
    , _difficulty("medium")  // 默认难度为中等
{
}

LevelConfig::LevelConfig(int levelId)
    : _levelId(levelId)
    , _difficulty("medium")  // 默认难度为中等
{
}

LevelConfig::LevelConfig(const LevelConfig& other)
    : _levelId(other._levelId)
    , _playfieldCards(other._playfieldCards)
    , _stackCards(other._stackCards)
    , _deckCards(other._deckCards)
    , _difficulty(other._difficulty)
{
}

LevelConfig& LevelConfig::operator=(const LevelConfig& other) {
    if (this != &other) {
        _levelId = other._levelId;
        _playfieldCards = other._playfieldCards;
        _stackCards = other._stackCards;
        _deckCards = other._deckCards;
        _difficulty = other._difficulty;
    }
    return *this;
}

LevelConfig::~LevelConfig() {
    // 无需特殊清理
}

int LevelConfig::getLevelId() const {
    return _levelId;
}

void LevelConfig::setLevelId(int levelId) {
    _levelId = levelId;
}

const std::vector<CardConfig>& LevelConfig::getPlayfieldCards() const {
    return _playfieldCards;
}

const std::vector<CardConfig>& LevelConfig::getStackCards() const {
    return _stackCards;
}

const std::vector<CardConfig>& LevelConfig::getDeckCards() const {
    return _deckCards;
}

void LevelConfig::addPlayfieldCard(const CardConfig& cardConfig) {
    _playfieldCards.push_back(cardConfig);
}

void LevelConfig::addStackCard(const CardConfig& cardConfig) {
    _stackCards.push_back(cardConfig);
}

void LevelConfig::addDeckCard(const CardConfig& cardConfig) {
    _deckCards.push_back(cardConfig);
}

void LevelConfig::clear() {
    _playfieldCards.clear();
    _stackCards.clear();
    _deckCards.clear();
}

size_t LevelConfig::getPlayfieldCardCount() const {
    return _playfieldCards.size();
}

size_t LevelConfig::getStackCardCount() const {
    return _stackCards.size();
}

size_t LevelConfig::getDeckCardCount() const {
    return _deckCards.size();
}

std::string LevelConfig::getDifficulty() const {
    return _difficulty;
}

void LevelConfig::setDifficulty(const std::string& difficulty) {
    _difficulty = difficulty;
}
