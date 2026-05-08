# CMakeLists for DeckFlipNotWorkingBugTest
cmake_minimum_required(VERSION 3.1)

project(DeckFlipNotWorkingBugTest)

set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../../cocos2d)
set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)

include(CocosBuildSet)
if(NOT USE_COCOS_PREBUILT)
    add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${CMAKE_BINARY_DIR}/cocos/core)
endif()

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${COCOS2DX_ROOT_PATH}/cocos/audio/include/
)

# Add test executable
add_executable(DeckFlipNotWorkingBugTest
    DeckFlipNotWorkingBugTest.cpp
    ../controllers/StackController.cpp
    ../views/StackView.cpp
    ../views/DeckView.cpp
    ../views/CardView.cpp
    ../models/GameModel.cpp
    ../models/CardModel.cpp
    ../models/UndoModel.cpp
    ../managers/UndoManager.cpp
    ../configs/models/CardResConfig.cpp
    ../utils/AnimationUtils.cpp
)

# Link against cocos2d
target_link_libraries(DeckFlipNotWorkingBugTest cocos2d)

# Set output directory
set_target_properties(DeckFlipNotWorkingBugTest PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
