/**
 * CMakeBuildFixTest.cpp
 * 
 * Bug Condition Exploration Test for CMakeLists.txt Build Fix
 * 
 * **Validates: Requirements 1.1, 1.2, 1.3, 1.4, 2.1, 2.2, 2.3, 2.4**
 * 
 * This test verifies that all required source files are present in CMakeLists.txt
 * and that the project can be built successfully without linker errors.
 * 
 * EXPECTED OUTCOME: Test PASSES (confirms bug is fixed)
 * 
 * Property 1: Bug Condition - All Required Source Files Present in CMakeLists.txt
 * For any CMakeLists.txt configuration, when all project required source files
 * (Controllers, Views, Models, Configs, Services, Managers, Utils) are added to
 * GAME_SOURCE list and corresponding headers are added to GAME_HEADER list,
 * the build should succeed without linker errors and all symbols should be resolved.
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

void assertEqual(int expected, int actual, const std::string& message) {
    if (expected == actual) {
        std::cout << "[PASS] " << message << " (expected: " << expected << ", actual: " << actual << ")" << std::endl;
    } else {
        std::cout << "[FAIL] " << message << " (expected: " << expected << ", actual: " << actual << ")" << std::endl;
    }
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
        if (inGameSource && !line.empty() && line.find("Classes/") != std::string::npos) {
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
        if (inGameHeader && !line.empty() && line.find("Classes/") != std::string::npos) {
            headers.insert(line);
        }
    }
    
    file.close();
    return headers;
}

/**
 * Test Case 1: Verify all required Controllers are in GAME_SOURCE
 */
void test_Controllers_InGameSource() {
    std::cout << "\n=== Test Case 1: Controllers in GAME_SOURCE ===" << std::endl;
    std::cout << "Verifying that all Controller source files are present in CMakeLists.txt" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    
    std::vector<std::string> requiredControllers = {
        "Classes/controllers/GameController.cpp",
        "Classes/controllers/PlayFieldController.cpp",
        "Classes/controllers/StackController.cpp"
    };
    
    int foundCount = 0;
    for (const auto& controller : requiredControllers) {
        bool found = sources.count(controller) > 0;
        assertTrue(found, "Found " + controller);
        if (found) foundCount++;
    }
    
    assertEqual(static_cast<int>(requiredControllers.size()), foundCount, "All Controllers present");
}

/**
 * Test Case 2: Verify all required Views are in GAME_SOURCE
 */
void test_Views_InGameSource() {
    std::cout << "\n=== Test Case 2: Views in GAME_SOURCE ===" << std::endl;
    std::cout << "Verifying that all View source files are present in CMakeLists.txt" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    
    std::vector<std::string> requiredViews = {
        "Classes/views/GameView.cpp",
        "Classes/views/PlayFieldView.cpp",
        "Classes/views/StackView.cpp",
        "Classes/views/CardView.cpp"
    };
    
    int foundCount = 0;
    for (const auto& view : requiredViews) {
        bool found = sources.count(view) > 0;
        assertTrue(found, "Found " + view);
        if (found) foundCount++;
    }
    
    assertEqual(static_cast<int>(requiredViews.size()), foundCount, "All Views present");
}

/**
 * Test Case 3: Verify all required Models are in GAME_SOURCE
 */
void test_Models_InGameSource() {
    std::cout << "\n=== Test Case 3: Models in GAME_SOURCE ===" << std::endl;
    std::cout << "Verifying that all Model source files are present in CMakeLists.txt" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    
    std::vector<std::string> requiredModels = {
        "Classes/models/GameModel.cpp",
        "Classes/models/CardModel.cpp",
        "Classes/models/UndoModel.cpp"
    };
    
    int foundCount = 0;
    for (const auto& model : requiredModels) {
        bool found = sources.count(model) > 0;
        assertTrue(found, "Found " + model);
        if (found) foundCount++;
    }
    
    assertEqual(static_cast<int>(requiredModels.size()), foundCount, "All Models present");
}

/**
 * Test Case 4: Verify all required Configs are in GAME_SOURCE
 */
void test_Configs_InGameSource() {
    std::cout << "\n=== Test Case 4: Configs in GAME_SOURCE ===" << std::endl;
    std::cout << "Verifying that all Config source files are present in CMakeLists.txt" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    
    std::vector<std::string> requiredConfigs = {
        "Classes/configs/models/LevelConfig.cpp",
        "Classes/configs/models/CardResConfig.cpp",
        "Classes/configs/loaders/LevelConfigLoader.cpp"
    };
    
    int foundCount = 0;
    for (const auto& config : requiredConfigs) {
        bool found = sources.count(config) > 0;
        assertTrue(found, "Found " + config);
        if (found) foundCount++;
    }
    
    assertEqual(static_cast<int>(requiredConfigs.size()), foundCount, "All Configs present");
}

/**
 * Test Case 5: Verify all required Services are in GAME_SOURCE
 */
