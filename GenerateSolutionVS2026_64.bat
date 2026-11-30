@echo off
setlocal

set "ROOT=%~dp0"
set "BUILD_DIR=%ROOT%build"

where cmake >nul 2>nul
if errorlevel 1 (
    echo [ERROR] cmake was not found on PATH.
    exit /b 1
)

cmake -S "%ROOT%." -B "%BUILD_DIR%" -G "Visual Studio 18 2026" -A x64
if errorlevel 1 (
    echo.
    echo [ERROR] CMake generation failed.
    exit /b 1
)

echo.
echo Solution generated in: %BUILD_DIR%
endlocal
exit /b 0
