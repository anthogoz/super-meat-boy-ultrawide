@echo off
rem Builds dinput8.dll into the "out" folder. Needs Visual Studio 2019 Build Tools (x86).
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars32.bat" >nul
cd /d "%~dp0"
if not exist out mkdir out
cl /nologo /O2 /MT /W3 /Brepro /D_CRT_SECURE_NO_WARNINGS proxy.c smbwide.c /LD /Fo:out\ /Fe:out\dinput8.dll /link /Brepro /DEF:proxy.def user32.lib
