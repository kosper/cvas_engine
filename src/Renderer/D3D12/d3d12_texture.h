#ifndef D3D12_TEXTURE_H
#define D3D12_TEXTURE_H

#include <Core/defines.h>
#include <D3D12/d3d12_defines.h>

#include <Renderer/texture.h>
#include <Renderer/renderer.h>

typedef struct d3d12_sampler {
	D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle;
	D3D12_GPU_DESCRIPTOR_HANDLE gpu_handle;
} d3d12_sampler;

b8 d3d12_sampler_init(sampler* s);
void d3d12_sampler_shutdown(sampler* s);

typedef struct d3d12_texture2d {
	ID3D12Resource* resource;

	D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle;
	D3D12_GPU_DESCRIPTOR_HANDLE gpu_handle;
} d3d12_texture2d;

b8 d3d12_texture2d_init(renderer_device* device, texture2d* tx);
void d3d12_texture2d_shutdown(texture2d* tx);

b8 d3d12_sampler_create(renderer_device* device, sampler* s);

#endif
