@echo off

if not exist "../shaders/hlsl/compiled" mkdir "../shaders/hlsl/compiled"

pushd "../shaders/hlsl"

fxc /T vs_5_1 /E VSMain /Fo "compiled/main_shader_vs.cso" main_shader_vs.hlsl 
fxc /T ps_5_1 /E PSMain /Fo "compiled/main_shader_ps.cso" main_shader_ps.hlsl 

popd
