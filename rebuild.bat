@echo off
cd /d "I:\Kit Wizard\KitWizardAI"
if exist build rmdir /s /q build
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
cmake -B build -G "Visual Studio 17 2022" -A x64
echo CMake exit code: %errorlevel%
pause