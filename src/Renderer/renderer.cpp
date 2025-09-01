#include <Renderer/renderer.h>

#ifdef CV_WINDOWS
	#include <D3D12/d3d12_renderer.h>
#endif

#include <Core/logger.h>
#include <Core/cv_assert.h>

static b8 is_initialized = FALSE;
static renderer_s* renderer_global_ptr;

b8 renderer_init(renderer_s* renderer, renderer_configuration* config) {
	if(is_initialized == TRUE) {
		LOG_ERROR("Renderer Is Already Initialized!");
		return FALSE;
	}

	CV_ASSERT(config->resolution.width != 0, "Resolution width is not set correctly!");
	CV_ASSERT(config->resolution.height != 0, "Resolution height is not set correctly!");

	renderer_global_ptr = renderer;
	renderer->config = config;

	switch(config->backend)	{
		case CV_RENDERER_D3D12: {
		#ifdef CV_WINDOWS
			LOG_INFO("D3D12 Renderer Selected");	

			/* 
			 * NOTE: Debug code gets stripped, on release mode,
			 * in the function implementations.
			 */ 
			renderer->debug.init = d3d12_debug_init;
			renderer->debug.shutdown = d3d12_debug_shutdown;
			renderer->debug.info_queue = d3d12_info_queue_init;
			renderer->debug.print = d3d12_info_queue_print;

			renderer->device.init = d3d12_device_init;
			renderer->device.shutdown = d3d12_device_shutdown;

			renderer->swapchain.init = d3d12_swapchain_init;
			renderer->swapchain.shutdown = d3d12_swapchain_shutdown;
			renderer->swapchain.present = d3d12_swapchain_present;
			renderer->swapchain.resize = d3d12_swapchain_resize;

			renderer->memory.init = d3d12_memory_init;
			renderer->memory.shutdown = d3d12_memory_shutdown;
			renderer->memory.get_buffer_handle = d3d12_get_buffer_handle;
			renderer->memory.get_sampler_handle = d3d12_get_sampler_handle;
			renderer->memory.get_texture2d_handle = d3d12_get_texture2d_handle;
			renderer->memory.get_depth_stencil_handle = d3d12_get_depth_stencil_handle;

			renderer->begin = d3d12_renderer_begin;	
			renderer->end = d3d12_renderer_end;	
			renderer->bind_shader = d3d12_bind_shader;
			renderer->draw = d3d12_draw;

			renderer->upload_vertex_data = d3d12_upload_vertex_data;
			renderer->upload_index_data = d3d12_upload_index_data;
			renderer->upload_texture2d = d3d12_upload_texture2d;
			renderer->set_uniform_constants = d3d12_set_uniform_constants;
			renderer->set_uniform_buffer = d3d12_set_uniform_buffer;
			renderer->set_texture2d = d3d12_set_texture2d;

			renderer->clear_screen = d3d12_clear_screen;	
		#else
			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;
		#endif

			break;
		}
		default: {
			LOG_ERROR("Renderer Is Not Supported!");
			return FALSE;
		} 
	}

	event_subscribe(CV_EVENT_WINDOW_RESIZE, (void*)&renderer, renderer_on_resize);

	b8 debug_exists = renderer->debug.init(&renderer->debug);
	
	if(debug_exists == FALSE)
		LOG_WARNING("Renderer: Cannot Initialize Debug, continuing without debugging!");
	
	if(renderer->device.init(&renderer->device) == FALSE) {
	       	LOG_ERROR("Renderer: Cannot Initialise Device.");
		renderer_shutdown(renderer);

		return FALSE;
	}

	if(debug_exists == TRUE) 
		if(renderer->debug.info_queue(&renderer->device, &renderer->debug) == FALSE) {
			LOG_WARNING("Renderer: Cannot Initialize Info Queue, continuing without console printing!");
		}

	renderer->frame_index = 0;
	renderer->swapchain.frame_count = (config->triple_buffering == TRUE) ? 3 : 2;
	renderer->swapchain.resolution.width = config->resolution.width;
	renderer->swapchain.resolution.height= config->resolution.height;

	if(renderer->swapchain.init(&renderer->device, &renderer->swapchain) == FALSE) {
	       	LOG_ERROR("Renderer: Cannot Initialise Swapchain.");
		renderer_shutdown(renderer);

		return FALSE;
	}

	if(renderer->memory.init(&renderer->device, &renderer->memory) == FALSE) {
	       	LOG_ERROR("Renderer: Cannot Initialise Context.");
		renderer_shutdown(renderer);

		return FALSE;
	}

	//TODO: Change alignment.
	if(upload_buffer_init(&renderer->device, &renderer->ub_static_data, DEfAULT_STATIC_DATA_BUFFER_SIZE, 0) == FALSE) {
		LOG_ERROR("Renderer: Cannot initialize static data upload buffer!");
		renderer_shutdown(renderer);

		return FALSE;
	}

	//TODO: Set alignment.
	if(upload_buffer_init(&renderer->device, &renderer->ub_textures, DEfAULT_TEXTURE_DATA_BUFFER_SIZE, 0) == FALSE) {
		LOG_ERROR("Renderer: Cannot initialize static data upload buffer!");
		renderer_shutdown(renderer);

		return FALSE;
	}


	if(renderer_init_shaders(renderer) == FALSE) {
		LOG_ERROR("Renderer: Cannot initialize shaders!");
		renderer_shutdown(renderer);

		return FALSE;
	}
	
	//NOTE: Depth buffer initialization.
	if(depth_buffer_init(&renderer->device, &renderer->zbuffer, renderer->swapchain.resolution.width, renderer->swapchain.resolution.height) == FALSE) {
		LOG_ERROR("Renderer: Cannot initialize depth buffer");
		renderer_shutdown(renderer);

		return FALSE;
	}

	is_initialized = TRUE;

	LOG_NOTICE("Renderer Initialized!");

	return TRUE;
}

