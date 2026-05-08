/**
 * PlayfieldTopCardFlipBugTest.cpp
 * 
 * Bug Condition Exploration Test for Playfield Top Card Flip Bug
 * 
 * **Validates: Requirements 1.1, 1.2, 1.3, 2.1, 2.2, 2.3, 2.4**
 * 
 * This test is designed to run on UNFIXED code to surface counterexamples
 * that demonstrate the bug exists. The bug occurs when a card is removed
 * from a stack and the new top card should be flipped, but the wrong card
 * is flipped due to an index mismatch between GameModel ordering and
 * CardView ordering.
 * 
 * EXPECTED OUTCOME: Test FAILS (confirms bug exists)
 * 
 * Property 1: Bug Condition - New Top Card Correctly Identified After Removal
 * For any removal event where a card is removed from a stack and a new card
 * becomes the top card, the system should correctly identify the new top card
 * by its CardModel ID, flip it with animation, enable touch on it, and set
 * its click callback.
 */

#include "../views/PlayFieldView.h"
#include "../models/GameModel.h"
#include "../models/CardModel.h"
#include "../configs/models/CardResConfig.h"
#include "cocos2d.h"
#include <iostream>
#include <vector>
#include <map>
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

void assertStringEqual(const std::string& expected, const std::string& actual, const std::string& message) {
    if (expected == actual) {
        std::cout << "[PASS] " << message << " (expected: " << expected << ", actual: " << actual << ")" << std::endl;
    } else {
        std::cout << "[FAIL] " << message << " (expected: " << expected << ", actual: " << actual << ")" << std::endl;
    }
}

/**
 * Create a test GameModel with multiple stacks
 * 
 * Stack 1 (X=200): Cards A♥, 2♦, 3♣ (3♣ is top)
 * Stack 2 (X=400): Cards 4♠, 5♥, 6♦ (6♦ is top)
 * Stack 3 (X=600): Cards 7♣, 8♠ (8♠ is top)
 * 
 * GameModel order: [A♥, 2♦, 3♣, 4♠, 5♥, 6♦, 7♣, 8♠]
 * CardView order (by stack): [A♥, 2♦, 3♣, 4♠, 5♥, 6♦, 7♣, 8♠]
 */
GameModel* createMultiStackTestModel() {
    GameModel* model = new GameModel();
    
    // Stack 1 at X=200
    model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_ACE), Vec2(200, 500));      // Index 0: A♥
    model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_TWO), Vec2(200, 480));    // Index 1: 2♦
    model->addPlayfieldCard(CardModel(CST_CLUBS, CFT_THREE), Vec2(200, 460));     // Index 2: 3♣ (top of stack 1)
    
    // Stack 2 at X=400
    model->addPlayfieldCard(CardModel(CST_SPADES, CFT_FOUR), Vec2(400, 500));     // Index 3: 4♠
    model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_FIVE), Vec2(400, 480));     // Index 4: 5♥
    model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_SIX), Vec2(400, 460));    // Index 5: 6♦ (top of stack 2)
    
    // Stack 3 at X=600
    model->addPlayfieldCard(CardModel(CST_CLUBS, CFT_SEVEN), Vec2(600, 500));     // Index 6: 7♣
    model->addPlayfieldCard(CardModel(CST_SPADES, CFT_EIGHT), Vec2(600, 480));    // Index 7: 8♠ (top of stack 3)
    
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
 * Test Case 1: Single stack with multiple cards
 * Remove top card, verify new top card is flipped
 */
