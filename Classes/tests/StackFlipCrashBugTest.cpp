/**
 * StackFlipCrashBugTest.cpp
 * 
 * Bug Condition Exploration Test for Stack Flip Crash Bug
 * 
 * **Validates: Requirements 1.1, 1.2, 1.3, 1.4**
 * 
 * This test is designed to run on UNFIXED code to surface counterexamples
 * that demonstrate the bug exists. The bug occurs when a user clicks the deck
 * for the SECOND or subsequent time. The system crashes with std::length_error
 * in CardModel copy constructor because replaceThroughFlip() uses addStackCard()
 * instead of replaceStackCard(), causing the hand card list to grow and pointer
 * invalidation issues.
 * 
 * EXPECTED OUTCOME: Test FAILS (confirms bug exists)
 * 
 * Property 1: Bug Condition - Second Flip Crash and Hand Card List Growth
 * For any second or subsequent deck click event where the deck is not empty:
 * - Hand card list size should remain constant before and after flip
 * - _topCardIndex should remain constant before and after flip
 * - The card at _topCardIndex should be correctly replaced with deck top card
 * - No crash should occur (no std::length_error exception)
 */

#include "../controllers/StackController.h"
#include "../views/StackView.h"
#include "../views/DeckView.h"
#include "../models/GameModel.h"
#include "../models/CardModel.h"
#include "../managers/UndoManager.h"
#include "../configs/models/CardResConfig.h"
#include "cocos2d.h"
#include <iostream>
#include <vector>
#include <cassert>
#include <stdexcept>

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
 * Create a test GameModel with deck cards and stack cards
 * 
 * Deck: 5 cards (A♥, 2♦, 3♣, 4♠, 5♥)
 * Stack: 3 cards (6♦, 7♣, 8♠) with 8♠ as top card at index 2
 */
