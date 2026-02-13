@echo off
cd ..
cd Build
cmake -DCMAKE_BUILD_TYPE=Debug -B Debug -G Ninja ..
cd Debug
ninja QraftLauncher
cd Bin
@REM C:/App/Qt/5.15.2/mingw81_64/bin/windeployqt.exe QraftLauncher.exe
cd ../../..
pause