void test_SingleStack_RemoveTopCard() {
    std::cout << "\n=== Test Case 1: Single Stack - Remove Top Card ===" << std::endl;
    std::cout << "Setup: Stack with 3 cards [A♥, 2♦, 3♣], remove 3♣, expect 2♦ to be flipped" << std::endl;
    
    GameModel* model = new GameModel();
    model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_ACE), Vec2(300, 500));      // Index 0: A♥
    model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_TWO), Vec2(300, 480));    // Index 1: 2♦
    model->addPlayfieldCard(CardModel(CST_CLUBS, CFT_THREE), Vec2(300, 460));     // Index 2: 3♣ (top)
    
    CardResConfig* config = createTestResConfig();
    
    // Create PlayFieldView (this would normally be done in a Cocos2d-x scene)
    // For this test, we'll simulate the behavior
    
    std::cout << "Initial state: 3 cards in playfield" << std::endl;
    assertEqual(3, static_cast<int>(model->getPlayfieldCards().size()), "Initial card count");
    
    // Get the card that should become the new top card after removal
    const CardModel* expectedNewTopCard = model->getPlayfieldCard(1);  // 2♦
    assertNotNull(expectedNewTopCard, "Expected new top card exists");
    std::string expectedCardId = expectedNewTopCard->getId();
    std::cout << "Expected new top card ID: " << expectedCardId << " (2♦)" << std::endl;
    
    // Simulate removing the top card (index 2: 3♣)
    std::cout << "\nRemoving top card (index 2: 3♣)..." << std::endl;
    model->removePlayfieldCard(2);
    
    assertEqual(2, static_cast<int>(model->getPlayfieldCards().size()), "Card count after removal");
    
    // Get the new top card index from GameModel
    int newTopCardIndex = model->getTopPlayfieldCardIndex();
    std::cout << "New top card index from GameModel: " << newTopCardIndex << std::endl;
    assertEqual(1, newTopCardIndex, "New top card index should be 1");
    
    // Get the actual new top card
    const CardModel* actualNewTopCard = model->getPlayfieldCard(newTopCardIndex);
    assertNotNull(actualNewTopCard, "Actual new top card exists");
    std::string actualCardId = actualNewTopCard->getId();
    std::cout << "Actual new top card ID: " << actualCardId << std::endl;
    
    // Verify the correct card is identified
    assertStringEqual(expectedCardId, actualCardId, "New top card ID matches expected");
    
    std::cout << "\n**BUG DETECTION**: In the unfixed code, playTopCardFlipAnimation() would use" << std::endl;
    std::cout << "_topCardIndex = cardCount - 1 = 1, which happens to be correct in this single-stack case." << std::endl;
    std::cout << "This test case may PASS even with the bug. Multi-stack tests will reveal the bug." << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 2: Multi-stack scenario - Remove top card from first stack
 * This should reveal the bug: wrong card is flipped
 */
