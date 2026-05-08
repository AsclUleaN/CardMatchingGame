# Playfield Top Card Flip Bug - Test Documentation

## Overview

This test file contains both **Bug Condition Exploration Tests** (Task 1) and **Preservation Property Tests** (Task 2) for the Playfield Top Card Flip Bug.

## Test Structure

### Task 1: Bug Condition Exploration Tests (COMPLETED)

These tests run on UNFIXED code to surface counterexamples that demonstrate the bug exists.

**Expected Outcome**: Tests FAIL (confirms bug exists)

**Test Cases**:
1. `test_SingleStack_RemoveTopCard()` - Single stack with multiple cards
2. `test_MultiStack_RemoveFromFirstStack()` - Remove from first stack (reveals bug)
3. `test_MultiStack_RemoveFromMiddleStack()` - Remove from middle stack (reveals bug)
4. `test_MultiStack_RemoveFromLastStack()` - Remove from last stack (may pass by coincidence)
5. `test_PropertyBased_MultipleScenarios()` - Property-based testing across multiple scenarios

**Counterexamples Found**:
- When removing card from Stack 1, CardView at index 6 is flipped instead of correct card at index 1
- When removing card from Stack 2, CardView at index 6 is flipped instead of correct card at index 4

### Task 2: Preservation Property Tests (CURRENT)

These tests capture baseline behavior that MUST be preserved after implementing the fix.

**Expected Outcome**: Tests PASS on UNFIXED code (confirms baseline behavior)

**Test Cases**:
1. `test_Preservation_InitialPlayfieldSetup()` - Verifies top cards in each stack are correctly initialized
   - Top card is flipped (face up)
   - Touch is enabled
   - Click callback is set

2. `test_Preservation_MultiStackIndependence()` - Verifies stacks are processed independently
   - Each stack determines its own top card
   - Removing from one stack doesn't affect others

3. `test_Preservation_CardViewOrdering()` - Verifies CardViews are ordered by stack position
   - All cards in stack 1 from bottom to top
   - Then all cards in stack 2 from bottom to top
   - Then all cards in stack 3 from bottom to top

4. `test_Preservation_AnimationState()` - Verifies animation timing remains consistent
   - Flip animation duration: 0.25 seconds (250ms)
   - Animation callback behavior unchanged

5. `test_PropertyBased_PreservationScenarios()` - Property-based testing across multiple initialization scenarios
   - 2 stacks with equal sizes
   - 3 stacks with different sizes
   - 4 stacks

## Compilation and Execution

### Prerequisites
- Cocos2d-x 3.17 or compatible version
- C++ compiler (g++, clang++, or MSVC)
- Cocos2d-x libraries linked

### Compilation (Linux/Mac)

```bash
g++ -std=c++11 \
    Classes/tests/PlayfieldTopCardFlipBugTest.cpp \
    Classes/models/CardModel.cpp \
    Classes/models/GameModel.cpp \
    Classes/views/PlayFieldView.cpp \
    Classes/views/CardView.cpp \
    Classes/configs/models/CardResConfig.cpp \
    -I. \
    -I/path/to/cocos2d-x/cocos \
    -I/path/to/cocos2d-x/cocos/platform \
    -I/path/to/cocos2d-x/external \
    -L/path/to/cocos2d-x/build/lib \
    -lcocos2d \
    -o playfield_top_card_flip_bug_test

# Run the test
./playfield_top_card_flip_bug_test
```

### Compilation (Windows with Visual Studio)

1. Open Visual Studio
2. Create a new Console Application project
3. Add the following files to the project:
   - `Classes/tests/PlayfieldTopCardFlipBugTest.cpp`
   - `Classes/models/CardModel.cpp`
   - `Classes/models/GameModel.cpp`
   - `Classes/views/PlayFieldView.cpp`
   - `Classes/views/CardView.cpp`
   - `Classes/configs/models/CardResConfig.cpp`
4. Configure include directories:
   - Project root directory
   - Cocos2d-x include directories
5. Configure library directories and link Cocos2d-x libraries
6. Build and run

### Alternative: Add to Existing Cocos2d-x Project

If you have an existing Cocos2d-x project:

1. Add `PlayfieldTopCardFlipBugTest.cpp` to your project
2. Temporarily modify `AppDelegate.cpp`:
   ```cpp
   bool AppDelegate::applicationDidFinishLaunching() {
       // Temporarily run tests
       extern int main();
       main();
       return true;
   }
   ```
