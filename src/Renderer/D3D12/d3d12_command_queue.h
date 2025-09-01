#ifndef D3D12_COMMAND_QUEUE_H
#define D3D12_COMMAND_QUEUE_H

#include <Core/defines.h>
#include <D3D12/d3d12_defines.h>
#include <D3D12/d3d12_device.h>

typedef struct d3d12_fence {
	ID3D12Fence1* fence;
	HANDLE fence_event;	
	i32 fence_value;
} d3d12_fence;

typedef struct d3d12_command_list {
	ID3D12CommandAllocator* allocator;
	ID3D12GraphicsCommandList* list;
} d3d12_command_list;

typedef struct d3d12_command_queue {
	ID3D12CommandQueue* command_queue;
	d3d12_command_list* command_lists;
	d3d12_fence fence;
	i32 list_count;
} d3d12_command_queue;

//NOTE: Fence Functions.
b8 d3d12_fence_init(d3d12_device* device, d3d12_fence* fence);
void d3d12_fence_shutdown(d3d12_fence* fence);

b8 d3d12_fence_signal(d3d12_command_queue* command_queue, d3d12_fence* fence);
void d3d12_fence_sync(d3d12_fence* fence);

//TODO: start recording-stop recording functions
//NOTE: Command List Functions.
b8 d3d12_command_list_init(d3d12_device* device, d3d12_command_list* command_list, D3D12_COMMAND_LIST_TYPE type);
void d3d12_command_list_shutdown(d3d12_command_list* command_list);
void d3d12_command_list_reset(d3d12_command_list* command_list);

//NOTE: Command Queue Functions.
b8 d3d12_command_queue_init(d3d12_device* device, d3d12_command_queue* command_queue, D3D12_COMMAND_LIST_TYPE type, i32 num_of_lists);
void d3d12_command_queue_shutdown(d3d12_command_queue* command_queue);
void d3d12_command_queue_flush(d3d12_command_queue* command_queue);
void d3d12_command_list_execute(d3d12_command_queue* command_queue, d3d12_command_list* command_list);

#endif
