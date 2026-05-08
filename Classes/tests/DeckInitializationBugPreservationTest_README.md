# Deck Initialization Bug - Preservation Property Tests

## Overview

This test suite verifies that existing functionality remains unchanged after fixing the Deck Initialization Bug. The fix changes CardView's base class from `Sprite` to `Node`, and these tests ensure that all non-buggy functionality (StackView display, PlayFieldView display, card interactions, animations, GameView layout) continues to work correctly.

## Test Methodology

**Observation-First Approach:**
1. Run tests on UNFIXED code to observe baseline behavior
2. Capture observed behavior patterns in property-based tests
3. After fix is implemented, re-run tests to verify no regressions

## Property Being Tested

**Property 2: Preservation - Existing Card Display and Interaction Functionality**

For any functionality not affected by the CardView base class change, the behavior should remain identical before and after the fix.

## Requirements Validated

- **3.1**: StackView displays hand cards correctly (all cards visible and positioned)
- **3.2**: PlayFieldView displays playfield cards correctly (all cards visible and positioned)
- **3.3**: Card click/touch events work correctly (touch listeners respond)
- **3.4**: Card animations work correctly (move, flip animations play)
- **3.5**: GameView layout maintains correct positions for PlayFieldView and StackView

## Test Cases

### Unit Tests

1. **test_StackView_DisplaysHandCards**
   - Verifies StackView creates and displays all hand card views
   - Checks that each card view is added to scene and visible
   - Validates card view dimensions (80x120)
   - Confirms top card view is created and visible

2. **test_PlayFieldView_DisplaysPlayfieldCards**
   - Verifies PlayFieldView creates and displays all playfield card views
   - Checks that each card view is added to scene and visible
   - Validates card view dimensions (80x120)
   - Confirms correct number of card views for playfield

3. **test_CardView_TouchEventsWork**
   - Verifies CardView touch events are properly configured
   - Tests enabling/disabling touch
   - Confirms click callbacks can be set

4. **test_CardView_AnimationsWork**
   - Verifies CardView animations can be initiated
   - Tests face up/down state changes
   - Confirms flip and move animations can be started

5. **test_GameView_LayoutCorrect**
   - Verifies GameView layout positions are correct
   - Checks PlayFieldView position (0, 580) and size (1080x1500)
   - Checks StackView position (0, 0) and size (1080x580)

### Property-Based Tests

1. **test_PropertyBased_MultipleStackSizes**
   - Tests various stack sizes: 1, 2, 3, 5, 7, 10 cards
   - Verifies StackView display is preserved across all configurations
   - Checks card view count and validity for each configuration

2. **test_PropertyBased_MultiplePlayfieldLayouts**
   - Tests various playfield layouts: 2, 4, 6, 8, 10 cards
   - Verifies PlayFieldView display is preserved across all configurations
   - Checks card view count and validity for each layout

## Expected Outcomes

### On UNFIXED Code
**Expected: Tests PASS**

This confirms the baseline behavior that must be preserved. All existing functionality (StackView, PlayFieldView, card interactions, animations, GameView layout) should work correctly on the unfixed code.

### After Fix Implementation
**Expected: Tests PASS**

This confirms that the fix did not introduce any regressions. All existing functionality should continue to work exactly as before.

## Running the Tests

### Using Python Script (Recommended)
```bash
python3 Classes/tests/run_deck_initialization_preservation_test.py
```

### Manual Compilation
```bash
g++ -std=c++11 \
    -I Classes \
    -I cocos2d/cocos \
    -I cocos2d/cocos/platform \
    -I cocos2d/external \
    Classes/tests/DeckInitializationBugPreservationTest.cpp \
    Classes/views/StackView.cpp \
    Classes/views/PlayFieldView.cpp \
    Classes/views/GameView.cpp \
    Classes/views/CardView.cpp \
    Classes/models/GameModel.cpp \
    Classes/models/CardModel.cpp \
    Classes/configs/models/CardResConfig.cpp \
    -o deck_initialization_preservation_test \
    -DCOCOS2D_DEBUG=1

./deck_initialization_preservation_test
```

## Test Output

The test output includes:
- Individual test case results (PASS/FAIL)
- Observations about baseline behavior
- Property-based test summaries with pass rates
- Overall conclusion about preservation

Example output:
```
=== Test Case 1: StackView Displays Hand Cards ===
[PASS] StackView created successfully
[PASS] StackView width is 1080
[PASS] StackView height is 580
[PASS] StackView has correct number of hand card views
[PASS] Card view 0 exists
[PASS] Card view 0 has parent (added to scene)
[PASS] Card view 0 is visible
...
**OBSERVATION**: StackView displays all hand cards correctly
```

## Integration with Bugfix Workflow

This test is part of the bugfix workflow:

1. **Task 1**: Write bug condition exploration test (EXPECTED: FAIL on unfixed code)
2. **Task 2**: Write preservation property tests (EXPECTED: PASS on unfixed code) ← **This test**
3. **Task 3**: Implement fix (change CardView base class from Sprite to Node)
4. **Task 4**: Verify bug condition test now passes
5. **Task 5**: Verify preservation tests still pass

## Notes

- These tests focus on **preservation** - ensuring existing functionality is not broken
- The tests are designed to run on both unfixed and fixed code
- Property-based tests provide stronger guarantees by testing multiple configurations
- All tests should pass on both unfixed and fixed code (preservation property)

## Related Files

- `DeckInitializationBugTest.cpp` - Bug condition exploration test
- `run_deck_initialization_bug_test.py` - Script to run bug condition test
- `DeckInitializationBugTest_README.md` - Documentation for bug condition test
- `.kiro/specs/deck-initialization-bug/design.md` - Design document
- `.kiro/specs/deck-initialization-bug/bugfix.md` - Requirements document
- `.kiro/specs/deck-initialization-bug/tasks.md` - Implementation tasks
