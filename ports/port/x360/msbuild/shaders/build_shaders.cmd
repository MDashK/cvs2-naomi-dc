@echo off
rem Compiles gl1.hlsl to Xenos microcode headers with the XDK's fxc.exe (RXDK-360 ships it). Re-run after editing
rem gl1.hlsl: tools\x360\build.py does when the headers are older.
setlocal
set XDK=%RXDK360%
if "%XDK%"=="" set XDK=E:\RXDK-360
set HERE=%~dp0
"%XDK%\bin\win32\fxc.exe" /nologo /T vs_3_0 /E mainVS /Vn g_gl1VS /Fh "%HERE%gl1_vs.h" "%HERE%gl1.hlsl" || exit /b 1
"%XDK%\bin\win32\fxc.exe" /nologo /T ps_3_0 /E mainPS /Vn g_gl1PS /Fh "%HERE%gl1_ps.h" "%HERE%gl1.hlsl" || exit /b 1
echo Shaders compiled
