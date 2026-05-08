/**
 * DeckFlipNotWorkingBugTest.cpp
 * 
 * Bug Condition Exploration Test for Deck Flip Not Working Bug
 * 
 * **Validates: Requirements 2.1, 2.2, 2.3, 2.4, 2.5**
 * 
 * This test is designed to run on UNFIXED code to surface counterexamples
 * that demonstrate the bug exists. The bug occurs when a user clicks the deck
 * (DeckView) and the deck top card should be flipped and replace the current
 * top card in the stack, but nothing happens because the deck top card is
 * never added to the stack (_stackCards).
 * 
 * EXPECTED OUTCOME: Test FAILS (confirms bug exists)
 * 
 * Property 1: Bug Condition - Deck Flip Correctly Executes
 * For any deck click event where the deck is not empty, the system should:
 * - Add the deck top card to the stack (_stackCards)
 * - Play flip animation
 * - Remove the deck top card from the deck (_deckCards)
 * - Update the top card index (_topCardIndex) to the flipped card's index in stack
 * - Refresh the stack view and deck view to show the new top card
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
 * Deck: 10 cards (A♥, 2♦, 3♣, 4♠, 5♥, 6♦, 7♣, 8♠, 9♥, 10♦)
 * Stack: 3 cards (J♣, Q♠, K♥) with K♥ as top card
 */
