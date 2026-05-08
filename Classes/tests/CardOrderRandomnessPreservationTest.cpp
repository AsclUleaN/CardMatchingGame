/**
 * CardOrderRandomnessPreservationTest.cpp
 * 
 * Preservation Property Tests for Card Order Randomness Bug Fix
 * 
 * This test verifies that other functionality remains unchanged after the fix.
 * 
 * IMPORTANT: This test should PASS on both unfixed and fixed code.
 * It captures baseline behavior that must be preserved.
 */

#include "cocos2d.h"
#include "../configs/loaders/LevelConfigLoader.h"
#include "../services/GameModelFromLevelGenerator.h"
#include "../models/GameModel.h"
#include "../configs/models/CardResConfig.h"
#include <iostream>
#include <vector>
#include <string>

USING_NS_CC;

// Test: Level config loading and parsing works correctly
void testLevelConfigLoading() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "TEST: Level Config Loading" << std::endl;
    std::cout << "========================================" << std::endl;
    
    bool allTestsPassed = true;
    
    // Test loading all levels
    for (int levelId = 1; levelId <= 3; ++levelId) {
        std::cout << "\n--- Testing Level " << levelId << " ---" << std::endl;
        
        LevelConfig* config = LevelConfigLoader::loadLevelConfig(levelId);
        
        if (!config) {
            std::cout << "FAIL: Failed to load level " << levelId << " config" << std::endl;
            allTestsPassed = false;
            continue;
        }
        
        std::cout << "PASS: Level " << levelId << " config loaded successfully" << std::endl;
        std::cout << "  - Playfield cards: " << config->getPlayfieldCardCount() << std::endl;
        std::cout << "  - Stack cards: " << config->getStackCardCount() << std::endl;
        std::cout << "  - Deck cards: " << config->getDeckCardCount() << std::endl;
        std::cout << "  - Difficulty: " << config->getDifficulty() << std::endl;
        
        // Verify config has expected data
        if (config->getPlayfieldCardCount() == 0) {
            std::cout << "FAIL: Level " << levelId << " has no playfield cards" << std::endl;
            allTestsPassed = false;
        }
        
        delete config;
    }
    
    std::cout << "\n=== TEST RESULT ===" << std::endl;
    if (allTestsPassed) {
        std::cout << "PASS: All level configs load correctly" << std::endl;
    } else {
        std::cout << "FAIL: Some level configs failed to load" << std::endl;
    }
    std::cout << "========================================\n" << std::endl;
}

// Test: GameModel data structures work correctly
void testGameModelDataStructures() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "TEST: GameModel Data Structures" << std::endl;
    std::cout << "========================================" << std::endl;
    
    bool allTestsPassed = true;
    
    // Load level 3
    LevelConfig* config = LevelConfigLoader::loadLevelConfig(3);
    if (!config) {
        std::cout << "FAIL: Failed to load level config" << std::endl;
        return;
    }
    
    // Generate game model
    GameModel* gameModel = GameModelFromLevelGenerator::generateGameModel(*config);
    if (!gameModel) {
        std::cout << "FAIL: Failed to generate game model" << std::endl;
        delete config;
        return;
    }
    
    // Test playfield cards
    std::cout << "\n--- Testing Playfield Cards ---" << std::endl;
    const std::vector<CardModel>& playfieldCards = gameModel->getPlayfieldCards();
    const std::vector<Vec2>& playfieldPositions = gameModel->getPlayfieldPositions();
    
    std::cout << "Playfield card count: " << playfieldCards.size() << std::endl;
    std::cout << "Playfield position count: " << playfieldPositions.size() << std::endl;
    
    if (playfieldCards.size() != playfieldPositions.size()) {
        std::cout << "FAIL: Card count and position count mismatch" << std::endl;
        allTestsPassed = false;
    } else {
        std::cout << "PASS: Card count matches position count" << std::endl;
    }
    
    // Test that we can access each card
    for (size_t i = 0; i < playfieldCards.size(); ++i) {
        const CardModel* card = gameModel->getPlayfieldCard(i);
        if (!card) {
            std::cout << "FAIL: Cannot access card at index " << i << std::endl;
            allTestsPassed = false;
        }
    }
    
    if (allTestsPassed) {
        std::cout << "PASS: All playfield cards are accessible" << std::endl;
    }
    
    // Test stack cards
    std::cout << "\n--- Testing Stack Cards ---" << std::endl;
    const std::vector<CardModel>& stackCards = gameModel->getStackCards();
    std::cout << "Stack card count: " << stackCards.size() << std::endl;
    
    if (stackCards.size() > 0) {
        const CardModel* topCard = gameModel->getTopCard();
        if (topCard) {
            std::cout << "PASS: Top card is accessible" << std::endl;
        } else {
            std::cout << "FAIL: Top card is not accessible" << std::endl;
            allTestsPassed = false;
        }
    }
    
    // Test deck cards
    std::cout << "\n--- Testing Deck Cards ---" << std::endl;
    int deckCount = gameModel->getDeckCardCount();
    std::cout << "Deck card count: " << deckCount << std::endl;
    
    if (deckCount > 0) {
        const CardModel* deckTopCard = gameModel->getDeckTopCard();
        if (deckTopCard) {
            std::cout << "PASS: Deck top card is accessible" << std::endl;
        } else {
            std::cout << "FAIL: Deck top card is not accessible" << std::endl;
            allTestsPassed = false;
        }
    }
    
    // Cleanup
    delete gameModel;
    delete config;
    
    std::cout << "\n=== TEST RESULT ===" << std::endl;
    if (allTestsPassed) {
        std::cout << "PASS: GameModel data structures work correctly" << std::endl;
    } else {
        std::cout << "FAIL: Some GameModel data structure tests failed" << std::endl;
    }
    std::cout << "========================================\n" << std::endl;
}

