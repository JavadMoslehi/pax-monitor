@echo off
setlocal
if not defined POS_ROOT set "POS_ROOT=%~dp0..\.."
if not defined POS_SWITCH set "POS_SWITCH=ecd"
if not defined POS_CONFIGURATION set "POS_CONFIGURATION=Release"
pushd "%POS_ROOT%" || exit /b 1
if not "%POS_CONFIGURATION%"=="Release" if not "%POS_CONFIGURATION%"=="Debug" exit /b 2
if not exist obj_Sxx_%POS_CONFIGURATION% mkdir obj_Sxx_%POS_CONFIGURATION%
nmake /nologo /f makefile POS_DEVICE=pax_monitor POS_SWITCH=%POS_SWITCH% POS_CONFIGURATION=%POS_CONFIGURATION% clean
if errorlevel 1 goto done
nmake /nologo /f makefile POS_DEVICE=pax_monitor POS_SWITCH=%POS_SWITCH% POS_CONFIGURATION=%POS_CONFIGURATION%
:done
set "rc=%errorlevel%"
popd
exit /b %rc%
