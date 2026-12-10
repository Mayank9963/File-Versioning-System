@echo off
REM Build with MinGW g++ (C++17)
g++ -std=c++17 -O2 -Wall main.cpp -o my_program.exe
echo Compiled to my_program.exe
