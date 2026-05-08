/**
 * GameModelFromLevelGenerator.cpp
 * 
 * GameModelFromLevelGenerator 类的实现
 */

#include "GameModelFromLevelGenerator.h"
#include <algorithm>
#include <random>
#include <ctime>

GameModel* GameModelFromLevelGenerator::generateGameModel(const LevelConfig& config) {
    // 创建新的 GameModel 实例
    GameModel* gameModel = new GameModel();
    
    // 1. 处理桌面牌配置
    // 遍历 LevelConfig 中的桌面牌配置数组
    const std::vector<CardConfig>& playfieldCards = config.getPlayfieldCards();
    
    CCLOG("GameModelFromLevelGenerator: Processing %zu playfield cards", playfieldCards.size());
    
    for (const CardConfig& cardConfig : playfieldCards) {
        // 为每张桌面牌创建 CardModel 实例
        CardModel card(cardConfig.suit, cardConfig.face);
        
        // 将卡牌及其位置添加到 GameModel 的桌面牌列表
        gameModel->addPlayfieldCard(card, cardConfig.position);
    }
    
    // 2. 处理手牌堆配置
    // 遍历 LevelConfig 中的手牌堆配置数组
    const std::vector<CardConfig>& stackCards = config.getStackCards();
    
    CCLOG("GameModelFromLevelGenerator: Processing %zu stack cards", stackCards.size());
    
    for (const CardConfig& cardConfig : stackCards) {
        // 为每张手牌创建 CardModel 实例
        CardModel card(cardConfig.suit, cardConfig.face);
        
        // 将卡牌添加到 GameModel 的手牌堆列表
        gameModel->addStackCard(card);
    }
    
    // 3. 设置初始顶部牌索引
    // 如果手牌堆不为空，设置顶部牌索引为最后一张手牌（索引 N-1）
    // 配置文件中：索引 0 = 底牌，索引 N-1 = 顶牌
    // 如果手牌堆为空，保持默认值 -1（无效状态）
    if (!stackCards.empty()) {
        gameModel->setTopCardIndex(static_cast<int>(stackCards.size()) - 1);
    }
    
    // 4. 处理牌堆配置
    // 遍历 LevelConfig 中的牌堆配置数组
    const std::vector<CardConfig>& deckCards = config.getDeckCards();
    
    if (!deckCards.empty()) {
        CCLOG("GameModelFromLevelGenerator: Initializing deck with %zu cards from config", deckCards.size());
        for (const CardConfig& cardConfig : deckCards) {
            // 为每张牌堆卡牌创建 CardModel 实例
            CardModel card(cardConfig.suit, cardConfig.face);
            
            // 将卡牌添加到 GameModel 的牌堆列表
            gameModel->addCardToDeckTop(card);
        }
        CCLOG("GameModelFromLevelGenerator: Deck initialized with %d cards", gameModel->getDeckCardCount());
    } else {
        CCLOG("GameModelFromLevelGenerator: No deck cards in config");
    }
    
    // 返回完整配置的 GameModel 指针
    return gameModel;
}
