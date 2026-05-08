/**
 * CardView.cpp
 * 
 * 卡牌视图类实现
 */

#include "CardView.h"
#include "cocos2d.h"

USING_NS_CC;

// 创建 CardView 实例
CardView* CardView::create(const CardModel* model, const CardResConfig* config)
{
    CardView* ret = new (std::nothrow) CardView();
    if (ret && ret->init(model, config))
    {
        ret->autorelease();
        return ret;
    }
    else
    {
        delete ret;
        ret = nullptr;
        return nullptr;
    }
}

// 初始化 CardView
bool CardView::init(const CardModel* model, const CardResConfig* config)
{
    if (!Node::init())
    {
        return false;
    }
    
    // 验证输入参数
    if (model == nullptr || config == nullptr)
    {
        CCLOG("CardView::init - Invalid parameters (model or config is null)");
        return false;
    }
    
    // 保存模型和配置引用
    _cardModel = model;
    _resConfig = config;
    _touchEnabled = true;
    _isFaceUp = true;  // 默认正面朝上
    _isFlipping = false;
    _frontSprite = nullptr;
    _backSprite = nullptr;
    
    // 创建正面精灵
    createFrontSprite();
    
    // 创建背面精灵
    createBackSprite();
    
    // 设置卡牌大小（增大 50%）
    this->setContentSize(Size(120, 180));
    
    // 初始化触摸监听器
    initTouchListener();
    
    return true;
}

// 创建正面精灵
void CardView::createFrontSprite()
{
    // 创建一个容器节点来组合所有组件
    _frontSprite = Sprite::create();
    if (!_frontSprite)
    {
        CCLOG("CardView::createFrontSprite - Failed to create front sprite");
        return;
    }
    
    // 1. 加载卡牌背景
    auto cardBackground = Sprite::create("res_extracted/res/card_general.png");
    if (!cardBackground)
    {
        CCLOG("CardView::createFrontSprite - Failed to load card background, trying alternative path");
        cardBackground = Sprite::create("res/card_general.png");
    }
    
    if (!cardBackground)
    {
        CCLOG("CardView::createFrontSprite - Failed to load card background, using fallback");
        // 使用备用方案：绘制简单矩形
        auto drawNode = DrawNode::create();
        drawNode->drawSolidRect(Vec2(-60, -90), Vec2(60, 90), Color4F(1.0f, 1.0f, 1.0f, 1.0f));
        drawNode->drawRect(Vec2(-60, -90), Vec2(60, 90), Color4F::BLACK);
        _frontSprite->addChild(drawNode);
    }
    else
    {
        // 获取背景原始尺寸
        Size bgSize = cardBackground->getContentSize();
        
        // 缩放背景以适应卡牌大小 (120x180)
        float scaleX = 120.0f / bgSize.width;
        float scaleY = 180.0f / bgSize.height;
        float scale = std::min(scaleX, scaleY);  // 保持宽高比
        
        cardBackground->setScale(scale);
        cardBackground->setPosition(Vec2(0, 0));
        _frontSprite->addChild(cardBackground, 0);
        
        CCLOG("CardView::createFrontSprite - Background loaded, size: %.0fx%.0f, scale: %.2f", 
              bgSize.width, bgSize.height, scale);
    }
    
    // 2. 确定是红色还是黑色
    bool isRed = (_cardModel->getSuit() == CardSuitType::CST_HEARTS || 
                  _cardModel->getSuit() == CardSuitType::CST_DIAMONDS);
    std::string colorPrefix = isRed ? "red" : "black";
    
    // 3. 确定牌面值
    std::string faceStr;
    switch (_cardModel->getFace()) {
    case CardFaceType::CFT_ACE: faceStr = "A"; break;
    case CardFaceType::CFT_TWO: faceStr = "2"; break;
    case CardFaceType::CFT_THREE: faceStr = "3"; break;
    case CardFaceType::CFT_FOUR: faceStr = "4"; break;
    case CardFaceType::CFT_FIVE: faceStr = "5"; break;
    case CardFaceType::CFT_SIX: faceStr = "6"; break;
    case CardFaceType::CFT_SEVEN: faceStr = "7"; break;
    case CardFaceType::CFT_EIGHT: faceStr = "8"; break;
    case CardFaceType::CFT_NINE: faceStr = "9"; break;
    case CardFaceType::CFT_TEN: faceStr = "10"; break;
    case CardFaceType::CFT_JACK: faceStr = "J"; break;
    case CardFaceType::CFT_QUEEN: faceStr = "Q"; break;
    case CardFaceType::CFT_KING: faceStr = "K"; break;
    default: faceStr = "2"; break;
    }
    
    // 4. 不加载左上角的小数字，只使用中间的大数字
    // 注释掉小数字的加载
    /*
    std::string smallNumberPath = "res_extracted/res/number/small_" + colorPrefix + "_" + faceStr + ".png";
    auto smallNumber = Sprite::create(smallNumberPath);
    if (!smallNumber)
    {
        smallNumberPath = "res/number/small_" + colorPrefix + "_" + faceStr + ".png";
        smallNumber = Sprite::create(smallNumberPath);
    }
    
    if (smallNumber)
    {
        smallNumber->setAnchorPoint(Vec2(0, 1));
        smallNumber->setPosition(Vec2(-32, 52));
        smallNumber->setScale(0.8f);
        _frontSprite->addChild(smallNumber, 1);
        CCLOG("CardView::createFrontSprite - Small number loaded: %s", smallNumberPath.c_str());
    }
    else
    {
        CCLOG("CardView::createFrontSprite - Failed to load small number: %s", smallNumberPath.c_str());
    }
    */
    
    // 5. 加载中间的大数字
    std::string bigNumberPath = "res_extracted/res/number/big_" + colorPrefix + "_" + faceStr + ".png";
    auto bigNumber = Sprite::create(bigNumberPath);
    if (!bigNumber)
    {
        bigNumberPath = "res/number/big_" + colorPrefix + "_" + faceStr + ".png";
        bigNumber = Sprite::create(bigNumberPath);
    }
    
    if (bigNumber)
    {
        bigNumber->setPosition(Vec2(0, 0));  // 中心位置
        bigNumber->setScale(0.75f);  // 放大到 0.75 倍
        _frontSprite->addChild(bigNumber, 1);
        CCLOG("CardView::createFrontSprite - Big number loaded: %s", bigNumberPath.c_str());
    }
    else
    {
        CCLOG("CardView::createFrontSprite - Failed to load big number: %s", bigNumberPath.c_str());
    }
    
    // 6. 加载花色图标（放在右上角）
    std::string suitName;
    switch (_cardModel->getSuit()) {
    case CardSuitType::CST_HEARTS: suitName = "heart"; break;
    case CardSuitType::CST_DIAMONDS: suitName = "diamond"; break;
    case CardSuitType::CST_CLUBS: suitName = "club"; break;
    case CardSuitType::CST_SPADES: suitName = "spade"; break;
    default: suitName = "heart"; break;
    }
    
    std::string suitPath = "res_extracted/res/suits/" + suitName + ".png";
    auto suitIcon = Sprite::create(suitPath);
    if (!suitIcon)
    {
        suitPath = "res/suits/" + suitName + ".png";
        suitIcon = Sprite::create(suitPath);
    }
    
    if (suitIcon)
    {
        suitIcon->setAnchorPoint(Vec2(1, 1));  // 右上角锚点
        suitIcon->setPosition(Vec2(52, 82));  // 右上角位置，按比例调整
        suitIcon->setScale(0.9f);  // 放大花色图标
        _frontSprite->addChild(suitIcon, 1);
        CCLOG("CardView::createFrontSprite - Suit icon loaded: %s", suitPath.c_str());
    }
    else
    {
        CCLOG("CardView::createFrontSprite - Failed to load suit icon: %s", suitPath.c_str());
    }
    
    // 设置可见性
    _frontSprite->setVisible(_isFaceUp);
    this->addChild(_frontSprite);
    
    CCLOG("CardView::createFrontSprite - Card created: %s of %s", faceStr.c_str(), suitName.c_str());
}

