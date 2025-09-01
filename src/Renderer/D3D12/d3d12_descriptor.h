#ifndef D3D12_DESCRIPTOR_H
#define D3D12_DESCRIPTOR_H

#include <Core/defines.h>
#include <D3D12/d3d12_defines.h>
#include <D3D12/d3d12_device.h>

/*
 * NOTE: descriptor_heap will be used as a linear allocator. All the resources
 * will be allocated on the initialization process and resources wil be able
 * to reserve a descriptor linearly. All the resources will then be deallocated
 * on the shutdown or cleanup process.
*/

#define DEFAULT_CB_HEAP_SIZE 64
#define DEFAULT_SAMPLER_HEAP_SIZE 64

typedef struct d3d12_descriptor_heap {
	ID3D12DescriptorHeap* heap;
	ui32 heap_size;
	ui32 descriptor_size;
	ui32 available_descriptors;

	D3D12_CPU_DESCRIPTOR_HANDLE first_cpu_descriptor;
	D3D12_GPU_DESCRIPTOR_HANDLE first_gpu_descriptor;

	b8* free_descriptors;	
	b8 shader_visible;
} d3d12_descriptor_heap;

b8 d3d12_descriptor_heap_init(d3d12_device* device, d3d12_descriptor_heap* heap, ui32 size, D3D12_DESCRIPTOR_HEAP_TYPE type, b8 shader_visible);
void d3d12_descriptor_heap_shutdown(d3d12_descriptor_heap* heap);

i32 d3d12_descriptor_heap_allocate(d3d12_descriptor_heap* heap, D3D12_CPU_DESCRIPTOR_HANDLE* cpu_handle, D3D12_GPU_DESCRIPTOR_HANDLE* gpu_handle);
void d3d12_descriptor_heap_deallocate(d3d12_descriptor_heap* heap, D3D12_CPU_DESCRIPTOR_HANDLE handle);

typedef struct d3d12_memory {
	//TODO: this heap is not only for constant buffers but also for rtv's and uav's.
	d3d12_descriptor_heap cb_heap;
	d3d12_descriptor_heap sampler_heap;
	d3d12_descriptor_heap dsv_heap;
} d3d12_memory;

b8 d3d12_memory_init(renderer_device* device, renderer_memory* mm);
void d3d12_memory_shutdown(renderer_memory* nn);

b8 d3d12_get_buffer_handle(renderer_device* device, renderer_memory* mm, renderer_buffer* buffer);	
b8 d3d12_get_sampler_handle(renderer_memory* mm, sampler* s);	
b8 d3d12_get_texture2d_handle(renderer_device* device, renderer_memory* mm, texture2d* tx);
b8 d3d12_get_depth_stencil_handle(renderer_device* device, renderer_memory* mm, depth_buffer* buffer);

#endif
