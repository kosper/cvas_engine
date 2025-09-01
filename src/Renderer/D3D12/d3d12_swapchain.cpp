#include <D3D12/d3d12_swapchain.h>

#include <Core/logger.h>
#include <Core/engine.h>
#include <D3D12/d3d12_descriptor.h>

#include <Platform/platform.h>

b8 d3d12_swapchain_init(renderer_device* device, renderer_swapchain* sc) {
	sc->internal = platform_allocate(sizeof(d3d12_swapchain), TRUE);

	if(sc->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for swapchain.");	
		return FALSE;
	}

	d3d12_swapchain* isc = (d3d12_swapchain*)sc->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;

	//NOTE: Initialize descriptor heap for backbuffers.
	if(d3d12_descriptor_heap_init(idevice, &isc->frame_heap, sc->frame_count, D3D12_DESCRIPTOR_HEAP_TYPE_RTV, FALSE) == FALSE) {
		LOG_ERROR("D3D12: Cannot Initialize Frame Descriptor Heap For BackBuffers.");
		return FALSE;
	}
	
	//NOTE: Initialize the command queues.
	if(d3d12_command_queue_init(idevice, &isc->direct_queue, D3D12_COMMAND_LIST_TYPE_DIRECT, sc->frame_count) == FALSE)  {
		LOG_ERROR("D3D12: Cannot Initialize Direct Command Queue\n");
		return FALSE;
	}

	if(d3d12_command_queue_init(idevice, &isc->copy_queue, D3D12_COMMAND_LIST_TYPE_COPY, sc->frame_count) == FALSE) {
		LOG_ERROR("D3D12: Cannot Initialize Copy Command Queue\n");
		return FALSE;
	}

	DXGI_SWAP_CHAIN_DESC1 sc_desc = {};

	//TODO: Configure.
	sc_desc.Width = sc->resolution.width;
	sc_desc.Height = sc->resolution.height;
	sc_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sc_desc.Stereo = false; //NOTE: Used for VR.
	sc_desc.SampleDesc.Count = 1;
	sc_desc.SampleDesc.Quality = 0;
	sc_desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sc_desc.BufferCount = sc->frame_count;
	sc_desc.Scaling = DXGI_SCALING_NONE; //TODO: NONE for debug, STRETCH for release.
	sc_desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
	sc_desc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
	sc_desc.Flags = 0;

	DXGI_SWAP_CHAIN_FULLSCREEN_DESC fsc_desc = {};

	fsc_desc.Windowed = TRUE; //NOTE: We only handle borderless fullscreen not exclusive for the time being.
	fsc_desc.RefreshRate.Numerator = 0;
	fsc_desc.RefreshRate.Denominator = 0;
	fsc_desc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
	fsc_desc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;

	//isc->viewport.TopLeftX = 0;
	//isc->viewport.TopLeftY = 0;
	//isc->viewport.Width = (FLOAT)sc_desc.Width;
	//isc->viewport.Height = (FLOAT)sc_desc.Height;
	//isc->viewport.MinDepth = 0.0f;
	//isc->viewport.MaxDepth = 1.0f;

	//isc->scissor_rect.left = 0;
	//isc->scissor_rect.top = 0;
	//isc->scissor_rect.right = sc_desc.Width;
	//isc->scissor_rect.bottom = sc_desc.Height;

	LOG_INFO("Swapchain width = %d, height = %d", sc_desc.Width, sc_desc.Height);

	//NOTE: No Need To Crossplatform, d3d12 is windows exclusive.
	if(idevice->factory->CreateSwapChainForHwnd(isc->direct_queue.command_queue, platform_get_handle(), &sc_desc, NULL, NULL, &isc->sc) != S_OK) {
		LOG_ERROR("D3D12: Cannot Create Swapchain.");
		return FALSE;
	}

	if(idevice->factory->MakeWindowAssociation(platform_get_handle(), DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES) != S_OK) {
		LOG_ERROR("D3D12: could not disable ALT+ENTER.");
		return FALSE;
	}

	isc->framebuffer = (d3d12_framebuffer*)platform_allocate(sizeof(d3d12_framebuffer) * sc->frame_count, TRUE);

	if(isc->framebuffer == NULL) {
		LOG_ERROR("Platform: could not allocate memory for framebuffers");
		return FALSE;

	}

	for(i32 i = 0; i < sc->frame_count; i++) {
		if(isc->sc->GetBuffer(i, __uuidof(ID3D12Resource), (void**)&isc->framebuffer[i].frame) != S_OK) {
			LOG_ERROR("D3D12: Cannot Get Buffer For Frame %d.", i);
			return FALSE;
		}

		if(d3d12_descriptor_heap_allocate(&isc->frame_heap, &isc->framebuffer[i].handle, NULL) == INVALID_RESOURCE_HANDLE) {
			LOG_ERROR("D3D12: Cannot Allocate render target For Frame %d.", i);
			return FALSE;
		}

		D3D12_RENDER_TARGET_VIEW_DESC rtv_desc = {};
		rtv_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		rtv_desc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;

		idevice->device->CreateRenderTargetView(isc->framebuffer[i].frame, &rtv_desc, isc->framebuffer[i].handle);	
	}

	LOG_NOTICE("D3D12: Swapchain Initialized!");

	return TRUE;
}

