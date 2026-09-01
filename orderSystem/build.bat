@echo off
setlocal

echo Building Simple Order System with MinGW...

REM 如果 g++ 不在系统 PATH 里，可以在这里手动指定 MinGW 的 bin 路径
REM set PATH=C:\mingw64\bin;%PATH%

g++ -std=c++17 -Iinclude ^
    src\main.cpp ^
    src\orderSys\core\*.cpp ^
    src\orderSys\domain\*.cpp ^
    -o order_system.exe

if %errorlevel% neq 0 (
    echo.
    echo ========================================
    echo Build FAILED. Check errors above.
    echo ========================================
    pause
    exit /b %errorlevel%
)

echo.
echo ========================================
echo Build SUCCESS! Run order_system.exe
echo ========================================
pause