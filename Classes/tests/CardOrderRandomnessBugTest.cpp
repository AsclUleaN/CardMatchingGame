/**
 * CardOrderRandomnessBugTest.cpp
 * 
 * Bug Condition Exploration Test for Card Order Randomness Bug
 * 
 * This test verifies that card order is consistent across multiple level loads.
 * 
 * CRITICAL: This test MUST FAIL on unfixed code - failure confirms the bug exists.
 * DO NOT attempt to fix the test or the code when it fails.
 * 
 * Expected behavior: Multiple loads of the same level should produce identical card order
 * that matches the config file order.
 */

#include "cocos2d.h"
#include "../configs/loaders/LevelConfigLoader.h"
#include "../services/GameModelFromLevelGenerator.h"
#include "../models/GameModel.h"
#include "../views/PlayFieldView.h"
#include "../configs/models/CardResConfig.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>

USING_NS_CC;

// Helper function to get card order from GameModel
std::vector<std::string> getCardOrder(const GameModel* gameModel) {
    std::vector<std::string> cardOrder;
    const std::vector<CardModel>& cards = gameModel->getPlayfieldCards();
    const std::vector<Vec2>& positions = gameModel->getPlayfieldPositions();
    
    for (size_t i = 0; i < cards.size(); ++i) {
        std::ostringstream oss;
        oss << "Card[" << i << "]: ";
        
        // Get suit
        switch (cards[i].getSuit()) {
            case CST_HEARTS: oss << "Hearts "; break;
            case CST_DIAMONDS: oss << "Diamonds "; break;
            case CST_CLUBS: oss << "Clubs "; break;
            case CST_SPADES: oss << "Spades "; break;
            default: oss << "Unknown "; break;
        }
        
        // Get face
        switch (cards[i].getFace()) {
            case CFT_ACE: oss << "A"; break;
            case CFT_TWO: oss << "2"; break;
            case CFT_THREE: oss << "3"; break;
            case CFT_FOUR: oss << "4"; break;
            case CFT_FIVE: oss << "5"; break;
            case CFT_SIX: oss << "6"; break;
            case CFT_SEVEN: oss << "7"; break;
            case CFT_EIGHT: oss << "8"; break;
            case CFT_NINE: oss << "9"; break;
            case CFT_TEN: oss << "10"; break;
            case CFT_JACK: oss << "J"; break;
            case CFT_QUEEN: oss << "Q"; break;
            case CFT_KING: oss << "K"; break;
            default: oss << "?"; break;
        }
        
        oss << " at (" << positions[i].x << ", " << positions[i].y << ")";
        cardOrder.push_back(oss.str());
    }
    
    return cardOrder;
}

// Helper function to compare two card orders
bool compareCardOrders(const std::vector<std::string>& order1, 
                       const std::vector<std::string>& order2) {
    if (order1.size() != order2.size()) {
        return false;
    }
    
    for (size_t i = 0; i < order1.size(); ++i) {
        if (order1[i] != order2[i]) {
            return false;
        }
    }
    
    return true;
}

// Helper function to print card order
void printCardOrder(const std::vector<std::string>& order, int attemptNumber) {
    std::cout << "\n=== Attempt " << attemptNumber << " Card Order ===" << std::endl;
    for (size_t i = 0; i < order.size(); ++i) {
        std::cout << order[i] << std::endl;
    }
}

// Test: Multiple loads of the same level should produce identical card order
void testCardOrderConsistency() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "TEST: Card Order Consistency" << std::endl;
    std::cout << "========================================" << std::endl;
    
    const int LEVEL_ID = 3;
    const int NUM_ATTEMPTS = 5;
    
    std::vector<std::vector<std::string>> allOrders;
    
    // Load the same level multiple times and record card order
    for (int attempt = 1; attempt <= NUM_ATTEMPTS; ++attempt) {
        std::cout << "\n--- Loading Level " << LEVEL_ID << " (Attempt " << attempt << ") ---" << std::endl;
        
        // Load level config
        LevelConfig* config = LevelConfigLoader::loadLevelConfig(LEVEL_ID);
        if (!config) {
            std::cout << "ERROR: Failed to load level config" << std::endl;
            return;
        }
        
        // Generate game model
        GameModel* gameModel = GameModelFromLevelGenerator::generateGameModel(*config);
        if (!gameModel) {
            std::cout << "ERROR: Failed to generate game model" << std::endl;
            delete config;
            return;
        }
        
        // Get card order
        std::vector<std::string> cardOrder = getCardOrder(gameModel);
        allOrders.push_back(cardOrder);
        
        // Print card order
        printCardOrder(cardOrder, attempt);
        
        // Cleanup
        delete gameModel;
        delete config;
    }
    
    // Compare all orders
    std::cout << "\n=== Comparing Card Orders ===" << std::endl;
    bool allOrdersMatch = true;
    
    for (int i = 1; i < NUM_ATTEMPTS; ++i) {
        bool match = compareCardOrders(allOrders[0], allOrders[i]);
        std::cout << "Attempt 1 vs Attempt " << (i + 1) << ": " 
                  << (match ? "MATCH" : "MISMATCH") << std::endl;
        
        if (!match) {
            allOrdersMatch = false;
            
            // Print differences
            std::cout << "  Differences found:" << std::endl;
            for (size_t j = 0; j < allOrders[0].size() && j < allOrders[i].size(); ++j) {
                if (allOrders[0][j] != allOrders[i][j]) {
                    std::cout << "    Position " << j << ":" << std::endl;
                    std::cout << "      Attempt 1: " << allOrders[0][j] << std::endl;
                    std::cout << "      Attempt " << (i + 1) << ": " << allOrders[i][j] << std::endl;
                }
            }
        }
    }
    
    // Test result
    std::cout << "\n=== TEST RESULT ===" << std::endl;
    if (allOrdersMatch) {
        std::cout << "PASS: All card orders are consistent" << std::endl;
    } else {
        std::cout << "FAIL: Card orders are inconsistent across multiple loads" << std::endl;
        std::cout << "BUG CONFIRMED: Card order randomness bug exists" << std::endl;
    }
    
    std::cout << "========================================\n" << std::endl;
}

