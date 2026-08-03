@echo off
setlocal EnableDelayedExpansion

pushd bin

if exist "%~dp0bin\result" @RD /S /Q "%~dp0bin\result"

mkdir result

echo Running Raytracer...
main.exe

REM Counts files in current directory
for /f %%A in ('dir ^| find "File(s)"') do set cnt=%%A

REM If more then one file -> create gif
if %cnt% GTR 1 ffmpeg -i result\frame_%%04d.ppm result\animation.gif

popd
endlocal
