@echo off
g++ -std=c++11 -Wall main.cpp rota_urbana.cpp -o main
if %errorlevel% neq 0 (
    echo Erro na compilacao.
    pause
    exit /b 1
)
main.exe
pause
