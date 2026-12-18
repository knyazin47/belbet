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
where msbuild.exe >nul 2>nul || goto tools
echo Building Belbet - Release x64
msbuild Belbet.sln /t:Build /p:Configuration=Release /p:Platform=x64 /v:minimal /nologo || goto fail
"build\x64\Release\Belbet.exe" || goto fail
pause
exit /b 0

:tools
echo Install Desktop development with C++ and Windows SDK in Visual Studio Installer.
:fail
echo Could not build or start Belbet. Save the first error message.
pause
exit /b 1
