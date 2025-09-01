#ifndef D3D12_SHADER_H
#define D3D12_SHADER_H

#include <Core/defines.h>
#include <D3D12/d3d12_defines.h>

#include <Renderer/shader.h>

typedef struct d3d12_shader {
	ID3D12RootSignature* rs;
	ID3D12PipelineState* pso;	
} d3d12_shader;

b8 d3d12_shader_init(shader* ptr);
void d3d12_shader_shutdown(shader* ptr);

b8 d3d12_set_root_signature(renderer_device* device, shader* ptr, shader_uniform_layout* layout);
b8 d3d12_set_pipeline_state(renderer_device* device, shader* ptr, shader_pipeline_configuration* config);

#endif
