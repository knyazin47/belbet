@echo off
setlocal
cd /d "%~dp0" || exit /b 1
if not exist Belbet.sln goto fail
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto manual
set "VSROOT="
for /f "usebackq delims=" %%V in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%V"
if not defined VSROOT goto manual
call "%VSROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if errorlevel 1 goto fail
:manual
cd /d "%~dp0" || goto fail
where cl.exe >nul 2>nul || goto tools
where msbuild.exe >nul 2>nul || goto tools
echo [1/5] Build Belbet x64 Debug
msbuild Belbet.sln /t:Rebuild /p:Configuration=Debug /p:Platform=x64 /v:minimal /nologo || goto fail
echo [2/5] T-01
"build\x64\Debug\Roulette777Tests.exe" || goto fail
echo T-01 OK
if not exist "build\tests" mkdir "build\tests"
pushd "build\tests" || goto fail
echo [3/5] T-03 and T-04, T-05
cl /nologo /std:c++17 /EHsc /utf-8 /I"..\..\src" "..\..\tests\dice_test.cpp" "..\..\src\dice\dice.cpp" /Fedice_test.exe || goto compilefail
.\dice_test.exe || goto compilefail
cl /nologo /std:c++17 /EHsc /utf-8 /I"..\..\src" "..\..\tests\session_test.cpp" "..\..\src\session\session.cpp" /Fesession_test.exe || goto compilefail
.\session_test.exe || goto compilefail
echo [4/5] T-02 and T-06
cl /nologo /std:c++17 /EHsc /utf-8 /I"..\..\src" "..\..\tests\integration_test.cpp" "..\..\src\wallet\wallet.cpp" "..\..\src\roulette777\roulette777.cpp" "..\..\src\dice\dice.cpp" "..\..\src\session\session.cpp" /Feintegration_test.exe || goto compilefail
.\integration_test.exe || goto compilefail
echo [5/5] T-07 to T-09
cl /nologo /std:c++17 /EHsc /utf-8 /I"..\..\src" "..\..\tests\console_test.cpp" "..\..\src\console\console.cpp" "..\..\src\roulette777\roulette777.cpp" "..\..\src\wallet\wallet.cpp" "..\..\src\session\session.cpp" "..\..\src\dice\dice.cpp" /Feconsole_test.exe || goto compilefail
.\console_test.exe || goto compilefail
popd
echo T-01 to T-09 OK. Starting Belbet for manual tests.
"build\x64\Debug\Belbet.exe" || goto fail
pause
exit /b 0
:compilefail
popd
goto fail
:tools
echo Use x64 Native Tools Command Prompt for VS 2022 with MSVC v143 and Windows SDK installed.
:fail
echo Could not complete checks. Save the first error message.
pause
exit /b 1
