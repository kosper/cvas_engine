#include <D3D12/d3d12_buffer.h>
#include <D3D12/d3d12_swapchain.h>

#include <Core/cv_string.h>
#include <Core/cv_assert.h>
#include <Core/logger.h>

#include <Platform/platform_utils.h>
#include <Math/math_utils.h>

#define D3D12_BUFFER_INVALID_POSITION -1

b8 d3d12_create_commited_buffer(ID3D12Device6* device, ID3D12Resource** resource, ui32 size, ui32 alignment, D3D12_HEAP_PROPERTIES* heap_properties, D3D12_RESOURCE_STATES initial_state) {
	D3D12_RESOURCE_DESC description = {0};	

	description.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
	description.Alignment = alignment;
	description.Width = size;
	description.Height = 1;
	description.DepthOrArraySize = 1;
	description.MipLevels = 1;
	description.Format = DXGI_FORMAT_UNKNOWN;
	description.SampleDesc.Count = 1;
	description.SampleDesc.Quality = 0;
	description.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	description.Flags = D3D12_RESOURCE_FLAG_NONE;

	if(device->CreateCommittedResource(heap_properties, D3D12_HEAP_FLAG_NONE, &description, initial_state, NULL, __uuidof(ID3D12Resource), (void**)resource) != S_OK) {
		LOG_ERROR("D3D12: Could Not Create Commited Resource.");
		return FALSE;
	}

	return TRUE;
}

b8 d3d12_vertex_buffer_init(renderer_device* device, renderer_buffer* buffer) {
	buffer->internal = platform_allocate(sizeof(d3d12_vertex_buffer), TRUE); 

	if(buffer->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for vertex buffer.");
		return FALSE;
	}

	d3d12_device* idevice = (d3d12_device*)device->internal;
	d3d12_vertex_buffer* ibuffer = (d3d12_vertex_buffer*)buffer->internal;

	D3D12_HEAP_PROPERTIES heap_properties = {0};

	heap_properties.Type = D3D12_HEAP_TYPE_DEFAULT;
	heap_properties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heap_properties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
	heap_properties.CreationNodeMask = 1;
	heap_properties.VisibleNodeMask = 1;

	if(d3d12_create_commited_buffer(idevice->device, &ibuffer->resource, buffer->size, 0, &heap_properties, D3D12_RESOURCE_STATE_COPY_DEST) == FALSE) {
		LOG_ERROR("D3D12: Could Not Create Commited Resource For Vertex Buffer.");
		return FALSE;
	}

	ibuffer->view.BufferLocation = ibuffer->resource->GetGPUVirtualAddress();
	ibuffer->view.SizeInBytes = buffer->size;
	ibuffer->view.StrideInBytes = buffer->stride;

	return TRUE;
}

void d3d12_vertex_buffer_shutdown(renderer_buffer* buffer) {
	d3d12_vertex_buffer* ibuffer = (d3d12_vertex_buffer*)buffer->internal;

	if(ibuffer != NULL) {
		if(ibuffer->resource != NULL)
			ibuffer->resource->Release();

		platform_free(ibuffer, sizeof(d3d12_vertex_buffer), TRUE);
	}

	return;
}

b8 d3d12_index_buffer_init(renderer_device* device, renderer_buffer* buffer) {
	buffer->internal = platform_allocate(sizeof(d3d12_index_buffer), TRUE); 

	if(buffer->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for index buffer.");
		return FALSE;
	}

	d3d12_device* idevice = (d3d12_device*)device->internal;
	d3d12_index_buffer* ibuffer = (d3d12_index_buffer*)buffer->internal;

	D3D12_HEAP_PROPERTIES heap_properties = {0};

	heap_properties.Type = D3D12_HEAP_TYPE_DEFAULT;
	heap_properties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heap_properties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
	heap_properties.CreationNodeMask = 1;
	heap_properties.VisibleNodeMask = 1;

	if(d3d12_create_commited_buffer(idevice->device, &ibuffer->resource, buffer->size, 0, &heap_properties, D3D12_RESOURCE_STATE_COPY_DEST) == FALSE) {
		LOG_ERROR("D3D12: Could Not Create Commited Resource For Index Buffer.");
		return FALSE;
	}

	ibuffer->view.BufferLocation = ibuffer->resource->GetGPUVirtualAddress();
	ibuffer->view.SizeInBytes = buffer->size;
	ibuffer->view.Format = DXGI_FORMAT_R32_UINT;

	return TRUE;
}

