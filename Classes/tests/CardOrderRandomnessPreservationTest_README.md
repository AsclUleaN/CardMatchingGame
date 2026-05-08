# Card Order Randomness Preservation Test

## Overview

This test verifies that other functionality remains unchanged after the bug fix.

**IMPORTANT**: This test should **PASS** on both unfixed and fixed code. It captures baseline behavior that must be preserved.

## Test Cases

### Test 1: Level Config Loading
- **Goal**: Verify that level config files load and parse correctly
- **Method**: Load all levels (1, 2, 3) and verify config data
- **Expected Result**: PASS - all levels load successfully with correct data

### Test 2: GameModel Data Structures
- **Goal**: Verify that GameModel data structures work correctly
- **Method**: Create GameModel and verify all data accessors work
- **Expected Result**: PASS - all data structures are accessible and consistent

### Test 3: Card Matching Logic
- **Goal**: Verify that card matching logic functions correctly
- **Method**: Test isPlayfieldCardMatchable() and related methods
- **Expected Result**: PASS - matching logic executes without errors

### Test 4: Other Levels Load Correctly
- **Goal**: Verify that levels 1 and 2 are not affected by the fix
- **Method**: Load and verify levels 1 and 2
- **Expected Result**: PASS - other levels load and work correctly

## How to Build and Run

### Using CMake

1. Create CMakeLists file:

```cmake
# CMakeLists_card_order_preservation_test.txt
cmake_minimum_required(VERSION 3.10)
project(CardOrderRandomnessPreservationTest)

set(CMAKE_CXX_STANDARD 11)

# Cocos2d-x setup
set(COCOS2D_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../../cocos2d)
set(CLASSES_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

include_directories(
    ${COCOS2D_ROOT}
    ${COCOS2D_ROOT}/cocos
    ${COCOS2D_ROOT}/cocos/platform
    ${COCOS2D_ROOT}/external
    ${CLASSES_ROOT}
)

# Source files
set(TEST_SOURCES
    CardOrderRandomnessPreservationTest.cpp
    ${CLASSES_ROOT}/configs/loaders/LevelConfigLoader.cpp
    ${CLASSES_ROOT}/configs/models/LevelConfig.cpp
    ${CLASSES_ROOT}/configs/models/CardResConfig.cpp
    ${CLASSES_ROOT}/services/GameModelFromLevelGenerator.cpp
    ${CLASSES_ROOT}/models/GameModel.cpp
    ${CLASSES_ROOT}/models/CardModel.cpp
)

# Create executable
add_executable(CardOrderRandomnessPreservationTest ${TEST_SOURCES})

# Link Cocos2d-x libraries
if(WIN32)
    target_link_libraries(CardOrderRandomnessPreservationTest
        ${COCOS2D_ROOT}/build/lib/Debug/libcocos2d.lib
    )
else()
    target_link_libraries(CardOrderRandomnessPreservationTest
        ${COCOS2D_ROOT}/build/lib/Debug/libcocos2d.a
    )
endif()
```

2. Build:
```bash
cd Classes/tests
mkdir -p build_card_order_preservation_test
cd build_card_order_preservation_test
cmake -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 17 2022" -A Win32 ../ -f ../CMakeLists_card_order_preservation_test.txt
cmake --build . --config Debug
```

3. Run:
```bash
Debug/CardOrderRandomnessPreservationTest.exe
```

## Expected Output

```
========================================
Card Order Randomness Preservation Test
========================================

This test verifies that other functionality
remains unchanged after the bug fix.

IMPORTANT: This test should PASS on both
unfixed and fixed code.
========================================

========================================
TEST: Level Config Loading
========================================

--- Testing Level 1 ---
PASS: Level 1 config loaded successfully
  - Playfield cards: X
  - Stack cards: X
  - Deck cards: X
  - Difficulty: easy

[Similar output for levels 2 and 3]

=== TEST RESULT ===
PASS: All level configs load correctly
========================================

========================================
TEST: GameModel Data Structures
========================================

--- Testing Playfield Cards ---
Playfield card count: 9
Playfield position count: 9
PASS: Card count matches position count
PASS: All playfield cards are accessible

--- Testing Stack Cards ---
Stack card count: 1
PASS: Top card is accessible

--- Testing Deck Cards ---
Deck card count: 2
PASS: Deck top card is accessible

=== TEST RESULT ===
PASS: GameModel data structures work correctly
========================================

========================================
TEST: Card Matching Logic
========================================

--- Testing Card Matchability ---
Top card: Spades 2
Matchable cards: X
PASS: Card matching logic executes without errors

=== TEST RESULT ===
PASS: Card matching logic works correctly
========================================

========================================
TEST: Other Levels Load Correctly
========================================

--- Testing Level 1 ---
PASS: Level 1 loaded successfully
  - Playfield cards: X
  - Stack cards: X
  - Deck cards: X

--- Testing Level 2 ---
PASS: Level 2 loaded successfully
  - Playfield cards: X
  - Stack cards: X
  - Deck cards: X

=== TEST RESULT ===
PASS: All other levels load correctly
========================================

========================================
All Preservation Tests Completed
========================================
```

## Interpreting Results

### On Both Unfixed and Fixed Code
- **All tests should PASS**
- This confirms that the fix does not break existing functionality
- If any test fails, it indicates a regression

## Notes

- This test follows the observation-first methodology
- It captures baseline behavior that must be preserved
- Run this test BEFORE implementing the fix to establish baseline
- Run this test AFTER implementing the fix to verify no regressions
- All tests passing confirms that the fix is safe and does not introduce side effects