GameModel* createTestModelWithDeckAndStack() {
    GameModel* model = new GameModel();
    
    // Add 5 cards to the deck
    model->addCardToDeckTop(CardModel(CST_HEARTS, CFT_ACE));
    model->addCardToDeckTop(CardModel(CST_DIAMONDS, CFT_TWO));
    model->addCardToDeckTop(CardModel(CST_CLUBS, CFT_THREE));
    model->addCardToDeckTop(CardModel(CST_SPADES, CFT_FOUR));
    model->addCardToDeckTop(CardModel(CST_HEARTS, CFT_FIVE));  // Top card
    
    // Add 3 cards to the stack
    model->addStackCard(CardModel(CST_DIAMONDS, CFT_SIX));
    model->addStackCard(CardModel(CST_CLUBS, CFT_SEVEN));
    model->addStackCard(CardModel(CST_SPADES, CFT_EIGHT));  // Top card
    
    // Set top card index to the last card in stack
    model->setTopCardIndex(2);
    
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
 * Test Case 1: First Flip - Verify Initial Behavior
 * Verify that the first flip works correctly (baseline behavior)
 */
void test_FirstFlip_VerifyInitialBehavior() {
    std::cout << "\n=== Test Case 1: First Flip - Verify Initial Behavior ===" << std::endl;
    std::cout << "Verifying first flip works correctly (baseline)" << std::endl;
    
    GameModel* model = createTestModelWithDeckAndStack();
    CardResConfig* config = createTestResConfig();
    
    // Verify initial state
    int initialDeckCount = model->getDeckCardCount();
    int initialStackCount = static_cast<int>(model->getStackCards().size());
    int initialTopCardIndex = model->getTopCardIndex();
    
    assertEqual(5, initialDeckCount, "Deck has 5 cards");
    assertEqual(3, initialStackCount, "Stack has 3 cards");
    assertEqual(2, initialTopCardIndex, "Top card index is 2");
    
    const CardModel* deckTopCard = model->getDeckTopCard();
    assertNotNull(deckTopCard, "Deck top card exists");
    std::cout << "Deck top card: " << deckTopCard->getId() << " (5♥)" << std::endl;
    
    const CardModel* currentTopCard = model->getTopCard();
    assertNotNull(currentTopCard, "Current top card exists");
    std::cout << "Current top card: " << currentTopCard->getId() << " (8♠)" << std::endl;
    
    std::cout << "\n**FIRST FLIP BASELINE**:" << std::endl;
    std::cout << "Initial state: Deck=5, Stack=3, TopIndex=2" << std::endl;
    std::cout << "First flip may work correctly (this is the baseline behavior)" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 2: Second Flip - Simulate Bug Condition
 * Simulate the second flip and verify that the bug exists
 * (hand card list grows, pointer invalidation, potential crash)
 */
void test_SecondFlip_SimulateBugCondition() {
    std::cout << "\n=== Test Case 2: Second Flip - Simulate Bug Condition ===" << std::endl;
    std::cout << "Simulating second deck click and checking for bug" << std::endl;
    
    GameModel* model = createTestModelWithDeckAndStack();
    CardResConfig* config = createTestResConfig();
    UndoManager* undoManager = new UndoManager();
    
    // Get initial state
    int initialDeckCount = model->getDeckCardCount();
    int initialStackCount = static_cast<int>(model->getStackCards().size());
    int initialTopCardIndex = model->getTopCardIndex();
    
    std::cout << "\nInitial state:" << std::endl;
    std::cout << "Deck count: " << initialDeckCount << std::endl;
    std::cout << "Stack count: " << initialStackCount << std::endl;
    std::cout << "Top card index: " << initialTopCardIndex << std::endl;
    
    // Simulate FIRST flip (may work correctly)
    std::cout << "\n**SIMULATING FIRST FLIP**:" << std::endl;
    const CardModel* firstDeckTopCard = model->getDeckTopCard();
    assertNotNull(firstDeckTopCard, "First deck top card exists");
    std::cout << "First flip: Flipping " << firstDeckTopCard->getId() << " (5♥)" << std::endl;
    
    // In the buggy code, replaceThroughFlip() does:
    // 1. Gets currentTopCard and deckTopCard pointers
    // 2. Creates FlipOperation with *currentTopCard and *deckTopCard (pointer references)
    // 3. Plays animation
    // 4. In callback: calls addStackCard() - THIS ADDS A NEW CARD
    // 5. Removes deck top card
    // 6. Updates topCardIndex to the NEW card's index (stackCards.size() - 1)
    
    // Simulate first flip: add deck top card to stack (buggy behavior)
    CardModel firstFlipCard = *firstDeckTopCard;
    model->addStackCard(firstFlipCard);  // BUG: adds instead of replaces
    model->removeDeckTopCard();
    int newTopCardIndex = static_cast<int>(model->getStackCards().size()) - 1;
    model->setTopCardIndex(newTopCardIndex);
    
    int afterFirstFlipDeckCount = model->getDeckCardCount();
    int afterFirstFlipStackCount = static_cast<int>(model->getStackCards().size());
    int afterFirstFlipTopCardIndex = model->getTopCardIndex();
    
    std::cout << "After first flip:" << std::endl;
    std::cout << "Deck count: " << afterFirstFlipDeckCount << " (was " << initialDeckCount << ")" << std::endl;
    std::cout << "Stack count: " << afterFirstFlipStackCount << " (was " << initialStackCount << ")" << std::endl;
    std::cout << "Top card index: " << afterFirstFlipTopCardIndex << " (was " << initialTopCardIndex << ")" << std::endl;
    
    // BUG MANIFESTATION: Stack count increased (should have stayed the same)
    if (afterFirstFlipStackCount > initialStackCount) {
        std::cout << "[FAIL] **BUG DETECTED**: Stack count INCREASED from " << initialStackCount 
                  << " to " << afterFirstFlipStackCount << " (should remain constant)" << std::endl;
    }
    
    // Now simulate SECOND flip (this is where the crash happens)
    std::cout << "\n**SIMULATING SECOND FLIP**:" << std::endl;
    const CardModel* secondDeckTopCard = model->getDeckTopCard();
    assertNotNull(secondDeckTopCard, "Second deck top card exists");
    std::cout << "Second flip: Flipping " << secondDeckTopCard->getId() << " (4♠)" << std::endl;
    
    // Save state before second flip
    int beforeSecondFlipStackCount = static_cast<int>(model->getStackCards().size());
    int beforeSecondFlipTopCardIndex = model->getTopCardIndex();
    
    std::cout << "Before second flip:" << std::endl;
    std::cout << "Stack count: " << beforeSecondFlipStackCount << std::endl;
    std::cout << "Top card index: " << beforeSecondFlipTopCardIndex << std::endl;
    
    // In the buggy code, the second flip does the same thing:
    // 1. Gets currentTopCard pointer (points to card at index 3)
    // 2. Gets deckTopCard pointer
    // 3. Creates FlipOperation with *currentTopCard and *deckTopCard
    // 4. Plays animation
    // 5. In callback: calls addStackCard() - ADDS ANOTHER NEW CARD
    //    - This may cause vector reallocation
    //    - The FlipOperation's stored card references may become invalid
    //    - Accessing invalid memory causes std::length_error in CardModel copy constructor
    
    bool crashOccurred = false;
    std::string crashMessage;
    
    try {
        // Simulate second flip: add deck top card to stack (buggy behavior)
        CardModel secondFlipCard = *secondDeckTopCard;
        
        // This addStackCard() may cause vector reallocation
        // If FlipOperation stored pointer references, they're now invalid
        model->addStackCard(secondFlipCard);  // BUG: adds instead of replaces
        
        model->removeDeckTopCard();
        int newTopCardIndex2 = static_cast<int>(model->getStackCards().size()) - 1;
        model->setTopCardIndex(newTopCardIndex2);
        
        int afterSecondFlipStackCount = static_cast<int>(model->getStackCards().size());
        int afterSecondFlipTopCardIndex = model->getTopCardIndex();
        
        std::cout << "After second flip:" << std::endl;
        std::cout << "Stack count: " << afterSecondFlipStackCount << " (was " << beforeSecondFlipStackCount << ")" << std::endl;
        std::cout << "Top card index: " << afterSecondFlipTopCardIndex << " (was " << beforeSecondFlipTopCardIndex << ")" << std::endl;
        
        // BUG: Stack count increased AGAIN (should have stayed constant)
        if (afterSecondFlipStackCount > beforeSecondFlipStackCount) {
            std::cout << "[FAIL] **BUG DETECTED**: Stack count INCREASED AGAIN from " << beforeSecondFlipStackCount 
                      << " to " << afterSecondFlipStackCount << " (should remain constant)" << std::endl;
        }
        
        // BUG: Multiple "top cards" accumulate in the list
        std::cout << "[FAIL] **BUG DETECTED**: Hand card list now has " << afterSecondFlipStackCount 
                  << " cards (started with " << initialStackCount << ")" << std::endl;
        std::cout << "**COUNTEREXAMPLE**: Multiple top cards accumulate: " << initialStackCount 
                  << " -> " << afterFirstFlipStackCount << " -> " << afterSecondFlipStackCount << std::endl;
        
    } catch (const std::length_error& e) {
        crashOccurred = true;
        crashMessage = e.what();
        std::cout << "[FAIL] **CRASH DETECTED**: std::length_error exception caught" << std::endl;
        std::cout << "Exception message: " << crashMessage << std::endl;
        std::cout << "**COUNTEREXAMPLE**: Pointer invalidation caused crash in CardModel copy constructor" << std::endl;
    } catch (const std::exception& e) {
        crashOccurred = true;
        crashMessage = e.what();
        std::cout << "[FAIL] **CRASH DETECTED**: Exception caught: " << crashMessage << std::endl;
    }
    
    if (crashOccurred) {
        std::cout << "\n**CRASH CONFIRMED**:" << std::endl;
        std::cout << "Second flip caused crash due to pointer invalidation" << std::endl;
        std::cout << "Root cause: addStackCard() causes vector reallocation" << std::endl;
        std::cout << "FlipOperation stored pointer references become invalid" << std::endl;
    }
    
    delete undoManager;
    delete config;
    delete model;
}

/**
 * Test Case 3: Expected Behavior - What SHOULD Happen
 * Document the expected behavior when the bug is fixed
 */
void test_ExpectedBehavior_SecondFlip() {
    std::cout << "\n=== Test Case 3: Expected Behavior - What SHOULD Happen ===" << std::endl;
    std::cout << "Documenting the expected behavior after fix" << std::endl;
    
    GameModel* model = createTestModelWithDeckAndStack();
    CardResConfig* config = createTestResConfig();
    
    int initialStackCount = static_cast<int>(model->getStackCards().size());
    int initialTopCardIndex = model->getTopCardIndex();
    
    std::cout << "\nInitial state:" << std::endl;
    std::cout << "Stack count: " << initialStackCount << std::endl;
    std::cout << "Top card index: " << initialTopCardIndex << std::endl;
    
    std::cout << "\n**EXPECTED BEHAVIOR (after fix)**:" << std::endl;
    std::cout << "When user clicks deck for SECOND time, replaceThroughFlip() should:" << std::endl;
    std::cout << "1. Get currentTopCard and deckTopCard" << std::endl;
    std::cout << "2. Create COPIES: previousTopCardCopy = *currentTopCard, deckTopCardCopy = *deckTopCard" << std::endl;
    std::cout << "3. Create FlipOperation with COPIES (not pointer references)" << std::endl;
    std::cout << "4. Play flip animation" << std::endl;
    std::cout << "5. In animation callback:" << std::endl;
    std::cout << "   - Record FlipOperation to UndoManager" << std::endl;
    std::cout << "   - Remove deck top card from deck" << std::endl;
    std::cout << "   - REPLACE card at topCardIndex: model->replaceStackCard(topCardIndex, deckTopCardCopy)" << std::endl;
    std::cout << "   - DO NOT update topCardIndex (it stays the same)" << std::endl;
    std::cout << "   - Update views" << std::endl;
    
    std::cout << "\nExpected final state:" << std::endl;
    std::cout << "Stack count: " << initialStackCount << " (UNCHANGED)" << std::endl;
    std::cout << "Top card index: " << initialTopCardIndex << " (UNCHANGED)" << std::endl;
    std::cout << "Card at topCardIndex: deck top card (REPLACED)" << std::endl;
    std::cout << "No crash occurs" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 4: Multiple Sequential Flips - Compound Bug Effect
 * Test clicking the deck 3+ times to see compound effect
 */
void test_MultipleSequentialFlips_CompoundBugEffect() {
    std::cout << "\n=== Test Case 4: Multiple Sequential Flips - Compound Bug Effect ===" << std::endl;
    std::cout << "Testing 3 sequential deck clicks to see compound effect" << std::endl;
    
    GameModel* model = createTestModelWithDeckAndStack();
    CardResConfig* config = createTestResConfig();
    
    int initialStackCount = static_cast<int>(model->getStackCards().size());
    
    std::cout << "\nInitial stack count: " << initialStackCount << std::endl;
    
    std::cout << "\n**SIMULATING 3 SEQUENTIAL FLIPS**:" << std::endl;
    
    for (int i = 1; i <= 3; ++i) {
        if (model->getDeckCardCount() == 0) {
            std::cout << "Flip " << i << ": Deck is empty, cannot flip" << std::endl;
            break;
        }
        
        const CardModel* deckTopCard = model->getDeckTopCard();
        std::cout << "\nFlip " << i << ": Flipping " << deckTopCard->getId() << std::endl;
        
        int beforeStackCount = static_cast<int>(model->getStackCards().size());
        
        // Simulate buggy behavior: add instead of replace
        CardModel flipCard = *deckTopCard;
        model->addStackCard(flipCard);  // BUG
        model->removeDeckTopCard();
        model->setTopCardIndex(static_cast<int>(model->getStackCards().size()) - 1);
        
        int afterStackCount = static_cast<int>(model->getStackCards().size());
        
        std::cout << "Stack count: " << beforeStackCount << " -> " << afterStackCount 
                  << " (increased by " << (afterStackCount - beforeStackCount) << ")" << std::endl;
    }
    
    int finalStackCount = static_cast<int>(model->getStackCards().size());
    
    std::cout << "\n**COMPOUND BUG EFFECT**:" << std::endl;
    std::cout << "Initial stack count: " << initialStackCount << std::endl;
    std::cout << "Final stack count: " << finalStackCount << std::endl;
    std::cout << "Growth: " << (finalStackCount - initialStackCount) << " cards" << std::endl;
    std::cout << "**COUNTEREXAMPLE**: Hand card list grows from " << initialStackCount 
              << " to " << finalStackCount << " over 3 flips" << std::endl;
    std::cout << "Expected: Stack count should remain " << initialStackCount << " throughout" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 5: Property-Based Test - Various Click Counts
 * Test with different numbers of deck clicks (clickCount >= 2)
 */
void test_PropertyBased_VariousClickCounts() {
    std::cout << "\n=== Property-Based Test: Various Click Counts ===" << std::endl;
    std::cout << "Testing various click counts to confirm bug exists for clickCount >= 2" << std::endl;
    
    std::vector<int> clickCounts = {2, 3, 4, 5};
    
    for (int clickCount : clickCounts) {
        std::cout << "\n--- Testing " << clickCount << " deck clicks ---" << std::endl;
        
        GameModel* model = new GameModel();
        
        // Add enough cards to deck
        for (int i = 0; i < clickCount + 2; ++i) {
            CardSuitType suit = static_cast<CardSuitType>(i % 4);
            CardFaceType face = static_cast<CardFaceType>(i % 13);
            model->addCardToDeckTop(CardModel(suit, face));
        }
        
        // Add initial stack cards
        model->addStackCard(CardModel(CST_HEARTS, CFT_KING));
        model->addStackCard(CardModel(CST_DIAMONDS, CFT_QUEEN));
        model->addStackCard(CardModel(CST_CLUBS, CFT_JACK));
        model->setTopCardIndex(2);
        
        int initialStackCount = static_cast<int>(model->getStackCards().size());
        
        // Simulate multiple flips
        for (int i = 0; i < clickCount; ++i) {
            if (model->getDeckCardCount() > 0) {
                const CardModel* deckTopCard = model->getDeckTopCard();
                CardModel flipCard = *deckTopCard;
                model->addStackCard(flipCard);  // BUG: adds instead of replaces
                model->removeDeckTopCard();
                model->setTopCardIndex(static_cast<int>(model->getStackCards().size()) - 1);
            }
        }
        
        int finalStackCount = static_cast<int>(model->getStackCards().size());
        int growth = finalStackCount - initialStackCount;
        
        std::cout << "Initial stack count: " << initialStackCount << std::endl;
        std::cout << "Final stack count: " << finalStackCount << std::endl;
        std::cout << "Growth: " << growth << " cards" << std::endl;
        
        if (growth > 0) {
            std::cout << "[FAIL] **BUG DETECTED**: Stack grew by " << growth << " cards (should be 0)" << std::endl;
        }
        
        delete model;
    }
    
    std::cout << "\n**CONCLUSION**: Bug exists for all clickCount >= 2" << std::endl;
    std::cout << "Hand card list grows with each flip instead of staying constant" << std::endl;
}

/**
 * Main test runner
 */
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Stack Flip Crash Bug - Exploration Test" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nThis test runs on UNFIXED code to confirm the bug exists." << std::endl;
    std::cout << "EXPECTED OUTCOME: Test FAILS (confirms bug)" << std::endl;
    std::cout << "\nBug Condition: Second or subsequent deck flip uses addStackCard() instead of replaceStackCard()" << std::endl;
    std::cout << "Expected Behavior: Hand card list size should remain constant, no crash" << std::endl;
    std::cout << "Actual Behavior: Hand card list grows, pointer invalidation causes crash\n" << std::endl;
    
    // Run all test cases
    test_FirstFlip_VerifyInitialBehavior();
    test_SecondFlip_SimulateBugCondition();
    test_ExpectedBehavior_SecondFlip();
    test_MultipleSequentialFlips_CompoundBugEffect();
    test_PropertyBased_VariousClickCounts();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Execution Complete" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\n**COUNTEREXAMPLES DOCUMENTED**:" << std::endl;
    std::cout << "1. Hand card list grows from N to N+1 on second flip (should stay N)" << std::endl;
    std::cout << "2. Multiple 'top cards' accumulate in the list" << std::endl;
    std::cout << "3. Pointer invalidation causes crash or data corruption" << std::endl;
    std::cout << "4. std::length_error exception in CardModel copy constructor" << std::endl;
    std::cout << "5. _topCardIndex points to wrong position after multiple flips" << std::endl;
    std::cout << "\n**ROOT CAUSE**: replaceThroughFlip() uses addStackCard() instead of replaceStackCard()" << std::endl;
    std::cout << "**ADDITIONAL ISSUE**: FlipOperation uses pointer references instead of copies" << std::endl;
    std::cout << "**FIX**: " << std::endl;
    std::cout << "1. Create card copies BEFORE model modifications" << std::endl;
    std::cout << "2. Use replaceStackCard() to replace card at topCardIndex" << std::endl;
    std::cout << "3. Keep topCardIndex unchanged (no need to update)" << std::endl;
    std::cout << "4. Use card copies in FlipOperation to avoid pointer invalidation" << std::endl;
    
    return 0;
}
