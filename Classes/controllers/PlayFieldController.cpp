/**
 * PlayFieldController.cpp
 * 
 * 桌面牌区域控制器实现
 */

#include "PlayFieldController.h"
#include "GameController.h"
#include "StackController.h"
#include "../models/UndoModel.h"
#include "cocos2d.h"

USING_NS_CC;

// ==================== 构造函数和析构函数 ====================

PlayFieldController::PlayFieldController(GameModel* model, UndoManager* undoManager)
    : _gameModel(model)
    , _playfieldView(nullptr)
    , _undoManager(undoManager)
    , _stackController(nullptr)
    , _gameController(nullptr)
{
    // 验证参数
    if (_gameModel == nullptr) {
        CCLOG("PlayFieldController: GameModel cannot be nullptr");
    }
    if (_undoManager == nullptr) {
        CCLOG("PlayFieldController: UndoManager cannot be nullptr");
    }
}

PlayFieldController::~PlayFieldController()
{
    // 不拥有 _gameModel、_playfieldView、_undoManager、_stackController 和 _gameController 的所有权
    // 无需释放内存
    _gameModel = nullptr;
    _playfieldView = nullptr;
    _undoManager = nullptr;
    _stackController = nullptr;
    _gameController = nullptr;
}

// ==================== 初始化方法 ====================

void PlayFieldController::initView(PlayFieldView* view)
{
    if (view == nullptr) {
        CCLOG("PlayFieldController::initView: view cannot be nullptr");
        return;
    }
    
    _playfieldView = view;
    
    // 注册卡牌点击回调
    _playfieldView->setOnCardClickCallback([this](int cardIndex) {
        this->handleCardClick(cardIndex);
    });
    
    CCLOG("PlayFieldController: View initialized successfully");
}

// ==================== 事件处理方法 ====================

void PlayFieldController::handleCardClick(int cardIndex)
{
    // 验证游戏模型和视图是否已初始化
    if (_gameModel == nullptr || _playfieldView == nullptr) {
        CCLOG("PlayFieldController::handleCardClick: Model or View not initialized");
        return;
    }
    
    // 验证卡牌索引是否有效
    if (cardIndex < 0 || cardIndex >= static_cast<int>(_gameModel->getPlayfieldCards().size())) {
        CCLOG("PlayFieldController::handleCardClick: Invalid card index %d", cardIndex);
        return;
    }
    
    // 检查卡牌是否可匹配（点数差为1）
    if (!_gameModel->isPlayfieldCardMatchable(cardIndex)) {
        CCLOG("PlayFieldController::handleCardClick: Card at index %d is not matchable", cardIndex);
        return; // 不可匹配，忽略点击
    }
    
    // 执行匹配逻辑
    replaceTrayWithPlayFieldCard(cardIndex);
}

// ==================== 业务逻辑方法 ====================

void PlayFieldController::replaceTrayWithPlayFieldCard(int cardIndex)
{
    // 验证参数
    if (_gameModel == nullptr || _playfieldView == nullptr || _undoManager == nullptr) {
        CCLOG("PlayFieldController::replaceTrayWithPlayFieldCard: Not initialized");
        return;
    }
    
    // 验证卡牌是否可匹配（包括是否为顶牌的检查）
    if (!_gameModel->isPlayfieldCardMatchable(cardIndex)) {
        CCLOG("PlayFieldController::replaceTrayWithPlayFieldCard: Card at index %d is not matchable", cardIndex);
        return;
    }
    
    // 获取当前顶部牌
    const CardModel* topCard = _gameModel->getTopCard();
    if (topCard == nullptr) {
        CCLOG("PlayFieldController::replaceTrayWithPlayFieldCard: No top card");
        return;
    }
    
    // 获取被匹配的桌面牌
    const CardModel* matchedCard = _gameModel->getPlayfieldCard(cardIndex);
    if (matchedCard == nullptr) {
        CCLOG("PlayFieldController::replaceTrayWithPlayFieldCard: Invalid card index");
        return;
    }
    
    // 获取桌面牌的原始位置（用于回退动画）
    const std::vector<cocos2d::Vec2>& positions = _gameModel->getPlayfieldPositions();
    if (cardIndex >= static_cast<int>(positions.size())) {
        CCLOG("PlayFieldController::replaceTrayWithPlayFieldCard: Position not found");
        return;
    }
    cocos2d::Vec2 originalPosition = positions[cardIndex];
    
    // 创建操作对象并记录到 UndoManager
    TableCardMatchOperation* operation = new TableCardMatchOperation(
        *matchedCard,
        cardIndex,
        originalPosition,
        *topCard
    );
    _undoManager->recordOperation(operation);
    
    CCLOG("PlayFieldController: Matching card at index %d with top card", cardIndex);
    
    // 播放匹配动画
    // 注意：这里需要获取手牌区顶部牌的位置作为目标位置
    // 暂时使用占位符，实际实现需要从 StackView 获取
    cocos2d::Vec2 targetPosition(540, 300); // 占位符：手牌区顶部牌位置
    
    _playfieldView->playMatchAnimation(cardIndex, targetPosition, [this, cardIndex, matchedCard]() {
        // 动画完成后的回调
        // 1. 将匹配的牌设置为新的顶部牌
        _gameModel->replaceTopCard(*matchedCard);
        
        // 2. 从桌面移除该牌
        _gameModel->removePlayfieldCard(cardIndex);
        
        // 3. 更新桌面视图显示
        _playfieldView->updateCards();
        
        // 4. 检查是否胜利（桌面牌全部清空）
        if (_gameModel->getPlayfieldCards().empty()) {
            CCLOG("PlayFieldController: All playfield cards cleared - GAME WON!");
            // 延迟1秒后返回关卡选择场景
            auto delay = DelayTime::create(1.0f);
            auto callback = CallFunc::create([this]() {
                this->handleGameWon();
            });
            auto sequence = Sequence::create(delay, callback, nullptr);
            _playfieldView->runAction(sequence);
            return; // 不再执行后续的翻牌动画
        }
        
        // 5. 播放新顶牌的翻牌动画
        _playfieldView->playTopCardFlipAnimation(cardIndex, [this]() {
            // 6. 翻牌动画完成后，更新手牌区和回退按钮
            if (_stackController != nullptr) {
                _stackController->getStackView()->updateCards();
                _stackController->updateUndoButtonState();
                CCLOG("PlayFieldController: StackView and undo button updated after match");
            } else {
                CCLOG("PlayFieldController: Warning - StackController is nullptr, cannot update StackView");
            }
        });
        
        CCLOG("PlayFieldController: Match animation completed, model and view updated");
    });
}

