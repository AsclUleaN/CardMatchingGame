# Stack Flip Crash Bug Test

## Overview

This test is a **Bug Condition Exploration Test** designed to run on **UNFIXED code** to surface counterexamples that demonstrate the stack flip crash bug exists.

**EXPECTED OUTCOME**: Test FAILS (confirms bug exists)

## Bug Description

The bug occurs when a user clicks the deck for the **SECOND or subsequent time**. The system crashes with `std::length_error` in the `CardModel` copy constructor because `replaceThroughFlip()` uses `addStackCard()` instead of `replaceStackCard()`, causing:

1. Hand card list to grow with each flip (should remain constant)
2. Multiple "top cards" to accumulate in the list
3. Pointer invalidation when vector reallocates memory
4. Crash when accessing invalid memory

## Requirements Validated

**Validates: Requirements 1.1, 1.2, 1.3, 1.4**

- 1.1: Second flip causes crash with std::length_error
- 1.2: Hand card list grows instead of staying constant
- 1.3: `addStackCard()` is used instead of `replaceStackCard()`
- 1.4: FlipOperation uses pointer references that become invalid

## Test Cases

### Test Case 1: First Flip - Verify Initial Behavior
Verifies that the first flip works correctly (baseline behavior).

### Test Case 2: Second Flip - Simulate Bug Condition
Simulates the second deck click and verifies that the bug exists:
- Hand card list grows from N to N+1
- Pointer invalidation may cause crash
- `_topCardIndex` management becomes incorrect

### Test Case 3: Expected Behavior - What SHOULD Happen
Documents the expected behavior after the fix:
- Hand card list size remains constant
- Card at `_topCardIndex` is replaced (not added)
- `_topCardIndex` remains unchanged
- No crash occurs

### Test Case 4: Multiple Sequential Flips - Compound Bug Effect
Tests 3 sequential deck clicks to see the compound effect:
- Hand card list grows: 3 → 4 → 5 → 6
- Multiple "top cards" accumulate
- Index management becomes increasingly incorrect

### Test Case 5: Property-Based Test - Various Click Counts
Tests with different numbers of deck clicks (clickCount >= 2) to confirm the bug exists universally.

## Counterexamples Documented

1. **Hand card list growth**: List grows from N to N+1 on second flip (should stay N)
2. **Multiple top cards**: Multiple "top cards" accumulate in the list
3. **Pointer invalidation**: Causes crash or data corruption
4. **std::length_error**: Exception in CardModel copy constructor
5. **Index confusion**: `_topCardIndex` points to wrong position after multiple flips

## Root Cause

`StackController::replaceThroughFlip()` uses `addStackCard()` instead of `replaceStackCard()`:
- Each flip adds a new card to the end of the list
- Old "top card" remains in the list
- `_topCardIndex` is updated to point to the new card
- Vector reallocation invalidates pointers stored in FlipOperation

## Expected Fix

1. **Create card copies BEFORE model modifications**:
   ```cpp
   CardModel previousTopCardCopy = *currentTopCard;
   CardModel deckTopCardCopy = *deckTopCard;
   ```

2. **Use replaceStackCard() instead of addStackCard()**:
   ```cpp
   model->replaceStackCard(previousTopCardIndex, deckTopCardCopy);
   ```

3. **Keep topCardIndex unchanged** (no need to update it)

4. **Use card copies in FlipOperation** to avoid pointer invalidation

## How to Run

### Using Python Script (Recommended)

```bash
cd Classes/tests
python run_stack_flip_crash_bug_test.py
```

### Manual Build

```bash
cd Classes/tests
mkdir build_stack_flip_crash_test
cd build_stack_flip_crash_test
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build . --config Debug
./StackFlipCrashBugTest  # or StackFlipCrashBugTest.exe on Windows
```

## Expected Output

The test should output detailed information about:
- Initial state verification
- Bug manifestation on second flip
- Expected behavior documentation
- Compound bug effect over multiple flips
- Property-based test results

**Key indicators of bug**:
- `[FAIL] **BUG DETECTED**: Stack count INCREASED`
- `[FAIL] **CRASH DETECTED**: std::length_error exception caught`
- `**COUNTEREXAMPLE**: Multiple top cards accumulate`

## Test Status

- **Status**: Ready to run on unfixed code
- **Expected Result**: FAIL (confirms bug exists)
- **Next Step**: After documenting counterexamples, implement fix in task 3