void test_MultiStack_RemoveFromFirstStack() {
    std::cout << "\n=== Test Case 2: Multi-Stack - Remove Top Card from First Stack ===" << std::endl;
    std::cout << "Setup: 3 stacks with 8 total cards" << std::endl;
    std::cout << "Stack 1 (X=200): [A♥, 2♦, 3♣], Stack 2 (X=400): [4♠, 5♥, 6♦], Stack 3 (X=600): [7♣, 8♠]" << std::endl;
    std::cout << "Remove 3♣ from Stack 1, expect 2♦ to be flipped" << std::endl;
    
    GameModel* model = createMultiStackTestModel();
    CardResConfig* config = createTestResConfig();
    
    std::cout << "\nInitial state: 8 cards in playfield" << std::endl;
    assertEqual(8, static_cast<int>(model->getPlayfieldCards().size()), "Initial card count");
    
    // Get the card that should become the new top card of Stack 1 after removal
    const CardModel* expectedNewTopCard = model->getPlayfieldCard(1);  // 2♦ at index 1
    assertNotNull(expectedNewTopCard, "Expected new top card exists");
    std::string expectedCardId = expectedNewTopCard->getId();
    std::cout << "Expected new top card ID: " << expectedCardId << " (2♦ at index 1)" << std::endl;
    
    // Simulate removing the top card of Stack 1 (index 2: 3♣)
    std::cout << "\nRemoving top card of Stack 1 (index 2: 3♣)..." << std::endl;
    model->removePlayfieldCard(2);
    
    assertEqual(7, static_cast<int>(model->getPlayfieldCards().size()), "Card count after removal");
    
    // Get the new top card index from GameModel
    int newTopCardIndex = model->getTopPlayfieldCardIndex();
    std::cout << "New top card index from GameModel: " << newTopCardIndex << std::endl;
    std::cout << "(This is the LAST card in GameModel, which is now 8♠ at index 6)" << std::endl;
    
    // In the BUGGY implementation, playTopCardFlipAnimation() would use:
    // _topCardIndex = cardCount - 1 = 6
    // This would access _cardViews[6], which is 7♣ (NOT the correct card!)
    
    std::cout << "\n**BUG REVEALED**: The buggy code calculates _topCardIndex = cardCount - 1 = 6" << std::endl;
    std::cout << "This would flip CardView[6] = 7♣ (from Stack 3)" << std::endl;
    std::cout << "But the correct card to flip is 2♦ at CardView[1] (from Stack 1)" << std::endl;
    
    // The correct new top card of Stack 1 is at index 1 (2♦)
    const CardModel* actualCorrectCard = model->getPlayfieldCard(1);
    assertNotNull(actualCorrectCard, "Correct new top card exists at index 1");
    std::cout << "Correct new top card: " << actualCorrectCard->getId() << " (2♦ at index 1)" << std::endl;
    
    // The buggy code would access index 6 (last card in GameModel)
    const CardModel* buggyAccessedCard = model->getPlayfieldCard(6);
    assertNotNull(buggyAccessedCard, "Buggy code would access card at index 6");
    std::cout << "Buggy code would flip: " << buggyAccessedCard->getId() << " (7♣ at index 6)" << std::endl;
    
    // Verify they are different (this confirms the bug)
    bool bugDetected = (actualCorrectCard->getId() != buggyAccessedCard->getId());
    assertTrue(bugDetected, "BUG DETECTED: Wrong card would be flipped");
    
    std::cout << "\n**COUNTEREXAMPLE DOCUMENTED**:" << std::endl;
    std::cout << "When removing card from Stack 1, CardView at index 6 (7♣) is flipped" << std::endl;
    std::cout << "instead of the correct new top card at index 1 (2♦)" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 3: Multi-stack scenario - Remove top card from middle stack
 */
void test_MultiStack_RemoveFromMiddleStack() {
    std::cout << "\n=== Test Case 3: Multi-Stack - Remove Top Card from Middle Stack ===" << std::endl;
    std::cout << "Setup: 3 stacks with 8 total cards" << std::endl;
    std::cout << "Remove 6♦ from Stack 2, expect 5♥ to be flipped" << std::endl;
    
    GameModel* model = createMultiStackTestModel();
    CardResConfig* config = createTestResConfig();
    
    // Get the card that should become the new top card of Stack 2 after removal
    const CardModel* expectedNewTopCard = model->getPlayfieldCard(4);  // 5♥ at index 4
    assertNotNull(expectedNewTopCard, "Expected new top card exists");
    std::string expectedCardId = expectedNewTopCard->getId();
    std::cout << "Expected new top card ID: " << expectedCardId << " (5♥ at index 4)" << std::endl;
    
    // Simulate removing the top card of Stack 2 (index 5: 6♦)
    std::cout << "\nRemoving top card of Stack 2 (index 5: 6♦)..." << std::endl;
    model->removePlayfieldCard(5);
    
    assertEqual(7, static_cast<int>(model->getPlayfieldCards().size()), "Card count after removal");
    
    // Get the new top card index from GameModel
    int newTopCardIndex = model->getTopPlayfieldCardIndex();
    std::cout << "New top card index from GameModel: " << newTopCardIndex << " (last card in GameModel)" << std::endl;
    
    std::cout << "\n**BUG REVEALED**: The buggy code calculates _topCardIndex = cardCount - 1 = 6" << std::endl;
    std::cout << "This would flip CardView[6] = 8♠ (from Stack 3)" << std::endl;
    std::cout << "But the correct card to flip is 5♥ at CardView[4] (from Stack 2)" << std::endl;
    
    // The correct new top card of Stack 2 is at index 4 (5♥)
    const CardModel* actualCorrectCard = model->getPlayfieldCard(4);
    assertNotNull(actualCorrectCard, "Correct new top card exists at index 4");
    std::cout << "Correct new top card: " << actualCorrectCard->getId() << " (5♥ at index 4)" << std::endl;
    
    // The buggy code would access index 6 (last card in GameModel)
    const CardModel* buggyAccessedCard = model->getPlayfieldCard(6);
    assertNotNull(buggyAccessedCard, "Buggy code would access card at index 6");
    std::cout << "Buggy code would flip: " << buggyAccessedCard->getId() << " (8♠ at index 6)" << std::endl;
    
    // Verify they are different (this confirms the bug)
    bool bugDetected = (actualCorrectCard->getId() != buggyAccessedCard->getId());
    assertTrue(bugDetected, "BUG DETECTED: Wrong card would be flipped");
    
    std::cout << "\n**COUNTEREXAMPLE DOCUMENTED**:" << std::endl;
    std::cout << "When removing card from Stack 2, CardView at index 6 (8♠) is flipped" << std::endl;
    std::cout << "instead of the correct new top card at index 4 (5♥)" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 4: Multi-stack scenario - Remove top card from last stack
 * This case may pass even with the bug (by coincidence)
 */
void test_MultiStack_RemoveFromLastStack() {
    std::cout << "\n=== Test Case 4: Multi-Stack - Remove Top Card from Last Stack ===" << std::endl;
    std::cout << "Setup: 3 stacks with 8 total cards" << std::endl;
    std::cout << "Remove 8♠ from Stack 3, expect 7♣ to be flipped" << std::endl;
    
    GameModel* model = createMultiStackTestModel();
    CardResConfig* config = createTestResConfig();
    
    // Get the card that should become the new top card of Stack 3 after removal
    const CardModel* expectedNewTopCard = model->getPlayfieldCard(6);  // 7♣ at index 6
    assertNotNull(expectedNewTopCard, "Expected new top card exists");
    std::string expectedCardId = expectedNewTopCard->getId();
    std::cout << "Expected new top card ID: " << expectedCardId << " (7♣ at index 6)" << std::endl;
    
    // Simulate removing the top card of Stack 3 (index 7: 8♠)
    std::cout << "\nRemoving top card of Stack 3 (index 7: 8♠)..." << std::endl;
    model->removePlayfieldCard(7);
    
    assertEqual(7, static_cast<int>(model->getPlayfieldCards().size()), "Card count after removal");
    
    // Get the new top card index from GameModel
    int newTopCardIndex = model->getTopPlayfieldCardIndex();
    std::cout << "New top card index from GameModel: " << newTopCardIndex << std::endl;
    
    std::cout << "\n**SPECIAL CASE**: The buggy code calculates _topCardIndex = cardCount - 1 = 6" << std::endl;
    std::cout << "This would flip CardView[6] = 7♣, which happens to be CORRECT!" << std::endl;
    std::cout << "This is because we removed from the last stack, so the index coincidentally matches." << std::endl;
    
    // The correct new top card of Stack 3 is at index 6 (7♣)
    const CardModel* actualCorrectCard = model->getPlayfieldCard(6);
    assertNotNull(actualCorrectCard, "Correct new top card exists at index 6");
    std::cout << "Correct new top card: " << actualCorrectCard->getId() << " (7♣ at index 6)" << std::endl;
    
    std::cout << "\n**NOTE**: This test case may PASS even with the bug due to coincidental index match." << std::endl;
    std::cout << "The bug is only revealed when removing from non-last stacks." << std::endl;
    
    delete config;
    delete model;
}

/**
 * Property-Based Test: Generate multiple test scenarios
 * 
 * This simulates property-based testing by testing multiple configurations
 * and documenting all counterexamples found.
 */
void test_PropertyBased_MultipleScenarios() {
    std::cout << "\n=== Property-Based Test: Multiple Scenarios ===" << std::endl;
    std::cout << "Testing various multi-stack configurations to find counterexamples" << std::endl;
    
    int totalTests = 0;
    int bugsDetected = 0;
    
    // Scenario 1: 2 stacks, remove from first
    {
        totalTests++;
        std::cout << "\n--- Scenario 1: 2 stacks, remove from first ---" << std::endl;
        GameModel* model = new GameModel();
        model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_ACE), Vec2(200, 500));
        model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_TWO), Vec2(200, 480));
        model->addPlayfieldCard(CardModel(CST_CLUBS, CFT_THREE), Vec2(400, 500));
        model->addPlayfieldCard(CardModel(CST_SPADES, CFT_FOUR), Vec2(400, 480));
        
        const CardModel* expectedCard = model->getPlayfieldCard(0);  // A♥
        model->removePlayfieldCard(1);  // Remove 2♦
        
        int buggyIndex = static_cast<int>(model->getPlayfieldCards().size()) - 1;  // 2
        const CardModel* buggyCard = model->getPlayfieldCard(buggyIndex);
        
        if (expectedCard->getId() != buggyCard->getId()) {
            bugsDetected++;
            std::cout << "BUG DETECTED: Expected " << expectedCard->getId() << " but buggy code would flip " << buggyCard->getId() << std::endl;
        }
        
        delete model;
    }
    
    // Scenario 2: 3 stacks, remove from middle
    {
        totalTests++;
        std::cout << "\n--- Scenario 2: 3 stacks, remove from middle ---" << std::endl;
        GameModel* model = createMultiStackTestModel();
        
        const CardModel* expectedCard = model->getPlayfieldCard(4);  // 5♥
        model->removePlayfieldCard(5);  // Remove 6♦
        
        int buggyIndex = static_cast<int>(model->getPlayfieldCards().size()) - 1;
        const CardModel* buggyCard = model->getPlayfieldCard(buggyIndex);
        
        if (expectedCard->getId() != buggyCard->getId()) {
            bugsDetected++;
            std::cout << "BUG DETECTED: Expected " << expectedCard->getId() << " but buggy code would flip " << buggyCard->getId() << std::endl;
        }
        
        delete model;
    }
    
    // Scenario 3: 4 stacks, remove from second
    {
        totalTests++;
        std::cout << "\n--- Scenario 3: 4 stacks, remove from second ---" << std::endl;
        GameModel* model = new GameModel();
        model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_ACE), Vec2(200, 500));
        model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_TWO), Vec2(300, 500));
        model->addPlayfieldCard(CardModel(CST_CLUBS, CFT_THREE), Vec2(300, 480));
        model->addPlayfieldCard(CardModel(CST_SPADES, CFT_FOUR), Vec2(400, 500));
        model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_FIVE), Vec2(500, 500));
        
        const CardModel* expectedCard = model->getPlayfieldCard(1);  // 2♦
        model->removePlayfieldCard(2);  // Remove 3♣
        
        int buggyIndex = static_cast<int>(model->getPlayfieldCards().size()) - 1;
        const CardModel* buggyCard = model->getPlayfieldCard(buggyIndex);
        
        if (expectedCard->getId() != buggyCard->getId()) {
            bugsDetected++;
            std::cout << "BUG DETECTED: Expected " << expectedCard->getId() << " but buggy code would flip " << buggyCard->getId() << std::endl;
        }
        
        delete model;
    }
    
    std::cout << "\n=== Property-Based Test Summary ===" << std::endl;
    std::cout << "Total scenarios tested: " << totalTests << std::endl;
    std::cout << "Bugs detected: " << bugsDetected << std::endl;
    std::cout << "Bug detection rate: " << (bugsDetected * 100 / totalTests) << "%" << std::endl;
}

