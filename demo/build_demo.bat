@echo off

::Set your own compiler path here(only msvc).
set msvcdir="C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\"

if not defined DevEnvDir call %msvcdir%vcvars64.bat >nul

pushd ..\bin\ 

if not exist demo_obj mkdir demo_obj 

set files="../demo/*.cpp"
set flags=/nologo /W4 /wd4505 /wd4100 /wd4127  /I"../src/"
set names=/Fedemo.exe /Fo"./demo_obj/"
set links=/link "cvas.lib"

IF "%1" == "release" (
	set flags=%flags% /O2 /DCV_RELEASE
) ELSE (
	set flags=%flags% /Zi /DCV_DEBUG
	set names=%names% /Fddemo.pdp
)

cl.exe %flags% %files% %names% %links%

popd

