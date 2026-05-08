# Deck Flip Not Working Bug - Preservation Test

## Overview

This test suite verifies that non-buggy operations continue to work correctly on the unfixed code. These tests capture baseline behavior that must be preserved after implementing the fix for the deck flip bug.

**Test Type**: Preservation Property Tests  
**Expected Outcome**: Tests PASS (confirms baseline behavior to preserve)  
**Validates**: Requirements 3.1, 3.2, 3.3, 3.4, 3.5, 3.6

## Property 2: Preservation - Non-Flip Operation Behavior

For any input that is NOT a deck flip operation, the system should continue to work correctly:

1. **Hand card selection operations** (Req 3.1) - Clicking non-top cards works normally
2. **Table card matching operations** (Req 3.2) - Clicking table cards works normally
3. **Undo operations** (Req 3.3) - Clicking undo button works normally
4. **Empty deck click behavior** (Req 3.4) - System ignores click when deck is empty
5. **Animation period interaction** (Req 3.5) - User interaction disabled during animations
6. **UndoManager recording** (Req 3.6) - Operations correctly recorded for undo support

## Test Cases

### Test Case 1: Hand Card Selection - Basic Operation
**Validates**: Requirement 3.1

Tests that clicking a non-top hand card correctly updates the top card index.

**Setup**:
- Stack with 5 cards (A♥, 2♦, 3♣, 4♠, 5♥)
- Top card at index 4 (5♥)

**Action**:
- Click hand card at index 2 (3♣)

**Expected Result**:
- Top card index updates to 2
- New top card is 3♣

### Test Case 2: Hand Card Selection - Property-Based
**Validates**: Requirement 3.1

Tests hand card selection across multiple stack sizes and card indices.

**Test Strategy**:
- Generate stacks of various sizes (3, 5, 7, 10 cards)
- For each stack, test selecting each non-top card
- Verify top card index updates correctly

**Expected Result**:
- All selections work correctly
- 100% pass rate across all test cases

### Test Case 3: Empty Deck Click - System Ignores
**Validates**: Requirement 3.4

Tests that clicking an empty deck does nothing.

**Setup**:
- Empty deck (0 cards)
- Stack with 2 cards

**Action**:
- Click empty deck

**Expected Result**:
- Stack count unchanged
- Top card index unchanged
- No errors or crashes

### Test Case 4: Empty Deck Click - Property-Based
**Validates**: Requirement 3.4

Tests empty deck click behavior across multiple stack configurations.

**Test Strategy**:
- Generate stacks of various sizes (1, 2, 3, 5, 10 cards)
- For each configuration, verify empty deck click is ignored
- Verify state remains unchanged

**Expected Result**:
- Empty deck click ignored in all scenarios
- 100% pass rate

### Test Case 5: Undo Operation - Hand Card Selection
**Validates**: Requirement 3.3

Tests that undo operation correctly restores state after hand card selection.

**Setup**:
- Stack with 5 cards
- Top card at index 4

**Action**:
1. Select hand card at index 2
2. Perform undo

**Expected Result**:
- After selection: top card index is 2
- After undo: top card index restored to 4
- Operation removed from history

### Test Case 6: UndoManager Recording - Multiple Operations
**Validates**: Requirement 3.6

Tests that UndoManager correctly records multiple operations.

**Setup**:
- Stack with 5 cards
- Empty operation history

**Action**:
- Record 3 hand card selection operations

**Expected Result**:
- Operation count increases correctly (0 → 1 → 2 → 3)
- Can undo after recording
- Last operation is accessible

### Test Case 7: UndoManager Recording - Property-Based
**Validates**: Requirement 3.6

Tests UndoManager recording across various operation sequences.

**Test Strategy**:
- Test with different operation counts (1, 2, 3, 5, 10)
- For each count, record that many operations
- Verify operation count matches expected

**Expected Result**:
- All operation counts recorded correctly
- 100% pass rate

### Test Case 8: Top Card Not Selectable
**Validates**: Requirement 3.1

Tests that the top card cannot be selected.

**Setup**:
- Stack with 5 cards
- Top card at index 4

**Action**:
- Check if top card is selectable
- Check if other cards are selectable

**Expected Result**:
- Top card (index 4) is NOT selectable
- All other cards (indices 0-3) ARE selectable

## Running the Tests

### Using Python Runner Script

```bash
cd Classes/tests
python3 run_deck_flip_preservation_test.py
```

The script will:
1. Configure CMake with preservation test enabled
2. Build the test executable
3. Run the test and display results

### Manual Build and Run

```bash
# Create build directory
mkdir -p build
cd build

# Configure CMake
cmake -DCMAKE_BUILD_TYPE=Debug -DBUILD_DECK_FLIP_PRESERVATION_TEST=ON ..

# Build the test
cmake --build . --target DeckFlipNotWorkingPreservationTest

# Run the test
./bin/DeckFlipNotWorkingPreservationTest
```

## Expected Output

When running on unfixed code, all tests should PASS:

```
========================================
Deck Flip Not Working Bug - Preservation Test
========================================

This test runs on UNFIXED code to observe baseline behavior.
EXPECTED OUTCOME: Tests PASS (confirms behavior to preserve)

=== Test Case 1: Hand Card Selection - Basic Operation ===
[PASS] Initial top card index is 4
[PASS] Initial top card exists
[PASS] Card at index 2 is selectable
[PASS] Top card index updated to 2
[PASS] New top card exists

**PRESERVATION VERIFIED**: Hand card selection works correctly

...

========================================
Test Execution Complete
========================================

**PRESERVATION BEHAVIORS VERIFIED**:
1. Hand card selection operations work normally (Req 3.1)
2. Empty deck click is correctly ignored (Req 3.4)
3. Undo operations work correctly (Req 3.3)
4. UndoManager records operations correctly (Req 3.6)
5. Top card is not selectable (Req 3.1)
```

## Notes

### Requirements 3.2 and 3.5

**Requirement 3.2** (table card matching) and **Requirement 3.5** (animation interaction disabled) require integration with PlayFieldController and view animations. These are tested through the existing integration test suite rather than in this unit test.

### After Implementing the Fix

After implementing the fix in task 3.1, re-run this test suite to ensure no regressions:

```bash
python3 run_deck_flip_preservation_test.py
```

All tests should still PASS, confirming that the fix did not break any existing functionality.

## Test Design

This test follows the **observation-first methodology**:

1. **Observe** behavior on unfixed code for non-buggy inputs
2. **Capture** observed behavior patterns in property-based tests
3. **Verify** tests pass on unfixed code (baseline)
4. **Re-run** after fix to ensure no regressions

The tests use property-based testing to generate many test cases, providing stronger guarantees that all non-buggy operations continue to work correctly.

## Files

- `DeckFlipNotWorkingPreservationTest.cpp` - Test implementation
- `run_deck_flip_preservation_test.py` - Python runner script
- `CMakeLists_deck_flip_preservation_test.txt` - CMake build configuration
- `DeckFlipNotWorkingPreservationTest_README.md` - This documentation

## Related Tests

- `DeckFlipNotWorkingBugTest.cpp` - Bug condition exploration test (Task 1)
- Tests should be run in sequence:
  1. Bug condition test (confirms bug exists)
  2. Preservation test (confirms baseline behavior)
  3. Implement fix (Task 3.1)
  4. Re-run bug condition test (should now pass)
  5. Re-run preservation test (should still pass)
