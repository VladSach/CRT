@echo off
setlocal EnableDelayedExpansion

set CONFIG=%~1
if /I not "%CONFIG%"=="debug" if /I not "%CONFIG%"=="release" (
    set CONFIG=debug
)

set OUT_DIR=bin
set BUILD_DIR=build

set EXE_NAME=main

set INCLUDE_DIRS=/Isrc /Isrc/vendor
set SOURCE_FILES=src\main.cpp ^
    src\core\Scene.cpp ^
    src\core\filesystem.cpp ^
    src\core\Application.cpp ^
    src\renderer\accel.cpp ^
    src\renderer\KDtree.cpp ^
    src\renderer\renderer.cpp ^
    src\renderer\object\Camera.cpp ^
    src\renderer\raytracer\shading.cpp ^
    src\renderer\primitive\Triangle.cpp ^
    src\utility\serialize.cpp

if /I "%CONFIG%"=="debug" (
    echo Building in debug...
    set COMPILER_FLAGS=/EHsc /W4 /Z7 /std:c++17 /fsanitize=address
    set LINKER_FLAGS=/DEBUG:FULL /MANIFEST:EMBED
) else (
    echo Building in release...
    set COMPILER_FLAGS=/O2 /EHsc /std:c++17
    set LINKER_FLAGS=/DEBUG:NONE
)

if not exist %OUT_DIR% mkdir %OUT_DIR%
if not exist %BUILD_DIR% mkdir %BUILD_DIR%

REM Sets environment variable "VCROOT" to  Drive:\Path\To\VS\VC.
call tools\locateMSVC.bat
if errorlevel 1 exit /B %ERRORLEVEL%

REM Call vcvarsall.bat to set up environment variables
@call "%VCROOT%\Auxiliary\Build\vcvarsall.bat" x64 >nul

@cl %COMPILER_FLAGS% %INCLUDE_DIRS% /c ^
   %SOURCE_FILES% /Fo:build\ 2>&1 | findstr /i "error warning"

REM An empty string to hold the list of .obj files
set OBJ_FILES=

REM Add each .obj file to the list
for /R %BUILD_DIR% %%G in (*.obj) do (
    set OBJ_FILES=!OBJ_FILES! %%G
)

@link %LINKER_FLAGS% /OUT:%OUT_DIR%/%EXE_NAME%.exe ^
      %OBJ_FILES% 2>&1 | findstr /i "error warning"

if exist "%~dp0build\main.obj" del "%~dp0build\main.obj"
if exist "%~dp0build\renderer.obj" del "%~dp0build\renderer.obj"
if exist "%~dp0bin\main.ilk" del "%~dp0bin\main.ilk"
if exist "%~dp0bin\main.rdi" del "%~dp0bin\main.rdi"

if exist "%~dp0build" @RD /S /Q "%~dp0build"

endlocal
