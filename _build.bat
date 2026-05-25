@echo off
cd /d "I:\Kit Wizard\KitWizardAI"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64 > nul 2>&1
cmake -B build -G "Ninja" -DCMAKE_CXX_COMPILER=cl -DCMAKE_C_COMPILER=cl > cmake_out.txt 2>&1
echo EXIT:%errorlevel% >> cmake_out.txt
