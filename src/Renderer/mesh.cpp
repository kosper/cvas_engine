#include <Renderer/mesh.h>
#include <Renderer/renderer.h>

#include <Core/logger.h>
#include <Core/cv_string.h>
#include <Core/core_utils.h>

#include <Loaders/mesh_loader.h>

b8 mesh2d_sprite_init(mesh2d* handle, transform2d transform, material* mat) {
	handle->mat = mat;

	f32 sprite_vertices[] = {
		-1.0f,-1.0f, 0.0f, 0.0f, 1.0f,
		-1.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        	 1.0,  1.0f, 0.0f, 1.0f, 0.0f,
        	 1.0f,-1.0f, 0.0f, 1.0f, 1.0f
	};

	i32 sprite_indices[] = { 0, 2, 3, 0, 1, 2 };

	renderer_s* renderer = renderer_get();

	if(constant_buffer_init(&renderer->device, &handle->model_view_buffer, 256, 0) == FALSE) {
		LOG_ERROR("Mesh: Could not initialize model buffer!");
		return FALSE;
	}

	handle->model_view = mat4f_create_identity();

	handle->transform.position.x = transform.position.x;
	handle->transform.position.y = transform.position.y;

	handle->transform.scale.x = transform.scale.x;
	handle->transform.scale.y = transform.scale.y;
	handle->transform.rotation = transform.rotation;

	if(vertex_buffer_init(&renderer->device, &handle->vb, ARRAY_ELEMENT_COUNT(sprite_vertices, f32) * sizeof(f32), 5 * sizeof(f32)) == FALSE) {
		LOG_ERROR("Mesh: Cannot initialize vertex buffer.");
		return FALSE;
	}

	if(index_buffer_init(&renderer->device, &handle->ib, ARRAY_ELEMENT_COUNT(sprite_indices, i32) * sizeof(i32)) == FALSE) {
		LOG_ERROR("Mesh: Cannot initialize index buffer.");
		return FALSE;
	}

	renderer_upload_static_vertices(&handle->vb, sprite_vertices, 20 * sizeof(f32)); 
	renderer_upload_static_indices(&handle->ib, sprite_indices, 6 * sizeof(i32)); 

	return TRUE;
}

void mesh2d_shutdown(mesh2d* handle) {
	constant_buffer_shutdown(&handle->model_view_buffer);
	vertex_buffer_shutdown(&handle->vb);
	index_buffer_shutdown(&handle->ib);

	return;
}

//TODO: THIS IS OLD AND WRONG.
void mesh2d_draw(mesh2d* handle) {
	renderer_s* renderer = renderer_get();

	renderer->bind_shader(renderer, &renderer->shaders[SHADER_TYPE_DEFAULT]);

	renderer->set_uniform_buffer(renderer, 2, &handle->model_view_buffer);
	renderer->set_uniform_constants(renderer, 1, 0, &handle->mat->albedo_tx->thandle, sizeof(i32));

	renderer->draw(renderer, &handle->vb, &handle->ib);

	return;
}

void mesh2d_translate(mesh2d* handle, vec2f position) {
	handle->transform.position.x += position.x;
	handle->transform.position.y += position.y;

	//mesh2d_update_view(handle);

	return;
}

void mesh2d_update_view(mesh2d* handle) {
	handle->model_view = mat4f_mul(
			mat4f_mul(
				mat4f_translate(mat4f_create_identity(), { handle->transform.position.x, handle->transform.position.y, 0.0f, 0.0f }),
				mat4f_rotate_euler_z(mat4f_create_identity(), handle->transform.rotation)
			),

			mat4f_scale(mat4f_create_identity(), { handle->transform.scale.x, handle->transform.scale.y, 1.0f, 0.0f })
	);

	handle->model_view_buffer.upload(&handle->model_view_buffer, (void*)&handle->model_view, sizeof(mat4f));

	return;
}

