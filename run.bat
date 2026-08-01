@echo off
setlocal EnableDelayedExpansion

pushd bin

del *.ppm

echo Running Raytracer...
main.exe

popd
endlocal
