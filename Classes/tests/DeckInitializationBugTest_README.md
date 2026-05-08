# Deck Initialization Bug - Exploration Test

## Overview

This test file contains bug condition exploration tests for the Deck Initialization Bug. The bug occurs when CardView instances are created in DeckView but are not visible on screen because CardView inherits from `cocos2d::Sprite` without initializing a texture.

## Test Purpose

**CRITICAL**: This test is designed to run on **UNFIXED code** to surface counterexamples that demonstrate the bug exists.

**EXPECTED OUTCOME**: Test **FAILS** (this is correct - it proves the bug exists)

## Bug Condition

**Property 1: Bug Condition** - CardView Rendering Failure Due to Sprite Without Texture

For any CardView instance created by `DeckView::createDeckCardViews()`, the CardView should be visible on screen with correct contentSize and child sprites rendered. However, on unfixed code:

- CardView inherits from `cocos2d::Sprite`
- CardView does not initialize a texture
- Sprite without texture cannot render properly
- Result: CardView instances exist but are not visible on screen

## Test Cases

### Test Case 1: CardView Base Class Check
Verifies that CardView inherits from Sprite (this is the bug condition).

**Expected Result**: CardView is a Sprite without texture (BUG CONFIRMED)

### Test Case 2: CardView ContentSize Check
Verifies that CardView has correct contentSize (80x120) but may not render.

**Expected Result**: ContentSize is correct but visibility is affected

### Test Case 3: CardView Child Sprites Check
Verifies that CardView has child sprites (_frontSprite, _backSprite) created.

**Expected Result**: Child sprites exist but parent Sprite may not render

### Test Case 4: DeckView CardView Creation
Verifies that DeckView creates CardView instances but they are not visible.

**Expected Result**: CardView instances are created, added to scene, isVisible()=true, but won't render

### Test Case 5: DeckView Visibility Check
Verifies that DeckView is added to scene but CardViews are not visible.

**Expected Result**: DeckView and CardViews are marked visible but don't render

### Property-Based Test: Multiple Deck Sizes
Tests various deck sizes (1, 2, 3, 5, 10 cards) to verify the bug exists across different scenarios.

**Expected Result**: Bug detected across all deck configurations

## Counterexamples Documented

The test documents the following counterexamples:

1. CardView inherits from Sprite but has no texture
2. CardView instances are created and added to scene
3. CardView.isVisible() returns true
4. CardView has correct contentSize (80x120)
5. CardView has child sprites (_frontSprite, _backSprite)
6. **BUT**: CardView does not render on screen due to missing texture

## Root Cause

**ROOT CAUSE**: CardView should inherit from `cocos2d::Node`, not `cocos2d::Sprite`

CardView doesn't need a texture - it's just a container for child sprites (_frontSprite and _backSprite). Using Sprite as the base class without texture initialization causes rendering failure.

## How to Run

### Compile the Test

Add the test file to your CMakeLists.txt or build system:

```cmake
# Add to your test executable
add_executable(DeckInitializationBugTest
    Classes/tests/DeckInitializationBugTest.cpp
    Classes/views/DeckView.cpp
    Classes/views/CardView.cpp
    Classes/models/GameModel.cpp
    Classes/models/CardModel.cpp
    Classes/configs/models/CardResConfig.cpp
    # ... other dependencies
)
```

### Run the Test

```bash
# Build the test
cmake --build build --target DeckInitializationBugTest

# Run the test
./build/DeckInitializationBugTest
```

## Expected Output

The test should output detailed information about each test case, including:

- CardView base class verification
- ContentSize checks
- Child sprite verification
- DeckView creation and visibility checks
- Property-based test results across multiple deck sizes

**Final output should document counterexamples and confirm the bug exists.**

## Validation Requirements

**Validates: Requirements 1.1, 1.2, 1.3, 2.1, 2.2, 2.3, 2.4**

From bugfix.md:
- 1.1: DeckView not visible on game page
- 1.2: GameModel has 3 deck cards but DeckView doesn't display them
- 1.3: CardView instances not created or displayed correctly
- 2.1: DeckView should display stacked cards in bottom-right corner
- 2.2: DeckView should display 3 vertically stacked back-facing cards
- 2.3: DeckView should correctly create all CardView instances
- 2.4: Count label should display deck card count ("3")

## Next Steps

After running this test and confirming the bug exists:

1. **DO NOT attempt to fix the test or code** - the failure is expected
2. Document the counterexamples found
3. Proceed to Task 2: Write preservation property tests
4. Then implement the fix in Task 3: Change CardView base class from Sprite to Node
