@echo off
setlocal enabledelayedexpansion

echo Building Simple Order System with MinGW...

REM 如果 g++ 不在系统 PATH 里，可以在这里手动指定 MinGW 的 bin 路径
REM set PATH=C:\mingw64\bin;%PATH%

REM 收集 src 下所有 .cpp（递归，自动跳过空目录）
set SOURCES=src\main.cpp
for /r "src\orderSys" %%f in (*.cpp) do (
    set SOURCES=!SOURCES! "%%f"
)

g++ -std=c++17 -Iinclude %SOURCES% -o order_system.exe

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