/**
 * DeckView.cpp
 * 
 * 牌堆视图类的实现
 */

#include "DeckView.h"

USING_NS_CC;

// 常量定义
namespace {
    const float kDeckViewWidth = 200.0f;        // 牌堆区域宽度
    const float kDeckViewHeight = 200.0f;       // 牌堆区域高度
    const float kStackOffset = 3.0f;            // 牌堆垂直偏移量（3 像素）
    const float kFlipAnimationDuration = 0.3f;  // 翻牌动画时长（300ms）
    const float kReplaceAnimationDuration = 0.2f; // 替换动画时长（200ms）
    const float kCountLabelFontSize = 24.0f;    // 计数标签字体大小
    const float kCountLabelOffsetY = -80.0f;    // 计数标签 Y 偏移
}

DeckView* DeckView::create(const GameModel* model, const CardResConfig* config) {
    DeckView* ret = new (std::nothrow) DeckView();
    if (ret && ret->init(model, config)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool DeckView::init(const GameModel* model, const CardResConfig* config) {
    if (!Layer::init()) {
        return false;
    }
    
    // 验证参数
    if (!model || !config) {
        CCLOG("DeckView::init - Invalid parameters: model=%p, config=%p", model, config);
        return false;
    }
    
    // 保存引用
    _gameModel = model;
    _resConfig = config;
    _touchEnabled = true;
    _isAnimating = false;
    _countLabel = nullptr;
    
    // 设置视图尺寸
    this->setContentSize(Size(kDeckViewWidth, kDeckViewHeight));
    
    // 创建计数标签
    createCountLabel();
    
    // 创建牌堆卡牌视图
    createDeckCardViews();
    
    // 初始化触摸监听器
    initTouchListener();
    
    return true;
}

void DeckView::updateDeck() {
    // 清除现有视图
    clearDeckCardViews();
    
    // 重新创建视图
    createDeckCardViews();
    
    // 更新计数标签
    updateCountLabel();
}

void DeckView::updateCountLabel() {
    if (!_countLabel) {
        return;
    }
    
    int deckCount = _gameModel->getDeckCardCount();
    _countLabel->setString(StringUtils::format("%d", deckCount));
}

void DeckView::playFlipAndReplaceAnimation(
    const cocos2d::Vec2& topCardPos,
    const std::function<void()>& callback)
{
    if (_isAnimating) {
        CCLOG("DeckView::playFlipAndReplaceAnimation - Animation already in progress");
        if (callback) callback();
        return;
    }
    
    // 获取牌堆顶牌视图
    CardView* topCardView = getDeckTopCardView();
    if (!topCardView) {
        CCLOG("DeckView::playFlipAndReplaceAnimation - No top card view available");
        if (callback) callback();
        return;
    }
    
    _isAnimating = true;
    setTouchEnabled(false);
    
    // 第一阶段：播放翻牌动画（背面→正面）
    topCardView->playFlipAnimation(kFlipAnimationDuration, [this, topCardView, topCardPos, callback]() {
        // 翻牌完成后，将卡牌设置为正面朝上
        topCardView->setFaceUp(true, false);
        
        // 第二阶段：播放替换动画（移动到顶牌位置）
        // 将目标位置转换为卡牌视图的父节点坐标系
        Vec2 localTargetPos = this->convertToNodeSpace(topCardPos);
        
        topCardView->playMoveTo(localTargetPos, kReplaceAnimationDuration, [this, callback]() {
            // 动画完成
            _isAnimating = false;
            setTouchEnabled(true);
            
            // 调用回调函数
            if (callback) {
                callback();
            }
        });
    });
}

void DeckView::playReverseFlipAnimation(
    const cocos2d::Vec2& deckPos,
    const std::function<void()>& callback)
{
    if (_isAnimating) {
        CCLOG("DeckView::playReverseFlipAnimation - Animation already in progress");
        if (callback) callback();
        return;
    }
    
    _isAnimating = true;
    setTouchEnabled(false);
    
    // TODO: 实现反向翻牌动画
    // 这个方法将在后续任务中实现
    
    _isAnimating = false;
    setTouchEnabled(true);
    
    if (callback) {
        callback();
    }
}

void DeckView::setTouchEnabled(bool enabled) {
    _touchEnabled = enabled;
}

void DeckView::setOnDeckClickCallback(const std::function<void()>& callback) {
    _onDeckClickCallback = callback;
}

CardView* DeckView::getDeckTopCardView() const {
    if (_deckCardViews.empty()) {
        return nullptr;
    }
    
    // 返回最后一张卡牌视图（顶牌）
    return _deckCardViews.back();
}

cocos2d::Vec2 DeckView::getDeckPosition() const {
    // 返回牌堆的中心位置
    return Vec2(kDeckViewWidth / 2, kDeckViewHeight / 2);
}

int DeckView::getDeckCardCount() const {
    return static_cast<int>(_deckCardViews.size());
}

bool DeckView::isAnimating() const {
    return _isAnimating;
}

void DeckView::createDeckCardViews() {
    const auto& deckCards = _gameModel->getDeckCards();
    
    if (deckCards.empty()) {
        CCLOG("DeckView::createDeckCardViews - Deck is empty");
        return;
    }
    
    // 为每张牌堆卡牌创建视图
    for (size_t i = 0; i < deckCards.size(); ++i) {
        const CardModel& card = deckCards[i];
        
        // 创建卡牌视图
        CardView* cardView = CardView::create(&card, _resConfig);
        if (!cardView) {
            CCLOG("DeckView::createDeckCardViews - Failed to create card view at index: %zu", i);
            continue;
        }
        
        // 设置卡牌为背面朝上
        cardView->setFaceUp(false, false);
        
        // 设置卡牌位置（垂直堆叠，3 像素偏移）
        Vec2 position = calculateCardPosition(i);
        cardView->setPosition(position);
        
        // 设置 Z-order（顶牌在最上层）
        int zOrder = static_cast<int>(i);
        cardView->setLocalZOrder(zOrder);
        
        // 禁用卡牌的触摸响应（整个牌堆作为一个整体响应触摸）
        cardView->setTouchEnabled(false);
        
        // 添加到场景
        this->addChild(cardView);
        _deckCardViews.push_back(cardView);
    }
    
    CCLOG("DeckView::createDeckCardViews - Created %zu card views", _deckCardViews.size());
}

void DeckView::createCountLabel() {
    // 创建计数标签
    _countLabel = Label::createWithSystemFont("0", "Arial", kCountLabelFontSize);
    if (!_countLabel) {
        CCLOG("DeckView::createCountLabel - Failed to create count label");
        return;
    }
    
    // 设置标签位置（牌堆下方）
    float x = kDeckViewWidth / 2;
    float y = kDeckViewHeight / 2 + kCountLabelOffsetY;
    _countLabel->setPosition(Vec2(x, y));
    
    // 设置标签颜色
    _countLabel->setTextColor(Color4B::WHITE);
    
    // 添加到场景
    this->addChild(_countLabel);
    
    // 更新计数
    updateCountLabel();
}

void DeckView::clearDeckCardViews() {
    // 从场景中移除所有牌堆卡牌视图
    for (CardView* cardView : _deckCardViews) {
        if (cardView) {
            cardView->removeFromParent();
        }
    }
    
    // 清空列表
    _deckCardViews.clear();
}

void DeckView::initTouchListener() {
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    
    listener->onTouchBegan = [this](Touch* touch, Event* event) -> bool {
        if (!_touchEnabled || _isAnimating) {
            return false;
        }
        
        // 检查牌堆是否为空
        if (_deckCardViews.empty()) {
            return false;
        }
        
        // 检查触摸位置是否在牌堆区域内
        Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
        Size s = this->getContentSize();
        Rect rect = Rect(0, 0, s.width, s.height);
        
        if (rect.containsPoint(locationInNode)) {
            return true;
        }
        
        return false;
    };
    
    listener->onTouchEnded = [this](Touch* touch, Event* event) {
        if (!_touchEnabled || _isAnimating) {
            return;
        }
        
        // 检查牌堆是否为空
        if (_deckCardViews.empty()) {
            return;
        }
        
        // 检查触摸位置是否在牌堆区域内
        Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
        Size s = this->getContentSize();
        Rect rect = Rect(0, 0, s.width, s.height);
        
        if (rect.containsPoint(locationInNode)) {
            // 触发点击回调
            if (_onDeckClickCallback) {
                _onDeckClickCallback();
            }
        }
    };
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

cocos2d::Vec2 DeckView::calculateCardPosition(int index) const {
    // 牌堆卡牌垂直堆叠，每张牌之间有 3 像素的偏移量
    // 底部卡牌在中心位置，顶部卡牌向上偏移
    
    float x = kDeckViewWidth / 2;
    float y = kDeckViewHeight / 2 + index * kStackOffset;
    
    return Vec2(x, y);
}
