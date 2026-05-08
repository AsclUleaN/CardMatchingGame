/**
 * CardResConfig.cpp
 * 
 * CardResConfig 类的实现
 */

#include "CardResConfig.h"
#include <sstream>

// 默认卡牌尺寸（像素）
static const float kDefaultCardWidth = 120.0f;
static const float kDefaultCardHeight = 168.0f;
static const char* kDefaultCardDir = "cards/";

CardResConfig::CardResConfig()
    : _cardWidth(kDefaultCardWidth)
    , _cardHeight(kDefaultCardHeight)
    , _cardDir(kDefaultCardDir)
{
}

CardResConfig::CardResConfig(float cardWidth, float cardHeight, const std::string& cardDir)
    : _cardWidth(cardWidth)
    , _cardHeight(cardHeight)
    , _cardDir(cardDir)
{
    // 确保目录路径以 '/' 结尾
    if (!_cardDir.empty() && _cardDir[_cardDir.length() - 1] != '/') {
        _cardDir += '/';
    }
}

CardResConfig::CardResConfig(const CardResConfig& other)
    : _cardWidth(other._cardWidth)
    , _cardHeight(other._cardHeight)
    , _cardDir(other._cardDir)
{
}

CardResConfig& CardResConfig::operator=(const CardResConfig& other) {
    if (this != &other) {
        _cardWidth = other._cardWidth;
        _cardHeight = other._cardHeight;
        _cardDir = other._cardDir;
    }
    return *this;
}

CardResConfig::~CardResConfig() {
    // 无需特殊清理
}

float CardResConfig::getCardWidth() const {
    return _cardWidth;
}

float CardResConfig::getCardHeight() const {
    return _cardHeight;
}

cocos2d::Size CardResConfig::getCardSize() const {
    return cocos2d::Size(_cardWidth, _cardHeight);
}

std::string CardResConfig::getCardTexturePath(CardSuitType suit, CardFaceType face) const {
    std::ostringstream oss;
    oss << _cardDir << suitToString(suit) << "_" << faceToString(face) << ".png";
    return oss.str();
}

std::string CardResConfig::getCardBackTexturePath() const {
    std::ostringstream oss;
    oss << _cardDir << "back.png";
    return oss.str();
}

void CardResConfig::setCardWidth(float width) {
    _cardWidth = width;
}

void CardResConfig::setCardHeight(float height) {
    _cardHeight = height;
}

void CardResConfig::setCardDir(const std::string& cardDir) {
    _cardDir = cardDir;
    
    // 确保目录路径以 '/' 结尾
    if (!_cardDir.empty() && _cardDir[_cardDir.length() - 1] != '/') {
        _cardDir += '/';
    }
}

std::string CardResConfig::suitToString(CardSuitType suit) const {
    switch (suit) {
        case CST_CLUBS:
            return "clubs";
        case CST_DIAMONDS:
            return "diamonds";
        case CST_HEARTS:
            return "hearts";
        case CST_SPADES:
            return "spades";
        default:
            return "unknown";
    }
}

std::string CardResConfig::faceToString(CardFaceType face) const {
    switch (face) {
        case CFT_ACE:
            return "ace";
        case CFT_TWO:
            return "2";
        case CFT_THREE:
            return "3";
        case CFT_FOUR:
            return "4";
        case CFT_FIVE:
            return "5";
        case CFT_SIX:
            return "6";
        case CFT_SEVEN:
            return "7";
        case CFT_EIGHT:
            return "8";
        case CFT_NINE:
            return "9";
        case CFT_TEN:
            return "10";
        case CFT_JACK:
            return "jack";
        case CFT_QUEEN:
            return "queen";
        case CFT_KING:
            return "king";
        default:
            return "unknown";
    }
}