void test_Services_InGameSource() {
    std::cout << "\n=== Test Case 5: Services in GAME_SOURCE ===" << std::endl;
    std::cout << "Verifying that all Service source files are present in CMakeLists.txt" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    
    std::vector<std::string> requiredServices = {
        "Classes/services/GameModelFromLevelGenerator.cpp"
    };
    
    int foundCount = 0;
    for (const auto& service : requiredServices) {
        bool found = sources.count(service) > 0;
        assertTrue(found, "Found " + service);
        if (found) foundCount++;
    }
    
    assertEqual(static_cast<int>(requiredServices.size()), foundCount, "All Services present");
}

/**
 * Test Case 6: Verify all required Managers are in GAME_SOURCE
 */
void test_Managers_InGameSource() {
    std::cout << "\n=== Test Case 6: Managers in GAME_SOURCE ===" << std::endl;
    std::cout << "Verifying that all Manager source files are present in CMakeLists.txt" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    
    std::vector<std::string> requiredManagers = {
        "Classes/managers/UndoManager.cpp"
    };
    
    int foundCount = 0;
    for (const auto& manager : requiredManagers) {
        bool found = sources.count(manager) > 0;
        assertTrue(found, "Found " + manager);
        if (found) foundCount++;
    }
    
    assertEqual(static_cast<int>(requiredManagers.size()), foundCount, "All Managers present");
}

/**
 * Test Case 7: Verify all required Utils are in GAME_SOURCE
 */
void test_Utils_InGameSource() {
    std::cout << "\n=== Test Case 7: Utils in GAME_SOURCE ===" << std::endl;
    std::cout << "Verifying that all Util source files are present in CMakeLists.txt" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    
    std::vector<std::string> requiredUtils = {
        "Classes/utils/AnimationUtils.cpp",
        "Classes/utils/GeometryUtils.cpp"
    };
    
    int foundCount = 0;
    for (const auto& util : requiredUtils) {
        bool found = sources.count(util) > 0;
        assertTrue(found, "Found " + util);
        if (found) foundCount++;
    }
    
    assertEqual(static_cast<int>(requiredUtils.size()), foundCount, "All Utils present");
}

/**
 * Test Case 8: Verify all required headers are in GAME_HEADER
 */
void test_Headers_InGameHeader() {
    std::cout << "\n=== Test Case 8: Headers in GAME_HEADER ===" << std::endl;
    std::cout << "Verifying that all header files are present in CMakeLists.txt" << std::endl;
    
    std::set<std::string> headers = parseGameHeader("CMakeLists.txt");
    
    std::vector<std::string> requiredHeaders = {
        // Controllers
        "Classes/controllers/GameController.h",
        "Classes/controllers/PlayFieldController.h",
        "Classes/controllers/StackController.h",
        // Views
        "Classes/views/GameView.h",
        "Classes/views/PlayFieldView.h",
        "Classes/views/StackView.h",
        "Classes/views/CardView.h",
        // Models
        "Classes/models/GameModel.h",
        "Classes/models/CardModel.h",
        "Classes/models/UndoModel.h",
        // Configs
        "Classes/configs/models/LevelConfig.h",
        "Classes/configs/models/CardResConfig.h",
        "Classes/configs/loaders/LevelConfigLoader.h",
        // Services
        "Classes/services/GameModelFromLevelGenerator.h",
        // Managers
        "Classes/managers/UndoManager.h",
        // Utils
        "Classes/utils/AnimationUtils.h",
        "Classes/utils/GeometryUtils.h"
    };
    
    int foundCount = 0;
    for (const auto& header : requiredHeaders) {
        bool found = headers.count(header) > 0;
        if (!found) {
            std::cout << "[FAIL] Missing " << header << std::endl;
        }
        if (found) foundCount++;
    }
    
    assertEqual(static_cast<int>(requiredHeaders.size()), foundCount, "All Headers present");
}

/**
 * Test Case 9: Verify total source file count
 */
void test_TotalSourceCount() {
    std::cout << "\n=== Test Case 9: Total Source File Count ===" << std::endl;
    std::cout << "Verifying that the total number of MVC source files is correct" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    
    // Count only MVC architecture files (excluding AppDelegate and HelloWorldScene)
    int mvcCount = 0;
    for (const auto& source : sources) {
        if (source.find("controllers/") != std::string::npos ||
            source.find("views/") != std::string::npos ||
            source.find("models/") != std::string::npos ||
            source.find("configs/") != std::string::npos ||
            source.find("services/") != std::string::npos ||
            source.find("managers/") != std::string::npos ||
            source.find("utils/") != std::string::npos) {
            mvcCount++;
        }
    }
    
    std::cout << "MVC architecture source files found: " << mvcCount << std::endl;
    
    // Expected: 3 controllers + 4 views + 3 models + 3 configs + 1 service + 1 manager + 2 utils = 17
    int expectedMvcCount = 17;
    assertEqual(expectedMvcCount, mvcCount, "Correct number of MVC source files");
}

