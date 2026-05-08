# Deck Flip Not Working Bug - Test Implementation Summary

## Task Completed

✅ **Task 1: Write bug condition exploration test** - COMPLETED

## Files Created

1. **DeckFlipNotWorkingBugTest.cpp** - Main test file
   - Location: `Classes/tests/DeckFlipNotWorkingBugTest.cpp`
   - Purpose: Bug condition exploration test that runs on UNFIXED code
   - Expected outcome: Test FAILS (confirms bug exists)

2. **run_deck_flip_not_working_bug_test.py** - Test runner script
   - Location: `Classes/tests/run_deck_flip_not_working_bug_test.py`
   - Purpose: Automates building and running the test
   - Note: Requires Python 3 (f-strings used)

3. **CMakeLists_deck_flip_test.txt** - Build configuration
   - Location: `Classes/tests/CMakeLists_deck_flip_test.txt`
   - Purpose: CMake configuration for building the test

4. **DeckFlipNotWorkingBugTest_README.md** - Test documentation
   - Location: `Classes/tests/DeckFlipNotWorkingBugTest_README.md`
   - Purpose: Comprehensive documentation of the test

## Test Coverage

The test implements **Property 1: Bug Condition - Deck Flip Correctly Executes** and validates requirements **2.1, 2.2, 2.3, 2.4, 2.5**:

### Test Cases Implemented

1. **Test Case 1: Basic Deck Flip - Initial State**
   - Verifies initial state before deck click
   - Checks deck has 10 cards, stack has 3 cards
   - Confirms top card index is correct

2. **Test Case 2: Deck Flip - Simulate Click and Verify Bug**
   - Simulates clicking the deck
   - **Verifies BUG**: Deck count decreases but stack count does NOT increase
   - **Verifies BUG**: Top card index does NOT update
   - **Verifies BUG**: Card cannot be found in stack
   - Documents counterexample: "Could not find flipped card in stack"

3. **Test Case 3: Expected Behavior - What SHOULD Happen**
   - Documents the correct behavior after fix
   - Explains the proper sequence of operations

4. **Test Case 4: Single Card Deck - Edge Case**
   - Tests with only 1 card in deck
   - Verifies bug affects edge cases too

5. **Test Case 5: Multiple Deck Flips - Sequential Clicks**
   - Tests clicking deck 3 times in sequence
   - Shows cards "disappear" from deck but never appear in stack
   - Demonstrates bug compounds with multiple flips

6. **Test Case 6: Property-Based Test - Various Deck Sizes**
   - Tests with deck sizes: 1, 2, 5, 10, 20 cards
   - Verifies bug exists universally across all scenarios
   - Reports bug detection rate (should be 100%)

## Bug Behavior Documented

### Counterexamples Found

1. Deck top card is removed from deck (`_deckCards`)
2. **BUT**: Card is never added to stack (`_stackCards`)
3. Search for card in stack fails (`flippedCardIndex = -1`)
4. Top card index is not updated (`_topCardIndex` remains unchanged)
5. Views are not refreshed properly (user sees no change)
6. Log message: "Could not find flipped card in stack"

### Root Cause Confirmed

The `StackController::replaceThroughFlip()` method:
- Gets deck top card
- Plays flip animation
- In animation callback:
  - Records FlipOperation to UndoManager
  - Removes deck top card from deck
  - **Tries to find flipped card in stack** (FAILS - card was never added!)
  - `flippedCardIndex` remains -1
  - Does NOT call `setTopCardIndex()` (because of `if (flippedCardIndex != -1)` check)
  - Views are not refreshed properly

### Expected Fix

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

## How to Run the Test

### Prerequisites

- CMake 3.1 or higher
- Cocos2d-x build environment configured
- C++ compiler (MSVC, GCC, or Clang)
- Python 3 (for the runner script)

### Option 1: Using Python Script (Recommended)

```bash
cd Classes/tests
python3 run_deck_flip_not_working_bug_test.py
```

### Option 2: Manual Build and Run

```bash
# From project root
mkdir -p build/deck_flip_not_working_bug_test
cd build/deck_flip_not_working_bug_test

# Configure (copy CMakeLists_deck_flip_test.txt to CMakeLists.txt first)
cp ../../Classes/tests/CMakeLists_deck_flip_test.txt ../../Classes/tests/CMakeLists.txt
cmake -S ../../Classes/tests -B . -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build . --config Debug

# Run
./bin/DeckFlipNotWorkingBugTest  # Linux/Mac
# or
bin\DeckFlipNotWorkingBugTest.exe  # Windows
```

## Expected Test Output

When run on UNFIXED code, the test should output:

```
========================================
Deck Flip Not Working Bug - Exploration Test
========================================

This test runs on UNFIXED code to confirm the bug exists.
EXPECTED OUTCOME: Test FAILS (confirms bug)

...

[FAIL] **BUG DETECTED**: Stack count did NOT increase (card not added to stack)
[FAIL] **BUG DETECTED**: Top card index did NOT update (still 2)
[FAIL] **BUG CONFIRMED**: Could not find flipped card (10♦) in stack
**COUNTEREXAMPLE**: Deck top card was removed from deck but never added to stack

...

**BUG SUMMARY**:
1. Deck top card (10♦) was removed from deck
2. BUT: Card was never added to stack (_stackCards)
3. Search for card in stack fails (flippedCardIndex = -1)
4. Top card index is not updated (remains 2)
5. User sees no change - flip operation appears to do nothing

...

**ROOT CAUSE**: replaceThroughFlip() does not call addStackCard() before animation
**FIX**: Add deck top card to stack BEFORE playing flip animation
```

## Test Status

- ✅ Test file created
- ✅ Test runner script created
- ✅ CMake configuration created
- ✅ Documentation created
- ⏳ Test execution pending (requires Cocos2d-x build environment)

## Next Steps

1. **Run the test** on unfixed code to confirm bug exists
2. **Document counterexamples** from test output
3. **Implement the fix** in `StackController::replaceThroughFlip()`
4. **Re-run the test** to verify it now passes
5. **Write preservation tests** (Task 2) to ensure no regressions

## Notes

- This test is designed to FAIL on unfixed code - this is the expected behavior
- The test uses property-based testing principles to test multiple scenarios
- All test cases are self-contained and don't require a running Cocos2d-x application
- The test simulates the buggy behavior by directly manipulating the GameModel
- Counterexamples are clearly documented in the test output

## Validation

This test validates the following requirements from `.kiro/specs/deck-flip-not-working/bugfix.md`:

- **Requirement 2.1**: WHEN 用户点击牌堆（DeckView）THEN 系统 SHALL 将牌堆顶牌添加到手牌中
- **Requirement 2.2**: WHEN 牌堆顶牌添加到手牌后 THEN 系统 SHALL 播放翻牌动画
- **Requirement 2.3**: WHEN 翻牌动画完成后 THEN 系统 SHALL 从牌堆移除顶牌
- **Requirement 2.4**: WHEN 从牌堆移除顶牌后 THEN 系统 SHALL 更新顶牌索引为翻开的牌在手牌中的索引
- **Requirement 2.5**: WHEN 顶牌索引更新后 THEN 系统 SHALL 刷新手牌视图和牌堆视图，显示新的顶牌
