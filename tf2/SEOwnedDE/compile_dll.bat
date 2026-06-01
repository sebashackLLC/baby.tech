@echo off
if exist "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
)
msbuild SEOwnedDE.sln /p:Configuration=Release /p:Platform=x64
if exist bin\Release\SEOwnedDE.dll (
    copy /y bin\Release\SEOwnedDE.dll bin\Release\baby.dll
    if not exist "C:\Users\imina\Documents\GitHub\baby.tech\tf2\SEOwnedDE\bin\Release" mkdir "C:\Users\imina\Documents\GitHub\baby.tech\tf2\SEOwnedDE\bin\Release"
    copy /y bin\Release\SEOwnedDE.dll "C:\Users\imina\Documents\GitHub\baby.tech\tf2\SEOwnedDE\bin\Release\SEOwnedDE.dll"
    copy /y bin\Release\SEOwnedDE.dll "C:\Users\imina\Documents\GitHub\baby.tech\tf2\SEOwnedDE\bin\Release\baby.dll"
)
if exist bin\ReleaseAVX2\SEOwnedDE.dll (
    copy /y bin\ReleaseAVX2\SEOwnedDE.dll bin\ReleaseAVX2\baby.dll
)