b8 renderer_init_shaders(renderer_s* renderer) {
	input_assembler assembler = { 0 };
	input_assembler_init(&assembler);
	
	input_assembler_entry entry_position = { 0 };
	input_assembler_entry entry_texture = { 0 };
	input_assembler_entry entry_normals = { 0 };

	input_assembler_add(&assembler, "POSITION", 0, RENDERER_FORMAT_F32_3, 0, 0, 0, 0);
	input_assembler_add(&assembler, "TEXCOORD", 0, RENDERER_FORMAT_F32_2, 0, sizeof(f32) * 3, 0, 0);
	input_assembler_add(&assembler, "NORMAL", 0, RENDERER_FORMAT_F32_3, 0, sizeof(f32) * 5, 0, 0);
	
	shader_uniform_layout layout;
	shader_uniform_layout_init(&layout);

	shader_uniform_layout_add_descriptor(&layout, UNIFORM_VISIBILITY_VERTEX, UNIFORM_TYPE_CONSTANT_BUFFER, 0, 1);
	shader_uniform_layout_add_descriptor(&layout, UNIFORM_VISIBILITY_ALL, UNIFORM_TYPE_CONSTANT_BUFFER, 0, 2);
	shader_uniform_layout_add_descriptor(&layout, UNIFORM_VISIBILITY_FRAGMENT, UNIFORM_TYPE_CONSTANT_BUFFER, 1, 0);
	shader_uniform_layout_add_descriptor(&layout, UNIFORM_VISIBILITY_FRAGMENT, UNIFORM_TYPE_CONSTANT_BUFFER, 2, 0);

	uniform_descriptor_range srv = {0};
	srv.type = UNIFORM_TYPE_TEXTURE;
	srv.base_register = 0;
	srv.register_space = 0;
	srv.count = 16; //TODO: Change to max_textures or smt like that.
	srv.offset = 0;

	shader_uniform_layout_add_descriptor_table(&layout, UNIFORM_VISIBILITY_FRAGMENT, &srv, 1);

	uniform_descriptor_range rng = {0};
	rng.type = UNIFORM_TYPE_SAMPLER;
	rng.base_register = 0;
	rng.register_space = 0;
	rng.count = 4;
	rng.offset = 0;

	shader_uniform_layout_add_descriptor_table(&layout, UNIFORM_VISIBILITY_FRAGMENT, &rng, 1);

	if(shader_init(&renderer->shaders[SHADER_TYPE_DEFAULT], "../shaders/hlsl/compiled/main_shader_vs.cso", NULL, NULL, NULL, "../shaders/hlsl/compiled/main_shader_ps.cso") == FALSE) {
		LOG_ERROR("Renderer: Cannot initialize default shader!");
		return FALSE;
	}

	if(renderer->shaders[SHADER_TYPE_DEFAULT].set_uniform_layout(&renderer->device, &renderer->shaders[SHADER_TYPE_DEFAULT], &layout) == FALSE) {
		LOG_ERROR("Renderer: Cannot initialize layout for default shader!");
		return FALSE;
	}

	shader_pipeline_configuration pipeline_config = {};

	pipeline_config.assembler = &assembler;
	pipeline_config.fill_mode = SHADER_FILL_FULL;
	pipeline_config.cull_mode = SHADER_CULL_BACK;
	pipeline_config.blend_mode = SHADER_BLEND_MULTIPLY; //TODO: Not implemented
	pipeline_config.topology = SHADER_TOPOLOGY_TRIANGLE;

	if(renderer->shaders[SHADER_TYPE_DEFAULT].set_pipeline(&renderer->device, &renderer->shaders[SHADER_TYPE_DEFAULT], &pipeline_config) == FALSE) {
		LOG_ERROR("Renderer: Cannot initialize pipeline for default shader!");
		return FALSE;
	}

	input_assembler_shutdown(&assembler);

	shader_add_sampler(&renderer->shaders[SHADER_TYPE_DEFAULT], { 0.0f, CV_F32_MAX, 0.0f, 1 }, SAMPLER_MODE_DEFAULT);
	shader_add_sampler(&renderer->shaders[SHADER_TYPE_DEFAULT], { 0.0f, CV_F32_MAX, 0.0f, 1 }, SAMPLER_MODE_DEFAULT);

	return TRUE;
}