void d3d12_index_buffer_shutdown(renderer_buffer* buffer) {
	d3d12_index_buffer* ibuffer = (d3d12_index_buffer*)buffer->internal;

	if(ibuffer != NULL) {
		if(ibuffer->resource != NULL)
			ibuffer->resource->Release();

		platform_free(ibuffer, sizeof(d3d12_index_buffer), TRUE);
	}

	return;
}

b8 d3d12_depth_buffer_init(renderer_device* device, depth_buffer* buffer) {
	buffer->internal = platform_allocate(sizeof(d3d12_depth_buffer), TRUE); 

	if(buffer->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for depth buffer.");
		return FALSE;
	}

	d3d12_device* idevice = (d3d12_device*)device->internal;
	d3d12_depth_buffer* ibuffer = (d3d12_depth_buffer*)buffer->internal;

	D3D12_HEAP_PROPERTIES heap_properties = {0};

	heap_properties.Type = D3D12_HEAP_TYPE_DEFAULT;
	heap_properties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heap_properties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
	heap_properties.CreationNodeMask = NULL;
	heap_properties.VisibleNodeMask = NULL;

	D3D12_RESOURCE_DESC description = {0};	

	description.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
	description.Alignment = 0;
	description.Width = buffer->width;
	description.Height = buffer->height;
	description.DepthOrArraySize = 1;
	description.MipLevels = 1;
	description.Format = DXGI_FORMAT_D32_FLOAT;
	description.SampleDesc.Count = 1;
	description.SampleDesc.Quality = 0;
	description.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
	description.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

	D3D12_CLEAR_VALUE clear_value = {0};
	clear_value.Format = DXGI_FORMAT_D32_FLOAT;
	clear_value.DepthStencil = { 1.0f, 0 };

	if(idevice->device->CreateCommittedResource(&heap_properties, D3D12_HEAP_FLAG_NONE, &description, D3D12_RESOURCE_STATE_DEPTH_WRITE, &clear_value, __uuidof(ID3D12Resource), (void**)&ibuffer->resource) != S_OK) {
		LOG_ERROR("D3D12: Could Not Create Commited Resource For Depth buffer.");
		return FALSE;
	}

	return TRUE;
}

void d3d12_depth_buffer_shutdown(depth_buffer* buffer) {
	d3d12_depth_buffer* ibuffer = (d3d12_depth_buffer*)buffer->internal;

	if(ibuffer != NULL) {
		if(ibuffer->resource != NULL) {
			renderer_s* renderer = renderer_get();
			d3d12_memory* imm = (d3d12_memory*)renderer->memory.internal;
			d3d12_descriptor_heap_deallocate(&imm->dsv_heap, ibuffer->cpu_handle);

			ibuffer->resource->Release();
		}

		platform_free(ibuffer, sizeof(d3d12_depth_buffer), TRUE);
	}

	return;
}

b8 d3d12_upload_buffer_init(renderer_device* device, renderer_buffer* buffer) {
	buffer->internal = platform_allocate(sizeof(d3d12_upload_buffer), TRUE); 

	if(buffer->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for upload buffer.");
		return FALSE;
	}

	d3d12_device* idevice = (d3d12_device*)device->internal;
	d3d12_upload_buffer* ibuffer = (d3d12_upload_buffer*)buffer->internal;

	D3D12_HEAP_PROPERTIES heap_properties = { 0 };

	heap_properties.Type = D3D12_HEAP_TYPE_UPLOAD;
	heap_properties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heap_properties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
	heap_properties.CreationNodeMask = 1;
	heap_properties.VisibleNodeMask = 1;

	if(d3d12_create_commited_buffer(idevice->device, &ibuffer->resource, buffer->size, 0, &heap_properties, D3D12_RESOURCE_STATE_GENERIC_READ) == FALSE) {
		LOG_ERROR("D3D12: Could Not Create Commited Resource For Upload Buffer.");
		return FALSE;
	}

	return TRUE;
}

void d3d12_upload_buffer_shutdown(renderer_buffer* buffer) {
	d3d12_upload_buffer* ibuffer = (d3d12_upload_buffer*)buffer->internal;

	if(ibuffer != NULL) {
		if(ibuffer->resource != NULL)
			ibuffer->resource->Release();

		platform_free(ibuffer, sizeof(d3d12_upload_buffer), TRUE);
	}

	return;
}

