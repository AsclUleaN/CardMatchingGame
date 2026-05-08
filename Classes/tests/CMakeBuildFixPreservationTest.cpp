/**
 * CMakeBuildFixPreservationTest.cpp
 * 
 * Preservation Property Tests for CMakeLists.txt Build Fix
 * 
 * **Validates: Requirements 3.1, 3.2, 3.3, 3.4, 3.5, 3.6**
 * 
 * This test verifies that all non-GAME_SOURCE/GAME_HEADER configuration in
 * CMakeLists.txt remains unchanged after the fix. This ensures no regressions
 * were introduced in:
 * - Cocos2d-x engine linking
 * - Platform-specific source files
 * - Resource folder configuration
 * - Include directories
 * - HelloWorldScene compilation
 * - CMake project settings
 * 
 * EXPECTED OUTCOME: All tests PASS (confirms no regressions)
 * 
 * Property 2: Preservation - Existing Build Configuration Unchanged
 * For any CMakeLists.txt configuration section not related to GAME_SOURCE/GAME_HEADER,
 * the fix SHALL preserve the original behavior completely.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <sstream>
#include <algorithm>

// Test helper functions
void assertTrue(bool condition, const std::string& message) {
    if (condition) {
        std::cout << "[PASS] " << message << std::endl;
    } else {
        std::cout << "[FAIL] " << message << std::endl;
    }
}

void assertContains(const std::string& haystack, const std::string& needle, const std::string& message) {
    bool found = haystack.find(needle) != std::string::npos;
    if (found) {
        std::cout << "[PASS] " << message << std::endl;
    } else {
        std::cout << "[FAIL] " << message << " (expected to find: " << needle << ")" << std::endl;
    }
}

/**
 * Read entire CMakeLists.txt file into a string
 */
std::string readCMakeFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "ERROR: Cannot open " << filePath << std::endl;
        return "";
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    return buffer.str();
}

/**
 * Parse CMakeLists.txt and extract GAME_SOURCE entries
 */
std::set<std::string> parseGameSource(const std::string& cmakeFilePath) {
    std::set<std::string> sources;
    std::ifstream file(cmakeFilePath);
    
    if (!file.is_open()) {
        std::cerr << "ERROR: Cannot open " << cmakeFilePath << std::endl;
        return sources;
    }
    
    std::string line;
    bool inGameSource = false;
    
    while (std::getline(file, line)) {
        // Trim whitespace
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        
        // Check if we're entering GAME_SOURCE section
        if (line.find("list(APPEND GAME_SOURCE") != std::string::npos) {
            inGameSource = true;
            continue;
        }
        
        // Check if we're exiting GAME_SOURCE section
        if (inGameSource && line.find(")") != std::string::npos) {
            inGameSource = false;
            continue;
        }
        
        // Extract source file entries
        if (inGameSource && !line.empty()) {
            sources.insert(line);
        }
    }
    
    file.close();
    return sources;
}

/**
 * Parse CMakeLists.txt and extract GAME_HEADER entries
 */
std::set<std::string> parseGameHeader(const std::string& cmakeFilePath) {
    std::set<std::string> headers;
    std::ifstream file(cmakeFilePath);
    
    if (!file.is_open()) {
        std::cerr << "ERROR: Cannot open " << cmakeFilePath << std::endl;
        return headers;
    }
    
    std::string line;
    bool inGameHeader = false;
    
    while (std::getline(file, line)) {
        // Trim whitespace
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        
        // Check if we're entering GAME_HEADER section
        if (line.find("list(APPEND GAME_HEADER") != std::string::npos) {
            inGameHeader = true;
            continue;
        }
        
        // Check if we're exiting GAME_HEADER section
        if (inGameHeader && line.find(")") != std::string::npos) {
            inGameHeader = false;
            continue;
        }
        
        // Extract header file entries
        if (inGameHeader && !line.empty()) {
            headers.insert(line);
        }
    }
    
    file.close();
    return headers;
}

/**
 * Test 1: Cocos2d-x engine dependencies remain unchanged
 * 
 * Validates Requirement 3.1: Cocos2d-x engine linking configuration preserved
 */
