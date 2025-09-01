@echo off

::Set your compiler here.
set msvcdir="C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\"

if not defined DevEnvDir call %msvcdir%vcvars64.bat >nul

if not exist ..\bin mkdir ..\bin
pushd ..\bin\ 

if not exist obj mkdir obj

set files= "../src/Core/*.cpp" ^
	   "../src/Platform/Windows/*.cpp" ^
	   "../src/DataStructures/*.cpp" ^
	   "../src/Math/*.cpp" ^
	   "../src/Renderer/*.cpp" ^
	   "../src/Renderer/D3D12/*.cpp" ^
	   "../src/Loaders/*.cpp"

set include_directories= /I "../src/" ^
			 /I "../src/Core/" ^
			 /I "../src/Platform" ^
			 /I "../src/Plarform/Windows" ^
			 /I "../src/DataStructures" ^
			 /I "../src/Math" ^
			 /I "../src/Renderer/" ^
			 /I "../src/Renderer/D3D12" ^
			 /I "../src/Loaders"

set links=/link user32.lib D3d12.lib Dxgi.lib dxguid.lib d3dcompiler.lib

set names=/Fo"./obj/" /Fecvas
set flags= /nologo /W4 /wd4514 /wd4710 /wd4127 /wd4668 /LD /DCVAS_EXPORT %include_directories%

IF "%1" == "release" (
	set flags=%flags% /O2 /DCV_RELEASE
) ELSE (
	set names=%names% /Fdcvas.pdb
	set flags=%flags% /Zi /DCV_DEBUG 
)

cl.exe %flags% %files% %names% %links% 

popd
