@echo off
echo Kompilowanie Mrocznego Szlaku...

g++ main.cpp src/game/*.cpp src/items/*.cpp src/characters/*.cpp -Iinclude -static -o MrocznySzlak.exe

if %errorlevel% neq 0 (
    echo.
    echo [BLAD KOMPILACJI] Cos poszlo nie tak. Sprawdz bledy powyzej.
) else (
    echo [SUKCES] Skompilowano poprawnie! 
    echo.
)