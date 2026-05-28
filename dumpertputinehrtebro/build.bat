@echo off
echo ============================================================
echo   Building dumpertputinehrtebro - Signature Dumper DLL
echo ============================================================
echo.

if not exist build mkdir build
cd build

cmake .. -G "Visual Studio 18 2026" -A x64
if %ERRORLEVEL% neq 0 (
    echo [!] CMake generation failed. Trying VS 2022...
    cmake .. -G "Visual Studio 17 2022" -A x64
)

cmake --build . --config Release

echo.
if exist bin\Release\dumpertputinehrtebro.dll (
    echo [+] Build successful!
    echo [+] DLL location: build\bin\Release\dumpertputinehrtebro.dll
) else (
    echo [-] Build may have failed. Check output above.
)

echo.
pause
