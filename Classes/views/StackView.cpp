/**
 * StackView.cpp
 * 
 * 手牌堆区域视图类的实现
 */

#include "StackView.h"
#include "../utils/AnimationUtils.h"

USING_NS_CC;

// 常量定义
namespace {
    const float kStackViewWidth = 1080.0f;      // 手牌区域宽度
    const float kStackViewHeight = 580.0f;      // 手牌区域高度
    const float kTopCardYOffset = 400.0f;       // 顶部牌相对于底部的 Y 偏移
    const float kCardSpacing = 120.0f;          // 手牌之间的间距
    const float kAnimationDuration = 0.2f;      // 动画时长（200 毫秒）
    const float kUndoButtonWidth = 100.0f;      // 回退按钮宽度
    const float kUndoButtonHeight = 100.0f;     // 回退按钮高度
    const float kUndoButtonMargin = 20.0f;      // 回退按钮边距
}

StackView* StackView::create(const GameModel* model, const CardResConfig* config) {
    StackView* ret = new (std::nothrow) StackView();
    if (ret && ret->init(model, config)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool StackView::init(const GameModel* model, const CardResConfig* config) {
    if (!Layer::init()) {
        return false;
    }
    
    // 验证参数
    if (!model || !config) {
        CCLOG("StackView::init - Invalid parameters: model=%p, config=%p", model, config);
        return false;
    }
    
    // 保存引用
    _gameModel = model;
    _resConfig = config;
    _topCardView = nullptr;
    
    // 设置视图尺寸
    this->setContentSize(Size(kStackViewWidth, kStackViewHeight));
    
    // 创建回退按钮
    createUndoButton();
    
    // 创建手牌视图
    createCardViews();
    
    // 创建顶部牌视图
    createTopCardView();
    
    return true;
}

void StackView::updateCards() {
    // 清除现有视图
    clearCardViews();
    clearTopCardView();
    
    // 重新创建视图
    createCardViews();
    createTopCardView();
}

void StackView::playSelectionAnimation(int cardIndex, const cocos2d::Vec2& targetPos, const std::function<void()>& callback) {
    // 验证索引
    if (cardIndex < 0 || cardIndex >= static_cast<int>(_cardViews.size())) {
        CCLOG("StackView::playSelectionAnimation - Invalid card index: %d", cardIndex);
        if (callback) {
            callback();
        }
        return;
    }
    
    // 禁用所有交互
    setAllInteractionEnabled(false);
    
    // 获取要移动的卡牌视图
    CardView* cardView = _cardViews[cardIndex];
    if (!cardView) {
        CCLOG("StackView::playSelectionAnimation - Card view is null at index: %d", cardIndex);
        setAllInteractionEnabled(true);
        if (callback) {
            callback();
        }
        return;
    }
    
    // 将目标位置转换为卡牌视图的父节点坐标系
    Vec2 localTargetPos = this->convertToNodeSpace(targetPos);
    
    // 播放移动动画
    cardView->playMoveTo(localTargetPos, kAnimationDuration, [this, callback]() {
        // 动画完成后重新启用交互
        setAllInteractionEnabled(true);
        
        // 调用回调函数
        if (callback) {
            callback();
        }
    });
}

void StackView::playUndoAnimation(int previousTopCardIndex, const std::function<void()>& callback) {
    // 验证顶部牌视图存在
    if (!_topCardView) {
        CCLOG("StackView::playUndoAnimation - Top card view is null");
        if (callback) {
            callback();
        }
        return;
    }
    
    // 验证索引
    const auto& stackCards = _gameModel->getStackCards();
    if (previousTopCardIndex < 0 || previousTopCardIndex >= static_cast<int>(stackCards.size())) {
        CCLOG("StackView::playUndoAnimation - Invalid previous top card index: %d", previousTopCardIndex);
        if (callback) {
            callback();
        }
        return;
    }
    
    // 禁用所有交互
    setAllInteractionEnabled(false);
    
    // 计算目标位置（之前的手牌位置）
    Vec2 targetPos = calculateCardPosition(previousTopCardIndex, stackCards.size());
    
    // 播放移动动画
    _topCardView->playMoveTo(targetPos, kAnimationDuration, [this, callback]() {
        // 动画完成后重新启用交互
        setAllInteractionEnabled(true);
        
        // 调用回调函数
        if (callback) {
            callback();
        }
    });
}

void StackView::setUndoButtonEnabled(bool enabled) {
    if (_undoButton) {
        _undoButton->setEnabled(enabled);
        _undoButton->setBright(enabled);  // 设置按钮亮度
        
        // 设置按钮的视觉状态（调整透明度）
        if (enabled) {
            _undoButton->setOpacity(255);
            CCLOG("StackView: Undo button ENABLED");
        } else {
            _undoButton->setOpacity(128);
            CCLOG("StackView: Undo button DISABLED");
        }
    }
}

void StackView::setOnCardClickCallback(const std::function<void(int)>& callback) {
    _onCardClickCallback = callback;
}

void StackView::setOnUndoClickCallback(const std::function<void()>& callback) {
    _onUndoClickCallback = callback;
}

const GameModel* StackView::getGameModel() const {
    return _gameModel;
}

const CardResConfig* StackView::getResConfig() const {
    return _resConfig;
}

const std::vector<CardView*>& StackView::getCardViews() const {
    return _cardViews;
}

CardView* StackView::getTopCardView() const {
    return _topCardView;
}

cocos2d::ui::Button* StackView::getUndoButton() const {
    return _undoButton;
}

void StackView::createCardViews() {
    // 【优化】不创建任何手牌视图，只显示顶牌
    // 手牌区只显示当前正在匹配的顶牌，不显示备选的牌堆
    // 这样可以最大程度减少视觉混乱并提升性能
    
    // 【边界情况处理】验证模型和配置对象
    if (!_gameModel || !_resConfig) {
        CCLOG("StackView::createCardViews - Invalid model or config: model=%p, config=%p", _gameModel, _resConfig);
        return;
    }
    
    // 不创建任何手牌视图，所有牌都不显示（只显示顶牌）
    CCLOG("StackView::createCardViews - No stack card views created (only top card is displayed)");
}

void StackView::createTopCardView() {
    const CardModel* topCard = _gameModel->getTopCard();
    if (!topCard) {
        CCLOG("StackView::createTopCardView - No top card available");
        return;
    }
    
    // 创建顶部牌视图
    _topCardView = CardView::create(topCard, _resConfig);
    if (!_topCardView) {
        CCLOG("StackView::createTopCardView - Failed to create top card view");
        return;
    }
    
    // 设置顶部牌位置
    Vec2 position = getTopCardPosition();
    _topCardView->setPosition(position);
    
    // 顶部牌不响应点击（根据需求 1.5）
    _topCardView->setTouchEnabled(false);
    
    // 添加到场景
    this->addChild(_topCardView);
}

void StackView::createUndoButton() {
    // 创建回退按钮（使用默认样式，实际项目中应使用图片资源）
    _undoButton = ui::Button::create();
    if (!_undoButton) {
        CCLOG("StackView::createUndoButton - Failed to create undo button");
        return;
    }
    
    // 设置按钮标题（临时，实际应使用图片）
    _undoButton->setTitleText("Undo");
    _undoButton->setTitleFontSize(24);
    _undoButton->setTitleColor(Color3B::WHITE);
    
    // 设置按钮尺寸
    _undoButton->setContentSize(Size(kUndoButtonWidth, kUndoButtonHeight));
    
    // 设置按钮背景色（临时，实际应使用图片）
    _undoButton->loadTextureNormal("CloseNormal.png");
    
    // 设置按钮位置（左侧，避免与右侧的牌堆重叠）
    float x = kUndoButtonWidth / 2 + kUndoButtonMargin;  // 左侧位置
    float y = 250.0f;  // 从原来的位置往上移动
    _undoButton->setPosition(Vec2(x, y));
    
    // 设置点击回调
    _undoButton->addClickEventListener([this](Ref* sender) {
        if (_onUndoClickCallback) {
            _onUndoClickCallback();
        }
    });
    
    // 初始状态为禁用（无操作历史）
    setUndoButtonEnabled(false);
    
    // 添加到场景
    this->addChild(_undoButton);
}

void StackView::clearCardViews() {
    // 从场景中移除所有手牌视图
    for (CardView* cardView : _cardViews) {
        if (cardView) {
            cardView->removeFromParent();
        }
    }
    
    // 清空列表
    _cardViews.clear();
}

void StackView::clearTopCardView() {
    // 从场景中移除顶部牌视图
    if (_topCardView) {
        _topCardView->removeFromParent();
        _topCardView = nullptr;
    }
}

void StackView::handleCardClick(const CardModel* cardModel) {
    if (!cardModel) {
        return;
    }
    
    // 查找卡牌索引
    int cardIndex = findCardIndex(cardModel);
    if (cardIndex < 0) {
        CCLOG("StackView::handleCardClick - Card not found in stack");
        return;
    }
    
    // 调用回调函数
    if (_onCardClickCallback) {
        _onCardClickCallback(cardIndex);
    }
}

int StackView::findCardIndex(const CardModel* cardModel) const {
    if (!cardModel) {
        return -1;
    }
    
    const auto& stackCards = _gameModel->getStackCards();
    for (size_t i = 0; i < stackCards.size(); ++i) {
        if (stackCards[i].equals(*cardModel)) {
            return static_cast<int>(i);
        }
    }
    
    return -1;
}

cocos2d::Vec2 StackView::calculateCardPosition(int index, int totalCount) const {
    // 计算手牌的水平排列位置
    // 手牌居中排列，间距为 kCardSpacing
    
    float totalWidth = (totalCount - 1) * kCardSpacing;
    float startX = (kStackViewWidth - totalWidth) / 2;
    
    float x = startX + index * kCardSpacing;
    float y = 350.0f;  // 手牌区域的 Y 位置（从150提升到350）
    
    return Vec2(x, y);
}

cocos2d::Vec2 StackView::getTopCardPosition() const {
    // 顶部牌位于手牌区域上方的中心位置
    float x = kStackViewWidth / 2;
    float y = 200.0f;  // 顶部牌的 Y 位置（从kTopCardYOffset=400改为200，相对于StackView的原点）
    
    return Vec2(x, y);
}

void StackView::setAllCardsTouchEnabled(bool enabled) {
    // 设置所有手牌的触摸响应状态
    for (CardView* cardView : _cardViews) {
        if (cardView) {
            cardView->setTouchEnabled(enabled);
        }
    }
    
    // 顶部牌始终不响应触摸
    if (_topCardView) {
        _topCardView->setTouchEnabled(false);
    }
}

void StackView::setAllInteractionEnabled(bool enabled) {
    // 设置所有手牌的触摸响应状态
    setAllCardsTouchEnabled(enabled);
    
    // 设置回退按钮的启用状态
    if (_undoButton) {
        _undoButton->setEnabled(enabled);
    }
}
