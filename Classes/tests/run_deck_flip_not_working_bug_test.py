#!/usr/bin/env python3
"""
Run Deck Flip Not Working Bug Test

This script builds and runs the DeckFlipNotWorkingBugTest to verify the bug exists
on unfixed code.

Expected outcome: Test FAILS (confirms bug exists)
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
    print("Deck Flip Not Working Bug Test")
    print("=" * 60)
    print()
    print("This test runs on UNFIXED code to confirm the bug exists.")
    print("EXPECTED OUTCOME: Test FAILS (confirms bug)")
    print()
    
    # Get the project root directory (2 levels up from Classes/tests)
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.dirname(os.path.dirname(script_dir))
    
    # Create build directory
    build_dir = os.path.join(project_root, "build", "deck_flip_not_working_bug_test")
    os.makedirs(build_dir, exist_ok=True)
    
    print(f"Project root: {project_root}")
    print(f"Build directory: {build_dir}")
    print()
    
    # Step 1: Configure with CMake
    print("Step 1: Configuring with CMake...")
    
    # Copy CMakeLists file to the script directory temporarily
    cmake_source = os.path.join(script_dir, "CMakeLists_deck_flip_test.txt")
    cmake_dest = os.path.join(script_dir, "CMakeLists.txt")
    
    # Check if we need to use the specific CMakeLists file
    if os.path.exists(cmake_source):
        import shutil
        shutil.copy(cmake_source, cmake_dest)
        print(f"Using CMakeLists from: {cmake_source}")
    
    cmake_cmd = [
        "cmake",
        "-S", script_dir,
        "-B", build_dir,
        "-DCMAKE_BUILD_TYPE=Debug"
    ]
    
    if run_command(cmake_cmd) != 0:
        print("ERROR: CMake configuration failed")
        return 1
    
    print()
    
    # Step 2: Build
    print("Step 2: Building test...")
    build_cmd = ["cmake", "--build", build_dir, "--config", "Debug"]
    
    if run_command(build_cmd) != 0:
        print("ERROR: Build failed")
        return 1
    
    print()
    
    # Step 3: Run the test
    print("Step 3: Running test...")
    print("=" * 60)
    
    # Find the test executable
    test_exe = os.path.join(build_dir, "bin", "DeckFlipNotWorkingBugTest")
    if os.name == 'nt':  # Windows
        test_exe += ".exe"
    
    if not os.path.exists(test_exe):
        # Try alternative location
        test_exe = os.path.join(build_dir, "Debug", "DeckFlipNotWorkingBugTest.exe")
    
    if not os.path.exists(test_exe):
        print(f"ERROR: Test executable not found at {test_exe}")
        return 1
    
    result = run_command([test_exe])
    
    print("=" * 60)
    print()
    
    if result == 0:
        print("Test execution completed successfully")
        print()
        print("IMPORTANT: Review the test output above.")
        print("If the test shows BUG DETECTED messages, the bug exists.")
        print("This is EXPECTED on unfixed code.")
    else:
        print("Test execution failed")
        return 1
    
    return 0

if __name__ == "__main__":
    sys.exit(main())
