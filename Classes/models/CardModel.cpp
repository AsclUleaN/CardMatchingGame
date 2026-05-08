/**
 * CardModel.cpp
 * 
 * CardModel 类的实现
 */

#include "CardModel.h"
#include <sstream>
#include <ctime>
#include <cmath>

// 静态计数器，用于生成唯一ID
static unsigned int kCardCounter = 0;

std::string CardModel::generateId(CardSuitType suit, CardFaceType face) {
    std::ostringstream oss;
    oss << suitToString(suit) << "_" 
        << faceToString(face) << "_" 
        << static_cast<unsigned long>(time(nullptr)) << "_"
        << kCardCounter++;
    return oss.str();
}

CardModel::CardModel(CardSuitType suit, CardFaceType face)
    : _suit(suit)
    , _face(face)
    , _id(generateId(suit, face))
{
}

CardModel::CardModel(const CardModel& other)
    : _id(other._id)
    , _suit(other._suit)
    , _face(other._face)
{
}

CardModel& CardModel::operator=(const CardModel& other) {
    if (this != &other) {
        _id = other._id;
        _suit = other._suit;
        _face = other._face;
    }
    return *this;
}

CardModel::~CardModel() {
    // 无需特殊清理
}

std::string CardModel::getId() const {
    return _id;
}

CardSuitType CardModel::getSuit() const {
    return _suit;
}

CardFaceType CardModel::getFace() const {
    return _face;
}

bool CardModel::canMatchWith(const CardModel& other) const {
    // 获取两张卡牌的点数值
    int thisValue = faceToValue(_face);
    int otherValue = faceToValue(other._face);
    
    // 判断点数差的绝对值是否为1
    int diff = std::abs(thisValue - otherValue);
    return diff == 1;
}

bool CardModel::equals(const CardModel& other) const {
    return _id == other._id;
}

CardModel CardModel::clone() const {
    CardModel cloned(*this);
    // 保持相同的ID以维护卡牌身份
    return cloned;
}

std::string CardModel::suitToString(CardSuitType suit) {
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

std::string CardModel::faceToString(CardFaceType face) {
    switch (face) {
        case CFT_ACE:
            return "A";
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
            return "J";
        case CFT_QUEEN:
            return "Q";
        case CFT_KING:
            return "K";
        default:
            return "?";
    }
}

int CardModel::faceToValue(CardFaceType face) {
    // CFT_ACE = 0, 对应值为 1
    // CFT_TWO = 1, 对应值为 2
    // ...
    // CFT_KING = 12, 对应值为 13
    return static_cast<int>(face) + 1;
}
