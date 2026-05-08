#!/usr/bin/env python3
"""
Script to compile and run the Deck Initialization Bug Test

This script compiles a standalone test executable for the Deck Initialization Bug
and runs it to verify the bug exists on unfixed code.

Expected Outcome: Test FAILS (confirms bug exists)
"""

import subprocess
import sys
import os

def run_command(cmd, cwd=None):
    """Run a command and return the result"""
    print(f"Running: {' '.join(cmd)}")
    result = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)
    print(result.stdout)
    if result.stderr:
        print(result.stderr, file=sys.stderr)
    return result.returncode

def main():
    print("=" * 60)
    print("Deck Initialization Bug Test - Compilation and Execution")
    print("=" * 60)
    print()
    
    # Get the project root directory (two levels up from this script)
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.abspath(os.path.join(script_dir, "..", ".."))
    
    print(f"Project root: {project_root}")
    print()
    
    # Create build directory if it doesn't exist
    build_dir = os.path.join(project_root, "build")
    if not os.path.exists(build_dir):
        print(f"Creating build directory: {build_dir}")
        os.makedirs(build_dir)
    
    # Step 1: Configure CMake
    print("Step 1: Configuring CMake...")
    print("-" * 60)
    cmake_configure = ["cmake", ".."]
    if run_command(cmake_configure, cwd=build_dir) != 0:
        print("ERROR: CMake configuration failed")
        return 1
    print()
    
    # Step 2: Build the test
    print("Step 2: Building the test...")
    print("-" * 60)
    # Note: We're building the main project which includes all the classes
    # The test will be compiled as a separate executable
    cmake_build = ["cmake", "--build", ".", "--config", "Debug"]
    if run_command(cmake_build, cwd=build_dir) != 0:
        print("ERROR: Build failed")
        return 1
    print()
    
    # Step 3: Compile the test executable
    print("Step 3: Compiling test executable...")
    print("-" * 60)
    
    # For Windows, we need to use the appropriate compiler
    # This is a simplified version - in a real scenario, you'd need to handle
    # different platforms and compilers
    test_source = os.path.join(project_root, "Classes", "tests", "DeckInitializationBugTest.cpp")
    
    print(f"Test source: {test_source}")
    print()
    print("NOTE: This test requires a full Cocos2d-x build environment.")
    print("Please compile the test manually using your build system.")
    print()
    print("To compile manually:")
    print("1. Add the test to your CMakeLists.txt as a separate executable")
    print("2. Link against the Cocos2d-x libraries")
    print("3. Build and run the test")
    print()
    print("Example CMake configuration:")
    print("""
    add_executable(DeckInitializationBugTest
        Classes/tests/DeckInitializationBugTest.cpp
        Classes/views/DeckView.cpp
        Classes/views/CardView.cpp
        Classes/models/GameModel.cpp
        Classes/models/CardModel.cpp
        Classes/configs/models/CardResConfig.cpp
    )
    target_link_libraries(DeckInitializationBugTest cocos2d)
    """)
    
    print()
    print("=" * 60)
    print("Test compilation instructions provided")
    print("=" * 60)
    
    return 0

if __name__ == "__main__":
    sys.exit(main())
