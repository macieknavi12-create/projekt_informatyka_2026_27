@echo off
cd /d "%~dp0"
"C:\Users\macie\Desktop\Nowy folder\mingw64\bin\g++.exe" -c main.cpp game.cpp -I"C:\Users\macie\Desktop\Nowy folder\SFML-3.1.0\include"
if errorlevel 1 goto koniec
"C:\Users\macie\Desktop\Nowy folder\mingw64\bin\g++.exe" main.o game.o -o sfml-app -L"C:\Users\macie\Desktop\Nowy folder\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system
if errorlevel 1 goto koniec
echo Kompilacja OK - uruchom sfml-app.exe
:koniec
pause
