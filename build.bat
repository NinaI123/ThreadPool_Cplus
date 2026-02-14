@echo off
REM Build script for Thread Pool project on Windows

echo === Thread Pool Build Script ===
echo.

REM Check for MinGW g++
where g++ >nul 2>&1
if %ERRORLEVEL% == 0 (
    echo Found g++ compiler
    echo Compiling with g++...
    g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o threadpool.exe
    if %ERRORLEVEL% == 0 (
        echo.
        echo Build successful! Running program...
        echo.
        threadpool.exe
    ) else (
        echo Build failed!
    )
    goto :end
)

REM Check for MSVC cl
where cl >nul 2>&1
if %ERRORLEVEL% == 0 (
    echo Found MSVC compiler
    echo Compiling with cl...
    cl /std:c++17 /O2 /EHsc /Fe:threadpool.exe main.cpp
    if %ERRORLEVEL% == 0 (
        echo.
        echo Build successful! Running program...
        echo.
        threadpool.exe
    ) else (
        echo Build failed!
    )
    goto :end
)

REM No compiler found
echo ERROR: No C++ compiler found!
echo.
echo Please install one of the following:
echo   1. MinGW-w64 (provides g++)
echo   2. Visual Studio Build Tools (provides cl)
echo   3. Or use CMake with: mkdir build ^&^& cd build ^&^& cmake .. ^&^& cmake --build .
echo.

:end
pause
