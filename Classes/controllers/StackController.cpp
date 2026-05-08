/**
 * StackController.cpp
 * 
 * 手牌堆区域控制器实现
 */

#include "StackController.h"
#include "PlayFieldController.h"
#include "../models/UndoModel.h"
#include "../views/DeckView.h"
#include "cocos2d.h"

USING_NS_CC;

// ==================== 构造函数和析构函数 ====================

StackController::StackController(GameModel* model, UndoManager* undoManager)
    : _gameModel(model)
    , _stackView(nullptr)
    , _undoManager(undoManager)
    , _playfieldController(nullptr)
    , _deckView(nullptr)
{
    // 验证参数
    if (_gameModel == nullptr) {
        CCLOG("StackController: GameModel cannot be nullptr");
    }
    if (_undoManager == nullptr) {
        CCLOG("StackController: UndoManager cannot be nullptr");
    }
}

StackController::~StackController()
{
    // 不拥有 _gameModel、_stackView、_undoManager、_playfieldController 和 _deckView 的所有权
    // 无需释放内存
    _gameModel = nullptr;
    _stackView = nullptr;
    _undoManager = nullptr;
    _playfieldController = nullptr;
    _deckView = nullptr;
}

// ==================== 初始化方法 ====================

void StackController::initView(StackView* view)
{
    if (view == nullptr) {
        CCLOG("StackController::initView: view cannot be nullptr");
        return;
    }
    
    _stackView = view;
    
    // 注册手牌点击回调
    _stackView->setOnCardClickCallback([this](int cardIndex) {
        this->handleCardClick(cardIndex);
    });
    
    // 注册回退按钮点击回调
    _stackView->setOnUndoClickCallback([this]() {
        this->handleUndoClick();
    });
    
    // 更新回退按钮的启用状态
    updateUndoButtonState();
    
    CCLOG("StackController: View initialized successfully");
}

void StackController::initDeckView(DeckView* view)
{
    if (view == nullptr) {
        CCLOG("StackController::initDeckView: view cannot be nullptr");
        return;
    }
    
    _deckView = view;
    
    // 注册牌堆点击回调
    _deckView->setOnDeckClickCallback([this]() {
        this->handleDeckClick();
    });
    
    CCLOG("StackController: DeckView initialized successfully");
}

// ==================== 事件处理方法 ====================

void StackController::handleCardClick(int cardIndex)
{
    // 验证游戏模型和视图是否已初始化
    if (_gameModel == nullptr || _stackView == nullptr) {
        CCLOG("StackController::handleCardClick: Model or View not initialized");
        return;
    }
    
    // 验证手牌索引是否有效
    if (cardIndex < 0 || cardIndex >= static_cast<int>(_gameModel->getStackCards().size())) {
        CCLOG("StackController::handleCardClick: Invalid card index %d", cardIndex);
        return;
    }
    
    // 检查手牌是否可选（非顶部牌）
    if (!_gameModel->isStackCardSelectable(cardIndex)) {
        CCLOG("StackController::handleCardClick: Card at index %d is not selectable (is top card)", cardIndex);
        return; // 不可选，忽略点击（幂等性）
    }
    
    // 执行手牌替换逻辑
    replaceTopCardWithStackCard(cardIndex);
}

