#ifndef LIGHTING_H
#define LIGHTING_H

#include <core/defines.h>
#include <Math/vec.h>

#include <Renderer/buffer.h>

typedef struct directional_light {
	vec3f direction;
	vec3f color;

	f32 intensity;

	renderer_buffer cb;
} directional_light;

CVAS_API b8 directional_light_init(directional_light* light, vec3f direction, vec3f color, f32 intensity);
CVAS_API void directional_light_shutdown(directional_light* light);

CVAS_API void directional_light_bind(directional_light* light, vec3f camera_position);

#endif
