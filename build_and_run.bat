@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
if errorlevel 1 (
    echo [Error] Could not initialize Visual Studio 2022 Developer Command Prompt.
    echo You can also compile with g++: g++ -std=c++17 -O2 src\prims.cpp -o prims.exe
    exit /b 1
)

if not exist bin mkdir bin

echo Compiling all 4 C++17 programs...
cl /nologo /EHsc /std:c++17 /O2 /Fe:bin\prims.exe src\prims.cpp /Fo:bin\prims.obj
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++17 /O2 /Fe:bin\kruskals.exe src\kruskals.cpp /Fo:bin\kruskals.obj
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++17 /O2 /Fe:bin\coin_change.exe src\coin_change.cpp /Fo:bin\coin_change.obj
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++17 /O2 /Fe:bin\fibonacci.exe src\fibonacci.cpp /Fo:bin\fibonacci.obj
if errorlevel 1 exit /b 1

echo.
echo All 4 executables compiled successfully into bin\
echo.
bin\prims.exe > output\prims_output.txt
bin\kruskals.exe > output\kruskals_output.txt
bin\coin_change.exe > output\coin_change_output.txt
bin\fibonacci.exe > output\fibonacci_output.txt

echo === PRIM'S OUTPUT ===
type output\prims_output.txt
echo.
echo === KRUSKAL'S OUTPUT ===
type output\kruskals_output.txt
echo.
echo === COIN CHANGE OUTPUT ===
type output\coin_change_output.txt
echo.
echo === FIBONACCI OUTPUT ===
type output\fibonacci_output.txt
