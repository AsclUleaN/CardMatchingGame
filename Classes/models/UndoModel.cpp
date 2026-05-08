/**
 * UndoModel.cpp
 * 
 * UndoModel 类的实现
 */

#include "UndoModel.h"
#include <sstream>

// ============================================================================
// HandCardSelectionOperation 实现
// ============================================================================

HandCardSelectionOperation::HandCardSelectionOperation(
    int previousTopCardIndex,
    int newTopCardIndex,
    const CardModel& previousTopCard
)
    : _previousTopCardIndex(previousTopCardIndex)
    , _newTopCardIndex(newTopCardIndex)
    , _previousTopCard(previousTopCard)
{
}

HandCardSelectionOperation::HandCardSelectionOperation(const HandCardSelectionOperation& other)
    : _previousTopCardIndex(other._previousTopCardIndex)
    , _newTopCardIndex(other._newTopCardIndex)
    , _previousTopCard(other._previousTopCard)
{
}

HandCardSelectionOperation& HandCardSelectionOperation::operator=(const HandCardSelectionOperation& other) {
    if (this != &other) {
        _previousTopCardIndex = other._previousTopCardIndex;
        _newTopCardIndex = other._newTopCardIndex;
        _previousTopCard = other._previousTopCard;
    }
    return *this;
}

HandCardSelectionOperation::~HandCardSelectionOperation() {
    // 无需特殊清理
}

OperationType HandCardSelectionOperation::getType() const {
    return OT_HAND_CARD_SELECTION;
}

std::string HandCardSelectionOperation::getDescription() const {
    std::ostringstream oss;
    oss << "HandCardSelection: index " 
        << _previousTopCardIndex 
        << " -> " 
        << _newTopCardIndex;
    return oss.str();
}

int HandCardSelectionOperation::getPreviousTopCardIndex() const {
    return _previousTopCardIndex;
}

int HandCardSelectionOperation::getNewTopCardIndex() const {
    return _newTopCardIndex;
}

const CardModel& HandCardSelectionOperation::getPreviousTopCard() const {
    return _previousTopCard;
}

// ============================================================================
// TableCardMatchOperation 实现
// ============================================================================

TableCardMatchOperation::TableCardMatchOperation(
    const CardModel& matchedCard,
    int matchedCardIndex,
    const cocos2d::Vec2& matchedCardPosition,
    const CardModel& previousTopCard
)
    : _matchedCard(matchedCard)
    , _matchedCardIndex(matchedCardIndex)
    , _matchedCardPosition(matchedCardPosition)
    , _previousTopCard(previousTopCard)
{
}

TableCardMatchOperation::TableCardMatchOperation(const TableCardMatchOperation& other)
    : _matchedCard(other._matchedCard)
    , _matchedCardIndex(other._matchedCardIndex)
    , _matchedCardPosition(other._matchedCardPosition)
    , _previousTopCard(other._previousTopCard)
{
}

TableCardMatchOperation& TableCardMatchOperation::operator=(const TableCardMatchOperation& other) {
    if (this != &other) {
        _matchedCard = other._matchedCard;
        _matchedCardIndex = other._matchedCardIndex;
        _matchedCardPosition = other._matchedCardPosition;
        _previousTopCard = other._previousTopCard;
    }
    return *this;
}

TableCardMatchOperation::~TableCardMatchOperation() {
    // 无需特殊清理
}

OperationType TableCardMatchOperation::getType() const {
    return OT_TABLE_CARD_MATCH;
}

std::string TableCardMatchOperation::getDescription() const {
    std::ostringstream oss;
    
    // 获取花色符号
    std::string suitSymbol;
    switch (_matchedCard.getSuit()) {
        case CST_CLUBS:
            suitSymbol = "♣";
            break;
        case CST_DIAMONDS:
            suitSymbol = "♦";
            break;
        case CST_HEARTS:
            suitSymbol = "♥";
            break;
        case CST_SPADES:
            suitSymbol = "♠";
            break;
        default:
            suitSymbol = "?";
            break;
    }
    
    oss << "TableCardMatch: " 
        << suitSymbol 
        << CardModel::faceToString(_matchedCard.getFace())
        << " at index " 
        << _matchedCardIndex;
    
    return oss.str();
}

const CardModel& TableCardMatchOperation::getMatchedCard() const {
    return _matchedCard;
}

int TableCardMatchOperation::getMatchedCardIndex() const {
    return _matchedCardIndex;
}

cocos2d::Vec2 TableCardMatchOperation::getMatchedCardPosition() const {
    return _matchedCardPosition;
}

const CardModel& TableCardMatchOperation::getPreviousTopCard() const {
    return _previousTopCard;
}

// ============================================================================
// FlipOperation 实现
// ============================================================================

FlipOperation::FlipOperation(
    int previousTopCardIndex,
    const CardModel& previousTopCard,
    const CardModel& flippedCard,
    const cocos2d::Vec2& deckPosition
)
    : _previousTopCardIndex(previousTopCardIndex)
    , _previousTopCard(previousTopCard)
    , _flippedCard(flippedCard)
    , _deckPosition(deckPosition)
{
}

FlipOperation::FlipOperation(const FlipOperation& other)
    : _previousTopCardIndex(other._previousTopCardIndex)
    , _previousTopCard(other._previousTopCard)
    , _flippedCard(other._flippedCard)
    , _deckPosition(other._deckPosition)
{
}

FlipOperation& FlipOperation::operator=(const FlipOperation& other) {
    if (this != &other) {
        _previousTopCardIndex = other._previousTopCardIndex;
        _previousTopCard = other._previousTopCard;
        _flippedCard = other._flippedCard;
        _deckPosition = other._deckPosition;
    }
    return *this;
}

FlipOperation::~FlipOperation() {
    // 无需特殊清理
}

OperationType FlipOperation::getType() const {
    return OT_FLIP;
}

std::string FlipOperation::getDescription() const {
    std::ostringstream oss;
    
    // 获取花色符号
    std::string suitSymbol;
    switch (_flippedCard.getSuit()) {
        case CST_CLUBS:
            suitSymbol = "♣";
            break;
        case CST_DIAMONDS:
            suitSymbol = "♦";
            break;
        case CST_HEARTS:
            suitSymbol = "♥";
            break;
        case CST_SPADES:
            suitSymbol = "♠";
            break;
        default:
            suitSymbol = "?";
            break;
    }
    
    oss << "Flip: " 
        << suitSymbol 
        << CardModel::faceToString(_flippedCard.getFace())
        << " from deck";
    
    return oss.str();
}

int FlipOperation::getPreviousTopCardIndex() const {
    return _previousTopCardIndex;
}

const CardModel& FlipOperation::getPreviousTopCard() const {
    return _previousTopCard;
}

const CardModel& FlipOperation::getFlippedCard() const {
    return _flippedCard;
}

const cocos2d::Vec2& FlipOperation::getDeckPosition() const {
    return _deckPosition;
}
