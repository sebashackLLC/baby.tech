@echo off
title baby.tech loader compiler
color 0A
echo ===================================================
echo   Compiling Premium baby.tech UI Loader mock-up...
echo ===================================================
echo.

:: Detect Visual Studio developer environment
where cl.exe >nul 2>nul
if %errorlevel% neq 0 (
    echo MSVC cl.exe not found in current PATH.
    echo Searching for Visual Studio installation...
    echo.
    
    if exist "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" (
        call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
    ) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" (
        call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
    ) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" (
        call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
    ) else (
        echo [ERROR] Visual Studio vcvarsall.bat developer command prompt not found!
        echo Please run this batch script inside a VS Developer Command Prompt.
        pause
        exit /b 1
    )
)

echo.
echo Compiling C++ source...
cl.exe /O2 /MT /DNDEBUG /EHsc /std:c++20 main.cpp /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib advapi32.lib /OUT:loader.exe

if %errorlevel% equ 0 (
    echo.
    echo ===================================================
    echo   SUCCESS: loader.exe built successfully!
    echo ===================================================
) else (
    echo.
    echo [ERROR] Compilation failed.
)
