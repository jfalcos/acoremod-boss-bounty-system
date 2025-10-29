@echo off
setlocal enabledelayedexpansion

REM ================================================
REM Boss Bounty System - Test Runner
REM ================================================
REM Runs all database tests for the bounty system
REM ================================================

echo.
echo ================================================
echo Boss Bounty System - Database Tests
echo ================================================
echo.

REM Load environment variables
set ENV_FILE=%~dp0..\.env
if exist "%ENV_FILE%" (
    for /f "usebackq tokens=1,* delims==" %%a in ("%ENV_FILE%") do (
        set "%%a=%%b"
    )
) else (
    echo ERROR: .env file not found at %ENV_FILE%
    exit /b 1
)

REM Set test directory
set TEST_DIR=%~dp0..\..\modules\boss-bounty-system\tests\db
set FAILURES=0

REM Check if test directory exists
if not exist "%TEST_DIR%" (
    echo ERROR: Test directory not found: %TEST_DIR%
    exit /b 1
)

echo Running tests from: %TEST_DIR%
echo.

REM Run each test file
for %%f in ("%TEST_DIR%\*.sql") do (
    echo ========================================
    echo Running: %%~nxf
    echo ========================================

    REM Execute test in Docker container
    docker exec ac-database mysql -uroot -proot < "%%f"

    if !errorlevel! neq 0 (
        echo [FAILED] %%~nxf
        set /a FAILURES+=1
    ) else (
        echo [PASSED] %%~nxf
    )
    echo.
)

echo.
echo ================================================
echo Test Results
echo ================================================

if %FAILURES%==0 (
    echo [SUCCESS] All tests passed!
    exit /b 0
) else (
    echo [FAILURE] %FAILURES% test(s) failed
    exit /b 1
)
