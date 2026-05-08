cmake_minimum_required(VERSION 3.10)
project(StackFlipCrashBugTest)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Cocos2d-x directory
set(COCOS2D_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../../cocos2d)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${COCOS2D_ROOT}
    ${COCOS2D_ROOT}/cocos
    ${COCOS2D_ROOT}/cocos/platform
    ${COCOS2D_ROOT}/external
)

# Source files
set(TEST_SOURCES
    StackFlipCrashBugTest.cpp
    ../controllers/StackController.cpp
    ../models/GameModel.cpp
    ../models/CardModel.cpp
    ../models/UndoModel.cpp
    ../managers/UndoManager.cpp
    ../configs/models/CardResConfig.cpp
    ../configs/models/LevelConfig.cpp
    ../configs/loaders/LevelConfigLoader.cpp
)

# Create executable
add_executable(StackFlipCrashBugTest ${TEST_SOURCES})

# Link libraries (minimal for testing)
target_link_libraries(StackFlipCrashBugTest)

# Set output directory
set_target_properties(StackFlipCrashBugTest PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)
