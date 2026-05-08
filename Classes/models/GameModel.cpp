/**
 * GameModel.cpp
 * 
 * GameModel 类的实现
 */

#include "GameModel.h"
#include <sstream>

GameModel::GameModel()
    : _topCardIndex(-1)
{
}

GameModel::GameModel(const GameModel& other)
    : _playfieldCards(other._playfieldCards)
    , _playfieldPositions(other._playfieldPositions)
    , _stackCards(other._stackCards)
    , _topCardIndex(other._topCardIndex)
    , _deckCards(other._deckCards)
{
}

GameModel& GameModel::operator=(const GameModel& other) {
    if (this != &other) {
        _playfieldCards = other._playfieldCards;
        _playfieldPositions = other._playfieldPositions;
        _stackCards = other._stackCards;
        _topCardIndex = other._topCardIndex;
        _deckCards = other._deckCards;
    }
    return *this;
}

GameModel::~GameModel() {
    // 无需特殊清理
}

// ==================== 查询方法 ====================

CardModel* GameModel::getTopCard() {
    if (_topCardIndex >= 0 && _topCardIndex < static_cast<int>(_stackCards.size())) {
        return &_stackCards[_topCardIndex];
    }
    return nullptr;
}

const CardModel* GameModel::getTopCard() const {
    if (_topCardIndex >= 0 && _topCardIndex < static_cast<int>(_stackCards.size())) {
        return &_stackCards[_topCardIndex];
    }
    return nullptr;
}

CardModel* GameModel::getPlayfieldCard(int index) {
    if (index >= 0 && index < static_cast<int>(_playfieldCards.size())) {
        return &_playfieldCards[index];
    }
    return nullptr;
}

const CardModel* GameModel::getPlayfieldCard(int index) const {
    if (index >= 0 && index < static_cast<int>(_playfieldCards.size())) {
        return &_playfieldCards[index];
    }
    return nullptr;
}

CardModel* GameModel::getStackCard(int index) {
    if (index >= 0 && index < static_cast<int>(_stackCards.size())) {
        return &_stackCards[index];
    }
    return nullptr;
}

const CardModel* GameModel::getStackCard(int index) const {
    if (index >= 0 && index < static_cast<int>(_stackCards.size())) {
        return &_stackCards[index];
    }
    return nullptr;
}

const std::vector<CardModel>& GameModel::getPlayfieldCards() const {
    return _playfieldCards;
}

const std::vector<cocos2d::Vec2>& GameModel::getPlayfieldPositions() const {
    return _playfieldPositions;
}

const std::vector<CardModel>& GameModel::getStackCards() const {
    return _stackCards;
}

int GameModel::getTopCardIndex() const {
    return _topCardIndex;
}

int GameModel::getTopPlayfieldCardIndex() const {
    int count = static_cast<int>(_playfieldCards.size());
    return count > 0 ? count - 1 : -1;
}

// ==================== 牌堆操作方法 ====================

CardModel* GameModel::getDeckTopCard() {
    if (_deckCards.empty()) {
        return nullptr;
    }
    
    int topIndex = static_cast<int>(_deckCards.size()) - 1;
    if (topIndex < 0 || topIndex >= static_cast<int>(_deckCards.size())) {
        CCLOG("GameModel::getDeckTopCard: Invalid index");
        return nullptr;
    }
    
    return &_deckCards[topIndex];
}

const CardModel* GameModel::getDeckTopCard() const {
    if (_deckCards.empty()) {
        return nullptr;
    }
    
    int topIndex = static_cast<int>(_deckCards.size()) - 1;
    if (topIndex < 0 || topIndex >= static_cast<int>(_deckCards.size())) {
        CCLOG("GameModel::getDeckTopCard: Invalid index");
        return nullptr;
    }
    
    return &_deckCards[topIndex];
}

bool GameModel::removeDeckTopCard() {
    if (_deckCards.empty()) {
        CCLOG("GameModel::removeDeckTopCard: Deck is empty");
        return false;
    }
    
    _deckCards.pop_back();
    CCLOG("GameModel::removeDeckTopCard: Removed top card, remaining count: %d", 
          static_cast<int>(_deckCards.size()));
    return true;
}

void GameModel::addCardToDeckTop(const CardModel& card) {
    _deckCards.push_back(card);
    CCLOG("GameModel::addCardToDeckTop: Added card to deck top, new count: %d", 
          static_cast<int>(_deckCards.size()));
}

int GameModel::getDeckCardCount() const {
    return static_cast<int>(_deckCards.size());
}

const std::vector<CardModel>& GameModel::getDeckCards() const {
    return _deckCards;
}

// ==================== 状态判断方法 ====================

bool GameModel::isStackCardSelectable(int index) const {
    // 手牌可选择条件：
    // 1. 索引有效
    // 2. 不是当前顶部牌
    return (index >= 0 && 
            index < static_cast<int>(_stackCards.size()) && 
            index != _topCardIndex);
}

bool GameModel::isPlayfieldCardMatchable(int index) const {
    // 获取桌面牌
    const CardModel* playfieldCard = getPlayfieldCard(index);
    if (!playfieldCard) {
        return false;
    }
    
    // 获取顶部牌
    const CardModel* topCard = getTopCard();
    if (!topCard) {
        return false;
    }
    
    // 检查这张牌是否是其牌堆的顶牌
    // 顶牌的定义：在同一牌堆（相同 X 坐标）中，没有其他牌在它之后
    if (index < 0 || index >= static_cast<int>(_playfieldCards.size())) {
        return false;
    }
    
    float cardX = _playfieldPositions[index].x;
    
    // 检查是否有其他牌在同一牌堆且在这张牌之后
    for (int i = index + 1; i < static_cast<int>(_playfieldCards.size()); ++i) {
        if (_playfieldPositions[i].x == cardX) {
            // 找到了在同一牌堆中位于这张牌之后的牌
            // 说明当前牌不是顶牌，不能匹配
            return false;
        }
    }
    
    // 这张牌是其牌堆的顶牌，检查是否可以与手牌顶牌匹配
    // 判断是否可匹配（点数差为1）
    return topCard->canMatchWith(*playfieldCard);
}

