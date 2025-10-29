@echo off
REM =====================================================
REM Boss Bounty System - Installation Script
REM =====================================================
REM This script installs all required database tables and data
REM for the Boss Bounty System module.
REM
REM REQUIREMENTS:
REM 1. AzerothCore database must be running
REM 2. Run scripts\cli\UpDb.cmd first to start database
REM 3. Client DBC patch required for items 99004-99018
REM    (See README.md for details)
REM =====================================================

setlocal enabledelayedexpansion

REM Load environment variables
if exist "..\..\..\.env" (
    for /f "usebackq tokens=1,* delims==" %%a in ("..\..\..\.env") do (
        set "%%a=%%b"
    )
)

set MODULE_PATH=%~dp0
set SQL_PATH=%MODULE_PATH%data\sql\db-world\base

echo.
echo =====================================================
echo Boss Bounty System - Database Installation
echo =====================================================
echo.

REM Check if database is running
echo Checking database connection...
docker exec ac-database mysql -uroot -ppassword -e "SELECT 1" >nul 2>&1
if errorlevel 1 (
    echo ERROR: Database is not running!
    echo Please run: scripts\cli\UpDb.cmd
    echo.
    pause
    exit /b 1
)

echo Database connection OK
echo.

REM Array of SQL files in installation order (organized by table)
set FILES[0]=00_schema.sql
set FILES[1]=01_bounty_boss_pool.sql
set FILES[2]=02_bounty_modifiers.sql
set FILES[3]=03_bounty_loot_pools.sql
set FILES[4]=04_item_template.sql
set FILES[5]=05_creature_template.sql
set FILES[6]=06_npc_vendor.sql

set INDEX=0

:LOOP
if not defined FILES[%INDEX%] goto :DONE

call set FILE=%%FILES[%INDEX%]%%
set FILEPATH=%SQL_PATH%\!FILE!

echo [%INDEX%/6] Installing !FILE!...

REM Check if file exists
if not exist "!FILEPATH!" (
    echo    ERROR: File not found: !FILEPATH!
    set /a INDEX+=1
    goto :LOOP
)

REM Execute SQL file
type "!FILEPATH!" | docker exec -i ac-database mysql -uroot -ppassword acore_world 2>nul
if errorlevel 1 (
    echo    ERROR: Failed to execute !FILE!
    echo    Check file for syntax errors
    pause
    exit /b 1
)

echo    SUCCESS

set /a INDEX+=1
goto :LOOP

:DONE

echo.
echo =====================================================
echo Installation Complete!
echo =====================================================
echo.
echo IMPORTANT: Client DBC Patch Required
echo.
echo The custom bounty items (IDs 99004-99018) require
echo a client-side Item.dbc patch to display properly.
echo.
echo Without the DBC patch, items will show "?" texture
echo and cannot be equipped.
echo.
echo See README.md for DBC patch instructions.
echo =====================================================
echo.
pause