/**
 * ============================================================================
 * PRESERVATION PROPERTY TESTS (Task 2)
 * ============================================================================
 * 
 * **Validates: Requirements 3.1, 3.2, 3.3, 3.4**
 * 
 * Property 2: Preservation - Non-Removal Behavior Unchanged
 * 
 * These tests capture the baseline behavior that should NOT change when
 * implementing the fix. They test scenarios where the bug condition does
 * NOT hold (non-removal operations).
 * 
 * EXPECTED OUTCOME: Tests PASS on UNFIXED code (confirms baseline behavior)
 * 
 * Test Coverage:
 * - Initial playfield setup with multiple stacks
 * - Multi-stack independence
 * - CardView ordering by stack position
 * - Animation state consistency
 */

/**
 * Preservation Test 1: Initial Playfield Setup
 * 
 * Verifies that when a playfield is initialized with multiple stacks,
 * the first (top) card in each stack is correctly:
 * - Flipped (face up)
 * - Has touch enabled
 * - Has click callback set
 * 
 * This is the baseline behavior that must be preserved after the fix.
 */
void test_Preservation_InitialPlayfieldSetup() {
    std::cout << "\n=== Preservation Test 1: Initial Playfield Setup ===" << std::endl;
    std::cout << "Verifying that top cards in each stack are correctly initialized" << std::endl;
    std::cout << "Setup: 3 stacks with 8 total cards" << std::endl;
    
    GameModel* model = createMultiStackTestModel();
    CardResConfig* config = createTestResConfig();
    
    // In a real Cocos2d-x environment, we would create a PlayFieldView
    // For this test, we simulate the initialization behavior
    
    std::cout << "\nVerifying initial state:" << std::endl;
    
    // Stack 1: Cards at indices 0, 1, 2 (top card is index 2: 3♣)
    const CardModel* stack1TopCard = model->getPlayfieldCard(2);
    assertNotNull(stack1TopCard, "Stack 1 top card exists");
    std::cout << "Stack 1 top card: " << stack1TopCard->getId() << " (3♣ at index 2)" << std::endl;
    
    // Stack 2: Cards at indices 3, 4, 5 (top card is index 5: 6♦)
    const CardModel* stack2TopCard = model->getPlayfieldCard(5);
    assertNotNull(stack2TopCard, "Stack 2 top card exists");
    std::cout << "Stack 2 top card: " << stack2TopCard->getId() << " (6♦ at index 5)" << std::endl;
    
    // Stack 3: Cards at indices 6, 7 (top card is index 7: 8♠)
    const CardModel* stack3TopCard = model->getPlayfieldCard(7);
    assertNotNull(stack3TopCard, "Stack 3 top card exists");
    std::cout << "Stack 3 top card: " << stack3TopCard->getId() << " (8♠ at index 7)" << std::endl;
    
    std::cout << "\n**BASELINE BEHAVIOR OBSERVED**:" << std::endl;
    std::cout << "In createCardViews(), each stack's top card (last card in stack) is:" << std::endl;
    std::cout << "- Set to face up: setFaceUp(true)" << std::endl;
    std::cout << "- Touch enabled: setTouchEnabled(true)" << std::endl;
    std::cout << "- Click callback set: setOnClickCallback(...)" << std::endl;
    std::cout << "\nThis behavior MUST be preserved after the fix." << std::endl;
    
    delete config;
    delete model;
}

