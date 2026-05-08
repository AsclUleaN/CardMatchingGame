# Level 3 Flip Animation Wrong Position Bug Test

## Overview

This test explores the bug condition where clicking any playfield stack in level 3 causes the flip animation to always occur at the rightmost stack (x=780) instead of the clicked stack.

## Bug Description

**Symptom**: In level 3, when clicking the top card of the left stack (x=300) or middle stack (x=540), the flip animation occurs at the rightmost stack (x=780).

**Root Cause**: `GameModel::getTopPlayfieldCardIndex()` always returns `_playfieldCards.size() - 1` (the last card index), regardless of which stack was clicked.

## Test Cases

### Test Case 1: Left Stack Flip Animation
- **Input**: Click top card of left stack (x=300, hearts-5)
- **Expected**: Flip animation at (x=300, y=1250) for hearts-4
- **Actual (Unfixed)**: Flip animation at (x=780, y=1250) for clubs-Q
- **Result**: ❌ FAIL (confirms bug exists)

### Test Case 2: Middle Stack Flip Animation
- **Input**: Click top card of middle stack (x=540, diamonds-9)
- **Expected**: Flip animation at (x=540, y=1250) for diamonds-8
- **Actual (Unfixed)**: Flip animation at (x=780, y=1250) for clubs-Q
- **Result**: ❌ FAIL (confirms bug exists)

### Test Case 3: Right Stack Flip Animation (Baseline)
- **Input**: Click top card of right stack (x=780, clubs-K)
- **Expected**: Flip animation at (x=780, y=1250) for clubs-Q
- **Actual (Unfixed)**: Flip animation at (x=780, y=1250) for clubs-Q
- **Result**: ✓ PASS (baseline behavior correct)

### Test Case 4: Last Card in Stack
- **Input**: Click last card in left stack (x=300, hearts-3)
- **Expected**: No flip animation (no card below)
- **Actual (Unfixed)**: No flip animation
- **Result**: ✓ PASS (edge case handled correctly)

## Expected Outcome

**On Unfixed Code**:
- Test Cases 1 & 2: ❌ FAIL (confirms bug exists)
- Test Cases 3 & 4: ✓ PASS (baseline behavior)

**On Fixed Code**:
- All Test Cases: ✓ PASS (bug is fixed)

## How to Build and Run

### Option 1: Using CMake (Recommended)

```bash
# Navigate to test directory
cd Classes/tests

# Create build directory
mkdir -p build_level3_flip_bug_test
cd build_level3_flip_bug_test

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 16 2019"

# Build
cmake --build . --config Debug

# Run test
./Debug/Level3FlipAnimationWrongPositionBugTest.exe
```

### Option 2: Using provided CMakeLists

```bash
cd Classes/tests
mkdir -p build_level3_flip_bug_test
cd build_level3_flip_bug_test
cmake -DCMAKE_TOOLCHAIN_FILE=../CMakeLists_level3_flip_bug_test.txt ..
cmake --build .
./Level3FlipAnimationWrongPositionBugTest
```

## Interpreting Results

### On Unfixed Code (Current State)

You should see output like:

```
=== Test Case 1: Left Stack Flip Animation ===
Clicking top card of left stack (x=300, hearts-5)
Expected: Flip animation at (x=300, y=1250) for hearts-4

**BUG DETECTION**:
In the unfixed code, playTopCardFlipAnimation() uses getTopPlayfieldCardIndex()
which returns index 8 (clubs-K at x=780), not index 1 (hearts-4 at x=300)
This causes the flip animation to occur at the wrong stack position.

❌ EXPECTED FAILURE: Flip animation occurs at wrong position (x=780 instead of x=300)
```

This confirms the bug exists.

### After Fix is Applied

After implementing the fix in Phase 3, re-run this test. You should see:

```
=== Test Case 1: Left Stack Flip Animation ===
✓ Flip animation occurs at correct position (x=300, y=1250)

=== Test Case 2: Middle Stack Flip Animation ===
✓ Flip animation occurs at correct position (x=540, y=1250)

All tests PASS - Bug is fixed!
```

## Next Steps

1. **Phase 1 (Current)**: Run this test on unfixed code to confirm bug exists
2. **Phase 2**: Write preservation tests to capture baseline behavior
3. **Phase 3**: Implement the fix
4. **Phase 4**: Re-run this test to verify bug is fixed

## Related Files

- **Bug Spec**: `.kiro/specs/level3-flip-animation-wrong-position/bugfix.md`
- **Design Doc**: `.kiro/specs/level3-flip-animation-wrong-position/design.md`
- **Tasks**: `.kiro/specs/level3-flip-animation-wrong-position/tasks.md`
- **Test Source**: `Classes/tests/Level3FlipAnimationWrongPositionBugTest.cpp`
- **CMake Config**: `Classes/tests/CMakeLists_level3_flip_bug_test.txt`

## Bug Condition Formula

```
isBugCondition(input) = 
  (input.clickedStackPosition.x != 780) AND 
  hasCardBelowInSameStack(input.clickedCardIndex, input.playfieldCards)
```

Where:
- `clickedStackPosition.x != 780`: Not clicking the rightmost stack
- `hasCardBelowInSameStack`: There exists a card below the clicked card in the same stack

## Counterexamples Found

1. **Left Stack**: Clicking (x=300) → Flip at (x=780) ❌
2. **Middle Stack**: Clicking (x=540) → Flip at (x=780) ❌

These counterexamples prove the bug exists and guide the fix implementation.