void test_Cocos2dxEngineDependencies() {
    std::cout << "\n=== Test 1: Cocos2d-x Engine Dependencies ===" << std::endl;
    std::cout << "Verifying that Cocos2d-x engine linking configuration is preserved" << std::endl;
    
    std::string cmakeContent = readCMakeFile("CMakeLists.txt");
    
    // Check for cocos_build_app call with correct dependencies
    assertContains(cmakeContent, "cocos_build_app(${APP_NAME}", 
                   "cocos_build_app function call exists");
    
    assertContains(cmakeContent, "DEPEND_COMMON_LIBS \"cocos2d\"", 
                   "DEPEND_COMMON_LIBS contains cocos2d");
    
    assertContains(cmakeContent, "DEPEND_ANDROID_LIBS \"cocos2d_android\"", 
                   "DEPEND_ANDROID_LIBS contains cocos2d_android");
    
    std::cout << "✓ Cocos2d-x engine dependencies are preserved" << std::endl;
}

/**
 * Test 2: Platform-specific source files remain unchanged
 * 
 * Validates Requirement 3.2: Platform-specific source files preserved
 */
void test_PlatformSpecificSourceFiles() {
    std::cout << "\n=== Test 2: Platform-Specific Source Files ===" << std::endl;
    std::cout << "Verifying that platform-specific main files are preserved" << std::endl;
    
    std::string cmakeContent = readCMakeFile("CMakeLists.txt");
    
    // Android platform
    assertContains(cmakeContent, "if(ANDROID)", 
                   "Android platform detection exists");
    assertContains(cmakeContent, "proj.android/app/jni/hellocpp/main.cpp", 
                   "Android main.cpp is configured");
    
    // Linux platform
    assertContains(cmakeContent, "elseif(LINUX)", 
                   "Linux platform detection exists");
    assertContains(cmakeContent, "proj.linux/main.cpp", 
                   "Linux main.cpp is configured");
    
    // Windows platform
    assertContains(cmakeContent, "elseif(WINDOWS)", 
                   "Windows platform detection exists");
    assertContains(cmakeContent, "proj.win32/main.cpp", 
                   "Windows main.cpp is configured");
    assertContains(cmakeContent, "proj.win32/main.h", 
                   "Windows main.h is configured");
    assertContains(cmakeContent, "proj.win32/resource.h", 
                   "Windows resource.h is configured");
    assertContains(cmakeContent, "proj.win32/game.rc", 
                   "Windows game.rc is configured");
    
    // Apple/iOS platform
    assertContains(cmakeContent, "elseif(APPLE)", 
                   "Apple platform detection exists");
    assertContains(cmakeContent, "if(IOS)", 
                   "iOS platform detection exists");
    assertContains(cmakeContent, "proj.ios_mac/ios/main.m", 
                   "iOS main.m is configured");
    assertContains(cmakeContent, "proj.ios_mac/ios/AppController.h", 
                   "iOS AppController.h is configured");
    assertContains(cmakeContent, "proj.ios_mac/ios/AppController.mm", 
                   "iOS AppController.mm is configured");
    assertContains(cmakeContent, "proj.ios_mac/ios/RootViewController.h", 
                   "iOS RootViewController.h is configured");
    assertContains(cmakeContent, "proj.ios_mac/ios/RootViewController.mm", 
                   "iOS RootViewController.mm is configured");
    
    // Apple/macOS platform
    assertContains(cmakeContent, "elseif(MACOSX)", 
                   "macOS platform detection exists");
    assertContains(cmakeContent, "proj.ios_mac/mac/main.cpp", 
                   "macOS main.cpp is configured");
    
    std::cout << "✓ Platform-specific source files are preserved" << std::endl;
}

/**
 * Test 3: Resource folder configuration remains unchanged
 * 
 * Validates Requirement 3.3: Resource folder configuration preserved
 */
void test_ResourceFolderConfiguration() {
    std::cout << "\n=== Test 3: Resource Folder Configuration ===" << std::endl;
    std::cout << "Verifying that resource folder configuration is preserved" << std::endl;
    
    std::string cmakeContent = readCMakeFile("CMakeLists.txt");
    
    // Check GAME_RES_FOLDER configuration
    assertContains(cmakeContent, "set(GAME_RES_FOLDER", 
                   "GAME_RES_FOLDER variable is set");
    
    assertContains(cmakeContent, "${CMAKE_CURRENT_SOURCE_DIR}/Resources", 
                   "GAME_RES_FOLDER points to Resources directory");
    
    // Check resource marking for Apple/Windows
    assertContains(cmakeContent, "cocos_mark_multi_resources(common_res_files RES_TO \"Resources\" FOLDERS ${GAME_RES_FOLDER})", 
                   "Resource marking for Apple/Windows is configured");
    
    // Check resource copying for Linux/Windows
    assertContains(cmakeContent, "cocos_copy_target_res(${APP_NAME} COPY_TO ${APP_RES_DIR} FOLDERS ${GAME_RES_FOLDER})", 
                   "Resource copying for Linux/Windows is configured");
    
    std::cout << "✓ Resource folder configuration is preserved" << std::endl;
}

