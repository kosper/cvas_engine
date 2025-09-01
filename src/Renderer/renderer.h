#ifndef RENDERER_H
#define RENDERER_H

#include <Core/defines.h>
#include <Core/events.h>

#include <Math/vec.h>

#include <Renderer/renderer_types.h>

struct shader;

typedef struct renderer_s {
	renderer_debug debug;
	renderer_device device;
	renderer_swapchain swapchain;
	renderer_memory memory;

	i32 frame_index;
	renderer_configuration* config;

	shader shaders[SHADER_TYPE_MAX];

	//NOTE: Buffers.
	renderer_buffer ub_static_data;
	renderer_buffer ub_textures;
	depth_buffer zbuffer;

	void* renderer_backend;

	//NOTE: Function Pointers For CrossPlatform Calls(D3D12, Vulkan etc...).
	void (*begin)(renderer_s* renderer, frame_data* data);
	void (*end)(renderer_s* renderer);
	void (*bind_shader)(renderer_s* renderer, shader* sh);
	void (*draw)(renderer_s* renderer, renderer_buffer* vb, renderer_buffer* ib);

	void (*set_uniform_constants)(renderer_s* renderer, ui32 slot, ui32 offset, void* data, ui32 size);
	void (*set_uniform_buffer)(renderer_s* renderer, ui32 slot, renderer_buffer* buffer);
	void (*set_texture2d)(renderer_s* renderer, ui32 texture_slot, ui32 sampler_slot, texture2d* tx);

	i32 (*upload_vertex_data)(renderer_s* renderer, renderer_buffer* vb, renderer_buffer* ub, ui32 size, ui32 offset_in_ub);
	i32 (*upload_index_data)(renderer_s* renderer, renderer_buffer* ib, renderer_buffer* ub, ui32 size, ui32 offset_in_ub);
	i32 (*upload_texture2d)(renderer_s* renderer, texture2d* tx, renderer_buffer* ub, ui32 offset_ub);

	//NOTE: Event callbacks.
	b8 (*on_resize)(ui8 type, void* listener, event_data data);

	//NOTE: Renderer Commands.
	void (*clear_screen)(renderer_s* renderer, vec4f rgba);
} renderer_s;

b8 renderer_init(renderer_s* renderer, renderer_configuration* config);
void renderer_shutdown(renderer_s* renderer);

b8 renderer_init_shaders(renderer_s* renderer);

void renderer_begin(renderer_s* renderer, frame_data* data);
void renderer_end(renderer_s* renderer);
b8 renderer_on_resize(ui8 type, void* listener, event_data data);

//TODO: Instead of uploading to GPU immidiately, batch the uploads and upload all the data at once.
//NOTE: Uploads vertex/index/cb data to an upload buffer then to GPU and returns the position in the buffer.
i32 renderer_upload_static_vertices(renderer_buffer* vb, void* data, ui32 size);
i32 renderer_upload_static_indices(renderer_buffer* ib, void* data, ui32 size);
i32 renderer_upload_texture2d(texture2d* tx);

CVAS_API RENDERER_BACKEND renderer_get_backend_api(void);
renderer_s* renderer_get(void);
b8 renderer_is_initialized(void);

renderer_resolution renderer_get_resolution(void);

void renderer_set_viewport(renderer_viewport vp);
void renderer_set_scissor_rect(renderer_scissor_rect rect);

//NOTE: Renderer Commands.
CVAS_API void renderer_clear_screen(vec4f rgba);

//TODO: This is temporary.
CVAS_API void renderer_flush_gpu(void);

#endif