void StackController::handleUndoClick()
{
    CCLOG("StackController::handleUndoClick - Button clicked!");
    
    // 验证游戏模型、视图和回退管理器是否已初始化
    if (_gameModel == nullptr || _stackView == nullptr || _undoManager == nullptr) {
        CCLOG("StackController::handleUndoClick: Not initialized (model=%p, view=%p, undoMgr=%p)", 
              _gameModel, _stackView, _undoManager);
        return;
    }
    
    // 检查是否可以回退
    if (!_undoManager->canUndo()) {
        CCLOG("StackController::handleUndoClick: Cannot undo, history is empty");
        return; // 操作历史为空，忽略点击
    }
    
    // 获取最后一个操作
    IOperation* lastOperation = _undoManager->getLastOperation();
    if (lastOperation == nullptr) {
        CCLOG("StackController::handleUndoClick: Last operation is nullptr");
        return;
    }
    
    CCLOG("StackController: Undoing operation: %s", lastOperation->getDescription().c_str());
    
    // 根据操作类型执行相应的回退动画
    OperationType opType = lastOperation->getType();
    
    if (opType == OT_HAND_CARD_SELECTION) {
        // 手牌选择操作的回退
        HandCardSelectionOperation* operation = dynamic_cast<HandCardSelectionOperation*>(lastOperation);
        if (operation != nullptr) {
            playHandCardSelectionUndoAnimation(operation, [this]() {
                // 动画完成后执行回退逻辑
                _undoManager->undo();
                _stackView->updateCards();
                updateUndoButtonState();
                CCLOG("StackController: Hand card selection undo completed");
            });
        }
    } else if (opType == OT_TABLE_CARD_MATCH) {
        // 桌面牌匹配操作的回退
        TableCardMatchOperation* operation = dynamic_cast<TableCardMatchOperation*>(lastOperation);
        if (operation != nullptr) {
            playTableCardMatchUndoAnimation(operation, [this]() {
                // 动画完成后执行回退逻辑
                _undoManager->undo();
                _stackView->updateCards();
                
                // 更新桌面视图（桌面牌回退后需要显示）
                if (_playfieldController != nullptr && _playfieldController->getPlayFieldView() != nullptr) {
                    _playfieldController->getPlayFieldView()->updateCards();
                    CCLOG("StackController: PlayFieldView updated after table card match undo");
                } else {
                    CCLOG("StackController: Warning - PlayFieldController or PlayFieldView is nullptr");
                }
                
                updateUndoButtonState();
                CCLOG("StackController: Table card match undo completed");
            });
        }
    } else if (opType == OT_FLIP) {
        // 翻牌操作的回退
        FlipOperation* operation = dynamic_cast<FlipOperation*>(lastOperation);
        if (operation != nullptr) {
            playFlipUndoAnimation(operation, [this]() {
                // 动画完成后执行回退逻辑
                _undoManager->undo();
                _stackView->updateCards();
                
                // 更新牌堆视图
                if (_deckView != nullptr) {
                    _deckView->updateDeck();
                    _deckView->updateCountLabel();
                    CCLOG("StackController: DeckView updated after flip undo");
                } else {
                    CCLOG("StackController: Warning - DeckView is nullptr");
                }
                
                updateUndoButtonState();
                CCLOG("StackController: Flip undo completed");
            });
        }
    } else {
        CCLOG("StackController::handleUndoClick: Unknown operation type: %d", opType);
    }
}

void StackController::handleDeckClick()
{
    // 验证游戏模型、牌堆视图和回退管理器是否已初始化
    if (_gameModel == nullptr || _deckView == nullptr || _undoManager == nullptr) {
        CCLOG("StackController::handleDeckClick: Not initialized (model=%p, deckView=%p, undoMgr=%p)", 
              _gameModel, _deckView, _undoManager);
        return;
    }
    
    // 检查牌堆是否为空
    if (_gameModel->getDeckCardCount() == 0) {
        CCLOG("StackController::handleDeckClick: Deck is empty");
        return; // 牌堆为空，忽略点击
    }
    
    // 执行翻牌替换逻辑
    replaceThroughFlip();
}

// ==================== 业务逻辑方法 ====================