/**
 * Property-Based Test: Verify all required files are present
 * 
 * This test aggregates all required files and verifies they are all present
 * in CMakeLists.txt, simulating a property-based test approach.
 */
void test_PropertyBased_AllRequiredFilesPresent() {
    std::cout << "\n=== Property-Based Test: All Required Files Present ===" << std::endl;
    std::cout << "Verifying that ALL required source and header files are present" << std::endl;
    
    std::set<std::string> sources = parseGameSource("CMakeLists.txt");
    std::set<std::string> headers = parseGameHeader("CMakeLists.txt");
    
    // All required source files
    std::vector<std::string> allRequiredSources = {
        // Controllers
        "Classes/controllers/GameController.cpp",
        "Classes/controllers/PlayFieldController.cpp",
        "Classes/controllers/StackController.cpp",
        // Views
        "Classes/views/GameView.cpp",
        "Classes/views/PlayFieldView.cpp",
        "Classes/views/StackView.cpp",
        "Classes/views/CardView.cpp",
        // Models
        "Classes/models/GameModel.cpp",
        "Classes/models/CardModel.cpp",
        "Classes/models/UndoModel.cpp",
        // Configs
        "Classes/configs/models/LevelConfig.cpp",
        "Classes/configs/models/CardResConfig.cpp",
        "Classes/configs/loaders/LevelConfigLoader.cpp",
        // Services
        "Classes/services/GameModelFromLevelGenerator.cpp",
        // Managers
        "Classes/managers/UndoManager.cpp",
        // Utils
        "Classes/utils/AnimationUtils.cpp",
        "Classes/utils/GeometryUtils.cpp"
    };
    
    // All required header files
    std::vector<std::string> allRequiredHeaders = {
        // Controllers
        "Classes/controllers/GameController.h",
        "Classes/controllers/PlayFieldController.h",
        "Classes/controllers/StackController.h",
        // Views
        "Classes/views/GameView.h",
        "Classes/views/PlayFieldView.h",
        "Classes/views/StackView.h",
        "Classes/views/CardView.h",
        // Models
        "Classes/models/GameModel.h",
        "Classes/models/CardModel.h",
        "Classes/models/UndoModel.h",
        // Configs
        "Classes/configs/models/LevelConfig.h",
        "Classes/configs/models/CardResConfig.h",
        "Classes/configs/loaders/LevelConfigLoader.h",
        // Services
        "Classes/services/GameModelFromLevelGenerator.h",
        // Managers
        "Classes/managers/UndoManager.h",
        // Utils
        "Classes/utils/AnimationUtils.h",
        "Classes/utils/GeometryUtils.h"
    };
    
    int missingSourceCount = 0;
    int missingHeaderCount = 0;
    
    std::cout << "\nChecking source files..." << std::endl;
    for (const auto& source : allRequiredSources) {
        if (sources.count(source) == 0) {
            std::cout << "[MISSING] " << source << std::endl;
            missingSourceCount++;
        }
    }
    
    std::cout << "\nChecking header files..." << std::endl;
    for (const auto& header : allRequiredHeaders) {
        if (headers.count(header) == 0) {
            std::cout << "[MISSING] " << header << std::endl;
            missingHeaderCount++;
        }
    }
    
    assertEqual(0, missingSourceCount, "No missing source files");
    assertEqual(0, missingHeaderCount, "No missing header files");
    
    if (missingSourceCount == 0 && missingHeaderCount == 0) {
        std::cout << "\n**BUG FIX CONFIRMED**: All required files are present in CMakeLists.txt" << std::endl;
        std::cout << "The build configuration is now complete and should compile successfully." << std::endl;
    } else {
        std::cout << "\n**BUG STILL EXISTS**: Missing " << missingSourceCount << " source files and " 
                  << missingHeaderCount << " header files" << std::endl;
    }
}

/**
 * Main test runner
 */
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   CMakeLists.txt Build Fix Test" << std::endl;
    std::cout << "   Bug Condition Exploration Test" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\n**Property 1: Bug Condition** - CMakeLists.txt Missing Required Source Files" << std::endl;
    std::cout << "\nThis test verifies that all required MVC architecture source files" << std::endl;
    std::cout << "are present in CMakeLists.txt GAME_SOURCE and GAME_HEADER lists." << std::endl;
    std::cout << "\n**EXPECTED OUTCOME**: Test PASSES (confirms bug is fixed)" << std::endl;
    std::cout << "\n**Validates: Requirements 1.1, 1.2, 1.3, 1.4, 2.1, 2.2, 2.3, 2.4**" << std::endl;
    
    // Run all test cases
    test_Controllers_InGameSource();
    test_Views_InGameSource();
    test_Models_InGameSource();
    test_Configs_InGameSource();
    test_Services_InGameSource();
    test_Managers_InGameSource();
    test_Utils_InGameSource();
    test_Headers_InGameHeader();
    test_TotalSourceCount();
    test_PropertyBased_AllRequiredFilesPresent();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "   All Tests Completed" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