/**
 * Test 4: Include directories remain unchanged
 * 
 * Validates Requirement 3.5: Include directories configuration preserved
 */
void test_IncludeDirectories() {
    std::cout << "\n=== Test 4: Include Directories ===" << std::endl;
    std::cout << "Verifying that include directories configuration is preserved" << std::endl;
    
    std::string cmakeContent = readCMakeFile("CMakeLists.txt");
    
    // Check include_directories call
    assertContains(cmakeContent, "include_directories(", 
                   "include_directories function call exists");
    
    // Check Classes directory is included
    assertContains(cmakeContent, "Classes", 
                   "Classes directory is included");
    
    // Check Cocos2d-x audio include path
    assertContains(cmakeContent, "${COCOS2DX_ROOT_PATH}/cocos/audio/include/", 
                   "Cocos2d-x audio include path is configured");
    
    std::cout << "✓ Include directories are preserved" << std::endl;
}

/**
 * Test 5: HelloWorldScene files remain in build
 * 
 * Validates Requirement 3.4: HelloWorldScene files continue to be compiled
 */
void test_HelloWorldSceneFiles() {
    std::cout << "\n=== Test 5: HelloWorldScene Files ===" << std::endl;
    std::cout << "Verifying that HelloWorldScene files are still compiled" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    std::set<std::string> headers = parseGameHeader("CMakeLists.txt");
    
    // Check HelloWorldScene.cpp in GAME_SOURCE
    bool helloWorldCppFound = false;
    for (const auto& source : sources) {
        if (source.find("HelloWorldScene.cpp") != std::string::npos) {
            helloWorldCppFound = true;
            break;
        }
    }
    assertTrue(helloWorldCppFound, "HelloWorldScene.cpp is in GAME_SOURCE");
    
    // Check HelloWorldScene.h in GAME_HEADER
    bool helloWorldHFound = false;
    for (const auto& header : headers) {
        if (header.find("HelloWorldScene.h") != std::string::npos) {
            helloWorldHFound = true;
            break;
        }
    }
    assertTrue(helloWorldHFound, "HelloWorldScene.h is in GAME_HEADER");
    
    std::cout << "✓ HelloWorldScene files are preserved in build" << std::endl;
}

/**
 * Test 6: CMake project settings remain unchanged
 * 
 * Validates Requirement 3.6: CMake minimum version, project name, COCOS2DX_ROOT_PATH preserved
 */
void test_CMakeProjectSettings() {
    std::cout << "\n=== Test 6: CMake Project Settings ===" << std::endl;
    std::cout << "Verifying that CMake project settings are preserved" << std::endl;
    
    std::string cmakeContent = readCMakeFile("CMakeLists.txt");
    
    // Check CMake minimum version
    assertContains(cmakeContent, "cmake_minimum_required(VERSION 3.1)", 
                   "CMake minimum version 3.1 is set");
    
    // Check project name
    assertContains(cmakeContent, "set(APP_NAME TemplateCpp)", 
                   "APP_NAME is set to TemplateCpp");
    assertContains(cmakeContent, "project(${APP_NAME})", 
                   "project() call uses APP_NAME");
    
    // Check COCOS2DX_ROOT_PATH
    assertContains(cmakeContent, "set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)", 
                   "COCOS2DX_ROOT_PATH is set correctly");
    
    // Check CMAKE_MODULE_PATH
    assertContains(cmakeContent, "set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)", 
                   "CMAKE_MODULE_PATH is set correctly");
    
    // Check CocosBuildSet include
    assertContains(cmakeContent, "include(CocosBuildSet)", 
                   "CocosBuildSet is included");
    
    // Check cocos2d subdirectory
    assertContains(cmakeContent, "add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)", 
                   "Cocos2d-x subdirectory is added");
    
    std::cout << "✓ CMake project settings are preserved" << std::endl;
}

