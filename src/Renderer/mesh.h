#ifndef MESH_H
#define MESH_H

#include <Core/defines.h>

#include <Renderer/texture.h>
#include <Renderer/buffer.h>
#include <Renderer/material.h>

#include <Math/mat.h>
#include <Math/vec.h>

/*
 * NOTE: This file contains all the functions and structs used to create
 * a mesh and render it to the screen. This is far from finished. In the
 * final version we will use materials instead of raw textures as well as
 * a resource manager so we don't hold the actual buffers inside the mesh.
 */

//TODO: Remove 2d stuff.
typedef struct transform2d {
	vec2f position;
	vec2f scale;

	f32 rotation;
} transform2d;

typedef struct mesh2d {
	transform2d transform;
	mat4f model_view;

	renderer_buffer vb;
	renderer_buffer ib;
	renderer_buffer model_view_buffer;

	material* mat;
	//texture2d* texture;
} mesh2d;


CVAS_API b8 mesh2d_sprite_init(mesh2d* handle, transform2d transform, material* mat);
CVAS_API void mesh2d_shutdown(mesh2d* handle);

CVAS_API void mesh2d_draw(mesh2d* handle);
CVAS_API void mesh2d_translate(mesh2d* handle, vec2f position);

void mesh2d_update_view(mesh2d* handle);

typedef struct transform3d {
	vec3f position;
	vec3f scale;
	vec3f rotation;
} transform3d;

typedef struct mesh3d {
	transform3d transform;
	mat4f model_view;

	renderer_buffer model_view_buffer;
	renderer_buffer vb;
	renderer_buffer ib;

	material* mat;
} mesh3d;

CVAS_API b8 mesh3d_init_cube(mesh3d* handle, transform3d transform, material* mat);
CVAS_API b8 mesh3d_init_obj(mesh3d* handle, transform3d transform, const char* filepath, material* mat);

CVAS_API void mesh3d_shutdown(mesh3d* handle);

CVAS_API void mesh3d_draw(mesh3d* handle);
CVAS_API void mesh3d_translate(mesh3d* handle, vec3f position);

CVAS_API void mesh3d_euler_rotate_x(mesh3d* handle, f32 angle);

CVAS_API void mesh3d_update_view(mesh3d* handle);

#endif
