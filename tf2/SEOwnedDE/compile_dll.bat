@echo off
echo [baby.tech] Compiling from development workspace...
echo.

:: Set up MSVC environment
if exist "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
)

:: Always build from the DEVELOPMENT workspace (Desktop\a\SEOwnedDE-x64) to avoid stale source
set "DEV_DIR=C:\Users\imina\Desktop\a\SEOwnedDE-x64"
pushd "%DEV_DIR%"
msbuild SEOwnedDE.sln /p:Configuration=Release /p:Platform=x64
popd

:: Copy the freshly built DLL from the dev workspace to this repo's bin folder
if not exist "bin\Release" mkdir "bin\Release"

if exist "%DEV_DIR%\bin\Release\SEOwnedDE.dll" (
    copy /y "%DEV_DIR%\bin\Release\SEOwnedDE.dll" "bin\Release\SEOwnedDE.dll"
    copy /y "%DEV_DIR%\bin\Release\SEOwnedDE.dll" "bin\Release\baby.dll"
    echo.
    echo [baby.tech] Build successful! DLL copied to bin\Release\
) else (
    echo.
    echo [baby.tech] ERROR: Build failed or DLL not found at %DEV_DIR%\bin\Release\SEOwnedDE.dll
)