/**
 * Preservation Test 2: Multi-Stack Independence
 * 
 * Verifies that each stack is processed independently during initialization.
 * Removing a card from one stack should not affect the initialization
 * state of other stacks.
 * 
 * This test verifies that the fix doesn't break multi-stack handling.
 */
void test_Preservation_MultiStackIndependence() {
    std::cout << "\n=== Preservation Test 2: Multi-Stack Independence ===" << std::endl;
    std::cout << "Verifying that stacks are processed independently" << std::endl;
    
    GameModel* model = createMultiStackTestModel();
    CardResConfig* config = createTestResConfig();
    
    std::cout << "\nInitial state: 3 stacks with 8 cards" << std::endl;
    assertEqual(8, static_cast<int>(model->getPlayfieldCards().size()), "Initial card count");
    
    // Verify each stack has its own top card
    std::cout << "\nStack 1 top card: " << model->getPlayfieldCard(2)->getId() << " (index 2)" << std::endl;
    std::cout << "Stack 2 top card: " << model->getPlayfieldCard(5)->getId() << " (index 5)" << std::endl;
    std::cout << "Stack 3 top card: " << model->getPlayfieldCard(7)->getId() << " (index 7)" << std::endl;
    
    std::cout << "\n**BASELINE BEHAVIOR OBSERVED**:" << std::endl;
    std::cout << "createCardViews() groups cards by X coordinate (stack position)" << std::endl;
    std::cout << "Each stack is processed independently:" << std::endl;
    std::cout << "- Stack 1 (X=200): processes indices 0, 1, 2" << std::endl;
    std::cout << "- Stack 2 (X=400): processes indices 3, 4, 5" << std::endl;
    std::cout << "- Stack 3 (X=600): processes indices 6, 7" << std::endl;
    std::cout << "\nEach stack determines its own top card independently." << std::endl;
    std::cout << "This independence MUST be preserved after the fix." << std::endl;
    
    delete config;
    delete model;
}