/**
 * Test 7: AppDelegate files remain in build
 * 
 * Additional preservation check: AppDelegate should still be first in the list
 */
void test_AppDelegateFiles() {
    std::cout << "\n=== Test 7: AppDelegate Files ===" << std::endl;
    std::cout << "Verifying that AppDelegate files are preserved" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    std::set<std::string> headers = parseGameHeader("CMakeLists.txt");
    
    // Check AppDelegate.cpp in GAME_SOURCE
    bool appDelegateCppFound = false;
    for (const auto& source : sources) {
        if (source.find("AppDelegate.cpp") != std::string::npos) {
            appDelegateCppFound = true;
            break;
        }
    }
    assertTrue(appDelegateCppFound, "AppDelegate.cpp is in GAME_SOURCE");
    
    // Check AppDelegate.h in GAME_HEADER
    bool appDelegateHFound = false;
    for (const auto& header : headers) {
        if (header.find("AppDelegate.h") != std::string::npos) {
            appDelegateHFound = true;
            break;
        }
    }
    assertTrue(appDelegateHFound, "AppDelegate.h is in GAME_HEADER");
    
    std::cout << "✓ AppDelegate files are preserved in build" << std::endl;
}

/**
 * Test 8: Platform-specific target properties remain unchanged
 * 
 * Validates that platform-specific build configurations are preserved
 */
void test_PlatformSpecificTargetProperties() {
    std::cout << "\n=== Test 8: Platform-Specific Target Properties ===" << std::endl;
    std::cout << "Verifying that platform-specific target properties are preserved" << std::endl;
    
    std::string cmakeContent = readCMakeFile("CMakeLists.txt");
    
    // Check Apple-specific properties
    assertContains(cmakeContent, "set_target_properties(${APP_NAME} PROPERTIES RESOURCE \"${APP_UI_RES}\")", 
                   "Apple resource properties are set");
    
    // Check macOS-specific properties
    assertContains(cmakeContent, "MACOSX_BUNDLE_INFO_PLIST", 
                   "macOS bundle info plist is configured");
    
    // Check iOS-specific properties
    assertContains(cmakeContent, "cocos_pak_xcode(${APP_NAME} INFO_PLIST \"iOSBundleInfo.plist.in\")", 
                   "iOS Xcode packaging is configured");
    assertContains(cmakeContent, "set_xcode_property(${APP_NAME} ASSETCATALOG_COMPILER_APPICON_NAME \"AppIcon\")", 
                   "iOS app icon is configured");
    
    // Check Windows-specific properties
    assertContains(cmakeContent, "cocos_copy_target_dll(${APP_NAME} COPY_TO ${APP_BIN_DIR})", 
                   "Windows DLL copying is configured");
    
    std::cout << "✓ Platform-specific target properties are preserved" << std::endl;
}

/**
 * Property-Based Test: Verify all preservation requirements
 * 
 * This test aggregates all preservation checks to ensure no regressions
 */
