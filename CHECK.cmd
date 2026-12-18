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
for %%C in (Debug Release) do (
    echo Building Belbet and BelbetTests - x64 %%C
    msbuild Belbet.sln /t:Rebuild /p:Configuration=%%C /p:Platform=x64 /v:minimal /nologo || goto fail
    "build\x64\%%C\BelbetTests.exe" || goto fail
)

echo Automated tests passed in Debug and Release.
echo Check the menu, games, history, reset and input errors manually.
choice /C YN /M "Start Belbet in Release mode"
if errorlevel 3 goto fail
if errorlevel 2 exit /b 0
if not errorlevel 1 exit /b 0
"build\x64\Release\Belbet.exe" || goto fail
pause
exit /b 0

:tools
echo Use x64 Native Tools Command Prompt for VS 2022 with MSVC v143 and Windows SDK installed.
:fail
echo Could not complete checks. Save the first error message.
pause
exit /b 1
