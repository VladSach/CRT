@echo off

if not exist bin mkdir bin
if not exist build mkdir build

REM Sets environment variable "VCROOT" to  Drive:\Path\To\VS\VC.
call tools\locateMSVC.bat
if errorlevel 1 exit /B %ERRORLEVEL%

REM Call vcvarsall.bat to set up environment variables
@call "%VCROOT%\Auxiliary\Build\vcvarsall.bat" x64 >nul

cl /W4 /EHsc /Z7 /c /Isrc\ src\main.cpp src\renderer\renderer.cpp /Fo:build\
link /DEBUG:FULL /OUT:bin\main.exe build\main.obj build\renderer.obj

REM link /DEBUG:NONE /OUT:bin\main.exe main.obj renderer.obj

if exist "%~dp0build\main.obj" del "%~dp0build\main.obj"
if exist "%~dp0build\renderer.obj" del "%~dp0build\renderer.obj"
if exist "%~dp0bin\main.ilk" del "%~dp0bin\main.ilk"
if exist "%~dp0bin\main.rdi" del "%~dp0bin\main.rdi"

if exist "%~dp0build" @RD /S /Q "%~dp0build"
