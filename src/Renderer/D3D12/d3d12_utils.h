#ifndef D3D12_UTIlS_H
#define D3D12_UTIlS_H

#include <Renderer/shader.h>

//NOTE: Translate functions from platform agnostic to platform internal.
D3D12_SHADER_VISIBILITY d3d12_translate_visibility(enum UNIFORM_SHADER_VISIBILITY visibility);
D3D12_ROOT_PARAMETER_TYPE d3d12_translate_parameter(enum UNIFORM_TYPE type);
D3D12_DESCRIPTOR_RANGE_TYPE d3d12_translate_descriptor_range(enum UNIFORM_TYPE type);
D3D12_FILL_MODE d3d12_translate_fill_mode(enum SHADER_FILL_MODE mode);
D3D12_CULL_MODE d3d12_translate_cull_mode(enum SHADER_CULL_MODE mode);
D3D12_CULL_MODE d3d12_translate_cull_mode(enum SHADER_CULL_MODE mode);
D3D12_PRIMITIVE_TOPOLOGY_TYPE d3d12_translate_shader_topology(enum SHADER_TOPOLOGY topology);     
DXGI_FORMAT d3d12_translate_renderer_format(enum RENDERER_FORMAT format); 

#endif
