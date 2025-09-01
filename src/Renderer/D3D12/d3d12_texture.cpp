#include <D3D12/d3d12_texture.h>
#include <D3D12/d3d12_device.h>
#include <D3D12/d3d12_descriptor.h>

#include <Core/logger.h>
#include <Core/cv_assert.h>

#include <Platform/platform_utils.h>

b8 d3d12_sampler_init(sampler* s) {
	s->internal = platform_allocate(sizeof(d3d12_sampler), TRUE);

	if(s->internal == NULL) {
		LOG_ERROR("Platform: could not allocate memory for sampler!");
		return FALSE;
	}

	d3d12_sampler* isampler = (d3d12_sampler*)s->internal;
	isampler->cpu_handle.ptr = NULL;

	return TRUE;
}

b8 d3d12_sampler_create(renderer_device* device, sampler* s) {
	CV_ASSERT(s->internal != NULL, "Sampler is not initialized!");	

	d3d12_sampler* isampler = (d3d12_sampler*)s->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;
	
	CV_ASSERT(isampler->cpu_handle.ptr != NULL, "CPU handle should be set before creating sampler!");

	D3D12_SAMPLER_DESC sampler_desc = {};

    	sampler_desc.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;
    	sampler_desc.AddressU = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    	sampler_desc.AddressV = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    	sampler_desc.AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    	sampler_desc.MinLOD = s->config.lod_min;
    	sampler_desc.MaxLOD = s->config.lod_max;
    	sampler_desc.MipLODBias = s->config.lod_bias;
    	sampler_desc.MaxAnisotropy = s->config.anisotropy_max;
    	sampler_desc.ComparisonFunc = D3D12_COMPARISON_FUNC_ALWAYS;

	idevice->device->CreateSampler(&sampler_desc, isampler->cpu_handle);

	return TRUE;
}

void d3d12_sampler_shutdown(sampler* s) {
	if(s->internal != NULL) {
		renderer_s* renderer = renderer_get();
		d3d12_sampler* isampler = (d3d12_sampler*)s->internal;
		d3d12_memory* imm = (d3d12_memory*)renderer->memory.internal;
		d3d12_descriptor_heap_deallocate(&imm->sampler_heap, isampler->cpu_handle);


		platform_free(s->internal, sizeof(d3d12_sampler), TRUE);
	}

	return;
}

b8 d3d12_texture2d_init(renderer_device* device, texture2d* tx) {
	tx->internal = platform_allocate(sizeof(d3d12_texture2d), TRUE);

	if(tx->internal == NULL) {
		LOG_ERROR("Platform: could not allocate memory for texture2d.");
		return FALSE;
	}

	d3d12_texture2d* itx = (d3d12_texture2d*)tx->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;

	D3D12_HEAP_PROPERTIES heap_properties = {0};
	heap_properties.Type = D3D12_HEAP_TYPE_DEFAULT;
	heap_properties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heap_properties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
	heap_properties.CreationNodeMask = 1;
	heap_properties.VisibleNodeMask = 1;

	D3D12_RESOURCE_DESC resource_desc = {0};	
	resource_desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
	resource_desc.Alignment = 0;
	resource_desc.Width = tx->width;
	resource_desc.Height = tx->height;
	resource_desc.DepthOrArraySize = 1;
	resource_desc.MipLevels = 1;
	resource_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	resource_desc.SampleDesc.Count = 1;
	resource_desc.SampleDesc.Quality = 0;
	resource_desc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
	resource_desc.Flags = D3D12_RESOURCE_FLAG_NONE;

	if(idevice->device->CreateCommittedResource(&heap_properties, D3D12_HEAP_FLAG_NONE, &resource_desc, D3D12_RESOURCE_STATE_COMMON, NULL, __uuidof(ID3D12Resource), (void**)&itx->resource) != S_OK) {
		LOG_ERROR("D3D12: Could Not Create Texture Buffer.");
		return FALSE;
	}

	return TRUE;
}

void d3d12_texture2d_shutdown(texture2d* tx) {
	d3d12_texture2d* itx = (d3d12_texture2d*)tx->internal;

	if(itx != NULL) {
		if(itx->resource != NULL) {
			renderer_s* renderer = renderer_get();
			d3d12_memory* imm = (d3d12_memory*)renderer->memory.internal;
			d3d12_descriptor_heap_deallocate(&imm->cb_heap, itx->cpu_handle);


			itx->resource->Release();
		}

		platform_free(tx->internal, sizeof(d3d12_texture2d), TRUE);
	}

	return;
}
