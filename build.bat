@echo off
echo Building Rody&apos;s Angelica Editor...
if exist build rmdir /s /q build
mkdir build
cd build

REM Try MSVC first, then MinGW
cmake .. -G "Visual Studio 17 2022" -A x64 || cmake .. -G "MinGW Makefiles"
if %ERRORLEVEL% neq 0 (
  echo CMake failed. Install CMake/Qt6.
  pause
  exit /b 1
)

cmake --build . --config Release
if %ERRORLEVEL% neq 0 (
  echo Build failed.
  pause
  exit /b 1
)

REM Copy exe to root
copy Release\AngelicaEditor.exe ..\AngelicaEditor.exe
echo Built! Run AngelicaEditor.exe (test with sample.ang)
pause

