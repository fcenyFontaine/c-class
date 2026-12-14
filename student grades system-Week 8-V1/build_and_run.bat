@echo off
rem ============================================================
rem  Build & Run script for the Student Grade System
rem  Double-click this file to compile src\*.cpp and run the program.
rem  If cl.exe is not in PATH yet, the script tries to find Visual
rem  Studio automatically and load its build environment.
rem ============================================================
setlocal
cd /d "%~dp0"

where cl >nul 2>nul
if not errorlevel 1 goto BUILD

set "VCVARS="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto TRY_FIXED
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALL=%%i"
if not defined VSINSTALL goto TRY_FIXED
if exist "%VSINSTALL%\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%VSINSTALL%\VC\Auxiliary\Build\vcvars64.bat"
if defined VCVARS goto LOAD_VC

:TRY_FIXED
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if defined VCVARS goto LOAD_VC
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
if defined VCVARS goto LOAD_VC
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
if defined VCVARS goto LOAD_VC
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if defined VCVARS goto LOAD_VC
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if not defined VCVARS goto NO_CL

:LOAD_VC
call "%VCVARS%" >nul 2>nul
where cl >nul 2>nul
if errorlevel 1 goto NO_CL

:BUILD
echo Building StudentGradeSystem ...
cl /nologo /EHsc /W3 src\*.cpp /Fe:StudentGradeSystem.exe
if errorlevel 1 goto FAIL

echo.
echo Build OK. Starting program ...
StudentGradeSystem.exe
echo.
pause
goto END

:NO_CL
echo.
echo [ERROR] cl.exe was not found and Visual Studio could not be located automatically.
echo         Option 1: open "x64 Native Tools Command Prompt for VS 2022" from the
echo                   Start menu, "cd" to this folder and run build_and_run.bat there.
echo         Option 2: add all files under src\ to a Visual Studio console project
echo                   and press Ctrl+F5.
echo.
pause
goto END

:FAIL
echo.
echo [ERROR] Build failed. Please check the messages above.
echo.
pause

:END
endlocal
