#ifndef D3D12_SWAPCHAIN_H
#define D3D12_SWAPCHAIN_H

#include <Core/defines.h>

#include <D3D12/d3d12_device.h>
#include <D3D12/d3d12_defines.h>
#include <D3D12/d3d12_command_queue.h>
#include <D3D12/d3d12_descriptor.h>
#include <Renderer/renderer.h>

typedef struct d3d12_framebuffer {
	ID3D12Resource* frame;
	D3D12_CPU_DESCRIPTOR_HANDLE handle;
} d3d12_framebuffer;

typedef struct d3d12_swapchain {
	IDXGISwapChain1* sc;

	d3d12_descriptor_heap frame_heap;
	
	D3D12_VIEWPORT viewport;
	D3D12_RECT scissor_rect;

	d3d12_command_queue direct_queue;
	d3d12_command_queue copy_queue;
	
	d3d12_framebuffer* framebuffer;
} d3d12_swapchain;

b8 d3d12_swapchain_init(renderer_device* device, renderer_swapchain* sc);
void d3d12_swapchain_shutdown(renderer_swapchain* sc);
void d3d12_swapchain_present(renderer_swapchain* sc);

void d3d12_set_viewport(renderer_s* renderer, renderer_viewport vp);
void d3d12_set_scissor_rect(renderer_s* renderer, renderer_scissor_rect rect);

b8 d3d12_swapchain_resize(renderer_device* device, renderer_swapchain* sc);

#endif
