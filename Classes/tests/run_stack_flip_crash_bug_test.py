#!/usr/bin/env python
"""
Script to build and run the Stack Flip Crash Bug Test

This script:
1. Creates a build directory for the test
2. Runs CMake to configure the build
3. Builds the test executable
4. Runs the test and displays results
"""

import os
import sys
import subprocess
import shutil

def main():
    # Get the script directory and project root
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.abspath(os.path.join(script_dir, '..', '..'))
    
    print("=" * 60)
    print("Stack Flip Crash Bug Test - Build and Run")
    print("=" * 60)
    print("Project root: " + project_root)
    print("Script directory: " + script_dir)
    
    # Create build directory
    build_dir = os.path.join(script_dir, 'build_stack_flip_crash_test')
    if os.path.exists(build_dir):
        print("\nRemoving existing build directory: " + build_dir)
        shutil.rmtree(build_dir)
    
    print("Creating build directory: " + build_dir)
    os.makedirs(build_dir)
    
    # Copy CMakeLists.txt for this test
    cmake_file = os.path.join(script_dir, 'CMakeLists_stack_flip_crash_test.txt')
    if not os.path.exists(cmake_file):
        print("\nERROR: CMakeLists file not found: " + cmake_file)
        print("Creating CMakeLists file...")
        
        # Create the CMakeLists.txt file
        cmake_content = """cmake_minimum_required(VERSION 3.10)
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
"""
        with open(cmake_file, 'w') as f:
            f.write(cmake_content)
        print("Created: " + cmake_file)
    
    # Copy CMakeLists.txt to build directory
    build_cmake = os.path.join(build_dir, 'CMakeLists.txt')
    shutil.copy(cmake_file, build_cmake)
    print("Copied CMakeLists.txt to build directory")
    
    # Run CMake
    print("\n" + "=" * 60)
    print("Running CMake...")
    print("=" * 60)
    
    cmake_cmd = ['cmake', '..']
    try:
        result = subprocess.Popen(
            cmake_cmd,
            cwd=build_dir,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE
        )
        stdout, stderr = result.communicate()
        print(stdout)
        if stderr:
            print("CMake warnings/errors:")
            print(stderr)
        if result.returncode != 0:
            print("ERROR: CMake configuration failed")
            return 1
    except OSError:
        print("ERROR: CMake not found. Please install CMake.")
        return 1
    
    # Build the test
    print("\n" + "=" * 60)
    print("Building test...")
    print("=" * 60)
    
    build_cmd = ['cmake', '--build', '.', '--config', 'Debug']
    try:
        result = subprocess.Popen(
            build_cmd,
            cwd=build_dir,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE
        )
        stdout, stderr = result.communicate()
        print(stdout)
        if stderr:
            print("Build warnings/errors:")
            print(stderr)
        if result.returncode != 0:
            print("ERROR: Build failed")
            return 1
    except OSError as e:
        print("ERROR: Build command failed: " + str(e))
        return 1
    
    # Find the test executable
    print("\n" + "=" * 60)
    print("Running test...")
    print("=" * 60)
    
    # Try different possible executable names/locations
    possible_exes = [
        os.path.join(build_dir, 'StackFlipCrashBugTest.exe'),
        os.path.join(build_dir, 'StackFlipCrashBugTest'),
        os.path.join(build_dir, 'Debug', 'StackFlipCrashBugTest.exe'),
        os.path.join(build_dir, 'Debug', 'StackFlipCrashBugTest'),
    ]
    
    test_exe = None
    for exe in possible_exes:
        if os.path.exists(exe):
            test_exe = exe
            break
    
    if not test_exe:
        print("ERROR: Test executable not found")
        print("Searched locations:")
        for exe in possible_exes:
            print("  - " + exe)
        return 1
    
    print("Found test executable: " + test_exe)
    print()
    
    # Run the test
    try:
        result = subprocess.Popen(
            [test_exe],
            cwd=build_dir,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE
        )
        stdout, stderr = result.communicate()
        print(stdout)
        if stderr:
            print("Test stderr:")
            print(stderr)
        
        print("\n" + "=" * 60)
        print("Test execution completed")
        print("=" * 60)
        
        return result.returncode
        
    except Exception as e:
        print("ERROR: Failed to run test: " + str(e))
        return 1

if __name__ == '__main__':
    sys.exit(main())