void StackController::replaceTopCardWithStackCard(int cardIndex)
{
    // 验证参数
    if (_gameModel == nullptr || _stackView == nullptr || _undoManager == nullptr) {
        CCLOG("StackController::replaceTopCardWithStackCard: Not initialized");
        return;
    }
    
    // 获取当前顶部牌索引
    int previousTopCardIndex = _gameModel->getTopCardIndex();
    
    // 获取当前顶部牌
    const CardModel* previousTopCard = _gameModel->getTopCard();
    if (previousTopCard == nullptr) {
        CCLOG("StackController::replaceTopCardWithStackCard: No top card");
        return;
    }
    
    // 获取被选中的手牌
    const CardModel* selectedCard = _gameModel->getStackCard(cardIndex);
    if (selectedCard == nullptr) {
        CCLOG("StackController::replaceTopCardWithStackCard: Invalid card index");
        return;
    }
    
    // 创建操作对象并记录到 UndoManager
    HandCardSelectionOperation* operation = new HandCardSelectionOperation(
        previousTopCardIndex,
        cardIndex,
        *previousTopCard
    );
    _undoManager->recordOperation(operation);
    
    CCLOG("StackController: Selecting hand card at index %d (previous top: %d)", cardIndex, previousTopCardIndex);
    
    // 获取顶部牌位置作为目标位置
    cocos2d::Vec2 targetPosition = _stackView->getTopCardView()->getPosition();
    
    // 播放手牌选择动画
    _stackView->playSelectionAnimation(cardIndex, targetPosition, [this, cardIndex]() {
        // 动画完成后的回调
        // 1. 更新顶部牌索引为被选中的手牌索引
        _gameModel->setTopCardIndex(cardIndex);
        
        // 2. 更新视图显示
        _stackView->updateCards();
        
        // 3. 更新回退按钮的启用状态
        updateUndoButtonState();
        
        CCLOG("StackController: Hand card selection animation completed, model and view updated");
    });
}

void StackController::replaceThroughFlip()
{
    // 验证参数
    if (_gameModel == nullptr || _stackView == nullptr || _deckView == nullptr || _undoManager == nullptr) {
        CCLOG("StackController::replaceThroughFlip: Not initialized");
        return;
    }
    
    // 获取牌堆顶牌
    const CardModel* deckTopCard = _gameModel->getDeckTopCard();
    if (deckTopCard == nullptr) {
        CCLOG("StackController::replaceThroughFlip: No deck top card");
        return;
    }
    
    // 获取当前顶牌
    const CardModel* currentTopCard = _gameModel->getTopCard();
    if (currentTopCard == nullptr) {
        CCLOG("StackController::replaceThroughFlip: No current top card");
        return;
    }
    
    // 获取当前顶牌索引
    int previousTopCardIndex = _gameModel->getTopCardIndex();
    
    // 获取牌堆位置（用于回退动画）
    cocos2d::Vec2 deckPosition = _deckView->getDeckPosition();
    
    // 【修改】保存当前顶牌的副本（用于 FlipOperation）
    CardModel previousTopCardCopy = *currentTopCard;
    CardModel deckTopCardCopy = *deckTopCard;
    
    CCLOG("StackController: Replacing top card at index %d with deck top card", previousTopCardIndex);
    
    // 创建 FlipOperation 对象（使用副本，避免指针失效）
    FlipOperation* operation = new FlipOperation(
        previousTopCardIndex,
        previousTopCardCopy,
        deckTopCardCopy,
        deckPosition
    );
    
    // 动画开始时禁用所有交互
    _deckView->setTouchEnabled(false);
    _stackView->setAllInteractionEnabled(false);
    
    // 获取顶部牌位置作为目标位置
    cocos2d::Vec2 topCardPos = _stackView->getTopCardView()->getPosition();
    
    // 播放翻牌和替换动画
    _deckView->playFlipAndReplaceAnimation(topCardPos, [this, operation, previousTopCardIndex, deckTopCardCopy]() {
        // 动画完成后的回调
        // 1. 记录操作到 UndoManager
        _undoManager->recordOperation(operation);
        
        // 2. 从牌堆移除顶牌
        _gameModel->removeDeckTopCard();
        
        // 【修改】3. 替换当前顶牌（而不是添加新牌）
        // 直接修改当前顶牌索引位置的卡牌
        if (previousTopCardIndex >= 0 && previousTopCardIndex < static_cast<int>(_gameModel->getStackCards().size())) {
            _gameModel->replaceStackCard(previousTopCardIndex, deckTopCardCopy);
            CCLOG("StackController: Replaced stack card at index %d", previousTopCardIndex);
        } else {
            CCLOG("StackController: ERROR - Invalid top card index: %d", previousTopCardIndex);
        }
        
        // 4. 更新视图显示
        _stackView->updateCards();
        _deckView->updateDeck();
        _deckView->updateCountLabel();
        
        // 5. 更新回退按钮状态
        updateUndoButtonState();
        
        // 6. 动画完成后重新启用交互
        _deckView->setTouchEnabled(true);
        _stackView->setAllInteractionEnabled(true);
        
        CCLOG("StackController: Flip animation completed, model and views updated");
    });
}

