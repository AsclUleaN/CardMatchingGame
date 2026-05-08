/**
 * UndoManager.cpp
 * 
 * UndoManager 类的实现
 */

#include "UndoManager.h"
#include "cocos2d.h"

USING_NS_CC;

// ============================================================================
// 构造函数和析构函数
// ============================================================================

UndoManager::UndoManager(GameModel* gameModel)
    : _gameModel(gameModel)
{
    // 验证参数
    if (_gameModel == nullptr) {
        CCLOG("UndoManager: gameModel cannot be nullptr");
    }
}

UndoManager::~UndoManager() {
    // 释放所有操作对象的内存
    clear();
}

// ============================================================================
// 操作记录方法
// ============================================================================

void UndoManager::recordOperation(IOperation* operation) {
    // 验证参数
    if (operation == nullptr) {
        CCLOG("UndoManager::recordOperation: operation cannot be nullptr");
        return;
    }
    
    // 添加到历史栈顶
    _operationHistory.push_back(operation);
    
    // 调试日志
    CCLOG("UndoManager: Recorded operation: %s (total: %zu)", 
          operation->getDescription().c_str(), 
          _operationHistory.size());
}

// ============================================================================
// 回退方法
// ============================================================================

IOperation* UndoManager::undo() {
    // 检查历史栈是否为空
    if (!canUndo()) {
        CCLOG("UndoManager::undo: No operations to undo");
        return nullptr;
    }
    
    // 从栈顶取出操作
    IOperation* operation = _operationHistory.back();
    _operationHistory.pop_back();
    
    // 验证操作对象
    if (operation == nullptr) {
        CCLOG("UndoManager::undo: Operation is nullptr");
        return nullptr;
    }
    
    // 调试日志
    CCLOG("UndoManager: Undoing operation: %s (remaining: %zu)", 
          operation->getDescription().c_str(), 
          _operationHistory.size());
    
    // 根据操作类型执行相应的逆向逻辑
    switch (operation->getType()) {
        case OT_HAND_CARD_SELECTION:
            undoHandCardSelection(static_cast<HandCardSelectionOperation*>(operation));
            break;
            
        case OT_TABLE_CARD_MATCH:
            undoTableCardMatch(static_cast<TableCardMatchOperation*>(operation));
            break;
            
        default:
            CCLOG("UndoManager::undo: Unknown operation type: %d", operation->getType());
            break;
    }
    
    // 返回操作对象（调用者负责释放内存或执行动画）
    return operation;
}

bool UndoManager::canUndo() const {
    return !_operationHistory.empty();
}

// ============================================================================
// 查询方法
// ============================================================================

const std::vector<IOperation*>& UndoManager::getOperationHistory() const {
    return _operationHistory;
}

IOperation* UndoManager::getLastOperation() const {
    if (_operationHistory.empty()) {
        return nullptr;
    }
    return _operationHistory.back();
}

size_t UndoManager::getOperationCount() const {
    return _operationHistory.size();
}

// ============================================================================
// 清空方法
// ============================================================================

void UndoManager::clear() {
    // 释放所有操作对象的内存
    for (IOperation* operation : _operationHistory) {
        if (operation != nullptr) {
            delete operation;
        }
    }
    
    // 清空历史栈
    _operationHistory.clear();
    
    CCLOG("UndoManager: Cleared all operations");
}

// ============================================================================
// 私有方法：执行具体的回退逻辑
// ============================================================================

void UndoManager::undoHandCardSelection(HandCardSelectionOperation* operation) {
    if (_gameModel == nullptr || operation == nullptr) {
        CCLOG("UndoManager::undoHandCardSelection: Invalid parameters");
        return;
    }
    
    // 获取操作前的顶部牌索引
    int previousTopCardIndex = operation->getPreviousTopCardIndex();
    
    // 恢复顶部牌索引
    _gameModel->setTopCardIndex(previousTopCardIndex);
    
    CCLOG("UndoManager: Undid hand card selection, restored top card index to %d", 
          previousTopCardIndex);
}

void UndoManager::undoTableCardMatch(TableCardMatchOperation* operation) {
    if (_gameModel == nullptr || operation == nullptr) {
        CCLOG("UndoManager::undoTableCardMatch: Invalid parameters");
        return;
    }
    
    // 获取操作数据
    const CardModel& matchedCard = operation->getMatchedCard();
    int matchedCardIndex = operation->getMatchedCardIndex();
    cocos2d::Vec2 matchedCardPosition = operation->getMatchedCardPosition();
    const CardModel& previousTopCard = operation->getPreviousTopCard();
    
    // 1. 移除手牌堆末尾的匹配牌（即当前顶部牌）
    bool removed = _gameModel->removeLastStackCard();
    if (!removed) {
        CCLOG("UndoManager::undoTableCardMatch: Failed to remove last stack card");
        return;
    }
    
    // 2. 将匹配的牌放回桌面的原位置
    _gameModel->insertPlayfieldCard(matchedCardIndex, matchedCard, matchedCardPosition);
    
    // 3. 恢复之前的顶部牌到手牌堆
    // 因为 replaceTopCard 会移除旧顶部牌，所以回退时需要重新添加它
    _gameModel->addStackCard(previousTopCard);
    
    // 4. 设置顶部牌索引为恢复的牌
    int restoredTopCardIndex = static_cast<int>(_gameModel->getStackCards().size()) - 1;
    _gameModel->setTopCardIndex(restoredTopCardIndex);
    
    CCLOG("UndoManager: Undid table card match, restored card to playfield index %d, restored top card at stack index %d", 
          matchedCardIndex, restoredTopCardIndex);
}