void renderer_shutdown(renderer_s* renderer) {
	if(is_initialized == FALSE) {
		LOG_WARNING("Renderer shutdown failed, is not initialized");
		return;
	}

	for(i32 i = 0; i < SHADER_TYPE_MAX; ++i) 
		shader_shutdown(&renderer->shaders[i]);

	depth_buffer_shutdown(&renderer->zbuffer);
	upload_buffer_shutdown(&renderer->ub_textures);
	upload_buffer_shutdown(&renderer->ub_static_data);

	renderer->memory.shutdown(&renderer->memory);
	renderer->swapchain.shutdown(&renderer->swapchain);
	renderer->device.shutdown(&renderer->device);

	//NOTE: Reporting live objects on console is not supported.
	renderer->debug.shutdown(&renderer->debug);

	event_unsubscribe(CV_EVENT_WINDOW_RESIZE, renderer_on_resize);

	LOG_NOTICE("Renderer Shutdown!");

	return;
}

void renderer_begin(renderer_s* renderer, frame_data* data) {
	renderer->begin(renderer, data);

	return;
}

void renderer_end(renderer_s* renderer) {
	renderer->end(renderer);
	renderer->swapchain.present(&renderer->swapchain);

	renderer->frame_index = (renderer->frame_index + 1) % renderer->swapchain.frame_count;

	renderer->debug.print(&renderer->debug);

	return;
}

b8 renderer_on_resize(ui8 type, void* listener, event_data data) {
	(void)type;
	(void)listener;

	renderer_global_ptr->swapchain.resolution.width = data.i32[0];
	renderer_global_ptr->swapchain.resolution.height = data.i32[1];

	renderer_global_ptr->swapchain.resize(&renderer_global_ptr->device, &renderer_global_ptr->swapchain);

	renderer_global_ptr->frame_index = 0;

	return TRUE;
}

