#include <D3D12/d3d12_descriptor.h>

#include <Platform/platform_utils.h>
#include <Core/logger.h>

#include <D3D12/d3d12_device.h>
#include <D3D12/d3d12_buffer.h>
#include <D3D12/d3d12_texture.h>

b8 d3d12_descriptor_heap_init(d3d12_device* device, d3d12_descriptor_heap* heap, ui32 size, D3D12_DESCRIPTOR_HEAP_TYPE type, b8 shader_visible) {
	D3D12_DESCRIPTOR_HEAP_DESC desc = {};
	desc.Type = type;
	desc.NumDescriptors = size;
	desc.Flags = (shader_visible == TRUE) ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE : D3D12_DESCRIPTOR_HEAP_FLAG_NONE;	
	desc.NodeMask = 0;

	heap->heap_size = size;
	heap->descriptor_size = device->device->GetDescriptorHandleIncrementSize(type);
	heap->available_descriptors = size;
	heap->free_descriptors = (b8*)platform_allocate(sizeof(b8) * size, TRUE);

	if(heap->free_descriptors == NULL) {
		LOG_ERROR("Platform: Could not allocate memory for available descriptors array.");
		return FALSE;
	}

	heap->shader_visible = shader_visible;

	if(device->device->CreateDescriptorHeap(&desc, __uuidof(ID3D12DescriptorHeap), (void**)&heap->heap) != S_OK) {
		LOG_ERROR("D3D12: Could Not Create Descriptor Heap.");
		return FALSE;
	}

	heap->first_cpu_descriptor = heap->heap->GetCPUDescriptorHandleForHeapStart();
	
	if(heap->shader_visible == TRUE)
		heap->first_gpu_descriptor = heap->heap->GetGPUDescriptorHandleForHeapStart();

	//NOTE: Set every descriptor as empty.
	for(ui32 i = 0; i < size; ++i)
		heap->free_descriptors[i] = TRUE;

	return TRUE;
}

void d3d12_descriptor_heap_shutdown(d3d12_descriptor_heap* heap) {
	if(heap != NULL) {
		if(heap->heap != NULL)
			heap->heap->Release();

		if(heap->free_descriptors != NULL)
			platform_free(heap->free_descriptors, sizeof(b8) * heap->heap_size, TRUE);
	}

	return;
}

i32 d3d12_descriptor_heap_allocate(d3d12_descriptor_heap* heap, D3D12_CPU_DESCRIPTOR_HANDLE* cpu_handle, D3D12_GPU_DESCRIPTOR_HANDLE* gpu_handle) {
	cpu_handle->ptr = NULL;

	if(heap->shader_visible == TRUE) {
		gpu_handle->ptr = NULL;
	}

	if(heap->available_descriptors <= 0) {
		LOG_WARNING("D3D12 Descriptor Heap: Every descriptor is used.");
		return INVALID_RESOURCE_HANDLE;
	}

	for(ui32 i = 0; i < heap->heap_size; ++i) {
		if(heap->free_descriptors[i] == TRUE) {
			heap->free_descriptors[i] = FALSE;
			--heap->available_descriptors;
			i32 index = i * heap->descriptor_size;
			cpu_handle->ptr = heap->first_cpu_descriptor.ptr + index;
		
			if(heap->shader_visible == TRUE) {
				gpu_handle->ptr = heap->first_gpu_descriptor.ptr + index;
			}

			//NOTE: I is the handle id for now.
			return i;
		}	
	}

	//Note: This should be unreachable.
	return INVALID_RESOURCE_HANDLE;
}

void d3d12_descriptor_heap_deallocate(d3d12_descriptor_heap* heap, D3D12_CPU_DESCRIPTOR_HANDLE handle) {
	ui32 index_in_array = (ui32)(handle.ptr - heap->first_cpu_descriptor.ptr)/heap->descriptor_size;
	
	if(index_in_array >= heap->heap_size || index_in_array < 0) {
		LOG_WARNING("D3D12 Descriptor Heap: This handle does not exist.");
		return;
	}

	if(handle.ptr != (heap->first_cpu_descriptor.ptr + index_in_array * heap->descriptor_size)) {
		LOG_WARNING("D3D12 Descriptor Heap: This handle does not exist.");
		return;
	}

	++heap->available_descriptors;
	heap->free_descriptors[index_in_array] = TRUE;

	return;
}