b8 mesh3d_init_cube(mesh3d* handle, transform3d transform, material* mat) {
	handle->mat = mat;

	f32 cube_vertices[] = {
		-1.0f, -1.0f, -1.0f, 0.0f, 0.0f,  -0.577f, -0.577f, -0.577f,
		1.0f, -1.0f, -1.0f, 1.0f, 0.0f,   0.577f, -0.577f, -0.577f,
		1.0f,  1.0f, -1.0f, 1.0f, 1.0f,   0.577f,  0.577f, -0.577f,
		-1.0f,  1.0f, -1.0f, 0.0f, 1.0f,  -0.577f,  0.577f, -0.577f,
		-1.0f, -1.0f,  1.0f, 0.0f, 0.0f,  -0.577f, -0.577f,  0.577f,
		1.0f, -1.0f,  1.0f, 1.0f, 0.0f,   0.577f, -0.577f,  0.577f,
		1.0f,  1.0f,  1.0f, 1.0f, 1.0f,   0.577f,  0.577f,  0.577f,
		-1.0f,  1.0f,  1.0f, 0.0f, 1.0f,  -0.577f,  0.577f,  0.577f
	};

	i32 cube_indices[] = {
	    0, 2, 1,
	    2, 0, 3,
	    4, 5, 6,
	    6, 7, 4,
	    0, 7, 3,
	    7, 0, 4,
	    1, 6, 5,
	    6, 1, 2,
	    0, 5, 4,
	    5, 0, 1,
	    3, 6, 2,
	    6, 3, 7
	};

	renderer_s* renderer = renderer_get();

	if(constant_buffer_init(&renderer->device, &handle->model_view_buffer, 256, 0) == FALSE) {
		LOG_ERROR("Mesh: Could not initialize model buffer!");
		return FALSE;
	}

	handle->model_view = mat4f_create_identity();

	handle->transform.position.x = transform.position.x;
	handle->transform.position.y = transform.position.y;
	handle->transform.position.z = transform.position.z;

	handle->transform.scale.x = transform.scale.x;
	handle->transform.scale.y = transform.scale.y;
	handle->transform.scale.z = transform.scale.z;

	handle->transform.rotation.x = transform.rotation.x;
	handle->transform.rotation.y = transform.rotation.y;
	handle->transform.rotation.z = transform.rotation.z;

	mesh3d_update_view(handle);

	if(vertex_buffer_init(&renderer->device, &handle->vb, ARRAY_ELEMENT_COUNT(cube_vertices, f32) * sizeof(f32), 8 * sizeof(f32)) == FALSE) {
		LOG_ERROR("Mesh: Cannot initialize vertex buffer.");
		return FALSE;
	}

	if(index_buffer_init(&renderer->device, &handle->ib, ARRAY_ELEMENT_COUNT(cube_indices, i32) * sizeof(i32)) == FALSE) {
		LOG_ERROR("Mesh: Cannot initialize index buffer.");
		return FALSE;
	}

	renderer_upload_static_vertices(&handle->vb, cube_vertices, ARRAY_ELEMENT_COUNT(cube_vertices, f32) * sizeof(f32)); 
	renderer_upload_static_indices(&handle->ib, cube_indices, ARRAY_ELEMENT_COUNT(cube_indices, i32) * sizeof(i32)); 

	return TRUE;
}

b8 mesh3d_init_obj(mesh3d* handle, transform3d transform, const char* filepath, material* mat) {
	mesh_file_content content;

	if(parse_obj_file(filepath, &content) == FALSE) {
		LOG_ERROR("Mesh: Could not create mesh!");
		return FALSE;
	}

	handle->mat = mat;
	renderer_s* renderer = renderer_get();

	if(constant_buffer_init(&renderer->device, &handle->model_view_buffer, 256, 0) == FALSE) {
		LOG_ERROR("Mesh: Could not initialize model buffer!");
		return FALSE;
	}

	handle->model_view = mat4f_create_identity();

	handle->transform.position.x = transform.position.x;
	handle->transform.position.y = transform.position.y;
	handle->transform.position.z = transform.position.z;

	handle->transform.scale.x = transform.scale.x;
	handle->transform.scale.y = transform.scale.y;
	handle->transform.scale.z = transform.scale.z;

	handle->transform.rotation.x = transform.rotation.x;
	handle->transform.rotation.y = transform.rotation.y;
	handle->transform.rotation.z = transform.rotation.z;

	mesh3d_update_view(handle);

	if(vertex_buffer_init(&renderer->device, &handle->vb, content.total_vertices * sizeof(f32) * 8, 8 * sizeof(f32)) == FALSE) {
		LOG_ERROR("Mesh: Cannot initialize vertex buffer.");
		return FALSE;
	}

	if(index_buffer_init(&renderer->device, &handle->ib, content.total_indices * sizeof(i32)) == FALSE) {
		LOG_ERROR("Mesh: Cannot initialize index buffer.");
		return FALSE;
	}

	renderer_upload_static_vertices(&handle->vb, content.vertices , content.total_vertices * sizeof(f32) * 8); 
	renderer_upload_static_indices(&handle->ib, content.indices, content.total_indices * sizeof(i32));

	return TRUE;
}

void mesh3d_shutdown(mesh3d* handle) {
	//texture2d_shutdown(&handle->texture);
	constant_buffer_shutdown(&handle->model_view_buffer);
	vertex_buffer_shutdown(&handle->vb);
	index_buffer_shutdown(&handle->ib);

	return;
}

void mesh3d_draw(mesh3d* handle) {
	renderer_s* renderer = renderer_get();

	renderer->set_uniform_buffer(renderer, 1, &handle->model_view_buffer);
	material_bind(handle->mat);

	renderer->draw(renderer, &handle->vb, &handle->ib);

	return;
}

void mesh3d_translate(mesh3d* handle, vec3f position) {
	handle->transform.position.x += position.x;
	handle->transform.position.y += position.y;
	handle->transform.position.z += position.z;

	mesh3d_update_view(handle);

	return;
}

void mesh3d_euler_rotate_x(mesh3d* handle, f32 angle) {
	handle->transform.rotation.x += angle;

	mesh3d_update_view(handle);

	return;
}

void mesh3d_update_view(mesh3d* handle) {
	mat4f scale = mat4f_scale(mat4f_create_identity(), { handle->transform.scale.x, handle->transform.scale.y, handle->transform.scale.z, 0.0f });
	mat4f rotate = mat4f_rotate_euler_xyz(mat4f_create_identity(), { handle->transform.rotation.x, handle->transform.rotation.y, handle->transform.rotation.z, 0.0f });
	mat4f translate = mat4f_translate(mat4f_create_identity(), { handle->transform.position.x, handle->transform.position.y, handle->transform.position.z, 0.0f });

	handle->model_view = mat4f_mul(translate, mat4f_mul(rotate, scale));
	handle->model_view_buffer.upload(&handle->model_view_buffer, (void*)&handle->model_view, sizeof(mat4f));

	return;
}
