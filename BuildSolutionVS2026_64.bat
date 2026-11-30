@echo off
setlocal

set "ROOT=%~dp0"
set "BUILD_DIR=%ROOT%build"
set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Debug"

if /I not "%CONFIG%"=="Debug" if /I not "%CONFIG%"=="Release" (
    echo [ERROR] Unknown configuration "%CONFIG%". Use Debug or Release.
    exit /b 1
)

where cmake >nul 2>nul
if errorlevel 1 (
    echo [ERROR] cmake was not found on PATH.
    exit /b 1
)

cmake --build "%BUILD_DIR%" --config %CONFIG% --parallel
if errorlevel 1 (
    echo.
    echo [ERROR] Build failed ^(%CONFIG%^).
    exit /b 1
)

echo.
echo Build succeeded: %BUILD_DIR%\Ecosystem\%CONFIG%\Ecosystem.exe
endlocal
exit /b 0
