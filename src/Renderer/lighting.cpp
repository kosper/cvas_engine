#include <Renderer/lighting.h>

#include <Core/logger.h>
#include <Renderer/renderer.h>

#pragma pack(push, 1)

typedef struct directional_light_cb {
	vec3f direction; f32 intensity;
	vec3f color; f32 _pad0;
	vec3f camera_position; f32 _pad1;
} directional_light_cb;

#pragma pack(pop)

b8 directional_light_init(directional_light* light, vec3f direction, vec3f color, f32 intensity) {
	light->color = color;
	light->direction = direction;
	light->intensity = intensity;

	renderer_s* renderer = renderer_get();

	if(constant_buffer_init(&renderer->device, &light->cb, 256, 0) == FALSE) {
		LOG_ERROR("Lighting: Could not create constant buffer.!");
		return FALSE;
	}

	
	return TRUE;	
}

void directional_light_shutdown(directional_light* light) {
	constant_buffer_shutdown(&light->cb);

	return;
}

void directional_light_bind(directional_light* light, vec3f camera_position) {
	renderer_s* renderer = renderer_get();

	directional_light_cb cb = {0};

	cb.direction = light->direction;
	cb.color = light->color;
	cb.camera_position = camera_position;
	cb.intensity = light->intensity;

	light->cb.upload(&light->cb, &cb, sizeof(directional_light_cb));

	renderer->set_uniform_buffer(renderer, 3, &light->cb);	

	return;
}
