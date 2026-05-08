# Deck Flip Not Working Bug Test

## Overview

This test is designed to run on **UNFIXED code** to surface counterexamples that demonstrate the bug exists.

**EXPECTED OUTCOME**: Test FAILS (confirms bug exists)

## Bug Description

When a user clicks the deck (DeckView), the deck top card should be flipped and replace the current top card in the stack. However, nothing happens because the deck top card is never added to the stack (`_stackCards`).

### Root Cause

The `StackController::replaceThroughFlip()` method:
1. Gets the deck top card
2. Plays flip animation
3. In the animation callback:
   - Records FlipOperation to UndoManager
   - Removes deck top card from deck
   - **Tries to find the flipped card in the stack** (FAILS - card was never added!)
   - `flippedCardIndex` remains -1
   - Does NOT call `setTopCardIndex()` (because of the `if (flippedCardIndex != -1)` check)
   - Views are not refreshed properly

### Expected Behavior

The correct sequence should be:
1. Get deck top card
2. **Add deck top card to stack** (`model->addStackCard(*deckTopCard)`)
3. Save new top card index (`newTopCardIndex = stackCards.size() - 1`)
4. Play flip animation
5. In animation callback:
   - Record FlipOperation to UndoManager
   - Remove deck top card from deck
   - **Update top card index** (`model->setTopCardIndex(newTopCardIndex)`)
   - Update stack view and deck view
   - Re-enable user interaction

## Test Cases

### Test Case 1: Basic Deck Flip - Initial State
Verifies the initial state is correct before clicking the deck.

### Test Case 2: Deck Flip - Simulate Click and Verify Bug
Simulates clicking the deck and verifies that:
- Deck count decreases by 1
- **BUT stack count does NOT increase** (BUG!)
- **Top card index does NOT update** (BUG!)
- Card cannot be found in stack (BUG!)

### Test Case 3: Expected Behavior
Documents what SHOULD happen when the bug is fixed.

### Test Case 4: Single Card Deck - Edge Case
Tests with only 1 card in the deck to verify the bug affects this edge case too.

### Test Case 5: Multiple Deck Flips - Sequential Clicks
Tests clicking the deck multiple times in sequence. Shows that cards "disappear" from the deck but never appear in the stack.

### Test Case 6: Property-Based Test - Various Deck Sizes
Tests with different deck sizes (1, 2, 5, 10, 20 cards) to verify the bug exists universally across all scenarios.

## Counterexamples Documented

1. Deck top card is removed from deck (`_deckCards`)
2. **BUT**: Card is never added to stack (`_stackCards`)
3. Search for card in stack fails (`flippedCardIndex = -1`)
4. Top card index is not updated (`_topCardIndex` remains unchanged)
5. Views are not refreshed properly (user sees no change)
6. Log message: "Could not find flipped card in stack"

## How to Run

### Option 1: Using Python Script (Recommended)

```bash
cd Classes/tests
python run_deck_flip_not_working_bug_test.py
```

### Option 2: Manual Build and Run

```bash
# Create build directory
mkdir -p build/deck_flip_not_working_bug_test
cd build/deck_flip_not_working_bug_test

# Configure
cmake -S ../../Classes/tests -B . -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build . --config Debug

# Run
./bin/DeckFlipNotWorkingBugTest  # Linux/Mac
# or
bin\DeckFlipNotWorkingBugTest.exe  # Windows
```

## Expected Output

The test should output:
- `[FAIL]` messages indicating the bug is detected
- `**BUG DETECTED**` markers highlighting the specific failures
- `**COUNTEREXAMPLE**` sections documenting the bug behavior
- `**ROOT CAUSE**` and `**FIX**` sections explaining the issue and solution

## Validation

This test validates the following requirements from the bugfix specification:

- **Requirement 2.1**: System SHALL add deck top card to stack
- **Requirement 2.2**: System SHALL play flip animation
- **Requirement 2.3**: System SHALL remove deck top card from deck
- **Requirement 2.4**: System SHALL update top card index to flipped card's index in stack
- **Requirement 2.5**: System SHALL refresh stack view and deck view

## Next Steps

After this test confirms the bug exists:
1. Implement the fix in `StackController::replaceThroughFlip()`
2. Re-run this test to verify it now passes
3. Run preservation tests to ensure no regressions