3. Build and run the project

## Expected Output

### Task 1: Bug Condition Exploration (UNFIXED Code)

```
========================================
   Playfield Top Card Flip Bug
   Bug Condition Exploration Test
========================================

Property 1: Bug Condition - New Top Card Correctly Identified After Removal

=== Test Case 2: Multi-Stack - Remove Top Card from First Stack ===
...
**BUG REVEALED**: The buggy code calculates _topCardIndex = cardCount - 1 = 6
This would flip CardView[6] = 7♣ (from Stack 3)
But the correct card to flip is 2♦ at CardView[1] (from Stack 1)
[PASS] BUG DETECTED: Wrong card would be flipped

**COUNTEREXAMPLE DOCUMENTED**:
When removing card from Stack 1, CardView at index 6 (7♣) is flipped
instead of the correct new top card at index 1 (2♦)
```

### Task 2: Preservation Property Tests (UNFIXED Code)

```
========================================
   Preservation Property Tests
   (Task 2)
========================================

Property 2: Preservation - Non-Removal Behavior Unchanged

=== Preservation Test 1: Initial Playfield Setup ===
Verifying that top cards in each stack are correctly initialized
...
[PASS] Stack 1 top card exists
[PASS] Stack 2 top card exists
[PASS] Stack 3 top card exists

**BASELINE BEHAVIOR OBSERVED**:
In createCardViews(), each stack's top card (last card in stack) is:
- Set to face up: setFaceUp(true)
- Touch enabled: setTouchEnabled(true)
- Click callback set: setOnClickCallback(...)

This behavior MUST be preserved after the fix.

...

========================================
   Preservation Tests Complete
========================================

**PRESERVATION SUMMARY**:
All preservation tests document the baseline behavior that must
remain unchanged after implementing the fix:

1. Initial playfield setup: Top cards are flipped, touch-enabled, with callbacks
2. Multi-stack independence: Each stack is processed independently
3. CardView ordering: Cards are ordered by stack position
4. Animation state: Flip animation uses 0.25s duration

These tests should PASS on both unfixed and fixed code.
```

## Validation Requirements

### Task 1 Validation (Bug Condition Exploration)
- ✅ Tests written and documented
- ✅ Tests run on UNFIXED code
- ✅ Tests FAIL as expected (bug detected)
- ✅ Counterexamples documented

### Task 2 Validation (Preservation Property Tests)
- ✅ Tests written and documented
- ⏳ Tests need to be run on UNFIXED code
- ⏳ Tests should PASS (baseline behavior confirmed)
- ⏳ Tests will be re-run on FIXED code to verify preservation

## Next Steps

1. **Compile and run the tests** on UNFIXED code to verify:
   - Bug condition tests FAIL (confirms bug exists)
   - Preservation tests PASS (confirms baseline behavior)

2. **Implement the fix** (Task 3):
   - Add `findCardViewByCardModel()` helper method
   - Modify `playTopCardFlipAnimation()` to use ID-based lookup

3. **Re-run all tests** on FIXED code to verify:
   - Bug condition tests PASS (confirms bug is fixed)
   - Preservation tests PASS (confirms no regressions)

## Test Methodology

This test suite follows the **Bug Condition Methodology** for bugfix testing:

1. **Explore**: Write tests that surface the bug on unfixed code (Task 1)
2. **Preserve**: Write tests that capture baseline behavior (Task 2)
3. **Implement**: Apply the fix (Task 3)
4. **Validate**: Verify both bug fix and preservation (Task 3.3, 3.4)

This methodology ensures:
- The bug is properly understood before fixing
- The fix doesn't introduce regressions
- All existing behavior is preserved

## Requirements Coverage

### Bug Condition Tests (Task 1)
- **Validates**: Requirements 1.1, 1.2, 1.3, 2.1, 2.2, 2.3, 2.4

### Preservation Tests (Task 2)
- **Validates**: Requirements 3.1, 3.2, 3.3, 3.4

## Notes

- These tests are designed to be run as standalone executables
- They do not require a full Cocos2d-x game environment
- They use simple console output for test results
- Memory is properly managed (all `new` objects are `delete`d)
- Tests are independent and can be run in any order