i32 renderer_upload_static_vertices(renderer_buffer* vb, void* data, ui32 size) {
	i32 cpu_offset = renderer_global_ptr->ub_static_data.upload(&renderer_global_ptr->ub_static_data, data, size);

	if(cpu_offset == -1) {
		LOG_WARNING("Renderer: could not upload static vertex data to the cpu.");
		return -1;
	}

	renderer_buffer* ub = &renderer_global_ptr->ub_static_data;
	i32 vertex_offset_vb = renderer_global_ptr->upload_vertex_data(renderer_global_ptr, vb, ub, size, cpu_offset); 

	if(vertex_offset_vb == -1) {
		LOG_WARNING("Renderer: could not upload static vertex data to the gpu.");
		return -1;
	}

	return cpu_offset;
}

i32 renderer_upload_static_indices(renderer_buffer* ib, void* data, ui32 size) {
	i32 cpu_offset = renderer_global_ptr->ub_static_data.upload(&renderer_global_ptr->ub_static_data, data, size);

	if(cpu_offset == -1) {
		LOG_WARNING("Renderer: could not upload static index data to the cpu.");
		return -1;
	}

	renderer_buffer* ub = &renderer_global_ptr->ub_static_data;
	i32 index_offset_vb = renderer_global_ptr->upload_index_data(renderer_global_ptr, ib, ub, size, cpu_offset); 

	if(index_offset_vb == -1) {
		LOG_WARNING("Renderer: could not upload static index data to the gpu.");
		return -1;
	}

	return cpu_offset;
}

i32 renderer_upload_texture2d(texture2d* tx) {
	ui32 total_size = tx->height * tx->width * 4;

	i32 cpu_offset = renderer_global_ptr->ub_textures.upload(&renderer_global_ptr->ub_textures, tx->data, total_size);

	if(cpu_offset == -1) {
		LOG_WARNING("Renderer: could not upload static index data to the cpu.");
		return -1;
	}

	renderer_buffer* ub = &renderer_global_ptr->ub_textures;
	renderer_global_ptr->upload_texture2d(renderer_global_ptr, tx, ub, cpu_offset);

	return cpu_offset;
}

RENDERER_BACKEND renderer_get_backend_api(void) { return renderer_global_ptr->config->backend; }
b8 renderer_is_initialized(void) { return is_initialized; }
renderer_s* renderer_get(void) { return renderer_global_ptr; };
renderer_resolution renderer_get_resolution(void) { return renderer_global_ptr->swapchain.resolution; }

//NOTE: No overhead for this function, we only use once in the initialization and every resize.
void renderer_set_viewport(renderer_viewport vp) {
	renderer_s* renderer = renderer_get();

	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12:
			d3d12_set_viewport(renderer, vp);
			break;
		default:
			LOG_ERROR("Renderer: Could not call set viewport function, backend API is not supported!");
			break;
	}

	return;
}

//NOTE: No overhead for this function, we only use once in the initialization and every resize.
void renderer_set_scissor_rect(renderer_scissor_rect rect) {
	renderer_s* renderer = renderer_get();

	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12:
			d3d12_set_scissor_rect(renderer, rect);
			break;
		default:
			LOG_ERROR("Renderer: Could not call set scissor rect function, backend API is not supported!");
			break;
	}

	return;
}

void renderer_clear_screen(vec4f rgba) {
	renderer_global_ptr->clear_screen(renderer_global_ptr, rgba);

	return;
}

//TODO: REMOVEEEEEEEEEEEEEEEE
void renderer_flush_gpu(void) {
	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12:
		#ifdef CV_WINDOWS
			d3d12_renderer_flush_gpu(renderer_get());
		#else
			#error "DirectX is only supported on windows systems."
		#endif
			break;
		default:
			break;
	}

	return;
}
//TODO: REMOVEEEEEEE
