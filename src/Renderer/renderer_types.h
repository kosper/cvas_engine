#ifndef RENDERER_TYPES_H
#define RENDERER_TYPES_H

#include <Core/defines.h>
#include <Renderer/buffer.h>
#include <Renderer/texture.h>
#include <Renderer/shader.h>

#define DEfAULT_STATIC_DATA_BUFFER_SIZE Mib(20)
#define DEfAULT_TEXTURE_DATA_BUFFER_SIZE Mib(20) //4

#define DEFAULT_SAMPLER_COUNT 16 

#define INVALID_RESOURCE_HANDLE -1

//TODO: Add NONE and stubs for debug purposes.
typedef enum RENDERER_BACKEND {
	CV_RENDERER_D3D12 = 0x00,
} RENDERER_BACKEND;

typedef struct renderer_resolution {
		i32 width;
	       	i32 height;
} renderer_resolution;

typedef struct renderer_viewport {
	i32 width;
	i32 height;
	i32 x;
       	i32 y;
	f32 min_depth;
	f32 max_depth;
} renderer_viewport;

typedef struct renderer_scissor_rect {
	i32 left;
	i32 top;
	i32 right;
	i32 bottom;
} renderer_scissor_rect;

typedef struct renderer_configuration {
	enum RENDERER_BACKEND backend;
	renderer_resolution resolution;
	b8 triple_buffering;
} renderer_configuration;

typedef struct frame_data {
	i32 temp;
} frame_data;

/*
 * NOTE: Renderer device holds a cross platform implementation of the 
 * logical and physical device used. Internally, it is handled by the  
 * selected renderer API.
 */

typedef struct renderer_device {
	void* internal;
	b8 cpu_renderer;

	//NOTE: Function Pointers For CrossPlatform Calls(D3D12, Vulkan etc...).
	b8 (*init)(renderer_device* device);
	void (*shutdown)(renderer_device* device);
} renderer_device;

typedef struct renderer_debug {
	void* internal;

	//NOTE: Function Pointers For CrossPlatform Calls(D3D12, Vulkan etc...).
	b8 (*init)(renderer_debug* debug);
	void (*shutdown)(renderer_debug* debug);
	b8 (*info_queue)(renderer_device* device, renderer_debug* debug);
	void (*print)(renderer_debug* debug);
} renderer_debug;

typedef struct renderer_swapchain {
	void* internal;
	renderer_resolution resolution;
	i32 frame_count;

	//NOTE: Function Pointers For CrossPlatform Calls(D3D12, Vulkan etc...).
	b8 (*init)(renderer_device* device, renderer_swapchain* sc);
	void (*shutdown)(renderer_swapchain* sc);
	void (*present)(renderer_swapchain* sc);
	b8 (*resize)(renderer_device* device, renderer_swapchain* sc);
} renderer_swapchain;

typedef struct renderer_memory {
	void* internal;
	
	//NOTE: Function Pointers For CrossPlatform Calls(D3D12, Vulkan etc...).
	b8 (*init)(renderer_device* device, renderer_memory* mm);
	void (*shutdown)(renderer_memory* mm);

	//NOTE: Get Id's for resources.
	b8 (*get_buffer_handle)(renderer_device* device, renderer_memory* mm, renderer_buffer* buffer);	
	b8 (*get_sampler_handle)(renderer_memory* mm, sampler* s);	
	b8 (*get_texture2d_handle)(renderer_device* device, renderer_memory* mm, texture2d* tx);
	b8 (*get_depth_stencil_handle)(renderer_device* device, renderer_memory* mm, depth_buffer* depth_buffer);
} renderer_memory;

#endif
