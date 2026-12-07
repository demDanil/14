@echo off
setlocal
cd /d "%~dp0"

for %%D in (1M 2M 3M 4M 5M) do (
    pushd "%%D"
    for %%F in (*.cpp) do (
        echo == %%D\%%F
        mpicxx -std=c++17 -O2 -Wall -Wextra "%%F" -o "%%~nF.exe"
        if errorlevel 1 (
            echo Compilation failed: %%D\%%F
            popd
            exit /b 1
        )
    )
    popd
)

echo OK: all programs built
