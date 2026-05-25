@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
cd /d "I:\Kit Wizard\KitWizardAI"
cmake -B build -G "Visual Studio 17 2022" -A x64 -D CMAKE_SYSTEM_WINDOWS_SDK_VERSION=10.0.18362
if errorlevel 1 goto :end
cmake --build build --config Release --target KitWizardAI_VST3
:end
pause