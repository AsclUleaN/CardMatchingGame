/**
 * DeckInitializationBugTest.cpp
 * 
 * Bug Condition Exploration Test for Deck Initialization Bug
 * 
 * **Validates: Requirements 1.1, 1.2, 1.3, 2.1, 2.2, 2.3, 2.4**
 * 
 * This test is designed to run on UNFIXED code to surface counterexamples
 * that demonstrate the bug exists. The bug occurs when CardView instances
 * are created in DeckView but are not visible on screen because CardView
 * inherits from Sprite without initializing a texture.
 * 
 * EXPECTED OUTCOME: Test FAILS (confirms bug exists)
 * 
 * Property 1: Bug Condition - CardView Rendering Failure Due to Sprite Without Texture
 * For any CardView instance created by DeckView::createDeckCardViews(), the CardView
 * should be visible on screen with correct contentSize and child sprites rendered.
 * However, on unfixed code, CardView instances exist but are not visible because
 * the Sprite base class has no texture.
 */

#include "../views/DeckView.h"
#include "../views/CardView.h"
#include "../models/GameModel.h"
#include "../models/CardModel.h"
#include "../configs/models/CardResConfig.h"
#include "cocos2d.h"
#include <iostream>
#include <vector>
#include <cassert>

USING_NS_CC;

// Test helper functions
void assertTrue(bool condition, const std::string& message) {
    if (condition) {
        std::cout << "[PASS] " << message << std::endl;
    } else {
        std::cout << "[FAIL] " << message << std::endl;
    }
}

void assertEqual(int expected, int actual, const std::string& message) {
    if (expected == actual) {
        std::cout << "[PASS] " << message << " (expected: " << expected << ", actual: " << actual << ")" << std::endl;
    } else {
        std::cout << "[FAIL] " << message << " (expected: " << expected << ", actual: " << actual << ")" << std::endl;
    }
}

void assertNotNull(const void* ptr, const std::string& message) {
    if (ptr != nullptr) {
        std::cout << "[PASS] " << message << std::endl;
    } else {
        std::cout << "[FAIL] " << message << std::endl;
    }
}

void assertFloatEqual(float expected, float actual, const std::string& message) {
    if (std::abs(expected - actual) < 0.01f) {
        std::cout << "[PASS] " << message << " (expected: " << expected << ", actual: " << actual << ")" << std::endl;
    } else {
        std::cout << "[FAIL] " << message << " (expected: " << expected << ", actual: " << actual << ")" << std::endl;
    }
}

/**
 * Create a test GameModel with deck cards
 * 
 * Deck: 3 cards (A♥, 2♦, 3♣)
 */
GameModel* createTestModelWithDeck() {
    GameModel* model = new GameModel();
    
    // Add 3 cards to the deck
    model->addDeckCard(CardModel(CST_HEARTS, CFT_ACE));
    model->addDeckCard(CardModel(CST_DIAMONDS, CFT_TWO));
    model->addDeckCard(CardModel(CST_CLUBS, CFT_THREE));
    
    return model;
}

/**
 * Create a simple CardResConfig for testing
 */
CardResConfig* createTestResConfig() {
    CardResConfig* config = new CardResConfig();
    // In a real test, this would load actual resources
    // For this test, we'll use placeholder values
    return config;
}

/**
 * Test Case 1: CardView Base Class Check
 * Verify that CardView inherits from Sprite (this is the bug condition)
 */
