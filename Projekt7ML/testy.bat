@echo off
cd /d "%~dp0"
..\mingw64\bin\g++ -std=c++17 testy.cpp Stone.cpp -o testy -I"..\SFML-3.1.0\include" -L"..\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system
if errorlevel 1 exit /b 1
.\testy.exe