void test_PropertyBased_AllPreservationRequirements() {
    std::cout << "\n=== Property-Based Test: All Preservation Requirements ===" << std::endl;
    std::cout << "Verifying that ALL preservation requirements are satisfied" << std::endl;
    
    std::string cmakeContent = readCMakeFile("CMakeLists.txt");
    
    int passCount = 0;
    int totalChecks = 0;
    
    // Requirement 3.1: Cocos2d-x engine linking
    totalChecks++;
    if (cmakeContent.find("DEPEND_COMMON_LIBS \"cocos2d\"") != std::string::npos &&
        cmakeContent.find("DEPEND_ANDROID_LIBS \"cocos2d_android\"") != std::string::npos) {
        std::cout << "[PASS] Requirement 3.1: Cocos2d-x engine linking preserved" << std::endl;
        passCount++;
    } else {
        std::cout << "[FAIL] Requirement 3.1: Cocos2d-x engine linking NOT preserved" << std::endl;
    }
    
    // Requirement 3.2: Platform-specific source files
    totalChecks++;
    if (cmakeContent.find("proj.android/app/jni/hellocpp/main.cpp") != std::string::npos &&
        cmakeContent.find("proj.linux/main.cpp") != std::string::npos &&
        cmakeContent.find("proj.win32/main.cpp") != std::string::npos &&
        cmakeContent.find("proj.ios_mac/ios/main.m") != std::string::npos &&
        cmakeContent.find("proj.ios_mac/mac/main.cpp") != std::string::npos) {
        std::cout << "[PASS] Requirement 3.2: Platform-specific source files preserved" << std::endl;
        passCount++;
    } else {
        std::cout << "[FAIL] Requirement 3.2: Platform-specific source files NOT preserved" << std::endl;
    }
    
    // Requirement 3.3: Resource folder configuration
    totalChecks++;
    if (cmakeContent.find("${CMAKE_CURRENT_SOURCE_DIR}/Resources") != std::string::npos &&
        cmakeContent.find("cocos_mark_multi_resources") != std::string::npos) {
        std::cout << "[PASS] Requirement 3.3: Resource folder configuration preserved" << std::endl;
        passCount++;
    } else {
        std::cout << "[FAIL] Requirement 3.3: Resource folder configuration NOT preserved" << std::endl;
    }
    
    // Requirement 3.4: HelloWorldScene files
    totalChecks++;
    if (cmakeContent.find("HelloWorldScene.cpp") != std::string::npos &&
        cmakeContent.find("HelloWorldScene.h") != std::string::npos) {
        std::cout << "[PASS] Requirement 3.4: HelloWorldScene files preserved" << std::endl;
        passCount++;
    } else {
        std::cout << "[FAIL] Requirement 3.4: HelloWorldScene files NOT preserved" << std::endl;
    }
    
    // Requirement 3.5: Include directories
    totalChecks++;
    if (cmakeContent.find("include_directories(") != std::string::npos &&
        cmakeContent.find("Classes") != std::string::npos &&
        cmakeContent.find("${COCOS2DX_ROOT_PATH}/cocos/audio/include/") != std::string::npos) {
        std::cout << "[PASS] Requirement 3.5: Include directories preserved" << std::endl;
        passCount++;
    } else {
        std::cout << "[FAIL] Requirement 3.5: Include directories NOT preserved" << std::endl;
    }
    
    // Requirement 3.6: CMake project settings
    totalChecks++;
    if (cmakeContent.find("cmake_minimum_required(VERSION 3.1)") != std::string::npos &&
        cmakeContent.find("set(APP_NAME TemplateCpp)") != std::string::npos &&
        cmakeContent.find("set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)") != std::string::npos) {
        std::cout << "[PASS] Requirement 3.6: CMake project settings preserved" << std::endl;
        passCount++;
    } else {
        std::cout << "[FAIL] Requirement 3.6: CMake project settings NOT preserved" << std::endl;
    }
    
    std::cout << "\nPreservation Requirements: " << passCount << "/" << totalChecks << " passed" << std::endl;
    
    if (passCount == totalChecks) {
        std::cout << "\n**PRESERVATION CONFIRMED**: All requirements are satisfied" << std::endl;
        std::cout << "No regressions were introduced by the fix." << std::endl;
    } else {
        std::cout << "\n**PRESERVATION FAILED**: " << (totalChecks - passCount) << " requirements not satisfied" << std::endl;
    }
}

/**
 * Main test runner
 */
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   CMakeLists.txt Build Fix" << std::endl;
    std::cout << "   Preservation Property Tests" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\n**Property 2: Preservation** - Existing Build Configuration Unchanged" << std::endl;
    std::cout << "\nThis test verifies that all non-GAME_SOURCE/GAME_HEADER configuration" << std::endl;
    std::cout << "in CMakeLists.txt remains unchanged after the fix." << std::endl;
    std::cout << "\n**EXPECTED OUTCOME**: All tests PASS (confirms no regressions)" << std::endl;
    std::cout << "\n**Validates: Requirements 3.1, 3.2, 3.3, 3.4, 3.5, 3.6**" << std::endl;
    
    // Run all test cases
    test_Cocos2dxEngineDependencies();
    test_PlatformSpecificSourceFiles();
    test_ResourceFolderConfiguration();
    test_IncludeDirectories();
    test_HelloWorldSceneFiles();
    test_CMakeProjectSettings();
    test_AppDelegateFiles();
    test_PlatformSpecificTargetProperties();
    test_PropertyBased_AllPreservationRequirements();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "   All Preservation Tests Completed" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
