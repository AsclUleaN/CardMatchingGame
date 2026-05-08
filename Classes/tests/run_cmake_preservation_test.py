#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
CMakeLists.txt Build Fix - Preservation Property Tests

This script tests that all non-GAME_SOURCE/GAME_HEADER configuration
in CMakeLists.txt remains unchanged after the fix.

**Validates: Requirements 3.1, 3.2, 3.3, 3.4, 3.5, 3.6**

EXPECTED OUTCOME: All tests PASS (confirms no regressions)

Property 2: Preservation - Existing Build Configuration Unchanged
"""

from __future__ import print_function
import sys
import os
import re

# Test result tracking
test_results = []

def assertTrue(condition, message):
    """Assert that a condition is true"""
    if condition:
        print("[PASS] " + message)
        test_results.append(True)
    else:
        print("[FAIL] " + message)
        test_results.append(False)

def assertContains(haystack, needle, message):
    """Assert that haystack contains needle"""
    if needle in haystack:
        print("[PASS] " + message)
        test_results.append(True)
    else:
        print("[FAIL] " + message + " (expected to find: " + needle + ")")
        test_results.append(False)

def readCMakeFile(filePath):
    """Read entire CMakeLists.txt file"""
    try:
        with open(filePath, 'r') as f:
            return f.read()
    except IOError as e:
        print("ERROR: Cannot open " + filePath)
        print(str(e))
        return ""

def parseGameSource(cmakeFilePath):
    """Parse CMakeLists.txt and extract GAME_SOURCE entries"""
    sources = set()
    
    try:
        with open(cmakeFilePath, 'r') as f:
            inGameSource = False
            
            for line in f:
                line = line.strip()
                
                # Check if we're entering GAME_SOURCE section
                if 'list(APPEND GAME_SOURCE' in line:
                    inGameSource = True
                    continue
                
                # Check if we're exiting GAME_SOURCE section
                if inGameSource and line.startswith(')'):
                    inGameSource = False
                    continue
                
                # Extract source file entries
                if inGameSource and line:
                    sources.add(line)
        
        return sources
    except IOError as e:
        print("ERROR: Cannot open " + cmakeFilePath)
        print(str(e))
        return sources

def parseGameHeader(cmakeFilePath):
    """Parse CMakeLists.txt and extract GAME_HEADER entries"""
    headers = set()
    
    try:
        with open(cmakeFilePath, 'r') as f:
            inGameHeader = False
            
            for line in f:
                line = line.strip()
                
                # Check if we're entering GAME_HEADER section
                if 'list(APPEND GAME_HEADER' in line:
                    inGameHeader = True
                    continue
                
                # Check if we're exiting GAME_HEADER section
                if inGameHeader and line.startswith(')'):
                    inGameHeader = False
                    continue
                
                # Extract header file entries
                if inGameHeader and line:
                    headers.add(line)
        
        return headers
    except IOError as e:
        print("ERROR: Cannot open " + cmakeFilePath)
        print(str(e))
        return headers

def test_Cocos2dxEngineDependencies():
    """Test 1: Cocos2d-x engine dependencies remain unchanged"""
    print("\n=== Test 1: Cocos2d-x Engine Dependencies ===")
    print("Verifying that Cocos2d-x engine linking configuration is preserved")
    
    cmakeContent = readCMakeFile("CMakeLists.txt")
    
    # Check for cocos_build_app call with correct dependencies
    assertContains(cmakeContent, "cocos_build_app(${APP_NAME}",
                   "cocos_build_app function call exists")
    
    assertContains(cmakeContent, 'DEPEND_COMMON_LIBS "cocos2d"',
                   "DEPEND_COMMON_LIBS contains cocos2d")
    
    assertContains(cmakeContent, 'DEPEND_ANDROID_LIBS "cocos2d_android"',
                   "DEPEND_ANDROID_LIBS contains cocos2d_android")
    
    print("+ Cocos2d-x engine dependencies are preserved")

def test_PlatformSpecificSourceFiles():
    """Test 2: Platform-specific source files remain unchanged"""
    print("\n=== Test 2: Platform-Specific Source Files ===")
    print("Verifying that platform-specific main files are preserved")
    
    cmakeContent = readCMakeFile("CMakeLists.txt")
    
    # Android platform
    assertContains(cmakeContent, "if(ANDROID)",
                   "Android platform detection exists")
    assertContains(cmakeContent, "proj.android/app/jni/hellocpp/main.cpp",
                   "Android main.cpp is configured")
    
    # Linux platform
    assertContains(cmakeContent, "elseif(LINUX)",
                   "Linux platform detection exists")
    assertContains(cmakeContent, "proj.linux/main.cpp",
                   "Linux main.cpp is configured")
    
    # Windows platform
    assertContains(cmakeContent, "elseif(WINDOWS)",
                   "Windows platform detection exists")
    assertContains(cmakeContent, "proj.win32/main.cpp",
                   "Windows main.cpp is configured")
    assertContains(cmakeContent, "proj.win32/main.h",
                   "Windows main.h is configured")
    assertContains(cmakeContent, "proj.win32/resource.h",
                   "Windows resource.h is configured")
    assertContains(cmakeContent, "proj.win32/game.rc",
                   "Windows game.rc is configured")
    
    # Apple/iOS platform
    assertContains(cmakeContent, "elseif(APPLE)",
                   "Apple platform detection exists")
    assertContains(cmakeContent, "if(IOS)",
                   "iOS platform detection exists")
    assertContains(cmakeContent, "proj.ios_mac/ios/main.m",
                   "iOS main.m is configured")
    assertContains(cmakeContent, "proj.ios_mac/ios/AppController.h",
                   "iOS AppController.h is configured")
    assertContains(cmakeContent, "proj.ios_mac/ios/AppController.mm",
                   "iOS AppController.mm is configured")
    assertContains(cmakeContent, "proj.ios_mac/ios/RootViewController.h",
                   "iOS RootViewController.h is configured")
    assertContains(cmakeContent, "proj.ios_mac/ios/RootViewController.mm",
                   "iOS RootViewController.mm is configured")
    
    # Apple/macOS platform
    assertContains(cmakeContent, "elseif(MACOSX)",
                   "macOS platform detection exists")
    assertContains(cmakeContent, "proj.ios_mac/mac/main.cpp",
                   "macOS main.cpp is configured")
    
    print("+ Platform-specific source files are preserved")

def test_ResourceFolderConfiguration():
    """Test 3: Resource folder configuration remains unchanged"""
    print("\n=== Test 3: Resource Folder Configuration ===")
    print("Verifying that resource folder configuration is preserved")
    
    cmakeContent = readCMakeFile("CMakeLists.txt")
    
    # Check GAME_RES_FOLDER configuration
    assertContains(cmakeContent, "set(GAME_RES_FOLDER",
                   "GAME_RES_FOLDER variable is set")
    
    assertContains(cmakeContent, "${CMAKE_CURRENT_SOURCE_DIR}/Resources",
                   "GAME_RES_FOLDER points to Resources directory")
    
    # Check resource marking for Apple/Windows
    assertContains(cmakeContent, 'cocos_mark_multi_resources(common_res_files RES_TO "Resources" FOLDERS ${GAME_RES_FOLDER})',
                   "Resource marking for Apple/Windows is configured")
    
    # Check resource copying for Linux/Windows
    assertContains(cmakeContent, "cocos_copy_target_res(${APP_NAME} COPY_TO ${APP_RES_DIR} FOLDERS ${GAME_RES_FOLDER})",
                   "Resource copying for Linux/Windows is configured")
    
    print("+ Resource folder configuration is preserved")

def test_IncludeDirectories():
    """Test 4: Include directories remain unchanged"""
    print("\n=== Test 4: Include Directories ===")
    print("Verifying that include directories configuration is preserved")
    
    cmakeContent = readCMakeFile("CMakeLists.txt")
    
    # Check include_directories call
    assertContains(cmakeContent, "include_directories(",
                   "include_directories function call exists")
    
    # Check Classes directory is included
    assertContains(cmakeContent, "Classes",
                   "Classes directory is included")
    
    # Check Cocos2d-x audio include path
    assertContains(cmakeContent, "${COCOS2DX_ROOT_PATH}/cocos/audio/include/",
                   "Cocos2d-x audio include path is configured")
    
    print("+ Include directories are preserved")

def test_HelloWorldSceneFiles():
    """Test 5: HelloWorldScene files remain in build"""
    print("\n=== Test 5: HelloWorldScene Files ===")
    print("Verifying that HelloWorldScene files are still compiled")
    
    sources = parseGameSource("CMakeLists.txt")
    headers = parseGameHeader("CMakeLists.txt")
    
    # Check HelloWorldScene.cpp in GAME_SOURCE
    helloWorldCppFound = any("HelloWorldScene.cpp" in source for source in sources)
    assertTrue(helloWorldCppFound, "HelloWorldScene.cpp is in GAME_SOURCE")
    
    # Check HelloWorldScene.h in GAME_HEADER
    helloWorldHFound = any("HelloWorldScene.h" in header for header in headers)
    assertTrue(helloWorldHFound, "HelloWorldScene.h is in GAME_HEADER")
    
    print("+ HelloWorldScene files are preserved in build")

def test_CMakeProjectSettings():
    """Test 6: CMake project settings remain unchanged"""
    print("\n=== Test 6: CMake Project Settings ===")
    print("Verifying that CMake project settings are preserved")
    
    cmakeContent = readCMakeFile("CMakeLists.txt")
    
    # Check CMake minimum version
    assertContains(cmakeContent, "cmake_minimum_required(VERSION 3.1)",
                   "CMake minimum version 3.1 is set")
    
    # Check project name
    assertContains(cmakeContent, "set(APP_NAME TemplateCpp)",
                   "APP_NAME is set to TemplateCpp")
    assertContains(cmakeContent, "project(${APP_NAME})",
                   "project() call uses APP_NAME")
    
    # Check COCOS2DX_ROOT_PATH
    assertContains(cmakeContent, "set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)",
                   "COCOS2DX_ROOT_PATH is set correctly")
    
    # Check CMAKE_MODULE_PATH
    assertContains(cmakeContent, "set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)",
                   "CMAKE_MODULE_PATH is set correctly")
    
    # Check CocosBuildSet include
    assertContains(cmakeContent, "include(CocosBuildSet)",
                   "CocosBuildSet is included")
    
    # Check cocos2d subdirectory
    assertContains(cmakeContent, "add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)",
                   "Cocos2d-x subdirectory is added")
    
    print("+ CMake project settings are preserved")

def test_AppDelegateFiles():
    """Test 7: AppDelegate files remain in build"""
    print("\n=== Test 7: AppDelegate Files ===")
    print("Verifying that AppDelegate files are preserved")
    
    sources = parseGameSource("CMakeLists.txt")
    headers = parseGameHeader("CMakeLists.txt")
    
    # Check AppDelegate.cpp in GAME_SOURCE
    appDelegateCppFound = any("AppDelegate.cpp" in source for source in sources)
    assertTrue(appDelegateCppFound, "AppDelegate.cpp is in GAME_SOURCE")
    
    # Check AppDelegate.h in GAME_HEADER
    appDelegateHFound = any("AppDelegate.h" in header for header in headers)
    assertTrue(appDelegateHFound, "AppDelegate.h is in GAME_HEADER")
    
    print("+ AppDelegate files are preserved in build")

def test_PlatformSpecificTargetProperties():
    """Test 8: Platform-specific target properties remain unchanged"""
    print("\n=== Test 8: Platform-Specific Target Properties ===")
    print("Verifying that platform-specific target properties are preserved")
    
    cmakeContent = readCMakeFile("CMakeLists.txt")
    
    # Check Apple-specific properties
    assertContains(cmakeContent, 'set_target_properties(${APP_NAME} PROPERTIES RESOURCE "${APP_UI_RES}")',
                   "Apple resource properties are set")
    
    # Check macOS-specific properties
    assertContains(cmakeContent, "MACOSX_BUNDLE_INFO_PLIST",
                   "macOS bundle info plist is configured")
    
    # Check iOS-specific properties
    assertContains(cmakeContent, 'cocos_pak_xcode(${APP_NAME} INFO_PLIST "iOSBundleInfo.plist.in")',
                   "iOS Xcode packaging is configured")
    assertContains(cmakeContent, 'set_xcode_property(${APP_NAME} ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon")',
                   "iOS app icon is configured")
    
    # Check Windows-specific properties
    assertContains(cmakeContent, "cocos_copy_target_dll(${APP_NAME} COPY_TO ${APP_BIN_DIR})",
                   "Windows DLL copying is configured")
    
    print("+ Platform-specific target properties are preserved")

def test_PropertyBased_AllPreservationRequirements():
    """Property-Based Test: Verify all preservation requirements"""
    print("\n=== Property-Based Test: All Preservation Requirements ===")
    print("Verifying that ALL preservation requirements are satisfied")
    
    cmakeContent = readCMakeFile("CMakeLists.txt")
    
    passCount = 0
    totalChecks = 0
    
    # Requirement 3.1: Cocos2d-x engine linking
    totalChecks += 1
    if ('DEPEND_COMMON_LIBS "cocos2d"' in cmakeContent and
        'DEPEND_ANDROID_LIBS "cocos2d_android"' in cmakeContent):
        print("[PASS] Requirement 3.1: Cocos2d-x engine linking preserved")
        passCount += 1
    else:
        print("[FAIL] Requirement 3.1: Cocos2d-x engine linking NOT preserved")
    
    # Requirement 3.2: Platform-specific source files
    totalChecks += 1
    if ("proj.android/app/jni/hellocpp/main.cpp" in cmakeContent and
        "proj.linux/main.cpp" in cmakeContent and
        "proj.win32/main.cpp" in cmakeContent and
        "proj.ios_mac/ios/main.m" in cmakeContent and
        "proj.ios_mac/mac/main.cpp" in cmakeContent):
        print("[PASS] Requirement 3.2: Platform-specific source files preserved")
        passCount += 1
    else:
        print("[FAIL] Requirement 3.2: Platform-specific source files NOT preserved")
    
    # Requirement 3.3: Resource folder configuration
    totalChecks += 1
    if ("${CMAKE_CURRENT_SOURCE_DIR}/Resources" in cmakeContent and
        "cocos_mark_multi_resources" in cmakeContent):
        print("[PASS] Requirement 3.3: Resource folder configuration preserved")
        passCount += 1
    else:
        print("[FAIL] Requirement 3.3: Resource folder configuration NOT preserved")
    
    # Requirement 3.4: HelloWorldScene files
    totalChecks += 1
    if ("HelloWorldScene.cpp" in cmakeContent and
        "HelloWorldScene.h" in cmakeContent):
        print("[PASS] Requirement 3.4: HelloWorldScene files preserved")
        passCount += 1
    else:
        print("[FAIL] Requirement 3.4: HelloWorldScene files NOT preserved")
    
    # Requirement 3.5: Include directories
    totalChecks += 1
    if ("include_directories(" in cmakeContent and
        "Classes" in cmakeContent and
        "${COCOS2DX_ROOT_PATH}/cocos/audio/include/" in cmakeContent):
        print("[PASS] Requirement 3.5: Include directories preserved")
        passCount += 1
    else:
        print("[FAIL] Requirement 3.5: Include directories NOT preserved")
    
    # Requirement 3.6: CMake project settings
    totalChecks += 1
    if ("cmake_minimum_required(VERSION 3.1)" in cmakeContent and
        "set(APP_NAME TemplateCpp)" in cmakeContent and
        "set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)" in cmakeContent):
        print("[PASS] Requirement 3.6: CMake project settings preserved")
        passCount += 1
    else:
        print("[FAIL] Requirement 3.6: CMake project settings NOT preserved")
    
    print("\nPreservation Requirements: {}/{} passed".format(passCount, totalChecks))
    
    if passCount == totalChecks:
        print("\n**PRESERVATION CONFIRMED**: All requirements are satisfied")
        print("No regressions were introduced by the fix.")
    else:
        print("\n**PRESERVATION FAILED**: {} requirements not satisfied".format(totalChecks - passCount))

def main():
    """Main test runner"""
    print("========================================")
    print("   CMakeLists.txt Build Fix")
    print("   Preservation Property Tests")
    print("========================================")
    print("\n**Property 2: Preservation** - Existing Build Configuration Unchanged")
    print("\nThis test verifies that all non-GAME_SOURCE/GAME_HEADER configuration")
    print("in CMakeLists.txt remains unchanged after the fix.")
    print("\n**EXPECTED OUTCOME**: All tests PASS (confirms no regressions)")
    print("\n**Validates: Requirements 3.1, 3.2, 3.3, 3.4, 3.5, 3.6**")
    
    # Run all test cases
    test_Cocos2dxEngineDependencies()
    test_PlatformSpecificSourceFiles()
    test_ResourceFolderConfiguration()
    test_IncludeDirectories()
    test_HelloWorldSceneFiles()
    test_CMakeProjectSettings()
    test_AppDelegateFiles()
    test_PlatformSpecificTargetProperties()
    test_PropertyBased_AllPreservationRequirements()
    
    print("\n========================================")
    print("   All Preservation Tests Completed")
    print("========================================")
    
    # Summary
    passedCount = sum(1 for result in test_results if result)
    totalCount = len(test_results)
    
    print("\nTest Results: {}/{} tests passed".format(passedCount, totalCount))
    
    if passedCount == totalCount:
        print("\n[SUCCESS] ALL TESTS PASSED - No regressions detected!")
        return 0
    else:
        print("\n[FAILURE] SOME TESTS FAILED - Regressions detected!")
        return 1

if __name__ == "__main__":
    sys.exit(main())
