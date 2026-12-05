@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0"
title AryaMenu build

echo ============================================
echo   AryaMenu C++ build
echo ============================================
echo.

REM ---------- 1. MSVC toolchain ----------
set "VSPATH="
set "VCVARS="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"

if exist "%VSWHERE%" (
    for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%i"
)
if defined VSPATH if exist "!VSPATH!\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=!VSPATH!\VC\Auxiliary\Build\vcvars64.bat"

if not defined VCVARS (
    echo [X] Visual Studio 2022 with the C++ workload was not found.
    echo     Open the Visual Studio Installer and add
    echo     "Desktop development with C++".
    goto :fail
)

echo [*] MSVC : !VSPATH!
call "!VCVARS!" >nul 2>&1
if errorlevel 1 (
    echo [X] vcvars64.bat failed.
    goto :fail
)

REM ---------- 2. locate cmake ----------
set "CMAKE="
for %%d in (
    "%ProgramFiles%\CMake\bin\cmake.exe"
    "%ProgramFiles(x86)%\CMake\bin\cmake.exe"
    "!VSPATH!\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
    "!VSPATH!\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\cmake.exe"
) do if not defined CMAKE if exist %%d set "CMAKE=%%~d"
if not defined CMAKE for /f "delims=" %%i in ('where cmake 2^>nul') do if not defined CMAKE set "CMAKE=%%i"

if not defined CMAKE (
    echo [X] cmake.exe was not found anywhere.
    echo.
    echo     Install it with:
    echo         winget install --id Kitware.CMake -e
    echo     then run this file again.
    goto :fail
)
echo [*] cmake: !CMAKE!

REM ---------- 3. dependencies ----------
if not exist "third_party\imgui\imgui.cpp" (
    if not exist "third_party\minhook\include\MinHook.h" (
        where git >nul 2>&1 || (
            echo [X] git is required to fetch third_party.
            echo     Install Git for Windows and retry.
            goto :fail
        )
        echo [*] fetching third_party ...
        call fetch.bat
        if errorlevel 1 (
            echo [X] fetch.bat failed.
            goto :fail
        )
    )
)

REM ---------- 4. configure ----------
if exist build rmdir /s /q build 2>nul

set "GEN=Visual Studio 17 2022"
"!CMAKE!" -S . -B build -G "%GEN%" -A x64
if errorlevel 1 (
    echo.
    echo [*] VS generator failed, trying Ninja ...
    where ninja >nul 2>&1 || (
        echo [X] Ninja not found either. Install "CMake tools for Windows"
        echo     from the VS Installer.
        goto :fail
    )
    if exist build rmdir /s /q build 2>nul
    "!CMAKE!" -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
    if errorlevel 1 goto :fail
    set "GEN=Ninja"
)

REM ---------- 5. build ----------
echo.
echo [*] building with %GEN% ...
if /i "%GEN%"=="Ninja" (
    "!CMAKE!" --build build --parallel
) else (
    "!CMAKE!" --build build --config Release --parallel
)
if errorlevel 1 goto :fail

REM ---------- 6. collect output ----------
echo.
for %%f in ("build\Release\*.dll" "build\*.dll") do (
    if exist "%%f" (
        copy /y "%%f" "%~dp0" >nul 2>&1
        echo [OK] %%~nxf
    )
)

echo.
echo ============================================
echo   BUILD OK
echo ============================================
echo   Put key.txt next to the DLL, inject into
echo   FiveM, press INSERT in game.
echo ============================================
pause
exit /b 0

:fail
echo.
echo ============================================
echo   BUILD FAILED
echo ============================================
pause
exit /b 1