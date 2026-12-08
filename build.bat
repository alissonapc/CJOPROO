@echo off
REM ==================================================================
REM  Compila o jogo Faroleiro no Windows.
REM  Requisito: Raylib instalada com o instalador oficial em C:\raylib
REM  (https://raysan5.itch.io/raylib) - ele ja inclui o compilador
REM  w64devkit (g++).
REM ==================================================================

set RAYLIB=C:\raylib
set PATH=%RAYLIB%\w64devkit\bin;%PATH%

echo Compilando o Faroleiro...
g++ -std=c++17 -O2 -Wall -Wextra src\*.cpp -o Faroleiro.exe ^
    -I %RAYLIB%\raylib\src -L %RAYLIB%\raylib\src ^
    -lraylib -lopengl32 -lgdi32 -lwinmm

if %ERRORLEVEL% neq 0 (
    echo.
    echo ERRO na compilacao. Verifique se a Raylib esta instalada em %RAYLIB%.
    pause
    exit /b 1
)

echo Compilado com sucesso! Iniciando o jogo...
Faroleiro.exe
