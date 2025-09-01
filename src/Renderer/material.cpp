#include <Renderer/material.h>
#include <Renderer/renderer.h>

#include <Core/logger.h>
#include <Core/cv_assert.h>

#include <Loaders/material_loader.h>

#pragma pack(push, 1)

typedef struct material_cb {
	f32 ambient_reflection;
	f32 specular_strength;
	f32 shinyness;
	f32 pad0;

	i32 texture_index;
	i32 sampler_index;
} material_cb;

#pragma pack(pop)

b8 material_init(material* mat, texture2d* albedo_tx, material_properties props) {
	CV_ASSERT(albedo_tx != NULL, "Albedo texture must be provided to material!");

	if(albedo_tx->thandle == INVALID_RESOURCE_HANDLE) {
		LOG_ERROR("Material: Albedo texture doesn't have a valid handle!");
		return FALSE;
	}

	mat->props.ambient_reflection = props.ambient_reflection;
	mat->props.specular_strength = props.specular_strength;
	mat->props.shinyness = props.shinyness;
	
	mat->albedo_tx = albedo_tx;

	renderer_s* renderer = renderer_get();

	if(constant_buffer_init(&renderer->device, &mat->buffer, 256, 0) == FALSE) {
		LOG_ERROR("Material: Could not create constant buffer.!");
		return FALSE;
	}

	material_cb cb = {0};

	cb.ambient_reflection = props.ambient_reflection;
	cb.specular_strength = props.specular_strength;
	cb.shinyness = props.shinyness;
	cb.texture_index = albedo_tx->thandle;
	cb.sampler_index = albedo_tx->shandle;

	mat->buffer.upload(&mat->buffer, &cb, sizeof(material_cb));

	return TRUE;
}

b8 material_mtl_init(material* mat, texture2d* albedo_tx, const char* filepath) {
	material_file_content content = { 0 };
	
	if(parse_mtl_file(filepath, &content) == FALSE) {
		LOG_ERROR("Material: Could not parse material %s", filepath);	
		return FALSE;
	}

	material_properties properties = {0};
	properties.ambient_reflection = content.d;
	properties.specular_strength = content.ni;
	properties.shinyness = content.ns;

	if(material_init(mat, albedo_tx, properties) == FALSE)
		return FALSE;

	return TRUE;
}

void material_shutdown(material* mat) {
	mat->albedo_tx = NULL;

	constant_buffer_shutdown(&mat->buffer);

	return;
}

void material_bind(material* mat) {
	renderer_s* renderer = renderer_get();

	renderer->set_uniform_buffer(renderer, 2, &mat->buffer);

	return;
}
