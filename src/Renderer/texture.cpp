#include <Renderer/texture.h>

#include <Core/logger.h>
#include <Math/math_utils.h>

/*
 * NOTE: This is a temporary solution to load image files. 
 * Eventually, CVAS engine will provide its own png, jpeg, bmp loaders.
 */
#define STB_IMAGE_IMPLEMENTATION
#include <Vendor/stb_image.h>

#ifdef CV_WINDOWS
	#include <D3D12/d3d12_texture.h>
#endif

b8 sampler_init(sampler* s) {
	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12: {
		#ifdef CV_WINDOWS	
			s->init = d3d12_sampler_init;
			s->shutdown = d3d12_sampler_shutdown;
			s->create = d3d12_sampler_create;
		#else
			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;
		#endif
			break;

		}
		default:
			LOG_ERROR("Renderer Backend Is Not Supported!");
			return FALSE;
	};

	s->mode = SAMPLER_MODE_DEFAULT;

	if(s->init(s) == FALSE) {
		LOG_ERROR("Renderer: Cannot initialize sampler!");
		return FALSE;
	}


	return TRUE;
}

void sampler_shutdown(sampler* s) {
	if(s->shutdown != NULL)
		s->shutdown(s);

	return;
}

b8 texture2d_init(texture2d* tx, const char* filepath, SAMPLER_MODE mode) {
	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12: {
		#ifdef CV_WINDOWS	
			tx->init = d3d12_texture2d_init;
			tx->shutdown = d3d12_texture2d_shutdown;
		#else
			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;
		#endif
			break;

		}
		default:
			LOG_ERROR("Renderer Backend Is Not Supported!");

			return FALSE;
	};

	//TODO: dont do this every time plssssss.
	stbi_set_flip_vertically_on_load(1);

	tx->data = stbi_load(filepath, &tx->width, &tx->height, &tx->channels, 4);
	tx->filepath = filepath;

	renderer_s* renderer = renderer_get();

	if(tx->data == NULL) {
		LOG_ERROR("STBI: Could not load texture %s from disk.", filepath);
		return FALSE;
	}

	if(!(is_power_of_two(tx->width) && is_power_of_two(tx->height))) {
		LOG_ERROR("STBI: texture %s dimensions should be a power of two.", filepath);
		return FALSE;
	}

	if(tx->init(&renderer->device, tx) == FALSE) {
		LOG_ERROR("Renderer: texture %s cannot be initialized.", filepath);
		return FALSE;
	}

	renderer->memory.get_texture2d_handle(&renderer->device, &renderer->memory, tx);

	tx->shandle = shader_get_sampler(&renderer->shaders[SHADER_TYPE_DEFAULT], mode);	

	//TODO: Is this where it needs to be?
	renderer_upload_texture2d(tx);

	LOG_INFO("Texture: %s, initialized!", filepath);

	return TRUE;
}

void texture2d_shutdown(texture2d* tx) {
	if(tx->data != NULL) {
		stbi_image_free(tx->data);
		tx->width = 0;
		tx->height = 0;
		tx->channels = 0;
	}

	if(tx->shutdown != NULL) {
		tx->shutdown(tx);
	}

	LOG_INFO("Texture %s shutdown!", tx->filepath);

	return;
}
