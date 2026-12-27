@echo off
setlocal
pushd "%~dp0"

if not defined VSINSTALLDIR (
  if exist "C:\BuildTools\Common7\Tools\VsDevCmd.bat" (
    call "C:\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x64 >nul
  ) else (
    echo Visual Studio Build Tools not found at C:\BuildTools
    exit /b 2
  )
)

cl /nologo /std:c++17 /EHsc /W4 /utf-8 ^
  /I "..\reference_project\Source\FightArena" ^
  FightCoreTests.cpp ^
  "..\reference_project\Source\FightArena\Core\FightCore.cpp" ^
  /Fe:FightCoreTests.exe
if errorlevel 1 exit /b 1

FightCoreTests.exe
set RESULT=%ERRORLEVEL%
popd
exit /b %RESULT%
