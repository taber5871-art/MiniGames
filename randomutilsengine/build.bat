@echo off

cd %~dp0
set /p PRT="RESET BUILD FOLDER? Y OR N: "

IF /I "%PRT%"=="N" goto MAIN

rmdir /s /q build

:MAIN

set /p MSVCYN="GCC OR MSVC?: "

IF /I "%MSVCYN%"=="MSVC" goto MSVC

:GCC
cmake -B build -G "MinGW Makefiles" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
cmake --build build --config Release
cd..
copy /Y "%~dp0build\librandomutils.dll" "%~dp0randomutilsincludes.dll"
goto END

:MSVC
cmake -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
copy /Y "%~dp0build\Release\randomutils.dll" "%~dp0randomutilsincludes.dll"
:END