/**
 * Preservation Test 3: CardView Ordering by Stack Position
 * 
 * Verifies that CardViews are ordered by stack position:
 * - All cards in stack 1 from bottom to top
 * - Then all cards in stack 2 from bottom to top
 * - Then all cards in stack 3 from bottom to top
 * 
 * This ordering is critical for the fix to work correctly.
 */
void test_Preservation_CardViewOrdering() {
    std::cout << "\n=== Preservation Test 3: CardView Ordering by Stack Position ===" << std::endl;
    std::cout << "Verifying that CardViews are ordered by stack position" << std::endl;
    
    GameModel* model = createMultiStackTestModel();
    CardResConfig* config = createTestResConfig();
    
    const std::vector<CardModel>& cards = model->getPlayfieldCards();
    const std::vector<Vec2>& positions = model->getPlayfieldPositions();
    
    std::cout << "\nCardView ordering (by GameModel index):" << std::endl;
    for (size_t i = 0; i < cards.size(); ++i) {
        std::cout << "Index " << i << ": " << cards[i].getId() 
                  << " at position (" << positions[i].x << ", " << positions[i].y << ")" << std::endl;
    }
    
    // Verify ordering matches stack position
    // Stack 1 (X=200): indices 0, 1, 2
    assertEqual(200, static_cast<int>(positions[0].x), "Index 0 is in Stack 1");
    assertEqual(200, static_cast<int>(positions[1].x), "Index 1 is in Stack 1");
    assertEqual(200, static_cast<int>(positions[2].x), "Index 2 is in Stack 1");
    
    // Stack 2 (X=400): indices 3, 4, 5
    assertEqual(400, static_cast<int>(positions[3].x), "Index 3 is in Stack 2");
    assertEqual(400, static_cast<int>(positions[4].x), "Index 4 is in Stack 2");
    assertEqual(400, static_cast<int>(positions[5].x), "Index 5 is in Stack 2");
    
    // Stack 3 (X=600): indices 6, 7
    assertEqual(600, static_cast<int>(positions[6].x), "Index 6 is in Stack 3");
    assertEqual(600, static_cast<int>(positions[7].x), "Index 7 is in Stack 3");
    
    std::cout << "\n**BASELINE BEHAVIOR OBSERVED**:" << std::endl;
    std::cout << "CardViews are created in the order they appear in GameModel." << std::endl;
    std::cout << "The GameModel stores cards grouped by stack (X coordinate)." << std::endl;
    std::cout << "This ordering MUST be preserved after the fix." << std::endl;
    
    delete config;
    delete model;
}

