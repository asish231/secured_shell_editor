@echo off
echo ========================================
echo   Secure File Management System
echo   Build Script
echo ========================================
echo.

echo Compiling all modules...
g++ main.cpp auth.cpp filesystem.cpp editor.cpp shell.cpp -o filemanager.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Compilation successful!
    echo Executable created: filemanager.exe
    echo.
    echo Starting application...
    echo ========================================
    echo.
    filemanager.exe
) else (
    echo.
    echo Compilation failed!
    echo Please check for errors above.
    pause
)