i32 d3d12_upload_buffer_set(renderer_buffer* upload_buffer, void* data, ui32 size) {
	//NOTE: Calculate if the resource fits into the buffer.
	if(upload_buffer->size < upload_buffer->offset + size) {
		LOG_ERROR("D3D12: Cannot upload buffer to the cpu, buffer does not have enough capacity!");
		return D3D12_BUFFER_INVALID_POSITION;
	}

	d3d12_upload_buffer* ibuffer = (d3d12_upload_buffer*)upload_buffer->internal;

	CV_ASSERT(ibuffer->resource != NULL, "Upload buffer is not initialized!");

	D3D12_RANGE range;
	range.Begin = 0;
	range.End = 0;

	i8* data_begin = 0;

	if(ibuffer->resource->Map(0, &range, (void**)&data_begin) != S_OK) {
		LOG_ERROR("D3D12: Could Not Map Upload Buffer.");
		return D3D12_BUFFER_INVALID_POSITION;
	}

	memory_copy((data_begin + upload_buffer->offset), data, size);

	ibuffer->resource->Unmap(0, NULL);

	ui32 position = upload_buffer->offset;
	ui32 new_offset = (ui32)size;

	if(upload_buffer->alignment != 0)
		new_offset = ALIGN(size, upload_buffer->alignment);

	upload_buffer->offset += new_offset;
	++upload_buffer->count;

	return position;
}

b8 d3d12_constant_buffer_init(renderer_device* device, renderer_buffer* buffer) {
	buffer->internal = platform_allocate(sizeof(d3d12_constant_buffer), TRUE); 

	if(buffer->internal == NULL) {
		LOG_ERROR("Platform: Could not allocate memory for constant buffer.");
		return FALSE;
	}

	d3d12_device* idevice = (d3d12_device*)device->internal;
	d3d12_constant_buffer* ibuffer = (d3d12_constant_buffer*)buffer->internal;

	ibuffer->gpu_handle.ptr = NULL;
	ibuffer->cpu_handle.ptr = NULL;

	D3D12_HEAP_PROPERTIES heap_properties = {0};

	heap_properties.Type = D3D12_HEAP_TYPE_UPLOAD;
	heap_properties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heap_properties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
	heap_properties.CreationNodeMask = 1;
	heap_properties.VisibleNodeMask = 1;

	if(d3d12_create_commited_buffer(idevice->device, &ibuffer->resource, buffer->size, 0, &heap_properties, D3D12_RESOURCE_STATE_GENERIC_READ) == FALSE) {
		LOG_ERROR("D3D12: Could Not Create Commited Resource For Constant Buffer.");
		return FALSE;
	}

	return TRUE;
}

void d3d12_constant_buffer_shutdown(renderer_buffer* buffer) {
	d3d12_constant_buffer* ibuffer = (d3d12_constant_buffer*)buffer->internal;

	if(ibuffer != NULL) {
		if(ibuffer->resource != NULL) {
			renderer_s* renderer = renderer_get();
			d3d12_memory* imm = (d3d12_memory*)renderer->memory.internal;
			d3d12_descriptor_heap_deallocate(&imm->cb_heap, ibuffer->cpu_handle);

			ibuffer->resource->Release();
		}

		platform_free(ibuffer, sizeof(d3d12_constant_buffer), TRUE);
	}

	return;
}

i32 d3d12_constant_buffer_set(renderer_buffer* constant_buffer, void* data, ui32 size) {
	//NOTE: Check that there is enough space on the buffer.
	if(size >= constant_buffer->size) {
		LOG_ERROR("D3D12: Cannot upload data to constant buffer, not enough capacity!");
		return D3D12_BUFFER_INVALID_POSITION;
	}

	d3d12_constant_buffer* ibuffer = (d3d12_constant_buffer*)constant_buffer->internal;

	CV_ASSERT(ibuffer->resource != NULL, "Constant buffer is not initialized!");

	//NOTE: Check if descriptors are set.
	CV_ASSERT(ibuffer->gpu_handle.ptr != NULL, "D3D12: Buffer GPU location must be set before copying data.");
	CV_ASSERT(ibuffer->cpu_handle.ptr != NULL, "D3D12: Buffer CPU location must be set before copying data.");

	D3D12_RANGE range;
	range.Begin = 0;
	range.End = 0;

	i8* data_begin = 0;

	if(ibuffer->resource->Map(0, &range, (void**)&data_begin) != S_OK) {
		LOG_ERROR("D3D12: Could Not Map Constant Buffer.");
		return D3D12_BUFFER_INVALID_POSITION;
	}

	memory_copy(data_begin, data, size);

	ibuffer->resource->Unmap(0, NULL);

	return 0;
}
