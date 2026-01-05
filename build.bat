@echo off
REM Build script for JSON Serialization Library
REM This script compiles the library and demo application

echo ================================================
echo   Building JSON Serialization Library
echo ================================================
echo.

REM Check if clang is available
where clang >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo Using Clang compiler...
    clang -Wall -Wextra -std=c99 -I include src/meter_data.c src/json_serializer.c examples/demo_app.c -o demo.exe
    if %ERRORLEVEL% EQU 0 (
        echo Build successful!
        echo Executable: demo.exe
        goto :success
    ) else (
        echo Build failed!
        goto :error
    )
)

REM Check if cl (MSVC) is available
where cl >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo Using Microsoft C compiler...
    cl /W4 /I include src/meter_data.c src/json_serializer.c examples/demo_app.c /Fe:demo.exe
    if %ERRORLEVEL% EQU 0 (
        echo Build successful!
        echo Executable: demo.exe
        goto :success
    ) else (
        echo Build failed!
        goto :error
    )
)

REM No compiler found
echo ERROR: No C compiler found!
echo Please install one of the following:
echo   - Clang (recommended)
echo   - Microsoft Visual Studio (for cl.exe)
echo   - MinGW-w64 (for gcc)
goto :error

:success
echo.
echo ================================================
exit /b 0

:error
echo.
echo ================================================
exit /b 1
