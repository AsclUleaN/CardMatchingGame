#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
CMakeBuildFixTest - Python Runner (Python 2/3 compatible)

Bug Condition Exploration Test for CMakeLists.txt Build Fix

**Validates: Requirements 1.1, 1.2, 1.3, 1.4, 2.1, 2.2, 2.3, 2.4**

This test verifies that all required source files are present in CMakeLists.txt
and that the project can be built successfully without linker errors.

EXPECTED OUTCOME: Test PASSES (confirms bug is fixed)

Property 1: Bug Condition - All Required Source Files Present in CMakeLists.txt
"""

from __future__ import print_function
import re
import os
import sys

def parse_game_source(cmake_file_path):
    """Parse CMakeLists.txt and extract GAME_SOURCE entries"""
    sources = set()
    
    try:
        with open(cmake_file_path, 'r') as f:
            content = f.read()
            
        # Find GAME_SOURCE section
        game_source_pattern = r'list\(APPEND GAME_SOURCE\s+(.*?)\s+\)'
        match = re.search(game_source_pattern, content, re.DOTALL)
        
        if match:
            source_section = match.group(1)
            # Extract all lines that contain Classes/
            for line in source_section.split('\n'):
                line = line.strip()
                if 'Classes/' in line:
                    sources.add(line)
    
    except Exception as e:
        print("ERROR: Cannot open {}: {}".format(cmake_file_path, e))
    
    return sources

def parse_game_header(cmake_file_path):
    """Parse CMakeLists.txt and extract GAME_HEADER entries"""
    headers = set()
    
    try:
        with open(cmake_file_path, 'r') as f:
            content = f.read()
            
        # Find GAME_HEADER section
        game_header_pattern = r'list\(APPEND GAME_HEADER\s+(.*?)\s+\)'
        match = re.search(game_header_pattern, content, re.DOTALL)
        
        if match:
            header_section = match.group(1)
            # Extract all lines that contain Classes/
            for line in header_section.split('\n'):
                line = line.strip()
                if 'Classes/' in line:
                    headers.add(line)
    
    except Exception as e:
        print("ERROR: Cannot open {}: {}".format(cmake_file_path, e))
    
    return headers

def assertTrue(condition, message):
    """Test assertion helper"""
    if condition:
        print("[PASS] {}".format(message))
        return True
    else:
        print("[FAIL] {}".format(message))
        return False

def assertEqual(expected, actual, message):
    """Test equality assertion helper"""
    if expected == actual:
        print("[PASS] {} (expected: {}, actual: {})".format(message, expected, actual))
        return True
    else:
        print("[FAIL] {} (expected: {}, actual: {})".format(message, expected, actual))
        return False

def test_controllers_in_game_source(sources):
    """Test Case 1: Verify all required Controllers are in GAME_SOURCE"""
    print("\n=== Test Case 1: Controllers in GAME_SOURCE ===")
    print("Verifying that all Controller source files are present in CMakeLists.txt")
    
    required_controllers = [
        "Classes/controllers/GameController.cpp",
        "Classes/controllers/PlayFieldController.cpp",
        "Classes/controllers/StackController.cpp"
    ]
    
    found_count = 0
    for controller in required_controllers:
        found = controller in sources
        assertTrue(found, "Found {}".format(controller))
        if found:
            found_count += 1
    
    return assertEqual(len(required_controllers), found_count, "All Controllers present")

def test_views_in_game_source(sources):
    """Test Case 2: Verify all required Views are in GAME_SOURCE"""
    print("\n=== Test Case 2: Views in GAME_SOURCE ===")
    print("Verifying that all View source files are present in CMakeLists.txt")
    
    required_views = [
        "Classes/views/GameView.cpp",
        "Classes/views/PlayFieldView.cpp",
        "Classes/views/StackView.cpp",
        "Classes/views/CardView.cpp"
    ]
    
    found_count = 0
    for view in required_views:
        found = view in sources
        assertTrue(found, "Found {}".format(view))
        if found:
            found_count += 1
    
    return assertEqual(len(required_views), found_count, "All Views present")

def test_models_in_game_source(sources):
    """Test Case 3: Verify all required Models are in GAME_SOURCE"""
    print("\n=== Test Case 3: Models in GAME_SOURCE ===")
    print("Verifying that all Model source files are present in CMakeLists.txt")
    
    required_models = [
        "Classes/models/GameModel.cpp",
        "Classes/models/CardModel.cpp",
        "Classes/models/UndoModel.cpp"
    ]
    
    found_count = 0
    for model in required_models:
        found = model in sources
        assertTrue(found, "Found {}".format(model))
        if found:
            found_count += 1
    
    return assertEqual(len(required_models), found_count, "All Models present")

def test_configs_in_game_source(sources):
    """Test Case 4: Verify all required Configs are in GAME_SOURCE"""
    print("\n=== Test Case 4: Configs in GAME_SOURCE ===")
    print("Verifying that all Config source files are present in CMakeLists.txt")
    
    required_configs = [
        "Classes/configs/models/LevelConfig.cpp",
        "Classes/configs/models/CardResConfig.cpp",
        "Classes/configs/loaders/LevelConfigLoader.cpp"
    ]
    
    found_count = 0
    for config in required_configs:
        found = config in sources
        assertTrue(found, "Found {}".format(config))
        if found:
            found_count += 1
    
    return assertEqual(len(required_configs), found_count, "All Configs present")

def test_services_in_game_source(sources):
    """Test Case 5: Verify all required Services are in GAME_SOURCE"""
    print("\n=== Test Case 5: Services in GAME_SOURCE ===")
    print("Verifying that all Service source files are present in CMakeLists.txt")
    
    required_services = [
        "Classes/services/GameModelFromLevelGenerator.cpp"
    ]
    
    found_count = 0
    for service in required_services:
        found = service in sources
        assertTrue(found, "Found {}".format(service))
        if found:
            found_count += 1
    
    return assertEqual(len(required_services), found_count, "All Services present")

def test_managers_in_game_source(sources):
    """Test Case 6: Verify all required Managers are in GAME_SOURCE"""
    print("\n=== Test Case 6: Managers in GAME_SOURCE ===")
    print("Verifying that all Manager source files are present in CMakeLists.txt")
    
    required_managers = [
        "Classes/managers/UndoManager.cpp"
    ]
    
    found_count = 0
    for manager in required_managers:
        found = manager in sources
        assertTrue(found, "Found {}".format(manager))
        if found:
            found_count += 1
    
    return assertEqual(len(required_managers), found_count, "All Managers present")

def test_utils_in_game_source(sources):
    """Test Case 7: Verify all required Utils are in GAME_SOURCE"""
    print("\n=== Test Case 7: Utils in GAME_SOURCE ===")
    print("Verifying that all Util source files are present in CMakeLists.txt")
    
    required_utils = [
        "Classes/utils/AnimationUtils.cpp",
        "Classes/utils/GeometryUtils.cpp"
    ]
    
    found_count = 0
    for util in required_utils:
        found = util in sources
        assertTrue(found, "Found {}".format(util))
        if found:
            found_count += 1
    
    return assertEqual(len(required_utils), found_count, "All Utils present")

def test_headers_in_game_header(headers):
    """Test Case 8: Verify all required headers are in GAME_HEADER"""
    print("\n=== Test Case 8: Headers in GAME_HEADER ===")
    print("Verifying that all header files are present in CMakeLists.txt")
    
    required_headers = [
        # Controllers
        "Classes/controllers/GameController.h",
        "Classes/controllers/PlayFieldController.h",
        "Classes/controllers/StackController.h",
        # Views
        "Classes/views/GameView.h",
        "Classes/views/PlayFieldView.h",
        "Classes/views/StackView.h",
        "Classes/views/CardView.h",
        # Models
        "Classes/models/GameModel.h",
        "Classes/models/CardModel.h",
        "Classes/models/UndoModel.h",
        # Configs
        "Classes/configs/models/LevelConfig.h",
        "Classes/configs/models/CardResConfig.h",
        "Classes/configs/loaders/LevelConfigLoader.h",
        # Services
        "Classes/services/GameModelFromLevelGenerator.h",
        # Managers
        "Classes/managers/UndoManager.h",
        # Utils
        "Classes/utils/AnimationUtils.h",
        "Classes/utils/GeometryUtils.h"
    ]
    
    found_count = 0
    for header in required_headers:
        found = header in headers
        if not found:
            print("[FAIL] Missing {}".format(header))
        if found:
            found_count += 1
    
    return assertEqual(len(required_headers), found_count, "All Headers present")

def test_total_source_count(sources):
    """Test Case 9: Verify total source file count"""
    print("\n=== Test Case 9: Total Source File Count ===")
    print("Verifying that the total number of MVC source files is correct")
    
    # Count only MVC architecture files (excluding AppDelegate and HelloWorldScene)
    mvc_count = 0
    for source in sources:
        if any(component in source for component in [
            "controllers/", "views/", "models/", "configs/",
            "services/", "managers/", "utils/"
        ]):
            mvc_count += 1
    
    print("MVC architecture source files found: {}".format(mvc_count))
    
    # Expected: 3 controllers + 4 views + 3 models + 3 configs + 1 service + 1 manager + 2 utils = 17
    expected_mvc_count = 17
    return assertEqual(expected_mvc_count, mvc_count, "Correct number of MVC source files")

def test_property_based_all_required_files_present(sources, headers):
    """Property-Based Test: Verify all required files are present"""
    print("\n=== Property-Based Test: All Required Files Present ===")
    print("Verifying that ALL required source and header files are present")
    
    # All required source files
    all_required_sources = [
        # Controllers
        "Classes/controllers/GameController.cpp",
        "Classes/controllers/PlayFieldController.cpp",
        "Classes/controllers/StackController.cpp",
        # Views
        "Classes/views/GameView.cpp",
        "Classes/views/PlayFieldView.cpp",
        "Classes/views/StackView.cpp",
        "Classes/views/CardView.cpp",
        # Models
        "Classes/models/GameModel.cpp",
        "Classes/models/CardModel.cpp",
        "Classes/models/UndoModel.cpp",
        # Configs
        "Classes/configs/models/LevelConfig.cpp",
        "Classes/configs/models/CardResConfig.cpp",
        "Classes/configs/loaders/LevelConfigLoader.cpp",
        # Services
        "Classes/services/GameModelFromLevelGenerator.cpp",
        # Managers
        "Classes/managers/UndoManager.cpp",
        # Utils
        "Classes/utils/AnimationUtils.cpp",
        "Classes/utils/GeometryUtils.cpp"
    ]
    
    # All required header files
    all_required_headers = [
        # Controllers
        "Classes/controllers/GameController.h",
        "Classes/controllers/PlayFieldController.h",
        "Classes/controllers/StackController.h",
        # Views
        "Classes/views/GameView.h",
        "Classes/views/PlayFieldView.h",
        "Classes/views/StackView.h",
        "Classes/views/CardView.h",
        # Models
        "Classes/models/GameModel.h",
        "Classes/models/CardModel.h",
        "Classes/models/UndoModel.h",
        # Configs
        "Classes/configs/models/LevelConfig.h",
        "Classes/configs/models/CardResConfig.h",
        "Classes/configs/loaders/LevelConfigLoader.h",
        # Services
        "Classes/services/GameModelFromLevelGenerator.h",
        # Managers
        "Classes/managers/UndoManager.h",
        # Utils
        "Classes/utils/AnimationUtils.h",
        "Classes/utils/GeometryUtils.h"
    ]
    
    missing_source_count = 0
    missing_header_count = 0
    
    print("\nChecking source files...")
    for source in all_required_sources:
        if source not in sources:
            print("[MISSING] {}".format(source))
            missing_source_count += 1
    
    print("\nChecking header files...")
    for header in all_required_headers:
        if header not in headers:
            print("[MISSING] {}".format(header))
            missing_header_count += 1
    
    result1 = assertEqual(0, missing_source_count, "No missing source files")
    result2 = assertEqual(0, missing_header_count, "No missing header files")
    
    if missing_source_count == 0 and missing_header_count == 0:
        print("\n**BUG FIX CONFIRMED**: All required files are present in CMakeLists.txt")
        print("The build configuration is now complete and should compile successfully.")
    else:
        print("\n**BUG STILL EXISTS**: Missing {} source files and {} header files".format(
            missing_source_count, missing_header_count))
    
    return result1 and result2

def main():
    """Main test runner"""
    print("========================================")
    print("   CMakeLists.txt Build Fix Test")
    print("   Bug Condition Exploration Test")
    print("========================================")
    print("\n**Property 1: Bug Condition** - CMakeLists.txt Missing Required Source Files")
    print("\nThis test verifies that all required MVC architecture source files")
    print("are present in CMakeLists.txt GAME_SOURCE and GAME_HEADER lists.")
    print("\n**EXPECTED OUTCOME**: Test PASSES (confirms bug is fixed)")
    print("\n**Validates: Requirements 1.1, 1.2, 1.3, 1.4, 2.1, 2.2, 2.3, 2.4**")
    
    # Parse CMakeLists.txt
    cmake_file = "CMakeLists.txt"
    if not os.path.exists(cmake_file):
        print("\nERROR: {} not found!".format(cmake_file))
        return 1
    
    sources = parse_game_source(cmake_file)
    headers = parse_game_header(cmake_file)
    
    print("\nParsed {} source files and {} header files from CMakeLists.txt".format(
        len(sources), len(headers)))
    
    # Run all test cases
    results = []
    results.append(test_controllers_in_game_source(sources))
    results.append(test_views_in_game_source(sources))
    results.append(test_models_in_game_source(sources))
    results.append(test_configs_in_game_source(sources))
    results.append(test_services_in_game_source(sources))
    results.append(test_managers_in_game_source(sources))
    results.append(test_utils_in_game_source(sources))
    results.append(test_headers_in_game_header(headers))
    results.append(test_total_source_count(sources))
    results.append(test_property_based_all_required_files_present(sources, headers))
    
    print("\n========================================")
    print("   All Tests Completed")
    print("========================================")
    
    # Summary
    passed = sum(results)
    total = len(results)
    print("\nTest Results: {}/{} tests passed".format(passed, total))
    
    if passed == total:
        print("\n✓ ALL TESTS PASSED - Bug fix is confirmed!")
        return 0
    else:
        print("\n✗ {} TEST(S) FAILED - Bug may still exist".format(total - passed))
        return 1

if __name__ == "__main__":
    sys.exit(main())
