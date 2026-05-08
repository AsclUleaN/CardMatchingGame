# Card Order Randomness Bug Test

## Overview

This test verifies that card order is consistent across multiple level loads and matches the config file order.

**CRITICAL**: This test is expected to **FAIL** on unfixed code. Failure confirms the bug exists.

## Test Cases

### Test 1: Card Order Consistency
- **Goal**: Verify that multiple loads of the same level produce identical card order
- **Method**: Load level 3 five times and compare card orders
- **Expected Result (on unfixed code)**: FAIL - card orders differ between loads
- **Expected Result (on fixed code)**: PASS - all card orders are identical

### Test 2: Card Order Matches Config File
- **Goal**: Verify that displayed card order matches the config file order
- **Method**: Load level 3 and compare actual order with expected order from level_3.json
- **Expected Result (on unfixed code)**: FAIL - card order does not match config
- **Expected Result (on fixed code)**: PASS - card order matches config exactly

## How to Build and Run

### Option 1: Using CMake (Recommended)

1. Create a CMakeLists file for this test:

```cmake
# CMakeLists_card_order_test.txt
cmake_minimum_required(VERSION 3.10)
project(CardOrderRandomnessBugTest)

set(CMAKE_CXX_STANDARD 11)

# Cocos2d-x setup
set(COCOS2D_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../cocos2d)
include_directories(
    ${COCOS2D_ROOT}
    ${COCOS2D_ROOT}/cocos
    ${COCOS2D_ROOT}/external
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

# Source files
set(TEST_SOURCES
    CardOrderRandomnessBugTest.cpp
    ../configs/loaders/LevelConfigLoader.cpp
    ../configs/models/LevelConfig.cpp
    ../configs/models/CardResConfig.cpp
    ../services/GameModelFromLevelGenerator.cpp
    ../models/GameModel.cpp
    ../models/CardModel.cpp
)

# Create executable
add_executable(CardOrderRandomnessBugTest ${TEST_SOURCES})

# Link Cocos2d-x libraries
target_link_libraries(CardOrderRandomnessBugTest
    ${COCOS2D_ROOT}/build/lib/Debug/libcocos2d.a
)
```

2. Build:
```bash
cd Classes/tests
mkdir -p build_card_order_test
cd build_card_order_test
cmake -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 17 2022" -A Win32 ../ -f ../CMakeLists_card_order_test.txt
cmake --build . --config Debug
```

3. Run:
```bash
Debug/CardOrderRandomnessBugTest.exe
```

### Option 2: Manual Compilation

```bash
cd Classes/tests
g++ -std=c++11 -I../../cocos2d -I../../cocos2d/cocos -I.. \
    CardOrderRandomnessBugTest.cpp \
    ../configs/loaders/LevelConfigLoader.cpp \
    ../configs/models/LevelConfig.cpp \
    ../configs/models/CardResConfig.cpp \
    ../services/GameModelFromLevelGenerator.cpp \
    ../models/GameModel.cpp \
    ../models/CardModel.cpp \
    -o CardOrderRandomnessBugTest \
    -L../../cocos2d/build/lib/Debug -lcocos2d
    
./CardOrderRandomnessBugTest
```

## Expected Output (on unfixed code)

```
========================================
Card Order Randomness Bug Test
========================================

This test verifies that card order is consistent
across multiple level loads and matches the config file.

CRITICAL: This test is expected to FAIL on unfixed code.
Failure confirms the bug exists.
========================================

========================================
TEST: Card Order Consistency
========================================

--- Loading Level 3 (Attempt 1) ---
[Card order for attempt 1]

--- Loading Level 3 (Attempt 2) ---
[Card order for attempt 2]

...

=== Comparing Card Orders ===
Attempt 1 vs Attempt 2: MISMATCH
  Differences found:
    [List of differences]

=== TEST RESULT ===
FAIL: Card orders are inconsistent across multiple loads
BUG CONFIRMED: Card order randomness bug exists
========================================

========================================
TEST: Card Order Matches Config File
========================================

--- Expected Order (from config file) ---
[Expected card order]

--- Actual Order (from GameModel) ---
[Actual card order]

=== TEST RESULT ===
FAIL: Card order does not match config file order
BUG CONFIRMED: Card order is not preserved from config file

Differences:
  [List of differences]
========================================
```

## Interpreting Results

### On Unfixed Code
- **Both tests should FAIL**
- This confirms the bug exists
- Differences in card order will be printed
- Document the counterexamples found

### On Fixed Code
- **Both tests should PASS**
- This confirms the bug is fixed
- All card orders should be identical
- Card order should match config file exactly

## Notes

- This test does NOT modify any code
- It only observes and reports card order behavior
- The test is designed to surface counterexamples that demonstrate the bug
- After implementing the fix, re-run this test to verify the fix works