// 创建背面精灵
void CardView::createBackSprite()
{
    // 创建背面精灵容器
    _backSprite = Sprite::create();
    if (!_backSprite)
    {
        CCLOG("CardView::createBackSprite - Failed to create back sprite");
        return;
    }
    
    // 尝试从 CardResConfig 加载卡牌背面纹理
    std::string backTexturePath = _resConfig->getCardBackTexturePath();
    
    // 创建背面背景（深蓝色带边框）
    auto backDrawNode = DrawNode::create();
    
    // 外边框（金色）
    backDrawNode->drawSolidRect(Vec2(-60, -90), Vec2(60, 90), Color4F(0.8f, 0.6f, 0.2f, 1.0f));
    
    // 内部区域（深蓝色）
    backDrawNode->drawSolidRect(Vec2(-56, -86), Vec2(56, 86), Color4F(0.1f, 0.2f, 0.5f, 1.0f));
    
    // 装饰图案（菱形）
    Vec2 diamond1[] = {Vec2(0, 30), Vec2(22, 0), Vec2(0, -30), Vec2(-22, 0)};
    backDrawNode->drawSolidPoly(diamond1, 4, Color4F(0.2f, 0.3f, 0.6f, 0.5f));
    
    Vec2 diamond2[] = {Vec2(0, 45), Vec2(30, 0), Vec2(0, -45), Vec2(-30, 0)};
    backDrawNode->drawPoly(diamond2, 4, true, Color4F(0.3f, 0.4f, 0.7f, 0.8f));
    
    _backSprite->addChild(backDrawNode);
    
    // 添加文字装饰
    auto backLabel = Label::createWithSystemFont("CARD", "Arial", 20);
    if (backLabel)
    {
        backLabel->setPosition(Vec2(0, 0));
        backLabel->setTextColor(Color4B(200, 200, 255, 180));
        backLabel->setRotation(45);  // 旋转45度
        _backSprite->addChild(backLabel);
    }
    
    // 设置可见性
    _backSprite->setVisible(!_isFaceUp);
    this->addChild(_backSprite);
    
    CCLOG("CardView::createBackSprite - Back sprite created");
}

