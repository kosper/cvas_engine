#ifndef MATERIAL_H
#define MATERIAL_H

#include <Core/defines.h>

#include <Renderer/texture.h>
#include <Renderer/renderer_types.h>
#include <Renderer/buffer.h>

typedef struct material_properties {
	f32 ambient_reflection;	
	f32 specular_strength;	
	f32 shinyness;	
} material_properties;

typedef struct material {
	material_properties props;

	texture2d* albedo_tx;

	renderer_buffer buffer;	
} material;

CVAS_API b8 material_init(material* mat, texture2d* albedo_tx, material_properties props);
CVAS_API b8 material_mtl_init(material* mat, texture2d* albedo_tx, const char* filepath);

CVAS_API void material_shutdown(material* mat);

CVAS_API void material_bind(material* mat);

#endif
