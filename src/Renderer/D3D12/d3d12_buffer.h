#ifndef D3D12_BUFFER_H
#define D3D12_BUFFER_H

#include <Core/defines.h>
#include <D3D12/d3d12_defines.h>
#include <D3D12/d3d12_command_queue.h>

#include <Renderer/buffer.h>

//TODO: Placed resources, virtual resources.

struct texture2d;

//NOTE: Helper function to create commited resource buffers.
b8 d3d12_create_commited_buffer(ID3D12Device6* device, ID3D12Resource** resource, ui32 size, ui32 alignment, D3D12_HEAP_PROPERTIES* heap_prop, D3D12_RESOURCE_STATES initial_state);

//NOTE: Vertex buffers.
typedef struct d3d12_vertex_buffer {
	ID3D12Resource* resource;
	D3D12_VERTEX_BUFFER_VIEW view;
} d3d12_vertex_buffer;

b8 d3d12_vertex_buffer_init(renderer_device* device, renderer_buffer* buffer);
void d3d12_vertex_buffer_shutdown(renderer_buffer* buffer);

//NOTE: Index buffers.
typedef struct d3d12_index_buffer {
	ID3D12Resource* resource;
	D3D12_INDEX_BUFFER_VIEW view;
} d3d12_index_buffer;

b8 d3d12_index_buffer_init(renderer_device* device, renderer_buffer* buffer);
void d3d12_index_buffer_shutdown(renderer_buffer* buffer);

//NOTE: Upload buffers.
typedef struct d3d12_upload_buffer {
	ID3D12Resource* resource;
} d3d12_upload_buffer;

b8 d3d12_upload_buffer_init(renderer_device* device, renderer_buffer* buffer);
void d3d12_upload_buffer_shutdown(renderer_buffer* buffer);
i32 d3d12_upload_buffer_set(renderer_buffer* upload_buffer, void* data, ui32 size);

typedef struct d3d12_depth_buffer {
	ID3D12Resource* resource;
	D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle;
} d3d12_depth_buffer;

b8 d3d12_depth_buffer_init(renderer_device* device, depth_buffer* buffer);
void d3d12_depth_buffer_shutdown(depth_buffer* buffer);

//NOTE: Constant buffers.
typedef struct d3d12_constant_buffer {
	ID3D12Resource* resource;
	D3D12_CONSTANT_BUFFER_VIEW_DESC cbv;
	
	D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle;
	D3D12_GPU_DESCRIPTOR_HANDLE gpu_handle;
} d3d12_constant_buffer;

b8 d3d12_constant_buffer_init(renderer_device* device, renderer_buffer* buffer);
void d3d12_constant_buffer_shutdown(renderer_buffer* buffer);
i32 d3d12_constant_buffer_set(renderer_buffer* cb, void* data, ui32 size);

#endif