// 播放移动到目标位置的动画
void CardView::playMoveTo(const cocos2d::Vec2& targetPos, float duration, const std::function<void()>& callback)
{
    auto moveTo = MoveTo::create(duration, targetPos);
    auto callbackAction = CallFunc::create(callback);
    auto sequence = Sequence::create(moveTo, callbackAction, nullptr);
    this->runAction(sequence);
}

// 设置触摸响应状态
void CardView::setTouchEnabled(bool enabled)
{
    _touchEnabled = enabled;
}

// 获取触摸响应状态
bool CardView::isTouchEnabled() const
{
    return _touchEnabled;
}

// 设置点击回调函数
void CardView::setOnClickCallback(const std::function<void(const CardModel*)>& callback)
{
    _onClickCallback = callback;
}

// 获取卡牌数据模型
const CardModel* CardView::getCardModel() const
{
    return _cardModel;
}

// 获取资源配置
const CardResConfig* CardView::getResConfig() const
{
    return _resConfig;
}

// 初始化触摸事件监听器
void CardView::initTouchListener()
{
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    
    listener->onTouchBegan = CC_CALLBACK_2(CardView::onTouchBegan, this);
    listener->onTouchEnded = CC_CALLBACK_2(CardView::onTouchEnded, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

// 处理触摸开始事件
bool CardView::onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event)
{
    if (!_touchEnabled)
    {
        return false;
    }
    
    Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
    Size s = this->getContentSize();
    Rect rect = Rect(-s.width/2, -s.height/2, s.width, s.height);
    
    if (rect.containsPoint(locationInNode))
    {
        return true;
    }
    
    return false;
}

// 处理触摸结束事件
void CardView::onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event)
{
    if (!_touchEnabled)
    {
        return;
    }
    
    Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
    Size s = this->getContentSize();
    Rect rect = Rect(-s.width/2, -s.height/2, s.width, s.height);
    
    if (rect.containsPoint(locationInNode))
    {
        // 触发点击回调
        if (_onClickCallback)
        {
            _onClickCallback(_cardModel);
        }
    }
}

// 设置卡牌正反面状态
void CardView::setFaceUp(bool faceUp, bool animated)
{
    if (_isFaceUp == faceUp)
    {
        return;  // 状态相同，无需改变
    }
    
    _isFaceUp = faceUp;
    
    if (animated)
    {
        playFlipAnimation(0.25f, nullptr);
    }
    else
    {
        // 直接切换可见性
        if (_frontSprite)
        {
            _frontSprite->setVisible(_isFaceUp);
        }
        if (_backSprite)
        {
            _backSprite->setVisible(!_isFaceUp);
        }
    }
}

// 获取卡牌正反面状态
bool CardView::isFaceUp() const
{
    return _isFaceUp;
}

// 播放翻牌动画
void CardView::playFlipAnimation(float duration, const std::function<void()>& callback)
{
    if (_isFlipping)
    {
        CCLOG("CardView::playFlipAnimation - Animation already in progress");
        if (callback) callback();
        return;
    }
    
    _isFlipping = true;
    
    // 禁用触摸
    bool originalTouchEnabled = _touchEnabled;
    setTouchEnabled(false);
    
    // 第一阶段：缩放到 0（前半段）
    auto scaleDown = ScaleTo::create(duration / 2, 0.0f, 1.0f);
    auto easeScaleDown = EaseInOut::create(scaleDown, 2.0f);
    
    // 中间切换正反面
    auto switchSprite = CallFunc::create([this]() {
        if (_frontSprite)
        {
            _frontSprite->setVisible(_isFaceUp);
        }
        if (_backSprite)
        {
            _backSprite->setVisible(!_isFaceUp);
        }
    });
    
    // 第二阶段：缩放到 1（后半段）
    auto scaleUp = ScaleTo::create(duration / 2, 1.0f, 1.0f);
    auto easeScaleUp = EaseInOut::create(scaleUp, 2.0f);
    
    // 动画完成回调
    auto onComplete = CallFunc::create([this, originalTouchEnabled, callback]() {
        _isFlipping = false;
        setTouchEnabled(originalTouchEnabled);
        if (callback) callback();
    });
    
    // 组合动画序列
    auto sequence = Sequence::create(easeScaleDown, switchSprite, easeScaleUp, onComplete, nullptr);
    this->runAction(sequence);
}

// 获取是否正在翻牌
bool CardView::isFlipping() const
{
    return _isFlipping;
}
