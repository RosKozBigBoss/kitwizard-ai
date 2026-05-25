$vs="C:\Program Files\Microsoft Visual Studio\2022\Community"
$vcvars="$vs\VC\Auxiliary\Build\vcvarsall.bat"
$buildDir="I:\Kit Wizard\KitWizardAI\build"
$srcDir="I:\Kit Wizard\KitWizardAI"

# Run vcvarsall then cmake in same session
cmd /c " `"$vcvars`" x64 && cmake -B `"$buildDir`" -G `"Visual Studio 17 2022`" -A x64 -D CMAKE_SYSTEM_WINDOWS_SDK_VERSION=10.0.18362"