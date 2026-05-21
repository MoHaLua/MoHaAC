@echo off
REM MoHa AntiCheat - Native Module Compilation
REM Compiles MoHaAntiCheatEnterprise.dll with AES-256 + Code Hashing

setlocal enabledelayedexpansion
set SCRIPT_DIR=%~dp0
set BUILD_DIR=%SCRIPT_DIR%build
set VENDOR_DIR=%SCRIPT_DIR%vendor

echo ========================================
echo MoHa Native Module v6.1 Build Script
echo Features: AES-256 Tunnel + Code Hashing
echo ========================================
echo.

REM Check VS Build Tools
echo [1/4] Checking Visual Studio...
if exist "C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" (
    echo   VS 2022 Build Tools found
    set VCVARS64="C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    echo   VS 2022 Community found
    set VCVARS64="C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
) else (
    echo   ERROR: Visual Studio not found
    pause
    exit /b 1
)

REM Create build directory
echo [2/4] Preparing build directory...
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

REM Compile
echo [3/4] Compiling MoHaAntiCheatEnterprise.dll...
call %VCVARS64%
if %ERRORLEVEL% NEQ 0 (
    echo   ERROR: Failed to set up VS environment
    pause
    exit /b 1
)

cd /d "%BUILD_DIR%"

cl.exe /nologo /O2 /MT /W3 /EHsc /GL /guard:cf /std:c++17 ^
    /I"%VENDOR_DIR%" ^
    /I"%VENDOR_DIR%\sdk" ^
    /Fo"main.obj" ^
    /Fe"MoHaAntiCheatEnterprise.dll" ^
    "%SCRIPT_DIR%main.cpp" ^
    /link /DLL /GUARD:CF /LTCG ^
    iphlpapi.lib psapi.lib wbemuuid.lib advapi32.lib ^
    ws2_32.lib crypt32.lib dbghelp.lib winmm.lib bcrypt.lib

if %ERRORLEVEL% NEQ 0 (
    echo   COMPILATION FAILED!
    echo.
    echo   Check error messages above for details.
    pause
    exit /b 1
)

echo [4/4] Compilation successful!
echo   DLL: %BUILD_DIR%\MoHaAntiCheatEnterprise.dll
echo.
echo   Size:
dir MoHaAntiCheatEnterprise.dll
echo.
echo ========================================
echo Build complete!
echo ========================================
pause
