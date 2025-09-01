#include <Renderer/buffer.h>

#include <Core/logger.h>
#include <Core/cv_assert.h>

#include <Renderer/renderer.h>

#ifdef CV_WINDOWS
	#include <D3D12/d3d12_buffer.h>
#endif

b8 upload_buffer_init(renderer_device* device, renderer_buffer* buffer, ui32 size, ui32 alignment) {
	CV_ASSERT(size > 0, "Buffer size cannot be 0!");

	buffer->size = size;
	buffer->count = 0;
	buffer->offset = 0;
	buffer->alignment = alignment;

	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12:
		#ifdef CV_WINDOWS	
			buffer->init = d3d12_upload_buffer_init;
			buffer->shutdown = d3d12_upload_buffer_shutdown;
			buffer->upload = d3d12_upload_buffer_set; //NOTE: Only used for upload buffers.
		#else
			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;
		#endif
			break;
		default:
			LOG_ERROR("Buffer Backend Is Not Supported!");
			return FALSE;	
	}

	if(buffer->init(device, buffer) == FALSE) {
		LOG_ERROR("Buffer backend could not be created!");
		return FALSE;
	}

	return TRUE;

}

void upload_buffer_shutdown(renderer_buffer* buffer) {
	buffer->size = 0;
	buffer->count = 0;
	buffer->offset = 0;
	
	buffer->shutdown(buffer);

	return;

}

b8 vertex_buffer_init(renderer_device* device, renderer_buffer* buffer, ui32 size, ui32 stride) {
	buffer->size = size;
	buffer->count = 0;
	buffer->stride = stride;
	buffer->offset = 0;

	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12:
		#ifdef CV_WINDOWS	
			buffer->init = d3d12_vertex_buffer_init;
			buffer->shutdown = d3d12_vertex_buffer_shutdown;
			buffer->upload = NULL; //NOTE: Only used for upload buffers.
		#else
			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;
		#endif
			break;
		default:
			LOG_ERROR("Buffer Backend Is Not Supported!");
			return FALSE;	
	}

	if(buffer->init(device, buffer) == FALSE) {
		LOG_ERROR("Buffer backend could not be created!");
		return FALSE;
	}

	return TRUE;
}

void vertex_buffer_shutdown(renderer_buffer* buffer) {
	buffer->size = 0;
	buffer->count = 0;
	buffer->offset = 0;
	
	buffer->shutdown(buffer);

	return;
}

b8 index_buffer_init(renderer_device* device, renderer_buffer* buffer, ui32 size) {
	buffer->size = size;
	buffer->count = 0;
	buffer->offset = 0;

	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12:
		#ifdef CV_WINDOWS	
			buffer->init = d3d12_index_buffer_init;
			buffer->shutdown = d3d12_index_buffer_shutdown;
			buffer->upload = NULL; //NOTE: Only used for upload buffers.
		#else
			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;
		#endif
			break;
		default:
			LOG_ERROR("Buffer Backend Is Not Supported!");
			return FALSE;	
	}

	if(buffer->init(device, buffer) == FALSE) {
		LOG_ERROR("Buffer backend could not be created!");
		return FALSE;
	}

	return TRUE;
}

void index_buffer_shutdown(renderer_buffer* buffer) {
	buffer->size = 0;
	buffer->count = 0;
	buffer->offset = 0;

	buffer->shutdown(buffer);

	return;
}

b8 constant_buffer_init(renderer_device* device, renderer_buffer* buffer, ui32 size, ui32 alignment) {
	buffer->size = size;
	buffer->alignment = alignment;

	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12:
			#ifdef CV_WINDOWS	

			buffer->init = d3d12_constant_buffer_init;
			buffer->shutdown= d3d12_constant_buffer_shutdown;
			buffer->upload = d3d12_constant_buffer_set;
			
			#else

			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;

			#endif
			break;
		default:
			LOG_ERROR("Buffer Backend Is Not Supported!");
			return FALSE;
	}

	if(buffer->init(device, buffer) == FALSE) {
		LOG_ERROR("Constant buffer backend could not be created!");
		return FALSE;
	}

	renderer_s* renderer = renderer_get();

	if(renderer->memory.get_buffer_handle(&renderer->device, &renderer->memory, buffer) == FALSE) {
		LOG_ERROR("Could not set ID for constant buffer!");
		return FALSE;
	}

	return TRUE;
}

void constant_buffer_shutdown(renderer_buffer* buffer) {
	buffer->size = 0;
	buffer->alignment = 0;

	buffer->shutdown(buffer);

	return;
}

b8 depth_buffer_init(renderer_device* device, depth_buffer* buffer, ui32 width, ui32 height) {
	buffer->width = width;
	buffer->height = height;

	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12:
			#ifdef CV_WINDOWS	

			buffer->init = d3d12_depth_buffer_init;
			buffer->shutdown= d3d12_depth_buffer_shutdown;
			
			#else

			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;

			#endif
			break;
		default:
			LOG_ERROR("Buffer Backend Is Not Supported!");
			return FALSE;
	}

	if(buffer->init(device, buffer) == FALSE) {
		LOG_ERROR("Depth buffer backend could not be created!");
		return FALSE;
	}

	renderer_s* renderer = renderer_get();

	if(renderer->memory.get_depth_stencil_handle(&renderer->device, &renderer->memory, buffer) == FALSE) {
		LOG_ERROR("Could not set ID for depth buffer!");
		return FALSE;
	}

	event_subscribe(CV_EVENT_WINDOW_RESIZE, (void*)buffer, depth_buffer_resize);

	return TRUE;
}

void depth_buffer_shutdown(depth_buffer* buffer) {
	buffer->width = 0;
	buffer->height = 0;

	event_unsubscribe(CV_EVENT_WINDOW_RESIZE, depth_buffer_resize);
	buffer->shutdown(buffer);

	return;
}

b8 depth_buffer_resize(ui8 type, void* listener, event_data data) {
	(void)type;

	depth_buffer* buffer = (depth_buffer*)listener;
	depth_buffer_shutdown(buffer);
	renderer_s* renderer = renderer_get();

	buffer->width = data.i32[0];
	buffer->height = data.i32[1];

	depth_buffer_init(&renderer->device, buffer, data.i32[0], data.i32[1]);

	return TRUE;
}