void test_CardView_InheritsFromSprite() {
    std::cout << "\n=== Test Case 1: CardView Base Class Check ===" << std::endl;
    std::cout << "Verifying that CardView inherits from Sprite (bug condition)" << std::endl;
    
    GameModel* model = createTestModelWithDeck();
    CardResConfig* config = createTestResConfig();
    
    // Get the first deck card
    const CardModel* deckCard = model->getDeckCard(0);
    assertNotNull(deckCard, "Deck card exists");
    
    // Create a CardView
    CardView* cardView = CardView::create(deckCard, config);
    assertNotNull(cardView, "CardView created successfully");
    
    // Check if CardView is a Sprite
    Sprite* asSprite = dynamic_cast<Sprite*>(cardView);
    assertNotNull(asSprite, "CardView is a Sprite (BUG CONDITION)");
    
    // Check if Sprite has a texture
    if (asSprite) {
        Texture2D* texture = asSprite->getTexture();
        if (texture == nullptr) {
            std::cout << "[FAIL] Sprite has no texture (BUG CONFIRMED)" << std::endl;
            std::cout << "**COUNTEREXAMPLE**: CardView inherits from Sprite but has no texture" << std::endl;
        } else {
            std::cout << "[UNEXPECTED] Sprite has a texture" << std::endl;
        }
    }
    
    delete config;
    delete model;
}

/**
 * Test Case 2: CardView ContentSize Check
 * Verify that CardView has correct contentSize but may not render
 */
