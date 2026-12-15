@echo off
setlocal
cd /d "%~dp0.." || exit /b 1
if not exist "Belbet.sln" goto wrongfolder
if not exist "src\session\session.cpp" goto missing
if not exist "src\session\session.h" goto missing
if not exist "tests\session_test.cpp" goto missing
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto manual
set "VSROOT="
for /f "usebackq delims=" %%V in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%V"
if not defined VSROOT goto manual
call "%VSROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if errorlevel 1 goto manual
:manual
where cl.exe >nul 2>nul
if errorlevel 1 goto compiler
cd /d "%~dp0.." || exit /b 1
if not exist "build\session-test" mkdir "build\session-test"
pushd "build\session-test" || goto failed
cl /nologo /std:c++17 /EHsc /utf-8 /W4 /I"..\..\src" "..\..\tests\session_test.cpp" "..\..\src\session\session.cpp" /Fesession_test.exe
if errorlevel 1 goto buildfailed
session_test.exe
if errorlevel 1 goto testfailed
popd
pause
exit /b 0
:wrongfolder
echo Run tests\run_session_test.cmd from the Belbet checkout.
goto failed
:missing
echo Check src\session\session.h, src\session\session.cpp and tests\session_test.cpp.
goto failed
:compiler
echo Open x64 Native Tools Command Prompt for VS 2022 and run this file there.
echo If cl.exe is missing, install Desktop development with C++ in Visual Studio Installer.
goto failed
:buildfailed
echo BUILD FAILED. See the first compiler error above.
:testfailed
popd
:failed
pause
exit /b 1