// ==================== 查询方法 ====================

GameModel* StackController::getGameModel() const
{
    return _gameModel;
}

StackView* StackController::getStackView() const
{
    return _stackView;
}

void StackController::updateUndoButtonState()
{
    if (_stackView == nullptr || _undoManager == nullptr) {
        return;
    }
    
    // 根据 UndoManager 的状态更新回退按钮
    bool canUndo = _undoManager->canUndo();
    _stackView->setUndoButtonEnabled(canUndo);
    
    CCLOG("StackController: Undo button state updated, enabled: %s", canUndo ? "true" : "false");
}

void StackController::setPlayFieldController(PlayFieldController* playfieldController)
{
    _playfieldController = playfieldController;
    CCLOG("StackController: PlayFieldController reference set");
}

// ==================== 私有方法 ====================

void StackController::playHandCardSelectionUndoAnimation(
    HandCardSelectionOperation* operation,
    const std::function<void()>& callback)
{
    if (_stackView == nullptr || operation == nullptr) {
        CCLOG("StackController::playHandCardSelectionUndoAnimation: Invalid parameters");
        if (callback) {
            callback();
        }
        return;
    }
    
    // 获取之前的顶部牌索引
    int previousTopCardIndex = operation->getPreviousTopCardIndex();
    
    CCLOG("StackController: Playing hand card selection undo animation to index %d", previousTopCardIndex);
    
    // 播放回退动画（将当前顶部牌移动回原来的手牌位置）
    _stackView->playUndoAnimation(previousTopCardIndex, callback);
}

void StackController::playTableCardMatchUndoAnimation(
    TableCardMatchOperation* operation,
    const std::function<void()>& callback)
{
    if (_stackView == nullptr || operation == nullptr) {
        CCLOG("StackController::playTableCardMatchUndoAnimation: Invalid parameters");
        if (callback) {
            callback();
        }
        return;
    }
    
    // 获取匹配的牌的原始位置
    cocos2d::Vec2 originalPosition = operation->getMatchedCardPosition();
    
    CCLOG("StackController: Playing table card match undo animation to position (%.2f, %.2f)", 
          originalPosition.x, originalPosition.y);
    
    // 播放回退动画（将顶部牌移动回桌面原位置）
    // 注意：这里需要获取当前顶部牌视图并播放动画
    // 由于 StackView 的 playUndoAnimation 方法是为手牌选择设计的
    // 对于桌面牌匹配的回退，我们需要使用不同的动画方式
    
    // 获取顶部牌视图
    CardView* topCardView = _stackView->getTopCardView();
    if (topCardView == nullptr) {
        CCLOG("StackController::playTableCardMatchUndoAnimation: No top card view");
        if (callback) {
            callback();
        }
        return;
    }
    
    // 播放移动动画（从手牌区顶部移动到桌面原位置）
    topCardView->playMoveTo(originalPosition, 0.2f, callback);
}

void StackController::playFlipUndoAnimation(
    FlipOperation* operation,
    const std::function<void()>& callback)
{
    if (_deckView == nullptr || _stackView == nullptr || operation == nullptr) {
        CCLOG("StackController::playFlipUndoAnimation: Invalid parameters");
        if (callback) {
            callback();
        }
        return;
    }
    
    // 获取牌堆位置
    cocos2d::Vec2 deckPosition = operation->getDeckPosition();
    
    CCLOG("StackController: Playing flip undo animation to deck position (%.2f, %.2f)", 
          deckPosition.x, deckPosition.y);
    
    // 播放反向翻牌动画（将当前顶牌移回牌堆位置并翻转到背面）
    _deckView->playReverseFlipAnimation(deckPosition, callback);
}
