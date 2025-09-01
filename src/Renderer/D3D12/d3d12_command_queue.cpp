#include <D3D12/d3d12_command_queue.h>

#include <Core/logger.h>
#include <Platform/platform_utils.h>

//NOTE: Fence Functions.
b8 d3d12_fence_init(d3d12_device* device, d3d12_fence* fence) {
	if(device->device->CreateFence(0, D3D12_FENCE_FLAG_NONE, __uuidof(ID3D12Fence1), (void**)&fence->fence) != S_OK) {
		LOG_ERROR("D3D12: Could Not Create Fence.");
		return FALSE;
	}

	fence->fence_value = 0;
	fence->fence_event = CreateEvent(NULL, FALSE, FALSE, NULL);
	
	if(fence->fence_event == NULL) {
		LOG_ERROR("D3D12: Could Not Create Fence Event.");
		return FALSE;
	}

	return TRUE;
}

void d3d12_fence_shutdown(d3d12_fence* fence) {
	if(fence->fence != NULL)
		fence->fence->Release();

	return;
}

void d3d12_command_queue_flush(d3d12_command_queue* command_queue) {
	for(i32 i = 0; i < command_queue->list_count; i++) {
		d3d12_fence_signal(command_queue, &command_queue->fence);
		d3d12_fence_sync(&command_queue->fence);
	}

	return;
}

b8 d3d12_fence_signal(d3d12_command_queue* command_queue, d3d12_fence* fence) {
	++fence->fence_value;

	if(command_queue->command_queue->Signal(fence->fence, fence->fence_value) != S_OK) {
		LOG_ERROR("D3D12: Could Not Signal Command Queue.");
		return FALSE;
	}

	return TRUE;
}

void d3d12_fence_sync(d3d12_fence* fence) {
	if(fence->fence->GetCompletedValue() < fence->fence_value) {
		fence->fence->SetEventOnCompletion(fence->fence_value, fence->fence_event);
		WaitForSingleObject(fence->fence_event, INFINITE);
	}

	return;
}

//NOTE: Command List Functions.
b8 d3d12_command_list_init(d3d12_device* device, d3d12_command_list* command_list, D3D12_COMMAND_LIST_TYPE type) {
	if(device->device->CreateCommandAllocator(type, __uuidof(ID3D12CommandAllocator), (void**)&(command_list->allocator)) != S_OK) {
		LOG_ERROR("D3D12: Could Not Create Command Allocator.");
		return FALSE;
	}

	if(device->device->CreateCommandList1(0, type, D3D12_COMMAND_LIST_FLAG_NONE, __uuidof(ID3D12GraphicsCommandList), (void**)&(command_list->list)) != S_OK) {
		LOG_ERROR("D3D12: Could Not Create Command List.");
		return FALSE;
	}

	return TRUE;
}

void d3d12_command_list_shutdown(d3d12_command_list* command_list) {
	if(command_list->allocator != NULL)
		command_list->allocator->Release();

	if(command_list->list != NULL)
		command_list->list->Release();

	return;
}

void d3d12_command_list_reset(d3d12_command_list* command_list) {
	command_list->allocator->Reset();
	command_list->list->Reset(command_list->allocator, NULL);

	return;
}

//NOTE: Command Queue Functions.
b8 d3d12_command_queue_init(d3d12_device* device, d3d12_command_queue* command_queue, D3D12_COMMAND_LIST_TYPE type, i32 num_of_lists) {
	D3D12_COMMAND_QUEUE_DESC cq_desc;
	cq_desc.Type = type;
	cq_desc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_HIGH;
	cq_desc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
	cq_desc.NodeMask = 0;

	if(device->device->CreateCommandQueue(&cq_desc, __uuidof(ID3D12CommandQueue), (void**)&command_queue->command_queue) != S_OK) {
		LOG_ERROR("D3D12: Could Not Create Command Queue.");
		return FALSE;
	}

	//NOTE: Initialize Command Lists.
	command_queue->command_lists = (d3d12_command_list*)platform_allocate(sizeof(d3d12_command_list) * num_of_lists, TRUE); 

	if(command_queue->command_lists == NULL) {
		LOG_ERROR("Platform: Could Not allocate memory for command lists.");
		return FALSE;
	}

	command_queue->list_count = num_of_lists;

	for(i32 i = 0; i < num_of_lists; ++i ) 
		d3d12_command_list_init(device, &command_queue->command_lists[i], type);

	//NOTE: Initialize Fence.
	if(d3d12_fence_init(device, &command_queue->fence) == FALSE)
		return FALSE;

	return TRUE;
}

void d3d12_command_queue_shutdown(d3d12_command_queue* command_queue) {
	d3d12_command_queue_flush(command_queue);
	d3d12_fence_shutdown(&command_queue->fence);

	if(command_queue->command_lists != NULL) {
		for(i32 i = 0; i < command_queue->list_count; ++i)
			d3d12_command_list_shutdown(&command_queue->command_lists[i]);

		platform_free(command_queue->command_lists, sizeof(d3d12_command_list) * command_queue->list_count, TRUE);	
	}

	if(command_queue->command_queue != NULL)
		command_queue->command_queue->Release();

	return;
}

void d3d12_command_list_execute(d3d12_command_queue* command_queue, d3d12_command_list* command_list) {
	command_list->list->Close();

	ID3D12CommandList* const command_lists[] = { 
		command_list->list
	};
       
	command_queue->command_queue->ExecuteCommandLists(1, &command_lists[0]);

	d3d12_fence_signal(command_queue, &command_queue->fence);	

	return;
}