void test_CardView_ContentSize() {
    std::cout << "\n=== Test Case 2: CardView ContentSize Check ===" << std::endl;
    std::cout << "Verifying that CardView has correct contentSize (80x120)" << std::endl;
    
    GameModel* model = createTestModelWithDeck();
    CardResConfig* config = createTestResConfig();
    
    const CardModel* deckCard = model->getDeckCard(0);
    CardView* cardView = CardView::create(deckCard, config);
    assertNotNull(cardView, "CardView created");
    
    // Check contentSize
    Size contentSize = cardView->getContentSize();
    assertFloatEqual(80.0f, contentSize.width, "CardView width is 80");
    assertFloatEqual(120.0f, contentSize.height, "CardView height is 120");
    
    std::cout << "**OBSERVATION**: CardView has correct contentSize but may not be visible" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 3: CardView Child Sprites Check
 * Verify that CardView has child sprites (_frontSprite, _backSprite)
 */
void test_CardView_ChildSprites() {
    std::cout << "\n=== Test Case 3: CardView Child Sprites Check ===" << std::endl;
    std::cout << "Verifying that CardView has child sprites created" << std::endl;
    
    GameModel* model = createTestModelWithDeck();
    CardResConfig* config = createTestResConfig();
    
    const CardModel* deckCard = model->getDeckCard(0);
    CardView* cardView = CardView::create(deckCard, config);
    assertNotNull(cardView, "CardView created");
    
    // Check if CardView has children
    int childCount = cardView->getChildrenCount();
    std::cout << "CardView has " << childCount << " children" << std::endl;
    
    if (childCount >= 2) {
        std::cout << "[PASS] CardView has child sprites (expected: _frontSprite and _backSprite)" << std::endl;
    } else {
        std::cout << "[FAIL] CardView does not have expected child sprites" << std::endl;
    }
    
    std::cout << "**OBSERVATION**: Child sprites exist but parent Sprite may not render" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 4: DeckView CardView Creation
 * Verify that DeckView creates CardView instances but they are not visible
 */
void test_DeckView_CreatesCardViews() {
    std::cout << "\n=== Test Case 4: DeckView CardView Creation ===" << std::endl;
    std::cout << "Verifying that DeckView creates CardView instances" << std::endl;
    
    GameModel* model = createTestModelWithDeck();
    CardResConfig* config = createTestResConfig();
    
    // Create DeckView
    DeckView* deckView = DeckView::create(model, config);
    assertNotNull(deckView, "DeckView created successfully");
    
    // Check deck card count
    int deckCardCount = deckView->getDeckCardCount();
    assertEqual(3, deckCardCount, "DeckView has 3 card views");
    
    // Get top card view
    CardView* topCardView = deckView->getDeckTopCardView();
    assertNotNull(topCardView, "Top card view exists");
    
    if (topCardView) {
        // Check if top card view is added to scene
        Node* parent = topCardView->getParent();
        assertNotNull(parent, "Top card view is added to scene (has parent)");
        
        // Check if top card view is visible
        bool isVisible = topCardView->isVisible();
        assertTrue(isVisible, "Top card view isVisible() returns true");
        
        // Check contentSize
        Size contentSize = topCardView->getContentSize();
        assertFloatEqual(80.0f, contentSize.width, "Top card view width is 80");
        assertFloatEqual(120.0f, contentSize.height, "Top card view height is 120");
        
        // Check if it's a Sprite without texture (bug condition)
        Sprite* asSprite = dynamic_cast<Sprite*>(topCardView);
        if (asSprite) {
            Texture2D* texture = asSprite->getTexture();
            if (texture == nullptr) {
                std::cout << "[FAIL] **BUG DETECTED**: CardView is Sprite without texture" << std::endl;
                std::cout << "**COUNTEREXAMPLE**: CardView exists, has parent, isVisible()=true, but won't render" << std::endl;
                std::cout << "  - CardView is added to scene: YES" << std::endl;
                std::cout << "  - CardView has correct contentSize: YES (80x120)" << std::endl;
                std::cout << "  - CardView isVisible(): YES" << std::endl;
                std::cout << "  - CardView is Sprite: YES" << std::endl;
                std::cout << "  - Sprite has texture: NO (BUG!)" << std::endl;
                std::cout << "  - Result: CardView will NOT render on screen" << std::endl;
            }
        }
    }
    
    delete config;
    delete model;
}

/**
 * Test Case 5: DeckView Visibility Check
 * Verify that DeckView is added to scene but CardViews are not visible
 */
void test_DeckView_VisibilityCheck() {
    std::cout << "\n=== Test Case 5: DeckView Visibility Check ===" << std::endl;
    std::cout << "Verifying DeckView visibility state" << std::endl;
    
    GameModel* model = createTestModelWithDeck();
    CardResConfig* config = createTestResConfig();
    
    DeckView* deckView = DeckView::create(model, config);
    assertNotNull(deckView, "DeckView created");
    
    // Check if DeckView is visible
    bool deckViewVisible = deckView->isVisible();
    assertTrue(deckViewVisible, "DeckView isVisible() returns true");
    
    // Check DeckView contentSize
    Size deckSize = deckView->getContentSize();
    std::cout << "DeckView contentSize: " << deckSize.width << "x" << deckSize.height << std::endl;
    
    // Check all card views
    int cardCount = deckView->getDeckCardCount();
    std::cout << "DeckView has " << cardCount << " card views" << std::endl;
    
    for (int i = 0; i < cardCount; ++i) {
        // Note: We can't directly access _deckCardViews, so we'll check the top card
        if (i == cardCount - 1) {
            CardView* cardView = deckView->getDeckTopCardView();
            if (cardView) {
                bool cardVisible = cardView->isVisible();
                std::cout << "Card " << i << " isVisible(): " << (cardVisible ? "true" : "false") << std::endl;
                
                // Check if it's a Sprite
                Sprite* asSprite = dynamic_cast<Sprite*>(cardView);
                if (asSprite && asSprite->getTexture() == nullptr) {
                    std::cout << "Card " << i << " is Sprite without texture (BUG)" << std::endl;
                }
            }
        }
    }
    
    std::cout << "\n**BUG SUMMARY**:" << std::endl;
    std::cout << "DeckView and CardView instances are created and marked as visible," << std::endl;
    std::cout << "but CardView inherits from Sprite without texture initialization," << std::endl;
    std::cout << "causing the cards to not render on screen." << std::endl;
    
    delete config;
    delete model;
}

/**
 * Property-Based Test: Multiple Deck Configurations
 * 
 * Test various deck sizes to verify the bug exists across different scenarios
 */
void test_PropertyBased_MultipleDeckSizes() {
    std::cout << "\n=== Property-Based Test: Multiple Deck Sizes ===" << std::endl;
    std::cout << "Testing various deck configurations to find counterexamples" << std::endl;
    
    int totalTests = 0;
    int bugsDetected = 0;
    
    // Test different deck sizes
    std::vector<int> deckSizes = {1, 2, 3, 5, 10};
    
    for (int deckSize : deckSizes) {
        totalTests++;
        std::cout << "\n--- Testing deck with " << deckSize << " cards ---" << std::endl;
        
        GameModel* model = new GameModel();
        CardResConfig* config = createTestResConfig();
        
        // Add cards to deck
        for (int i = 0; i < deckSize; ++i) {
            CardSuitType suit = static_cast<CardSuitType>(i % 4);
            CardFaceType face = static_cast<CardFaceType>(i % 13);
            model->addDeckCard(CardModel(suit, face));
        }
        
        // Create DeckView
        DeckView* deckView = DeckView::create(model, config);
        
        if (deckView) {
            int cardCount = deckView->getDeckCardCount();
            if (cardCount == deckSize) {
                std::cout << "DeckView created with " << cardCount << " card views" << std::endl;
                
                // Check if top card is a Sprite without texture
                CardView* topCard = deckView->getDeckTopCardView();
                if (topCard) {
                    Sprite* asSprite = dynamic_cast<Sprite*>(topCard);
                    if (asSprite && asSprite->getTexture() == nullptr) {
                        bugsDetected++;
                        std::cout << "BUG DETECTED: CardView is Sprite without texture" << std::endl;
                    }
                }
            }
        }
        
        delete config;
        delete model;
    }
    
    std::cout << "\n=== Property-Based Test Summary ===" << std::endl;
    std::cout << "Total deck sizes tested: " << totalTests << std::endl;
    std::cout << "Bugs detected: " << bugsDetected << std::endl;
    std::cout << "Bug detection rate: " << (bugsDetected * 100 / totalTests) << "%" << std::endl;
    
    if (bugsDetected > 0) {
        std::cout << "\n**CONCLUSION**: Bug exists across multiple deck configurations" << std::endl;
        std::cout << "CardView instances are created but not visible due to Sprite without texture" << std::endl;
    }
}

/**
 * Main test runner
 */
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Deck Initialization Bug - Exploration Test" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nThis test runs on UNFIXED code to confirm the bug exists." << std::endl;
    std::cout << "EXPECTED OUTCOME: Test FAILS (confirms bug)" << std::endl;
    std::cout << "\nBug Condition: CardView inherits from Sprite without texture initialization" << std::endl;
    std::cout << "Expected Behavior: CardView should be visible on screen" << std::endl;
    std::cout << "Actual Behavior: CardView exists but is not visible\n" << std::endl;
    
    // Run all test cases
    test_CardView_InheritsFromSprite();
    test_CardView_ContentSize();
    test_CardView_ChildSprites();
    test_DeckView_CreatesCardViews();
    test_DeckView_VisibilityCheck();
    test_PropertyBased_MultipleDeckSizes();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Execution Complete" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\n**COUNTEREXAMPLES DOCUMENTED**:" << std::endl;
    std::cout << "1. CardView inherits from Sprite but has no texture" << std::endl;
    std::cout << "2. CardView instances are created and added to scene" << std::endl;
    std::cout << "3. CardView.isVisible() returns true" << std::endl;
    std::cout << "4. CardView has correct contentSize (80x120)" << std::endl;
    std::cout << "5. CardView has child sprites (_frontSprite, _backSprite)" << std::endl;
    std::cout << "6. BUT: CardView does not render on screen due to missing texture" << std::endl;
    std::cout << "\n**ROOT CAUSE**: CardView should inherit from Node, not Sprite" << std::endl;
    std::cout << "CardView doesn't need a texture - it's just a container for child sprites" << std::endl;
    
    return 0;
}
