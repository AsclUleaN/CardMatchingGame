#!/usr/bin/env python3
"""
Run Deck Initialization Bug Preservation Test

This script compiles and runs the preservation property tests for the
Deck Initialization Bug fix. These tests verify that existing functionality
(StackView, PlayFieldView, card interactions, animations, GameView layout)
remains unchanged after the fix.

Expected outcome on UNFIXED code: Tests PASS (confirms baseline behavior)
Expected outcome after FIX: Tests PASS (confirms preservation)
"""

import subprocess
import sys
import os

def run_command(cmd, description):
    """Run a shell command and print the output."""
    print(f"\n{'='*60}")
    print(f"{description}")
    print(f"{'='*60}")
    print(f"Command: {' '.join(cmd)}\n")
    
    try:
        result = subprocess.run(
            cmd,
            capture_output=True,
            text=True,
            check=False
        )
        
        # Print stdout
        if result.stdout:
            print(result.stdout)
        
        # Print stderr
        if result.stderr:
            print("STDERR:", file=sys.stderr)
            print(result.stderr, file=sys.stderr)
        
        return result.returncode == 0
    except Exception as e:
        print(f"Error running command: {e}", file=sys.stderr)
        return False

def main():
    """Main test execution function."""
    print("="*60)
    print("Deck Initialization Bug - Preservation Test Runner")
    print("="*60)
    print("\nThis test verifies that existing functionality is preserved")
    print("after the CardView base class change from Sprite to Node.")
    print("\nProperty 2: Preservation - Existing Card Display and Interaction")
    print("Requirements: 3.1, 3.2, 3.3, 3.4, 3.5")
    
    # Change to project root directory
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.abspath(os.path.join(script_dir, "..", ".."))
    os.chdir(project_root)
    
    print(f"\nProject root: {project_root}")
    
    # Step 1: Compile the test
    compile_cmd = [
        "g++",
        "-std=c++11",
        "-I", "Classes",
        "-I", "cocos2d/cocos",
        "-I", "cocos2d/cocos/platform",
        "-I", "cocos2d/external",
        "Classes/tests/DeckInitializationBugPreservationTest.cpp",
        "Classes/views/StackView.cpp",
        "Classes/views/PlayFieldView.cpp",
        "Classes/views/GameView.cpp",
        "Classes/views/CardView.cpp",
        "Classes/models/GameModel.cpp",
        "Classes/models/CardModel.cpp",
        "Classes/configs/models/CardResConfig.cpp",
        "-o", "deck_initialization_preservation_test",
        "-DCOCOS2D_DEBUG=1"
    ]
    
    if not run_command(compile_cmd, "Step 1: Compiling Preservation Test"):
        print("\n❌ Compilation failed!", file=sys.stderr)
        print("This is expected if Cocos2d-x is not properly set up.", file=sys.stderr)
        print("The test code has been created and can be run in the actual game environment.", file=sys.stderr)
        return 1
    
    # Step 2: Run the test
    run_cmd = ["./deck_initialization_preservation_test"]
    
    if not run_command(run_cmd, "Step 2: Running Preservation Test"):
        print("\n❌ Test execution failed!", file=sys.stderr)
        return 1
    
    print("\n" + "="*60)
    print("Test Execution Summary")
    print("="*60)
    print("\n✅ Preservation tests completed successfully!")
    print("\nExpected outcome on UNFIXED code: Tests PASS")
    print("This confirms the baseline behavior to preserve.")
    print("\nExpected outcome after FIX: Tests PASS")
    print("This confirms no regressions were introduced.")
    
    return 0

if __name__ == "__main__":
    sys.exit(main())