b8 d3d12_memory_init(renderer_device* device, renderer_memory* mm) {
	mm->internal = platform_allocate(sizeof(d3d12_memory), TRUE);

	if(mm->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for d3d12 memory.");
		return FALSE;
	}

	d3d12_memory* imm = (d3d12_memory*)mm->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;

	if(d3d12_descriptor_heap_init(idevice, &imm->cb_heap, DEFAULT_CB_HEAP_SIZE, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, TRUE) == FALSE) {
		LOG_ERROR("D3D12: Could not create heap for constant buffers.");
		return FALSE;
	}

	if(d3d12_descriptor_heap_init(idevice, &imm->sampler_heap, DEFAULT_SAMPLER_HEAP_SIZE, D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER, TRUE) == FALSE) {
		LOG_ERROR("D3D12: Could not create heap for Samplers.");
		return FALSE;
	}

	//TODO: Configure
	if(d3d12_descriptor_heap_init(idevice, &imm->dsv_heap, 1, D3D12_DESCRIPTOR_HEAP_TYPE_DSV, FALSE) == FALSE) {
		LOG_ERROR("D3D12: Could not create heap for depth buffers.");
		return FALSE;
	}

	LOG_NOTICE("D3D12: Context Initialized!");

	return TRUE;
}

void d3d12_memory_shutdown(renderer_memory* mm) {
	d3d12_memory* imm = (d3d12_memory*)mm->internal;

	if(imm != NULL) {
		d3d12_descriptor_heap_shutdown(&imm->cb_heap);
		d3d12_descriptor_heap_shutdown(&imm->sampler_heap);
		d3d12_descriptor_heap_shutdown(&imm->dsv_heap);

		platform_free(imm, sizeof(d3d12_memory), TRUE);
	}

	LOG_NOTICE("D3D12: Context Shutdown!");

	return;
}

b8 d3d12_get_buffer_handle(renderer_device* device, renderer_memory* mm, renderer_buffer* buffer) {
	d3d12_constant_buffer* icb = (d3d12_constant_buffer*)buffer->internal;
	d3d12_memory* imm = (d3d12_memory*)mm->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;

	//TODO: Save handle to resource. 
	if(d3d12_descriptor_heap_allocate(&imm->cb_heap, &icb->cpu_handle, &icb->gpu_handle) == INVALID_RESOURCE_HANDLE) {
		LOG_ERROR("D3D12: Could not allocate handles for cb.");
		return FALSE;
	}

	icb->cbv.BufferLocation = icb->resource->GetGPUVirtualAddress();
	icb->cbv.SizeInBytes = buffer->size;

	idevice->device->CreateConstantBufferView(&icb->cbv, icb->cpu_handle);

	return TRUE;
}

b8 d3d12_get_sampler_handle(renderer_memory* mm, sampler* s) {
	d3d12_memory* imm = (d3d12_memory*)mm->internal;
	d3d12_sampler* isampler = (d3d12_sampler*)s->internal;

	s->handle = d3d12_descriptor_heap_allocate(&imm->sampler_heap, &isampler->cpu_handle, &isampler->gpu_handle);

	if(s->handle == INVALID_RESOURCE_HANDLE) {
		LOG_ERROR("D3D12: Could not allocate handle for sampler.");
		return FALSE;
	}

	return TRUE;
}

b8 d3d12_get_texture2d_handle(renderer_device* device, renderer_memory* mm, texture2d* tx) {
	d3d12_texture2d* itx = (d3d12_texture2d*)tx->internal;
	d3d12_memory* imm = (d3d12_memory*)mm->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;

	tx->thandle = d3d12_descriptor_heap_allocate(&imm->cb_heap, &itx->cpu_handle, &itx->gpu_handle);

	if(tx->thandle == INVALID_RESOURCE_HANDLE) {
		LOG_ERROR("D3D12: Could not allocate handle for texture.");
		return FALSE;
	}

	D3D12_SHADER_RESOURCE_VIEW_DESC srv_desc= {0};
	srv_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	srv_desc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
	srv_desc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
	srv_desc.Texture2D.MipLevels = 1;
	srv_desc.Texture2D.MostDetailedMip = 0;
	srv_desc.Texture2D.PlaneSlice = 0;
	srv_desc.Texture2D.ResourceMinLODClamp = 0.0f;

	idevice->device->CreateShaderResourceView(itx->resource, &srv_desc, itx->cpu_handle);

	return TRUE;
}

b8 d3d12_get_depth_stencil_handle(renderer_device* device, renderer_memory* mm, depth_buffer* buffer) {
	d3d12_depth_buffer* idb = (d3d12_depth_buffer*)buffer->internal;
	d3d12_memory* imm = (d3d12_memory*)mm->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;

	//TODO: Save handle to resource. 
	if(d3d12_descriptor_heap_allocate(&imm->dsv_heap, &idb->cpu_handle, NULL) == INVALID_RESOURCE_HANDLE) {
		LOG_ERROR("D3D12: Could not allocate handles for cb.");
		return FALSE;
	}

	D3D12_DEPTH_STENCIL_VIEW_DESC desc = {0};

	desc.Format = DXGI_FORMAT_D32_FLOAT;
	desc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
	//desc.Flags = 0;
	idevice->device->CreateDepthStencilView(idb->resource, &desc, idb->cpu_handle);
	
	return TRUE;
}