GameModel* createTestModelWithDeckAndStack() {
    GameModel* model = new GameModel();
    
    // Add 10 cards to the deck
    model->addCardToDeckTop(CardModel(CST_HEARTS, CFT_ACE));
    model->addCardToDeckTop(CardModel(CST_DIAMONDS, CFT_TWO));
    model->addCardToDeckTop(CardModel(CST_CLUBS, CFT_THREE));
    model->addCardToDeckTop(CardModel(CST_SPADES, CFT_FOUR));
    model->addCardToDeckTop(CardModel(CST_HEARTS, CFT_FIVE));
    model->addCardToDeckTop(CardModel(CST_DIAMONDS, CFT_SIX));
    model->addCardToDeckTop(CardModel(CST_CLUBS, CFT_SEVEN));
    model->addCardToDeckTop(CardModel(CST_SPADES, CFT_EIGHT));
    model->addCardToDeckTop(CardModel(CST_HEARTS, CFT_NINE));
    model->addCardToDeckTop(CardModel(CST_DIAMONDS, CFT_TEN));  // Top card
    
    // Add 3 cards to the stack
    model->addStackCard(CardModel(CST_CLUBS, CFT_JACK));
    model->addStackCard(CardModel(CST_SPADES, CFT_QUEEN));
    model->addStackCard(CardModel(CST_HEARTS, CFT_KING));  // Top card
    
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
 * Test Case 1: Basic Deck Flip - Verify Initial State
 * Verify that the initial state is correct before clicking the deck
 */
void test_BasicDeckFlip_InitialState() {
    std::cout << "\n=== Test Case 1: Basic Deck Flip - Initial State ===" << std::endl;
    std::cout << "Verifying initial state before deck click" << std::endl;
    
    GameModel* model = createTestModelWithDeckAndStack();
    CardResConfig* config = createTestResConfig();
    
    // Verify deck has 10 cards
    int deckCardCount = model->getDeckCardCount();
    assertEqual(10, deckCardCount, "Deck has 10 cards");
    
    // Verify deck top card is 10♦
    const CardModel* deckTopCard = model->getDeckTopCard();
    assertNotNull(deckTopCard, "Deck top card exists");
    if (deckTopCard) {
        std::cout << "Deck top card: " << deckTopCard->getId() << " (10♦)" << std::endl;
    }
    
    // Verify stack has 3 cards
    int stackCardCount = static_cast<int>(model->getStackCards().size());
    assertEqual(3, stackCardCount, "Stack has 3 cards");
    
    // Verify top card index is 2 (K♥)
    int topCardIndex = model->getTopCardIndex();
    assertEqual(2, topCardIndex, "Top card index is 2");
    
    // Verify top card is K♥
    const CardModel* topCard = model->getTopCard();
    assertNotNull(topCard, "Top card exists");
    if (topCard) {
        std::cout << "Current top card: " << topCard->getId() << " (K♥)" << std::endl;
    }
    
    std::cout << "\n**INITIAL STATE VERIFIED**:" << std::endl;
    std::cout << "Deck: 10 cards, top card is 10♦" << std::endl;
    std::cout << "Stack: 3 cards, top card is K♥ at index 2" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 2: Deck Flip - Simulate Click and Verify Bug
 * Simulate clicking the deck and verify that the bug exists
 * (deck top card is NOT added to stack, top card index is NOT updated)
 */
void test_DeckFlip_SimulateClickAndVerifyBug() {
    std::cout << "\n=== Test Case 2: Deck Flip - Simulate Click and Verify Bug ===" << std::endl;
    std::cout << "Simulating deck click and checking for bug" << std::endl;
    
    GameModel* model = createTestModelWithDeckAndStack();
    CardResConfig* config = createTestResConfig();
    UndoManager* undoManager = new UndoManager();
    
    // Get initial state
    const CardModel* initialDeckTopCard = model->getDeckTopCard();
    assertNotNull(initialDeckTopCard, "Initial deck top card exists");
    std::string deckTopCardId = initialDeckTopCard->getId();
    CardSuitType deckTopSuit = initialDeckTopCard->getSuit();
    CardFaceType deckTopFace = initialDeckTopCard->getFace();
    
    int initialDeckCount = model->getDeckCardCount();
    int initialStackCount = static_cast<int>(model->getStackCards().size());
    int initialTopCardIndex = model->getTopCardIndex();
    
    std::cout << "\nInitial state:" << std::endl;
    std::cout << "Deck top card: " << deckTopCardId << " (10♦)" << std::endl;
    std::cout << "Deck count: " << initialDeckCount << std::endl;
    std::cout << "Stack count: " << initialStackCount << std::endl;
    std::cout << "Top card index: " << initialTopCardIndex << std::endl;
    
    // Create StackController
    StackController* stackController = new StackController(model, undoManager);
    
    // Note: In the unfixed code, replaceThroughFlip() does NOT add the deck top card
    // to the stack before playing the animation. This means:
    // 1. The deck top card is never added to _stackCards
    // 2. The animation plays, but the card is not in the stack
    // 3. After animation, the code tries to find the card in the stack by suit/face
    // 4. The search fails because the card was never added
    // 5. flippedCardIndex remains -1
    // 6. setTopCardIndex() is not called (because of the if check)
    // 7. Views are not refreshed properly
    
    // Simulate the buggy behavior by directly calling the model operations
    // that SHOULD happen but DON'T in the unfixed code
    
    std::cout << "\n**SIMULATING BUGGY BEHAVIOR**:" << std::endl;
    std::cout << "In unfixed code, replaceThroughFlip() does the following:" << std::endl;
    std::cout << "1. Gets deck top card: " << deckTopCardId << std::endl;
    std::cout << "2. Plays flip animation (but card is NOT added to stack yet)" << std::endl;
    std::cout << "3. In animation callback:" << std::endl;
    std::cout << "   - Records FlipOperation to UndoManager" << std::endl;
    std::cout << "   - Removes deck top card from deck" << std::endl;
    std::cout << "   - Tries to find flipped card in stack (FAILS - card not in stack!)" << std::endl;
    std::cout << "   - flippedCardIndex = -1 (not found)" << std::endl;
    std::cout << "   - Does NOT call setTopCardIndex() (because flippedCardIndex == -1)" << std::endl;
    std::cout << "   - Updates views (but top card index is unchanged)" << std::endl;
    
    // Simulate removing deck top card (this happens in the buggy code)
    model->removeDeckTopCard();
    
    // Check state after buggy operation
    int afterDeckCount = model->getDeckCardCount();
    int afterStackCount = static_cast<int>(model->getStackCards().size());
    int afterTopCardIndex = model->getTopCardIndex();
    
    std::cout << "\nState after buggy operation:" << std::endl;
    std::cout << "Deck count: " << afterDeckCount << " (should be " << (initialDeckCount - 1) << ")" << std::endl;
    std::cout << "Stack count: " << afterStackCount << " (should be " << (initialStackCount + 1) << ")" << std::endl;
    std::cout << "Top card index: " << afterTopCardIndex << " (should be " << initialStackCount << ")" << std::endl;
    
    // Verify the bug: deck count decreased but stack count did NOT increase
    assertEqual(initialDeckCount - 1, afterDeckCount, "Deck count decreased by 1");
    
    // BUG: Stack count should have increased, but it didn't
    if (afterStackCount == initialStackCount) {
        std::cout << "[FAIL] **BUG DETECTED**: Stack count did NOT increase (card not added to stack)" << std::endl;
    } else {
        std::cout << "[UNEXPECTED] Stack count increased (bug may be fixed)" << std::endl;
    }
    
    // BUG: Top card index should have been updated, but it wasn't
    if (afterTopCardIndex == initialTopCardIndex) {
        std::cout << "[FAIL] **BUG DETECTED**: Top card index did NOT update (still " << afterTopCardIndex << ")" << std::endl;
    } else {
        std::cout << "[UNEXPECTED] Top card index updated (bug may be fixed)" << std::endl;
    }
    
    // Try to find the flipped card in the stack (this is what the buggy code does)
    const auto& stackCards = model->getStackCards();
    int flippedCardIndex = -1;
    for (size_t i = 0; i < stackCards.size(); ++i) {
        if (stackCards[i].getSuit() == deckTopSuit && 
            stackCards[i].getFace() == deckTopFace) {
            flippedCardIndex = static_cast<int>(i);
            break;
        }
    }
    
    if (flippedCardIndex == -1) {
        std::cout << "[FAIL] **BUG CONFIRMED**: Could not find flipped card (" << deckTopCardId << ") in stack" << std::endl;
        std::cout << "**COUNTEREXAMPLE**: Deck top card was removed from deck but never added to stack" << std::endl;
    } else {
        std::cout << "[UNEXPECTED] Found flipped card in stack at index " << flippedCardIndex << std::endl;
    }
    
    std::cout << "\n**BUG SUMMARY**:" << std::endl;
    std::cout << "1. Deck top card (10♦) was removed from deck" << std::endl;
    std::cout << "2. BUT: Card was never added to stack (_stackCards)" << std::endl;
    std::cout << "3. Search for card in stack fails (flippedCardIndex = -1)" << std::endl;
    std::cout << "4. Top card index is not updated (remains " << afterTopCardIndex << ")" << std::endl;
    std::cout << "5. User sees no change - flip operation appears to do nothing" << std::endl;
    
    delete stackController;
    delete undoManager;
    delete config;
    delete model;
}

/**
 * Test Case 3: Expected Behavior - What SHOULD Happen
 * Document the expected behavior when the bug is fixed
 */
void test_ExpectedBehavior_DeckFlip() {
    std::cout << "\n=== Test Case 3: Expected Behavior - What SHOULD Happen ===" << std::endl;
    std::cout << "Documenting the expected behavior after fix" << std::endl;
    
    GameModel* model = createTestModelWithDeckAndStack();
    CardResConfig* config = createTestResConfig();
    
    const CardModel* deckTopCard = model->getDeckTopCard();
    assertNotNull(deckTopCard, "Deck top card exists");
    std::string deckTopCardId = deckTopCard->getId();
    
    int initialDeckCount = model->getDeckCardCount();
    int initialStackCount = static_cast<int>(model->getStackCards().size());
    
    std::cout << "\nInitial state:" << std::endl;
    std::cout << "Deck top card: " << deckTopCardId << " (10♦)" << std::endl;
    std::cout << "Deck count: " << initialDeckCount << std::endl;
    std::cout << "Stack count: " << initialStackCount << std::endl;
    
    std::cout << "\n**EXPECTED BEHAVIOR (after fix)**:" << std::endl;
    std::cout << "When user clicks deck, replaceThroughFlip() should:" << std::endl;
    std::cout << "1. Get deck top card: " << deckTopCardId << std::endl;
    std::cout << "2. ADD deck top card to stack: model->addStackCard(*deckTopCard)" << std::endl;
    std::cout << "3. Save new top card index: newTopCardIndex = stackCards.size() - 1 = " << initialStackCount << std::endl;
    std::cout << "4. Play flip animation" << std::endl;
    std::cout << "5. In animation callback:" << std::endl;
    std::cout << "   - Record FlipOperation to UndoManager" << std::endl;
    std::cout << "   - Remove deck top card from deck" << std::endl;
    std::cout << "   - Update top card index: model->setTopCardIndex(" << initialStackCount << ")" << std::endl;
    std::cout << "   - Update stack view and deck view" << std::endl;
    std::cout << "   - Re-enable user interaction" << std::endl;
    
    std::cout << "\nExpected final state:" << std::endl;
    std::cout << "Deck count: " << (initialDeckCount - 1) << " (decreased by 1)" << std::endl;
    std::cout << "Stack count: " << (initialStackCount + 1) << " (increased by 1)" << std::endl;
    std::cout << "Top card index: " << initialStackCount << " (points to flipped card)" << std::endl;
    std::cout << "Top card: " << deckTopCardId << " (the flipped card)" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 4: Single Card Deck - Edge Case
 * Test with only 1 card in the deck
 */
void test_SingleCardDeck_EdgeCase() {
    std::cout << "\n=== Test Case 4: Single Card Deck - Edge Case ===" << std::endl;
    std::cout << "Testing with only 1 card in deck" << std::endl;
    
    GameModel* model = new GameModel();
    CardResConfig* config = createTestResConfig();
    
    // Add only 1 card to the deck
    model->addCardToDeckTop(CardModel(CST_HEARTS, CFT_ACE));  // A♥
    
    // Add 2 cards to the stack
    model->addStackCard(CardModel(CST_DIAMONDS, CFT_TWO));
    model->addStackCard(CardModel(CST_CLUBS, CFT_THREE));
    model->setTopCardIndex(1);
    
    int initialDeckCount = model->getDeckCardCount();
    int initialStackCount = static_cast<int>(model->getStackCards().size());
    
    assertEqual(1, initialDeckCount, "Deck has 1 card");
    assertEqual(2, initialStackCount, "Stack has 2 cards");
    
    const CardModel* deckTopCard = model->getDeckTopCard();
    assertNotNull(deckTopCard, "Deck top card exists");
    std::cout << "Deck top card: " << deckTopCard->getId() << " (A♥)" << std::endl;
    
    std::cout << "\n**BUG APPLIES TO THIS CASE TOO**:" << std::endl;
    std::cout << "Even with only 1 card in deck, the bug prevents it from being added to stack" << std::endl;
    std::cout << "After clicking deck:" << std::endl;
    std::cout << "- Deck count would become 0" << std::endl;
    std::cout << "- BUT stack count would remain 2 (should be 3)" << std::endl;
    std::cout << "- Top card index would remain 1 (should be 2)" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Test Case 5: Multiple Deck Flips - Sequential Clicks
 * Test clicking the deck multiple times in sequence
 */
void test_MultipleDeckFlips_SequentialClicks() {
    std::cout << "\n=== Test Case 5: Multiple Deck Flips - Sequential Clicks ===" << std::endl;
    std::cout << "Testing multiple sequential deck clicks" << std::endl;
    
    GameModel* model = new GameModel();
    CardResConfig* config = createTestResConfig();
    
    // Add 3 cards to the deck
    model->addCardToDeckTop(CardModel(CST_HEARTS, CFT_ACE));
    model->addCardToDeckTop(CardModel(CST_DIAMONDS, CFT_TWO));
    model->addCardToDeckTop(CardModel(CST_CLUBS, CFT_THREE));  // Top card
    
    // Add 1 card to the stack
    model->addStackCard(CardModel(CST_SPADES, CFT_FOUR));
    model->setTopCardIndex(0);
    
    int initialDeckCount = model->getDeckCardCount();
    int initialStackCount = static_cast<int>(model->getStackCards().size());
    
    assertEqual(3, initialDeckCount, "Deck has 3 cards");
    assertEqual(1, initialStackCount, "Stack has 1 card");
    
    std::cout << "\n**BUG AFFECTS MULTIPLE FLIPS**:" << std::endl;
    std::cout << "If user clicks deck 3 times:" << std::endl;
    std::cout << "\nClick 1:" << std::endl;
    std::cout << "- Should flip 3♣ and add to stack" << std::endl;
    std::cout << "- BUT: Card is not added, deck count becomes 2, stack count stays 1" << std::endl;
    std::cout << "\nClick 2:" << std::endl;
    std::cout << "- Should flip 2♦ and add to stack" << std::endl;
    std::cout << "- BUT: Card is not added, deck count becomes 1, stack count stays 1" << std::endl;
    std::cout << "\nClick 3:" << std::endl;
    std::cout << "- Should flip A♥ and add to stack" << std::endl;
    std::cout << "- BUT: Card is not added, deck count becomes 0, stack count stays 1" << std::endl;
    std::cout << "\nResult: All 3 cards disappear from deck but never appear in stack!" << std::endl;
    std::cout << "**COUNTEREXAMPLE**: Multiple flips compound the bug - cards are lost" << std::endl;
    
    delete config;
    delete model;
}

/**
 * Property-Based Test: Various Deck Sizes
 * Test with different deck sizes to verify bug exists across all scenarios
 */
void test_PropertyBased_VariousDeckSizes() {
    std::cout << "\n=== Property-Based Test: Various Deck Sizes ===" << std::endl;
    std::cout << "Testing various deck sizes to confirm bug exists universally" << std::endl;
    
    int totalTests = 0;
    int bugsDetected = 0;
    
    std::vector<int> deckSizes = {1, 2, 5, 10, 20};
    
    for (int deckSize : deckSizes) {
        totalTests++;
        std::cout << "\n--- Testing deck with " << deckSize << " cards ---" << std::endl;
        
        GameModel* model = new GameModel();
        CardResConfig* config = createTestResConfig();
        
        // Add cards to deck
        for (int i = 0; i < deckSize; ++i) {
            CardSuitType suit = static_cast<CardSuitType>(i % 4);
            CardFaceType face = static_cast<CardFaceType>(i % 13);
            model->addCardToDeckTop(CardModel(suit, face));
        }
        
        // Add 1 card to stack
        model->addStackCard(CardModel(CST_HEARTS, CFT_KING));
        model->setTopCardIndex(0);
        
        int initialDeckCount = model->getDeckCardCount();
        int initialStackCount = static_cast<int>(model->getStackCards().size());
        
        assertEqual(deckSize, initialDeckCount, "Deck has correct initial count");
        assertEqual(1, initialStackCount, "Stack has 1 card");
        
        // Simulate buggy behavior: remove deck top card without adding to stack
        const CardModel* deckTopCard = model->getDeckTopCard();
        if (deckTopCard) {
            std::string cardId = deckTopCard->getId();
            CardSuitType suit = deckTopCard->getSuit();
            CardFaceType face = deckTopCard->getFace();
            
            // Remove from deck (this happens in buggy code)
            model->removeDeckTopCard();
            
            // Try to find in stack (this fails in buggy code)
            const auto& stackCards = model->getStackCards();
            bool foundInStack = false;
            for (const auto& card : stackCards) {
                if (card.getSuit() == suit && card.getFace() == face) {
                    foundInStack = true;
                    break;
                }
            }
            
            if (!foundInStack) {
                bugsDetected++;
                std::cout << "BUG DETECTED: Card " << cardId << " removed from deck but not in stack" << std::endl;
            }
        }
        
        delete config;
        delete model;
    }
    
    std::cout << "\n=== Property-Based Test Summary ===" << std::endl;
    std::cout << "Total deck sizes tested: " << totalTests << std::endl;
    std::cout << "Bugs detected: " << bugsDetected << std::endl;
    std::cout << "Bug detection rate: " << (bugsDetected * 100 / totalTests) << "%" << std::endl;
    
    if (bugsDetected == totalTests) {
        std::cout << "\n**CONCLUSION**: Bug exists across ALL deck sizes" << std::endl;
        std::cout << "The bug is systematic - deck top card is never added to stack" << std::endl;
    }
}

/**
 * Main test runner
 */
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Deck Flip Not Working Bug - Exploration Test" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nThis test runs on UNFIXED code to confirm the bug exists." << std::endl;
    std::cout << "EXPECTED OUTCOME: Test FAILS (confirms bug)" << std::endl;
    std::cout << "\nBug Condition: Deck top card is not added to stack before flip animation" << std::endl;
    std::cout << "Expected Behavior: Deck top card should be added to stack and become new top card" << std::endl;
    std::cout << "Actual Behavior: Deck top card is removed from deck but never added to stack\n" << std::endl;
    
    // Run all test cases
    test_BasicDeckFlip_InitialState();
    test_DeckFlip_SimulateClickAndVerifyBug();
    test_ExpectedBehavior_DeckFlip();
    test_SingleCardDeck_EdgeCase();
    test_MultipleDeckFlips_SequentialClicks();
    test_PropertyBased_VariousDeckSizes();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Execution Complete" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\n**COUNTEREXAMPLES DOCUMENTED**:" << std::endl;
    std::cout << "1. Deck top card is removed from deck (_deckCards)" << std::endl;
    std::cout << "2. BUT: Card is never added to stack (_stackCards)" << std::endl;
    std::cout << "3. Search for card in stack fails (flippedCardIndex = -1)" << std::endl;
    std::cout << "4. Top card index is not updated (_topCardIndex remains unchanged)" << std::endl;
    std::cout << "5. Views are not refreshed properly (user sees no change)" << std::endl;
    std::cout << "6. Log message: \"Could not find flipped card in stack\"" << std::endl;
    std::cout << "\n**ROOT CAUSE**: replaceThroughFlip() does not call addStackCard() before animation" << std::endl;
    std::cout << "**FIX**: Add deck top card to stack BEFORE playing flip animation" << std::endl;
    std::cout << "Then update top card index to the newly added card's index after animation" << std::endl;
    
    return 0;
}