// ==================== 查询方法 ====================

GameModel* PlayFieldController::getGameModel() const
{
    return _gameModel;
}

PlayFieldView* PlayFieldController::getPlayFieldView() const
{
    return _playfieldView;
}

void PlayFieldController::setStackController(StackController* stackController)
{
    _stackController = stackController;
    CCLOG("PlayFieldController: StackController reference set");
}


void PlayFieldController::setGameController(GameController* gameController)
{
    _gameController = gameController;
    CCLOG("PlayFieldController: GameController reference set");
}

void PlayFieldController::handleGameWon()
{
    CCLOG("PlayFieldController::handleGameWon() - Game completed!");
    
    if (_gameController == nullptr) {
        CCLOG("PlayFieldController::handleGameWon() - Error: _gameController is nullptr");
        return;
    }
    
    if (_playfieldView == nullptr) {
        CCLOG("PlayFieldController::handleGameWon() - Error: _playfieldView is nullptr");
        return;
    }
    
    // 获取当前关卡ID
    int levelId = _gameController->getCurrentLevelId();
    
    // 显示胜利提示
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    // 创建半透明黑色背景
    auto background = LayerColor::create(Color4B(0, 0, 0, 180));
    _playfieldView->addChild(background, 100);
    
    // 创建"恭喜通关!"标签
    auto congratsLabel = Label::createWithSystemFont("Congratulations!", "Arial", 80);
    congratsLabel->setTextColor(Color4B(255, 215, 0, 255));  // 金色
    congratsLabel->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                    origin.y + visibleSize.height / 2 + 100));
    background->addChild(congratsLabel);
    
    // 创建关卡完成标签
    std::string levelText = "Level " + std::to_string(levelId) + " Complete!";
    auto levelLabel = Label::createWithSystemFont(levelText, "Arial", 50);
    levelLabel->setTextColor(Color4B(255, 255, 255, 255));  // 白色
    levelLabel->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                 origin.y + visibleSize.height / 2));
    background->addChild(levelLabel);
    
    // 创建提示标签
    auto hintLabel = Label::createWithSystemFont("Returning to level selection...", "Arial", 35);
    hintLabel->setTextColor(Color4B(200, 200, 200, 255));  // 浅灰色
    hintLabel->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                origin.y + visibleSize.height / 2 - 100));
    background->addChild(hintLabel);
    
    // 添加缩放动画效果
    congratsLabel->setScale(0.0f);
    auto scaleUp = ScaleTo::create(0.3f, 1.2f);
    auto scaleDown = ScaleTo::create(0.2f, 1.0f);
    auto scaleSeq = Sequence::create(scaleUp, scaleDown, nullptr);
    congratsLabel->runAction(scaleSeq);
    
    // 2秒后返回关卡选择场景
    auto delay = DelayTime::create(2.0f);
    auto callback = CallFunc::create([this, levelId]() {
        // 通知关卡完成
        _gameController->notifyLevelCompleted(levelId);
        
        // 返回关卡选择场景
        _gameController->returnToLevelSelection();
    });
    auto sequence = Sequence::create(delay, callback, nullptr);
    background->runAction(sequence);
}
