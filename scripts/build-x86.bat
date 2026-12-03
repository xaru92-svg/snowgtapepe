@echo off
setlocal
cmake -S . -B build -A Win32
if errorlevel 1 exit /b 1
cmake --build build --config Release --parallel
if errorlevel 1 exit /b 1
echo.
echo Build complete. Expected output: build\Release\WinterCore.asi
endlocal
