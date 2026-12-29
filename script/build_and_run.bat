@echo off
setlocal
cd /d "%~dp0.."
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
where cl >nul 2>nul
if not errorlevel 1 goto tools_ready
if not exist "%VSWHERE%" (
  echo Please run this script in an x64 Native Tools Command Prompt for Visual Studio.
  exit /b 1
)
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "COURSE_VS=%%i"
if not defined COURSE_VS exit /b 1
call "%COURSE_VS%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
set "PATH=%COURSE_VS%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;%PATH%"
:tools_ready
where cmake >nul 2>nul
if errorlevel 1 (
  echo CMake is not on PATH. Install the Visual Studio CMake component.
  exit /b 1
)
cmake -S . -B build-course -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release
if errorlevel 1 exit /b 1
cmake --build build-course
if errorlevel 1 exit /b 1
ctest --test-dir build-course --output-on-failure
exit /b %errorlevel%
