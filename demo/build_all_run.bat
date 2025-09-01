@echo off

call ../build/cv_build.bat %1
call build_demo.bat %1
call ..\bin\demo.exe