// Test: Card order should match config file order
void testCardOrderMatchesConfig() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "TEST: Card Order Matches Config File" << std::endl;
    std::cout << "========================================" << std::endl;
    
    const int LEVEL_ID = 3;
    
    // Expected order from level_3.json (in order of appearance in config file)
    std::vector<std::string> expectedOrder = {
        "Card[0]: Hearts 3 at (300, 1300)",
        "Card[1]: Hearts 4 at (300, 1250)",
        "Card[2]: Hearts 5 at (300, 1200)",
        "Card[3]: Clubs 9 at (540, 1300)",
        "Card[4]: Clubs 7 at (540, 1250)",
        "Card[5]: Clubs 8 at (540, 1200)",
        "Card[6]: Diamonds J at (780, 1300)",
        "Card[7]: Diamonds 10 at (780, 1250)",
        "Card[8]: Diamonds 9 at (780, 1200)"
    };
    
    std::cout << "\n--- Expected Order (from config file) ---" << std::endl;
    for (size_t i = 0; i < expectedOrder.size(); ++i) {
        std::cout << expectedOrder[i] << std::endl;
    }
    
    // Load level and get actual order
    std::cout << "\n--- Loading Level " << LEVEL_ID << " ---" << std::endl;
    
    LevelConfig* config = LevelConfigLoader::loadLevelConfig(LEVEL_ID);
    if (!config) {
        std::cout << "ERROR: Failed to load level config" << std::endl;
        return;
    }
    
    GameModel* gameModel = GameModelFromLevelGenerator::generateGameModel(*config);
    if (!gameModel) {
        std::cout << "ERROR: Failed to generate game model" << std::endl;
        delete config;
        return;
    }
    
    std::vector<std::string> actualOrder = getCardOrder(gameModel);
    
    std::cout << "\n--- Actual Order (from GameModel) ---" << std::endl;
    for (size_t i = 0; i < actualOrder.size(); ++i) {
        std::cout << actualOrder[i] << std::endl;
    }
    
    // Compare orders
    bool ordersMatch = compareCardOrders(expectedOrder, actualOrder);
    
    std::cout << "\n=== TEST RESULT ===" << std::endl;
    if (ordersMatch) {
        std::cout << "PASS: Card order matches config file order" << std::endl;
    } else {
        std::cout << "FAIL: Card order does not match config file order" << std::endl;
        std::cout << "BUG CONFIRMED: Card order is not preserved from config file" << std::endl;
        
        // Print differences
        std::cout << "\nDifferences:" << std::endl;
        for (size_t i = 0; i < expectedOrder.size() && i < actualOrder.size(); ++i) {
            if (expectedOrder[i] != actualOrder[i]) {
                std::cout << "  Position " << i << ":" << std::endl;
                std::cout << "    Expected: " << expectedOrder[i] << std::endl;
                std::cout << "    Actual:   " << actualOrder[i] << std::endl;
            }
        }
    }
    
    // Cleanup
    delete gameModel;
    delete config;
    
    std::cout << "========================================\n" << std::endl;
}

int main() {
    std::cout << "\n" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Card Order Randomness Bug Test" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nThis test verifies that card order is consistent" << std::endl;
    std::cout << "across multiple level loads and matches the config file." << std::endl;
    std::cout << "\nCRITICAL: This test is expected to FAIL on unfixed code." << std::endl;
    std::cout << "Failure confirms the bug exists." << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    // Run tests
    testCardOrderConsistency();
    testCardOrderMatchesConfig();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "All Tests Completed" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    return 0;
}