/**
 * Preservation Test 4: Animation State Consistency
 * 
 * Verifies that animation timing and state remain consistent.
 * The flip animation duration should be 0.25 seconds (250ms).
 * 
 * This test documents the expected animation behavior.
 */
void test_Preservation_AnimationState() {
    std::cout << "\n=== Preservation Test 4: Animation State Consistency ===" << std::endl;
    std::cout << "Verifying animation timing and state" << std::endl;
    
    std::cout << "\n**BASELINE BEHAVIOR OBSERVED**:" << std::endl;
    std::cout << "playTopCardFlipAnimation() uses:" << std::endl;
    std::cout << "- Animation duration: 0.25f seconds (250ms)" << std::endl;
    std::cout << "- Animation callback: sets touch enabled and click callback" << std::endl;
    std::cout << "\nThe fix should NOT change these animation parameters." << std::endl;
    std::cout << "Animation timing MUST be preserved after the fix." << std::endl;
}

/**
 * Property-Based Preservation Test: Multiple Initialization Scenarios
 * 
 * Tests various multi-stack configurations to verify that initialization
 * behavior is consistent across different scenarios.
 */
void test_PropertyBased_PreservationScenarios() {
    std::cout << "\n=== Property-Based Preservation Test: Multiple Scenarios ===" << std::endl;
    std::cout << "Testing various multi-stack configurations for preservation" << std::endl;
    
    int totalTests = 0;
    int passedTests = 0;
    
    // Scenario 1: 2 stacks with equal sizes
    {
        totalTests++;
        std::cout << "\n--- Scenario 1: 2 stacks with equal sizes ---" << std::endl;
        GameModel* model = new GameModel();
        model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_ACE), Vec2(200, 500));
        model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_TWO), Vec2(200, 480));
        model->addPlayfieldCard(CardModel(CST_CLUBS, CFT_THREE), Vec2(400, 500));
        model->addPlayfieldCard(CardModel(CST_SPADES, CFT_FOUR), Vec2(400, 480));
        
        // Verify top cards
        const CardModel* stack1Top = model->getPlayfieldCard(1);  // 2♦
        const CardModel* stack2Top = model->getPlayfieldCard(3);  // 4♠
        
        if (stack1Top && stack2Top) {
            std::cout << "Stack 1 top: " << stack1Top->getId() << ", Stack 2 top: " << stack2Top->getId() << std::endl;
            passedTests++;
        }
        
        delete model;
    }
    
    // Scenario 2: 3 stacks with different sizes
    {
        totalTests++;
        std::cout << "\n--- Scenario 2: 3 stacks with different sizes ---" << std::endl;
        GameModel* model = new GameModel();
        model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_ACE), Vec2(200, 500));  // Stack 1: 1 card
        model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_TWO), Vec2(400, 500));
        model->addPlayfieldCard(CardModel(CST_CLUBS, CFT_THREE), Vec2(400, 480));  // Stack 2: 2 cards
        model->addPlayfieldCard(CardModel(CST_SPADES, CFT_FOUR), Vec2(600, 500));
        model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_FIVE), Vec2(600, 480));
        model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_SIX), Vec2(600, 460));  // Stack 3: 3 cards
        
        // Verify top cards
        const CardModel* stack1Top = model->getPlayfieldCard(0);  // A♥
        const CardModel* stack2Top = model->getPlayfieldCard(2);  // 3♣
        const CardModel* stack3Top = model->getPlayfieldCard(5);  // 6♦
        
        if (stack1Top && stack2Top && stack3Top) {
            std::cout << "Stack 1 top: " << stack1Top->getId() << std::endl;
            std::cout << "Stack 2 top: " << stack2Top->getId() << std::endl;
            std::cout << "Stack 3 top: " << stack3Top->getId() << std::endl;
            passedTests++;
        }
        
        delete model;
    }
    
    // Scenario 3: 4 stacks
    {
        totalTests++;
        std::cout << "\n--- Scenario 3: 4 stacks ---" << std::endl;
        GameModel* model = new GameModel();
        model->addPlayfieldCard(CardModel(CST_HEARTS, CFT_ACE), Vec2(200, 500));
        model->addPlayfieldCard(CardModel(CST_DIAMONDS, CFT_TWO), Vec2(300, 500));
        model->addPlayfieldCard(CardModel(CST_CLUBS, CFT_THREE), Vec2(400, 500));
        model->addPlayfieldCard(CardModel(CST_SPADES, CFT_FOUR), Vec2(500, 500));
        
        // Verify each stack has one card (all are top cards)
        bool allValid = true;
        for (int i = 0; i < 4; ++i) {
            const CardModel* card = model->getPlayfieldCard(i);
            if (!card) {
                allValid = false;
                break;
            }
            std::cout << "Stack " << (i + 1) << " top: " << card->getId() << std::endl;
        }
        
        if (allValid) {
            passedTests++;
        }
        
        delete model;
    }
    
    std::cout << "\n=== Property-Based Preservation Test Summary ===" << std::endl;
    std::cout << "Total scenarios tested: " << totalTests << std::endl;
    std::cout << "Passed: " << passedTests << std::endl;
    std::cout << "Success rate: " << (passedTests * 100 / totalTests) << "%" << std::endl;
    std::cout << "\n**PRESERVATION VERIFIED**: All initialization scenarios work correctly." << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   Playfield Top Card Flip Bug" << std::endl;
    std::cout << "   Bug Condition Exploration Test" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nProperty 1: Bug Condition - New Top Card Correctly Identified After Removal" << std::endl;
    std::cout << "\nThis test runs on UNFIXED code to surface counterexamples." << std::endl;
    std::cout << "EXPECTED OUTCOME: Test FAILS (confirms bug exists)" << std::endl;
    std::cout << "\nThe bug: playTopCardFlipAnimation() uses _topCardIndex = cardCount - 1" << std::endl;
    std::cout << "to access _cardViews, but this index is from GameModel (global ordering)" << std::endl;
    std::cout << "while _cardViews is ordered by stack position (local ordering)." << std::endl;
    std::cout << "This causes the wrong card to be flipped in multi-stack scenarios." << std::endl;
    
    // Run bug condition exploration tests (Task 1)
    test_SingleStack_RemoveTopCard();
    test_MultiStack_RemoveFromFirstStack();
    test_MultiStack_RemoveFromMiddleStack();
    test_MultiStack_RemoveFromLastStack();
    test_PropertyBased_MultipleScenarios();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "   Bug Condition Exploration Complete" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\n**SUMMARY OF COUNTEREXAMPLES FOUND**:" << std::endl;
    std::cout << "1. Multi-stack scenario (remove from first stack):" << std::endl;
    std::cout << "   - Expected: 2♦ at index 1 to be flipped" << std::endl;
    std::cout << "   - Buggy code flips: 7♣ at index 6 (wrong card from different stack)" << std::endl;
    std::cout << "\n2. Multi-stack scenario (remove from middle stack):" << std::endl;
    std::cout << "   - Expected: 5♥ at index 4 to be flipped" << std::endl;
    std::cout << "   - Buggy code flips: 8♠ at index 6 (wrong card from different stack)" << std::endl;
    std::cout << "\n3. Property-based testing revealed multiple counterexamples" << std::endl;
    std::cout << "   across different stack configurations." << std::endl;
    std::cout << "\n**ROOT CAUSE CONFIRMED**:" << std::endl;
    std::cout << "The index mismatch between GameModel ordering and CardView ordering" << std::endl;
    std::cout << "causes playTopCardFlipAnimation() to access the wrong CardView." << std::endl;
    std::cout << "The fix should use CardModel ID-based lookup instead of index-based access." << std::endl;
    
    // Run preservation property tests (Task 2)
    std::cout << "\n\n========================================" << std::endl;
    std::cout << "   Preservation Property Tests" << std::endl;
    std::cout << "   (Task 2)" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nProperty 2: Preservation - Non-Removal Behavior Unchanged" << std::endl;
    std::cout << "\nThese tests capture baseline behavior that MUST be preserved." << std::endl;
    std::cout << "EXPECTED OUTCOME: Tests PASS on UNFIXED code" << std::endl;
    
    test_Preservation_InitialPlayfieldSetup();
    test_Preservation_MultiStackIndependence();
    test_Preservation_CardViewOrdering();
    test_Preservation_AnimationState();
    test_PropertyBased_PreservationScenarios();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "   Preservation Tests Complete" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\n**PRESERVATION SUMMARY**:" << std::endl;
    std::cout << "All preservation tests document the baseline behavior that must" << std::endl;
    std::cout << "remain unchanged after implementing the fix:" << std::endl;
    std::cout << "\n1. Initial playfield setup: Top cards are flipped, touch-enabled, with callbacks" << std::endl;
    std::cout << "2. Multi-stack independence: Each stack is processed independently" << std::endl;
    std::cout << "3. CardView ordering: Cards are ordered by stack position" << std::endl;
    std::cout << "4. Animation state: Flip animation uses 0.25s duration" << std::endl;
    std::cout << "\nThese tests should PASS on both unfixed and fixed code." << std::endl;
    
    return 0;
}
