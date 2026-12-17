@echo off
setlocal
if not defined POS_ROOT set "POS_ROOT=%~dp0..\.."
if not defined POS_SWITCH set "POS_SWITCH=ecd"
if not defined POS_CONFIGURATION set "POS_CONFIGURATION=Debug"
pushd "%POS_ROOT%" || exit /b 1
if not exist obj_Sxx mkdir obj_Sxx
nmake /nologo /f makefile POS_DEVICE=pax_monitor POS_SWITCH=%POS_SWITCH% POS_CONFIGURATION=%POS_CONFIGURATION% clean
if errorlevel 1 goto done
nmake /nologo /f makefile POS_DEVICE=pax_monitor POS_SWITCH=%POS_SWITCH% POS_CONFIGURATION=%POS_CONFIGURATION%
:done
set "rc=%errorlevel%"
popd
exit /b %rc%
