/**
 * PlayFieldView.cpp
 * 
 * 桌面牌区域视图类实现
 */

#include "PlayFieldView.h"

USING_NS_CC;

// 常量定义
namespace {
    const float PLAYFIELD_WIDTH = 1080.0f;      // 桌面区域宽度
    const float PLAYFIELD_HEIGHT = 1500.0f;     // 桌面区域高度
    const float ANIMATION_DURATION = 0.2f;      // 动画时长（200毫秒）
    
    // 叠放布局常量
    const float STACK_BASE_X = 540.0f;           // 叠放基准 X 坐标
    const float STACK_BASE_Y = 500.0f;           // 叠放基准 Y 坐标
    const float STANDARD_VERTICAL_OFFSET = 20.0f; // 标准垂直偏移
    const float MINIMUM_VERTICAL_OFFSET = 5.0f;   // 最小垂直偏移
    const int MAX_STANDARD_CARDS = 10;            // 使用标准偏移的最大牌数
}

PlayFieldView* PlayFieldView::create(const GameModel* model, const CardResConfig* config) {
    // 参数验证
    if (model == nullptr || config == nullptr) {
        CCLOG("PlayFieldView::create - Invalid parameters: model or config is null");
        return nullptr;
    }
    
    // 创建实例
    PlayFieldView* view = new (std::nothrow) PlayFieldView();
    if (view && view->init(model, config)) {
        view->autorelease();
        return view;
    }
    
    // 创建失败，清理内存
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool PlayFieldView::init(const GameModel* model, const CardResConfig* config) {
    // 参数验证
    if (model == nullptr || config == nullptr) {
        CCLOG("PlayFieldView::init - Invalid parameters: model or config is null");
        return false;
    }
    
    // 调用父类初始化
    if (!Layer::init()) {
        CCLOG("PlayFieldView::init - Failed to initialize Layer");
        return false;
    }
    
    // 保存模型和配置引用
    _gameModel = model;
    _resConfig = config;
    
    // 设置视图尺寸
    this->setContentSize(Size(PLAYFIELD_WIDTH, PLAYFIELD_HEIGHT));
    
    // 创建卡牌视图
    createCardViews();
    
    return true;
}

void PlayFieldView::updateCards() {
    // 清除现有的卡牌视图
    clearCardViews();
    
    // 重新创建卡牌视图
    createCardViews();
}

void PlayFieldView::playMatchAnimation(int cardIndex, const Vec2& targetPos, const std::function<void()>& callback) {
    // 参数验证
    if (cardIndex < 0 || cardIndex >= static_cast<int>(_cardViews.size())) {
        CCLOG("PlayFieldView::playMatchAnimation - Invalid card index: %d", cardIndex);
        if (callback) {
            callback();
        }
        return;
    }
    
    // 禁用所有卡牌的触摸响应
    setAllCardsTouchEnabled(false);
    
    // 获取要移动的卡牌视图
    CardView* cardView = _cardViews[cardIndex];
    
    // 播放移动动画
    cardView->playMoveTo(targetPos, ANIMATION_DURATION, [this, callback]() {
        // 动画完成后，重新启用触摸响应
        setAllCardsTouchEnabled(true);
        
        // 调用回调函数
        if (callback) {
            callback();
        }
    });
}

void PlayFieldView::playUndoAnimation(int cardIndex, const Vec2& targetPos, const std::function<void()>& callback) {
    // 参数验证
    if (cardIndex < 0 || cardIndex >= static_cast<int>(_gameModel->getPlayfieldCards().size())) {
        CCLOG("PlayFieldView::playUndoAnimation - Invalid card index: %d", cardIndex);
        if (callback) {
            callback();
        }
        return;
    }
    
    // 禁用所有卡牌的触摸响应
    setAllCardsTouchEnabled(false);
    
    // 获取要回退的卡牌
    const CardModel* cardModel = _gameModel->getPlayfieldCard(cardIndex);
    if (cardModel == nullptr) {
        CCLOG("PlayFieldView::playUndoAnimation - Card model is null at index: %d", cardIndex);
        setAllCardsTouchEnabled(true);
        if (callback) {
            callback();
        }
        return;
    }
    
    // 创建临时卡牌视图用于动画
    CardView* tempCardView = CardView::create(cardModel, _resConfig);
    if (tempCardView == nullptr) {
        CCLOG("PlayFieldView::playUndoAnimation - Failed to create temporary card view");
        setAllCardsTouchEnabled(true);
        if (callback) {
            callback();
        }
        return;
    }
    
    // 将临时卡牌视图添加到场景
    this->addChild(tempCardView);
    
    // 设置初始位置（假设从手牌区顶部开始）
    // 注意：实际位置应该由 Controller 传入，这里使用屏幕中心作为占位
    Vec2 startPos = Vec2(PLAYFIELD_WIDTH / 2, PLAYFIELD_HEIGHT + 100);
    tempCardView->setPosition(startPos);
    
    // 播放移动动画
    tempCardView->playMoveTo(targetPos, ANIMATION_DURATION, [this, tempCardView, callback]() {
        // 动画完成后，移除临时卡牌视图
        tempCardView->removeFromParent();
        
        // 重新启用触摸响应
        setAllCardsTouchEnabled(true);
        
        // 调用回调函数
        if (callback) {
            callback();
        }
    });
}

void PlayFieldView::setOnCardClickCallback(const std::function<void(int)>& callback) {
    _onCardClickCallback = callback;
}

const GameModel* PlayFieldView::getGameModel() const {
    return _gameModel;
}

const CardResConfig* PlayFieldView::getResConfig() const {
    return _resConfig;
}

const std::vector<CardView*>& PlayFieldView::getCardViews() const {
    return _cardViews;
}

void PlayFieldView::calculateStackLayout() {
    int cardCount = static_cast<int>(_gameModel->getPlayfieldCards().size());
    
    // 基准位置：屏幕中心偏下
    _stackBasePosition = Vec2(STACK_BASE_X, STACK_BASE_Y);
    
    // 动态计算垂直偏移量
    if (cardCount <= MAX_STANDARD_CARDS) {
        _verticalOffset = STANDARD_VERTICAL_OFFSET;  // 标准偏移
    } else {
        // 超过 10 张牌时，按比例减小偏移量
        _verticalOffset = std::max(MINIMUM_VERTICAL_OFFSET, 200.0f / cardCount);
    }
    
    // 顶牌索引是最后一张牌
    _topCardIndex = cardCount - 1;
    
    CCLOG("PlayFieldView::calculateStackLayout - cardCount=%d, verticalOffset=%.2f, topCardIndex=%d",
          cardCount, _verticalOffset, _topCardIndex);
}

void PlayFieldView::createCardViews() {
    // 获取桌面牌列表和位置列表
    const std::vector<CardModel>& playfieldCards = _gameModel->getPlayfieldCards();
    const std::vector<Vec2>& playfieldPositions = _gameModel->getPlayfieldPositions();
    
    // 验证数据一致性
    if (playfieldCards.size() != playfieldPositions.size()) {
        CCLOG("PlayFieldView::createCardViews - Card count mismatch: cards=%zu, positions=%zu",
              playfieldCards.size(), playfieldPositions.size());
        return;
    }
    
    // 使用 vector 保持顺序，按首次出现的顺序分组牌堆
    // 这样可以保持配置文件中定义的原始顺序，而不是按 X 坐标排序
    std::vector<std::pair<float, std::vector<int>>> stackGroups;
    
    for (size_t i = 0; i < playfieldPositions.size(); ++i) {
        float x = playfieldPositions[i].x;
        
        // 查找是否已存在该 X 坐标的牌堆
        bool found = false;
        for (auto& stackPair : stackGroups) {
            if (stackPair.first == x) {
                stackPair.second.push_back(static_cast<int>(i));
                found = true;
                break;
            }
        }
        
        // 如果是新的牌堆，添加到 vector 末尾（保持首次出现的顺序）
        if (!found) {
            stackGroups.push_back({x, {static_cast<int>(i)}});
        }
    }
    
    CCLOG("PlayFieldView::createCardViews - Found %zu stacks (order preserved from config)", stackGroups.size());
    
    // 为每个牌堆创建卡牌视图
    for (const auto& stackPair : stackGroups) {
        float stackX = stackPair.first;
        const std::vector<int>& cardIndices = stackPair.second;
        
        // 计算该牌堆的垂直偏移量
        int stackSize = static_cast<int>(cardIndices.size());
        float verticalOffset = (stackSize <= MAX_STANDARD_CARDS) ? 
            STANDARD_VERTICAL_OFFSET : 
            std::max(MINIMUM_VERTICAL_OFFSET, 200.0f / stackSize);
        
        // 获取基准Y坐标（使用第一张牌的Y坐标）
        float baseY = playfieldPositions[cardIndices[0]].y;
        
        // 该牌堆的顶牌索引（最后一张）
        int topCardIndexInStack = cardIndices[stackSize - 1];
        
        CCLOG("PlayFieldView::createCardViews - Stack at x=%.0f: %d cards, topCard=%d", 
              stackX, stackSize, topCardIndexInStack);
        
        // 为该牌堆的每张牌创建视图
        for (size_t depth = 0; depth < cardIndices.size(); ++depth) {
            int cardIndex = cardIndices[depth];
            const CardModel& cardModel = playfieldCards[cardIndex];
            
            // 创建卡牌视图
            CardView* cardView = CardView::create(&cardModel, _resConfig);
            if (cardView == nullptr) {
                CCLOG("PlayFieldView::createCardViews - Failed to create card view at index: %d", cardIndex);
                continue;
            }
            
            // 计算位置：基准位置 + 深度偏移
            Vec2 position = Vec2(stackX, baseY - depth * verticalOffset);
            cardView->setPosition(position);
            
            // 设置 z-order：深度越大，z-order 越大（顶牌在最上层）
            cardView->setLocalZOrder(cardIndex);
            
            // 设置正反面状态：只有该牌堆的顶牌正面朝上
            // 使用 isTopCardInStack() 辅助方法来判断是否为顶牌
            bool isFaceUp = isTopCardInStack(cardIndex);
            cardView->setFaceUp(isFaceUp, false);
            
            // 只为顶牌启用触摸
            cardView->setTouchEnabled(isFaceUp);
            
            // 只为顶牌设置点击回调
            if (isFaceUp) {
                cardView->setOnClickCallback([this](const CardModel* clickedCard) {
                    handleCardClick(clickedCard);
                });
            }
            
            // 添加到场景
            this->addChild(cardView);
            
            // 添加到卡牌视图列表
            _cardViews.push_back(cardView);
        }
    }
    
    CCLOG("PlayFieldView::createCardViews - Created %zu card views in %zu stacks", 
          _cardViews.size(), stackGroups.size());
}

void PlayFieldView::clearCardViews() {
    // 从场景中移除所有卡牌视图
    for (CardView* cardView : _cardViews) {
        if (cardView != nullptr) {
            cardView->removeFromParent();
        }
    }
    
    // 清空卡牌视图列表
    _cardViews.clear();
}

void PlayFieldView::handleCardClick(const CardModel* cardModel) {
    // 查找卡牌索引
    int cardIndex = findCardIndex(cardModel);
    
    if (cardIndex == -1) {
        CCLOG("PlayFieldView::handleCardClick - Card not found in playfield");
        return;
    }
    
    // 调用回调函数
    if (_onCardClickCallback) {
        _onCardClickCallback(cardIndex);
    }
}

int PlayFieldView::findCardIndex(const CardModel* cardModel) const {
    if (cardModel == nullptr) {
        return -1;
    }
    
    // 获取桌面牌列表
    const std::vector<CardModel>& playfieldCards = _gameModel->getPlayfieldCards();
    
    // 遍历查找匹配的卡牌
    for (size_t i = 0; i < playfieldCards.size(); ++i) {
        const CardModel& card = playfieldCards[i];
        
        // 通过 ID 比较卡牌
        if (card.getId() == cardModel->getId()) {
            return static_cast<int>(i);
        }
    }
    
    // 未找到
    return -1;
}

void PlayFieldView::setAllCardsTouchEnabled(bool enabled) {
    for (CardView* cardView : _cardViews) {
        if (cardView != nullptr) {
            cardView->setTouchEnabled(enabled);
        }
    }
}

bool PlayFieldView::isTopCardInStack(int cardIndex) const {
    const std::vector<CardModel>& cards = _gameModel->getPlayfieldCards();
    const std::vector<Vec2>& positions = _gameModel->getPlayfieldPositions();
    
    // 参数验证
    if (cardIndex < 0 || cardIndex >= static_cast<int>(cards.size())) {
        return false;
    }
    
    // 获取这张牌的 X 坐标（牌堆标识）
    float cardX = positions[cardIndex].x;
    
    // 检查是否有其他牌在同一个牌堆（相同 X 坐标）且在这张牌之后
    for (int i = cardIndex + 1; i < static_cast<int>(cards.size()); ++i) {
        if (positions[i].x == cardX) {
            // 找到了在同一牌堆中位于这张牌之后的牌
            // 说明当前牌不是顶牌
            return false;
        }
    }
    
    // 没有找到在同一牌堆中位于这张牌之后的牌
    // 说明当前牌是顶牌
    return true;
}

CardView* PlayFieldView::findCardViewByCardModel(const CardModel* cardModel) {
    // 参数验证
    if (cardModel == nullptr) {
        CCLOG("PlayFieldView::findCardViewByCardModel - cardModel is null");
        return nullptr;
    }
    
    // 获取目标卡牌的 ID
    std::string targetCardId = cardModel->getId();
    
    CCLOG("PlayFieldView::findCardViewByCardModel - Searching for card with ID: %s", targetCardId.c_str());
    
    // 遍历 _cardViews 数组查找匹配的 CardView
    for (CardView* cardView : _cardViews) {
        if (cardView == nullptr) {
            continue;
        }
        
        // 获取 CardView 的 CardModel
        const CardModel* viewCardModel = cardView->getCardModel();
        if (viewCardModel == nullptr) {
            continue;
        }
        
        // 比较 CardModel ID
        if (viewCardModel->getId() == targetCardId) {
            CCLOG("PlayFieldView::findCardViewByCardModel - Found matching CardView for ID: %s", targetCardId.c_str());
            return cardView;
        }
    }
    
    // 未找到匹配的 CardView
    CCLOG("PlayFieldView::findCardViewByCardModel - No matching CardView found for ID: %s", targetCardId.c_str());
    return nullptr;
}

void PlayFieldView::playTopCardFlipAnimation(int clickedCardIndex, const std::function<void()>& callback) {
    // Get clicked card position
    const std::vector<cocos2d::Vec2>& positions = _gameModel->getPlayfieldPositions();
    if (clickedCardIndex < 0 || clickedCardIndex >= static_cast<int>(positions.size())) {
        CCLOG("PlayFieldView::playTopCardFlipAnimation - Invalid clickedCardIndex: %d", clickedCardIndex);
        if (callback) callback();
        return;
    }
    
    float clickedX = positions[clickedCardIndex].x;
    float clickedY = positions[clickedCardIndex].y;
    
    CCLOG("PlayFieldView::playTopCardFlipAnimation - Clicked card at position (%.1f, %.1f)", clickedX, clickedY);
    
    // Find next card in same stack (same x, smaller y)
    int nextCardIndex = -1;
    float maxY = -1.0f;  // Track highest y among cards below clicked card
    
    const std::vector<CardModel>& cards = _gameModel->getPlayfieldCards();
    for (int i = 0; i < static_cast<int>(cards.size()); ++i) {
        if (i == clickedCardIndex) continue;
        
        float cardX = positions[i].x;
        float cardY = positions[i].y;
        
        // Same stack (same x) and below clicked card (smaller y)
        if (cardX == clickedX && cardY < clickedY) {
            // Find closest card below (highest y value)
            if (cardY > maxY) {
                maxY = cardY;
                nextCardIndex = i;
            }
        }
    }
    
    // No next card found - clicked card is last in stack
    if (nextCardIndex < 0) {
        CCLOG("PlayFieldView::playTopCardFlipAnimation - No next card in stack");
        if (callback) callback();
        return;
    }
    
    // Get next card model and view
    const CardModel* nextCardModel = _gameModel->getPlayfieldCard(nextCardIndex);
    if (nextCardModel == nullptr) {
        CCLOG("PlayFieldView::playTopCardFlipAnimation - Card model is null at index: %d", nextCardIndex);
        if (callback) callback();
        return;
    }
    
    CCLOG("PlayFieldView::playTopCardFlipAnimation - Next card: %s at position (%.1f, %.1f)", 
          nextCardModel->getId().c_str(), positions[nextCardIndex].x, positions[nextCardIndex].y);
    
    CardView* nextCardView = findCardViewByCardModel(nextCardModel);
    if (nextCardView == nullptr) {
        CCLOG("PlayFieldView::playTopCardFlipAnimation - CardView not found for card: %s", 
              nextCardModel->getId().c_str());
        if (callback) callback();
        return;
    }
    
    CCLOG("PlayFieldView::playTopCardFlipAnimation - Found CardView for card: %s, starting flip animation", 
          nextCardModel->getId().c_str());
    
    // Play flip animation (keep existing logic - 250ms duration)
    nextCardView->playFlipAnimation(0.25f, [this, nextCardView, callback]() {
        // Animation completed - enable touch
        nextCardView->setTouchEnabled(true);
        
        // Set click callback
        nextCardView->setOnClickCallback([this](const CardModel* clickedCard) {
            handleCardClick(clickedCard);
        });
        
        CCLOG("PlayFieldView::playTopCardFlipAnimation - Flip animation completed");
        
        if (callback) callback();
    });
}
