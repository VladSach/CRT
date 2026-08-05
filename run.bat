@echo off
setlocal EnableDelayedExpansion

pushd bin

if exist "%~dp0bin\result" @RD /S /Q "%~dp0bin\result"

mkdir result

robocopy "%~dp0assets\scenes" "%~dp0bin\scenes" ^
         /E /COPY:DATO /R:5 /W:5 /MT:8 2>&1 | findstr /i "ERROR"

echo Running Raytracer...
main.exe

REM Counts files in result directory
for /f %%A in ('dir "%~dp0bin\result" ^| find "File(s)"') do set cnt=%%A

REM If more then one file -> create gif
if %cnt% GTR 1 ffmpeg -i result\frame_%%04d.ppm result\animation.gif

popd
endlocal