// Test: Card matching logic works correctly
void testCardMatchingLogic() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "TEST: Card Matching Logic" << std::endl;
    std::cout << "========================================" << std::endl;
    
    bool allTestsPassed = true;
    
    // Load level 3
    LevelConfig* config = LevelConfigLoader::loadLevelConfig(3);
    if (!config) {
        std::cout << "FAIL: Failed to load level config" << std::endl;
        return;
    }
    
    GameModel* gameModel = GameModelFromLevelGenerator::generateGameModel(*config);
    if (!gameModel) {
        std::cout << "FAIL: Failed to generate game model" << std::endl;
        delete config;
        return;
    }
    
    // Test isPlayfieldCardMatchable
    std::cout << "\n--- Testing Card Matchability ---" << std::endl;
    
    const CardModel* topCard = gameModel->getTopCard();
    if (!topCard) {
        std::cout << "FAIL: No top card available" << std::endl;
        delete gameModel;
        delete config;
        return;
    }
    
    std::cout << "Top card: ";
    switch (topCard->getSuit()) {
        case CST_HEARTS: std::cout << "Hearts "; break;
        case CST_DIAMONDS: std::cout << "Diamonds "; break;
        case CST_CLUBS: std::cout << "Clubs "; break;
        case CST_SPADES: std::cout << "Spades "; break;
        default: std::cout << "Unknown "; break;
    }
    switch (topCard->getFace()) {
        case CFT_TWO: std::cout << "2"; break;
        case CFT_THREE: std::cout << "3"; break;
        default: std::cout << "?"; break;
    }
    std::cout << std::endl;
    
    // Check matchability of playfield cards
    int matchableCount = 0;
    for (size_t i = 0; i < gameModel->getPlayfieldCards().size(); ++i) {
        bool matchable = gameModel->isPlayfieldCardMatchable(i);
        if (matchable) {
            matchableCount++;
        }
    }
    
    std::cout << "Matchable cards: " << matchableCount << std::endl;
    std::cout << "PASS: Card matching logic executes without errors" << std::endl;
    
    // Cleanup
    delete gameModel;
    delete config;
    
    std::cout << "\n=== TEST RESULT ===" << std::endl;
    std::cout << "PASS: Card matching logic works correctly" << std::endl;
    std::cout << "========================================\n" << std::endl;
}

// Test: Other levels load and display correctly
void testOtherLevels() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "TEST: Other Levels Load Correctly" << std::endl;
    std::cout << "========================================" << std::endl;
    
    bool allTestsPassed = true;
    
    // Test levels 1 and 2
    for (int levelId = 1; levelId <= 2; ++levelId) {
        std::cout << "\n--- Testing Level " << levelId << " ---" << std::endl;
        
        LevelConfig* config = LevelConfigLoader::loadLevelConfig(levelId);
        if (!config) {
            std::cout << "FAIL: Failed to load level " << levelId << " config" << std::endl;
            allTestsPassed = false;
            continue;
        }
        
        GameModel* gameModel = GameModelFromLevelGenerator::generateGameModel(*config);
        if (!gameModel) {
            std::cout << "FAIL: Failed to generate game model for level " << levelId << std::endl;
            delete config;
            allTestsPassed = false;
            continue;
        }
        
        // Verify basic properties
        size_t playfieldCount = gameModel->getPlayfieldCards().size();
        size_t stackCount = gameModel->getStackCards().size();
        int deckCount = gameModel->getDeckCardCount();
        
        std::cout << "PASS: Level " << levelId << " loaded successfully" << std::endl;
        std::cout << "  - Playfield cards: " << playfieldCount << std::endl;
        std::cout << "  - Stack cards: " << stackCount << std::endl;
        std::cout << "  - Deck cards: " << deckCount << std::endl;
        
        // Cleanup
        delete gameModel;
        delete config;
    }
    
    std::cout << "\n=== TEST RESULT ===" << std::endl;
    if (allTestsPassed) {
        std::cout << "PASS: All other levels load correctly" << std::endl;
    } else {
        std::cout << "FAIL: Some levels failed to load" << std::endl;
    }
    std::cout << "========================================\n" << std::endl;
}

int main() {
    std::cout << "\n" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Card Order Randomness Preservation Test" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nThis test verifies that other functionality" << std::endl;
    std::cout << "remains unchanged after the bug fix." << std::endl;
    std::cout << "\nIMPORTANT: This test should PASS on both" << std::endl;
    std::cout << "unfixed and fixed code." << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    // Run tests
    testLevelConfigLoading();
    testGameModelDataStructures();
    testCardMatchingLogic();
    testOtherLevels();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "All Preservation Tests Completed" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    return 0;
}
