@echo off
REM Build script for Deck Flip Not Working Preservation Test

echo ============================================================
echo Building Deck Flip Not Working Preservation Test
echo ============================================================
echo.

REM Create build directory
if not exist build_preservation mkdir build_preservation
cd build_preservation

REM Configure CMake
echo Step 1: Configuring CMake...
cmake -G "Visual Studio 15 2017" -A Win32 ..\CMakeLists_deck_flip_preservation_test.txt
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake configuration failed
    cd ..
    exit /b 1
)

echo.
echo Step 2: Building test...
cmake --build . --config Debug
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Build failed
    cd ..
    exit /b 1
)

echo.
echo Step 3: Running test...
echo ============================================================
Debug\DeckFlipNotWorkingPreservationTest.exe
set TEST_RESULT=%ERRORLEVEL%

cd ..

echo.
echo ============================================================
if %TEST_RESULT% EQU 0 (
    echo SUCCESS: Preservation test completed
    echo.
    echo All preservation behaviors verified on unfixed code.
    echo After implementing the fix, re-run this test to ensure no regressions.
) else (
    echo FAILURE: Preservation test failed
    echo.
    echo Some preservation behaviors are not working as expected.
    echo Review the test output above for details.
)

exit /b %TEST_RESULT%