void d3d12_swapchain_shutdown(renderer_swapchain* sc) {
	d3d12_swapchain* internal = (d3d12_swapchain*)sc->internal;

	if(internal->framebuffer != NULL) {
		for(i32 i = 0; i < sc->frame_count; ++i) {
			if(internal->framebuffer[i].frame != NULL)
				internal->framebuffer[i].frame->Release();
		}

		platform_free(internal->framebuffer, sizeof(d3d12_framebuffer) * sc->frame_count, TRUE);
	}

	if(sc->internal != NULL) {
		d3d12_command_queue_shutdown(&internal->direct_queue);
		d3d12_command_queue_shutdown(&internal->copy_queue);

		d3d12_descriptor_heap_shutdown(&internal->frame_heap);

		if(internal->sc != NULL)
			internal->sc->Release();	


		platform_free(sc->internal, sizeof(d3d12_swapchain), TRUE);
	}

	LOG_NOTICE("D3D12: Swapchain Shutdown.");

	return;
}

void d3d12_swapchain_present(renderer_swapchain* sc) {
	d3d12_swapchain* internal = (d3d12_swapchain*)sc->internal;

	DXGI_PRESENT_PARAMETERS present_pars = {
		  0,
		  NULL, 
		  NULL, 
		  NULL
	};

	if(internal->sc->Present1(0, 0, &present_pars) != S_OK)
		LOG_ERROR("D3D12: Could not present swapchain.");

	return;
}

void d3d12_set_viewport(renderer_s* renderer, renderer_viewport vp) {
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	//TODO: Should i pass as floats?
	isc->viewport.TopLeftX = (FLOAT)vp.x;
	isc->viewport.TopLeftY = (FLOAT)vp.y;
	isc->viewport.Width = (FLOAT)vp.width;
	isc->viewport.Height = (FLOAT)vp.height;
	isc->viewport.MinDepth = vp.min_depth;
	isc->viewport.MaxDepth = vp.max_depth;

	return;
}

void d3d12_set_scissor_rect(renderer_s* renderer, renderer_scissor_rect rect) {
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	isc->scissor_rect.left = rect.left;
	isc->scissor_rect.top = rect.top;
	isc->scissor_rect.right = rect.right;
	isc->scissor_rect.bottom = rect.bottom;

	return;
}

b8 d3d12_swapchain_resize(renderer_device* device, renderer_swapchain* sc) {
	d3d12_swapchain* isc = (d3d12_swapchain*)sc->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;
	
	d3d12_command_queue_flush(&isc->direct_queue);

	for (i32 i = 0; i < sc->frame_count; ++i) {
		isc->framebuffer[i].frame->Release();
	}

	isc->viewport.TopLeftX = 0;
	isc->viewport.TopLeftY = 0;
	isc->viewport.Width = (FLOAT)sc->resolution.width; 
	isc->viewport.Height = (FLOAT)sc->resolution.height;
	isc->viewport.MinDepth = 0.0f;
	isc->viewport.MaxDepth = 1.0f;

	isc->scissor_rect.left = 0;
	isc->scissor_rect.top = 0;
	isc->scissor_rect.right = sc->resolution.width;
	isc->scissor_rect.bottom = sc->resolution.height; 

	if(isc->sc->ResizeBuffers(sc->frame_count, sc->resolution.width, sc->resolution.height, DXGI_FORMAT_R8G8B8A8_UNORM, 0) != S_OK) {
		LOG_ERROR("D3D12: could not resize swapchain.");
		return FALSE;
	}
	
	for(i32 i = 0; i < sc->frame_count; ++i)
		d3d12_descriptor_heap_deallocate(&isc->frame_heap, isc->framebuffer[i].handle);

	for(i32 i = 0; i < sc->frame_count; ++i) {
		if(isc->sc->GetBuffer(i, __uuidof(ID3D12Resource), (void**)&isc->framebuffer[i].frame) != S_OK) {
			LOG_ERROR("D3D12: could not get backbuffer %d.", i);
			return FALSE;
		}

		D3D12_RENDER_TARGET_VIEW_DESC rtv_desc = {};
		rtv_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		rtv_desc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;

		idevice->device->CreateRenderTargetView(isc->framebuffer[i].frame, &rtv_desc, isc->framebuffer[i].handle);	
	}

	return TRUE;
}
