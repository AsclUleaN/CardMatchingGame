#!/usr/bin/env python
"""
Runner script for Deck Flip Not Working Preservation Test

This script compiles and runs the preservation property tests for the
deck flip not working bug. These tests verify that non-buggy operations
continue to work correctly on the unfixed code.

Expected outcome: Tests PASS (confirms baseline behavior to preserve)
"""

import subprocess
import sys
import os

def run_command(cmd, cwd=None):
    """Run a shell command and return the result"""
    print("Running: " + ' '.join(cmd))
    result = subprocess.Popen(cmd, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    stdout, stderr = result.communicate()
    print(stdout)
    if stderr:
        print(stderr, file=sys.stderr)
    return result.returncode

def main():
    print("=" * 60)
    print("Deck Flip Not Working Bug - Preservation Test Runner")
    print("=" * 60)
    print("")
    print("This test runs on UNFIXED code to observe baseline behavior.")
    print("EXPECTED OUTCOME: Tests PASS (confirms behavior to preserve)")
    print("")
    
    # Get the project root directory (3 levels up from this script)
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.abspath(os.path.join(script_dir, "..", ".."))
    build_dir = os.path.join(project_root, "build")
    
    print("Project root: " + project_root)
    print("Build directory: " + build_dir)
    print("")
    
    # Create build directory if it doesn't exist
    if not os.path.exists(build_dir):
        print("Creating build directory...")
        os.makedirs(build_dir)
    
    # Step 1: Configure CMake
    print("Step 1: Configuring CMake...")
    cmake_cmd = [
        "cmake",
        "-DCMAKE_BUILD_TYPE=Debug",
        "-DBUILD_DECK_FLIP_PRESERVATION_TEST=ON",
        ".."
    ]
    
    ret = run_command(cmake_cmd, cwd=build_dir)
    if ret != 0:
        print("ERROR: CMake configuration failed")
        return 1
    
    print("")
    
    # Step 2: Build the test
    print("Step 2: Building preservation test...")
    build_cmd = ["cmake", "--build", ".", "--target", "DeckFlipNotWorkingPreservationTest"]
    
    ret = run_command(build_cmd, cwd=build_dir)
    if ret != 0:
        print("ERROR: Build failed")
        return 1
    
    print("")
    
    # Step 3: Run the test
    print("Step 3: Running preservation test...")
    print("=" * 60)
    
    # Find the test executable
    test_exe = None
    possible_paths = [
        os.path.join(build_dir, "bin", "DeckFlipNotWorkingPreservationTest"),
        os.path.join(build_dir, "bin", "DeckFlipNotWorkingPreservationTest.exe"),
        os.path.join(build_dir, "DeckFlipNotWorkingPreservationTest"),
        os.path.join(build_dir, "DeckFlipNotWorkingPreservationTest.exe"),
    ]
    
    for path in possible_paths:
        if os.path.exists(path):
            test_exe = path
            break
    
    if test_exe is None:
        print("ERROR: Could not find test executable")
        print("Searched in:")
        for path in possible_paths:
            print("  - " + path)
        return 1
    
    print("Running test executable: " + test_exe)
    print("")
    
    ret = run_command([test_exe])
    
    print("")
    print("=" * 60)
    
    if ret == 0:
        print("SUCCESS: Preservation test completed")
        print("")
        print("All preservation behaviors verified on unfixed code.")
        print("After implementing the fix, re-run this test to ensure no regressions.")
    else:
        print("FAILURE: Preservation test failed")
        print("")
        print("Some preservation behaviors are not working as expected.")
        print("Review the test output above for details.")
    
    return ret

if __name__ == "__main__":
    sys.exit(main())
