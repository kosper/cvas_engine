#include <Renderer/camera.h>

#include <Core/logger.h>
#include <Math/vec.h>

#include <Renderer/renderer.h>

//NOTE: Helper functions to reduce reusable code.
static void camera_calculate_view_projection(camera* c);
static b8 camera_create(camera* c);

b8 ortho_camera_init(camera* c, f32 aspect_ratio) {
	c->aspect_ratio = aspect_ratio;
	c->is_orthographic = TRUE;

	c->projection = mat4f_orthographic(-1.0f * aspect_ratio, 1.0f * aspect_ratio, -1.0f, 1.0f, -1.0f, 1.0f);

	camera_create(c);	

	LOG_INFO("Camera: Orthographic Camera initialized!");

	return TRUE;
}

b8 perspective_camera_init(camera* c, f32 fov, f32 aspect_ratio, f32 nearz, f32 farz) {
	c->aspect_ratio = aspect_ratio;
	c->nearz = nearz;
	c->farz = farz;
	c->fov = fov;

	c->is_orthographic = FALSE;

	c->projection = mat4f_perspective(fov, aspect_ratio, nearz, farz);

	camera_create(c);	

	LOG_INFO("Camera: Perspective Camera initialized!");		
	
	return TRUE;
}

void camera_set_position(camera* c, vec3f position) {
	c->position.x = position.x;
	c->position.y = position.y;
	c->position.z = position.z;
	c->position.w = 0.0f;

	camera_calculate_view_projection(c);

	return;
}

void camera_set_rotation(camera* c, vec3f rotation) {
	c->rotation.x = rotation.x;
	c->rotation.y = rotation.y;
	c->rotation.z = rotation.z;
	c->rotation.w = 0.0f;

	camera_calculate_view_projection(c);

	return;

}

vec3f camera_get_position(camera* c) {
	return { c->position.x, c->position.y, c->position.z };
}

void camera_translate(camera* c, vec3f local_movement) {
	mat4f rot = mat4f_rotate_euler_xyz(mat4f_create_identity(), c->rotation);

	vec3f right = { rot.r1.x, rot.r1.y, rot.r1.z };
	vec3f up = { rot.r2.x, rot.r2.y, rot.r2.z };
	vec3f forward = { rot.r3.x, rot.r3.y, rot.r3.z };

	vec3f world_delta = vec3f_add(vec3f_add(
					vec3f_mul_s(right, local_movement.x),
					vec3f_mul_s(up, local_movement.y)
				),

				vec3f_mul_s(forward, local_movement.z)
			);

	c->position = vec4f_add(c->position, vec3f_to_4f(world_delta));

	camera_calculate_view_projection(c);

	return;
}

void camera_rotate(camera* c, vec3f rotation) {
	c->rotation.x += rotation.x;
	c->rotation.y += rotation.y;
	c->rotation.z += rotation.z;
	c->rotation.w = 0.0f;

	camera_calculate_view_projection(c);

	return;
}

void camera_shutdown(camera* c) {
	c->aspect_ratio = 0.0f;
	c->nearz = 0.0f;
	c->farz = 0.0f;
	c->fov = 0.0f;

	c->view = mat4f_create_identity();
	c->projection= mat4f_create_identity();
	c->view_projection= mat4f_create_identity();

	constant_buffer_shutdown(&c->buffer);

	LOG_INFO("Camera shutdown!");
		
	return;
}

void camera_resize(camera* c, f32 aspect_ratio) {
	c->aspect_ratio = aspect_ratio;

	if(c->is_orthographic == TRUE)
		c->projection = mat4f_orthographic(-1.0f * aspect_ratio, 1.0f * aspect_ratio, -1.0f, 1.0f, -1.0f, 1.0f);
	else
		c->projection = mat4f_perspective(c->fov, aspect_ratio, c->nearz, c->farz);

	camera_calculate_view_projection(c);

	return;
}

void camera_set_fov(camera* c, f32 fov) {
	if(c->is_orthographic == TRUE) {
		LOG_WARNING("Camera: FOV Cannot be changed on an orthographic view!");
		return;
	}

	c->fov = fov;
	c->projection = mat4f_perspective(fov, c->aspect_ratio, c->nearz, c->farz);

	camera_calculate_view_projection(c);

	return;
}

void camera_set_near_far(camera* c, f32 nearz, f32 farz) {
	if(c->is_orthographic == TRUE) {
		LOG_WARNING("Camera: Near and Far cannot be changed on an orthographic view!");
		return;
	}

	c->nearz = nearz;
	c->farz = farz;
	c->projection = mat4f_perspective(c->fov, c->aspect_ratio, nearz, farz);

	camera_calculate_view_projection(c);

	return;
}

static b8 camera_create(camera* c) {
	renderer_s* renderer = renderer_get(); 

	c->position.x = 0.0f;
	c->position.y = 0.0f;
	c->position.z = 0.0f;
	c->position.w = 0.0f;

	c->rotation.x = 0.0f;
	c->rotation.y = 0.0f;
	c->rotation.z = 0.0f;
	c->rotation.w = 0.0f;

	c->view = mat4f_create_identity();	

	if(constant_buffer_init(&renderer->device, &c->buffer, 256, 256) == FALSE) {
		LOG_ERROR("Could not initialize camera buffer!");
		return FALSE;
	}

	camera_calculate_view_projection(c);

	return TRUE;
}

static void camera_calculate_view_projection(camera* c) {
	c->view = mat4f_mul(mat4f_rotate_euler_xyz(mat4f_create_identity(), c->rotation), mat4f_translate(mat4f_create_identity(), vec4f_negate(c->position)));
	c->view_projection = mat4f_mul(c->projection, c->view);

	c->buffer.upload(&c->buffer, (void*)&c->view_projection, sizeof(mat4f));

	return;
}