// ==================== 状态修改方法 ====================

void GameModel::replaceTopCard(const CardModel& newCard) {
    // 如果有当前顶部牌，先移除它
    if (_topCardIndex >= 0 && _topCardIndex < static_cast<int>(_stackCards.size())) {
        _stackCards.erase(_stackCards.begin() + _topCardIndex);
        CCLOG("GameModel::replaceTopCard - Removed old top card at index %d", _topCardIndex);
    }
    
    // 将新卡牌添加到手牌堆末尾
    _stackCards.push_back(newCard);
    
    // 更新顶部牌索引为新卡牌的索引
    _topCardIndex = static_cast<int>(_stackCards.size()) - 1;
    
    CCLOG("GameModel::replaceTopCard - New top card added at index %d", _topCardIndex);
}

bool GameModel::removePlayfieldCard(int index) {
    // 检查索引有效性
    if (index < 0 || index >= static_cast<int>(_playfieldCards.size())) {
        return false;
    }
    
    // 移除桌面牌
    _playfieldCards.erase(_playfieldCards.begin() + index);
    
    // 移除对应的位置信息
    if (index < static_cast<int>(_playfieldPositions.size())) {
        _playfieldPositions.erase(_playfieldPositions.begin() + index);
    }
    
    return true;
}

void GameModel::setTopCardIndex(int index) {
    _topCardIndex = index;
}

void GameModel::addPlayfieldCard(const CardModel& card, const cocos2d::Vec2& position) {
    _playfieldCards.push_back(card);
    _playfieldPositions.push_back(position);
}

void GameModel::insertPlayfieldCard(int index, const CardModel& card, const cocos2d::Vec2& position) {
    // 检查索引有效性
    if (index < 0 || index > static_cast<int>(_playfieldCards.size())) {
        // 如果索引无效，添加到末尾
        addPlayfieldCard(card, position);
        return;
    }
    
    // 在指定位置插入卡牌
    _playfieldCards.insert(_playfieldCards.begin() + index, card);
    _playfieldPositions.insert(_playfieldPositions.begin() + index, position);
}

void GameModel::addStackCard(const CardModel& card) {
    _stackCards.push_back(card);
}

bool GameModel::removeLastStackCard() {
    if (_stackCards.empty()) {
        return false;
    }
    
    _stackCards.pop_back();
    
    // 如果移除的是顶部牌，需要调整顶部牌索引
    if (_topCardIndex >= static_cast<int>(_stackCards.size())) {
        _topCardIndex = static_cast<int>(_stackCards.size()) - 1;
    }
    
    return true;
}

bool GameModel::replaceStackCard(int index, const CardModel& newCard) {
    // 检查索引有效性
    if (index < 0 || index >= static_cast<int>(_stackCards.size())) {
        CCLOG("GameModel::replaceStackCard - Invalid index: %d (size: %zu)", index, _stackCards.size());
        return false;
    }
    
    // 替换指定索引的卡牌
    _stackCards[index] = newCard;
    
    CCLOG("GameModel::replaceStackCard - Replaced card at index %d", index);
    return true;
}

void GameModel::clear() {
    _playfieldCards.clear();
    _playfieldPositions.clear();
    _stackCards.clear();
    _deckCards.clear();
    _topCardIndex = -1;
}

// ==================== 序列化支持（预留接口）====================

std::string GameModel::toJson() const {
    // TODO: 实现 JSON 序列化
    // 这里提供一个简单的实现框架
    std::ostringstream oss;
    oss << "{";
    
    // 序列化顶部牌索引
    oss << "\"topCardIndex\":" << _topCardIndex << ",";
    
    // 序列化桌面牌
    oss << "\"playfieldCards\":[";
    for (size_t i = 0; i < _playfieldCards.size(); ++i) {
        if (i > 0) oss << ",";
        const CardModel& card = _playfieldCards[i];
        oss << "{";
        oss << "\"suit\":" << static_cast<int>(card.getSuit()) << ",";
        oss << "\"face\":" << static_cast<int>(card.getFace());
        oss << "}";
    }
    oss << "],";
    
    // 序列化桌面牌位置
    oss << "\"playfieldPositions\":[";
    for (size_t i = 0; i < _playfieldPositions.size(); ++i) {
        if (i > 0) oss << ",";
        const cocos2d::Vec2& pos = _playfieldPositions[i];
        oss << "{";
        oss << "\"x\":" << pos.x << ",";
        oss << "\"y\":" << pos.y;
        oss << "}";
    }
    oss << "],";
    
    // 序列化手牌堆
    oss << "\"stackCards\":[";
    for (size_t i = 0; i < _stackCards.size(); ++i) {
        if (i > 0) oss << ",";
        const CardModel& card = _stackCards[i];
        oss << "{";
        oss << "\"suit\":" << static_cast<int>(card.getSuit()) << ",";
        oss << "\"face\":" << static_cast<int>(card.getFace());
        oss << "}";
    }
    oss << "]";
    
    oss << "}";
    return oss.str();
}

bool GameModel::fromJson(const std::string& json) {
    // TODO: 实现 JSON 反序列化
    // 这里需要使用 JSON 解析库（如 RapidJSON）
    // 当前提供一个占位实现
    
    // 清空当前数据
    clear();
    
    // 解析 JSON 并填充数据
    // 实际实现需要使用 JSON 解析库
    
    return false; // 暂未实现
}
