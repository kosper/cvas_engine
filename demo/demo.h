#ifndef DEMO_H
#define DEMO_H

//NOTE: This header should be included first in every CVAS project.
#include <cvas.h>

/*
 * NOTE: Games need a way to store variables that will be used
 * through the game code. One way is to define every variable as a global.
 * CVAS engine provides a way to allocate memory that can store any data
 * that the game uses. Then the engine provides the pointer to the memory
 * through the function callbacks.
 */
typedef struct game_memory {
	//NOTE: meshes
	mesh3d cottage;
	mesh3d ground_plane;

	mesh3d tree_model_1;
	mesh3d tree_model_2;
	mesh3d tree_model_3;

	//NOTE: Textures.
	texture2d cottage_texture;
	texture2d ground_texture;
	texture2d tree_texture;

	//NOTE: Materials.
	material cottage_mtl;
	material ground_mtl;
	material tree_material;

	//NOTE: Lights.
	directional_light light;

	//NOTE: Misc.
	f32 camera_speed;
	f32 rotate_speed;

	b8 is_fullscreen;
} game_memory;

/*
 * NOTE: Functions below define the function callbacks that 
 * get called by the engine. The user provides a pointer to these functions.
 *
 * These functions are required to be implemented by the client.
 */

//NOTE: on_start gets called once before the game loop.
b8 on_start(application* app, void* memory);

//NOTE: on_update gets called every frame.
b8 on_update(application* app, void* memory);

//NOTE: on_render gets called every frame, when the renderer is recording commands.
b8 on_render(application* app, void* memory);

//NOTE: on_shutdown gets called once after the game loop is halted.
b8 on_shutdown(application* app, void* memory);

//NOTE: Functions bellow are not required.

//NOTE: on_event is a function callback that gets called when a registered event is fired.
b8 on_event(ui8 type, void* listener, event_data data);

void camera_controller(application* app, game_memory* gm);

#endif
