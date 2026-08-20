@echo off
setlocal EnableDelayedExpansion

REM Sets environment variable "VCROOT" to  Drive:\Path\To\VS\VC.
call tools\locateMSVC.bat
if errorlevel 1 exit /B %ERRORLEVEL%

set /p MSVC_VERSION=<"%VCROOT%\Auxiliary\Build\Microsoft.VCToolsVersion.default.txt"

pushd bin

if exist "%~dp0bin\result" @RD /S /Q "%~dp0bin\result"

mkdir result

robocopy "%~dp0assets\scenes" "%~dp0bin\scenes" ^
         /E /COPY:DATO /R:5 /W:5 /MT:8 2>&1 | findstr /i "ERROR"


REM Needed for ASan
robocopy "%VCROOT%\Tools\MSVC\%MSVC_VERSION%\bin\Hostx64\x64" "%~dp0bin" ^
          clang_rt.asan_dynamic-x86_64.dll /mt 2>&1 | findstr /i "ERROR"

set "startTime=%time: =0%"

echo Running Raytracer...
crt.exe "scenes/demo/demo.crtscene" 24

set "endTime=%time: =0%"

set "end=!endTime:%time:~8,1%=%%100)*100+1!" & set "start=!startTime:%time:~8,1%=%%100)*100+1!"

set /A "elap=((((10!end:%time:~2,1%=%%100)*60+1!%%100)-((((10!start:%time:~2,1%=%%100)*60+1!%%100), elap-=(elap>>31)*24*60*60*100"
set /A "cc=elap%%100+100,elap/=100,ss=elap%%60+100,elap/=60,mm=elap%%60+100,hh=elap/60+100"
set "elapsed=%hh:~1%%time:~2,1%%mm:~1%%time:~2,1%%ss:~1%%time:~8,1%%cc:~1%"

call %~dp0tools\notify.bat ^
    "Chaos Ray Tracer" ^
    "CRT is done \o/" ^
    "Hey, Your image took !elapsed! to render"

REM Counts files in result directory
for /f %%A in ('dir "%~dp0bin\result" ^| find "File(s)"') do set cnt=%%A

REM If more then one file -> create mp4
if !cnt! GTR 1 ffmpeg -i result\frame_%%04d.ppm result\animation.mp4

popd
endlocal
