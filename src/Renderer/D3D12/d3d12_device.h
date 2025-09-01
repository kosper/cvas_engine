#ifndef D3D12_DEVICE_H
#define D3D12_DEVICE_H

#include <Core/defines.h>
#include <Renderer/renderer.h>
#include <D3D12/d3d12_defines.h>

#ifdef CV_DEBUG
#include <dxgidebug.h>
#endif

//NOTE: Used in info queue to output debug errors in cmd.
#define D3D12_DEBUG_LAYER_MESSAGE_SIZE 1024

typedef struct d3d12_debug {
	#ifdef CV_DEBUG

	ID3D12Debug1* debug_controller;
	IDXGIDebug1* dxgi_debug;
	ID3D12InfoQueue* info_queue;

	#endif
} d3d12_debug;

typedef struct d3d12_device {
	IDXGIFactory7* factory;
	ID3D12Device6* device;

	D3D12_FEATURE_DATA_D3D12_OPTIONS options;
} d3d12_device;

b8 d3d12_debug_init(renderer_debug* debug);
void d3d12_debug_shutdown(renderer_debug* debug);

b8 d3d12_info_queue_init(renderer_device* device, renderer_debug* debug);
void d3d12_info_queue_print(renderer_debug* debug);

b8 d3d12_device_init(renderer_device* device);
void d3d12_device_shutdown(renderer_device* device);

#endif
