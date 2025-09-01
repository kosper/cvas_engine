#include "demo.h"

#include <math.h>

/*
 * NOTE: This is a callback to a function that describes the configuration of the engine.
 * This funciton is always required.
 */
b8 engine_config(engine_configuration* config) {
	/*
	 * NOTE: engine_configuration is a struct that contains
	 * everything that can be configured in te engine.
	 * User is required to fill these values. If a value
	 * is not set, default values are used.
	 */

	//NOTE: Function pointers to game callbacks.
	config->on_start = on_start;
	config->on_update = on_update;
	config->on_render = on_render;
	config->on_shutdown = on_shutdown;

	//NOTE: Window configuration.
	config->platform.width = 800;
	config->platform.height = 600;
	config->platform.x = 0;
	config->platform.y = 0;
	config->platform.title = "Demo";
	config->platform.set_fullscreen = FALSE;

	//NOTE: Logger configuration.
	config->logger.write_to_file = TRUE;
	config->logger.filepath = "cvas.log";

	//NOTE: Renderer configuration.
	config->renderer.backend = CV_RENDERER_D3D12;
	config->renderer.triple_buffering = TRUE;
	config->renderer.resolution.width = config->platform.width;
	config->renderer.resolution.height = config->platform.height;

	//NOTE: Engine configuration.
	config->framerate_lock = TRUE;
	config->framerate_target = 60;

	/*
	 * NOTE: Initialize game memory that will get passed to the user
	 * by the engine in the callbacks. User is responsible for freeing this
	 * memory.
	 */

	config->memory = (game_memory*)platform_allocate(sizeof(game_memory), TRUE);

	return TRUE;
}

b8 on_start(application* app, void* memory) {
	/*
	 * NOTE: Logging in the command line. There are multiple
	 * logging levels such us DEBUG and NOTICE.
	 * In release builds only WARNING, ERROR, CRITICAL and ALERT are 
	 * logged. Logging also supports formatted strings!
	 */
	LOG_INFO("GAME INIT");
	
	game_memory* gm = (game_memory*)memory;

	/*
	 * NOTE: Client can subscribe to different events and provide a callback
	 * to each event. Mind that the client can use the same callback for
	 * two events. The event system also accepts a listener that will get passed
	 * into the event callback and can be handled by the client.
	 *
	 * In this example, the on_event function gets called when the window closes, and does
	 * not accept a listener.
	 */
	event_subscribe(CV_EVENT_WINDOW_CLOSE, NULL, on_event);
	
	f32 camera_aspect_ratio = 1280.0f/720.0f;

	/*
	 * NOTE: The main camera should always be set by the user. 
	 * A main camera already exists in the application struct(TODO: for now) and client should just
	 * initialize it with the wanted values. The camera should always be freed by the client.
	 *
	 * There are two types of camera projections. Perspective and Orthographic. Client can choose
	 * what projection they want their camera to be initialized to.
	 * In this example we initialize a camera with a perspective projection, with
	 * a field of view of 50 degrees, an aspect ratio of 16:9 and near-far values of
	 * 0.1 and 200.
	 */
	perspective_camera_init(&app->main_camera, 50.0f, camera_aspect_ratio, 0.1f, 200.0f);

	gm->camera_speed = 10.0f;
	gm->rotate_speed = 3.0f;

	/*
	 * NOTE: User can set the position of the camera wherever they choose in world space.
	 */
	camera_set_position(&app->main_camera, { 0.0f, 0.0f, 20.0f });

	/*
	 * NOTE: Textures can be initialized by providing a pointer to the texture, the filepaht
	 * of the texture image and a sampler mode(TODO: for now).
	 */
	if(texture2d_init(&gm->ground_texture, "../demo/assets/ground_texture.png", SAMPLER_MODE_DEFAULT) == FALSE) {
		LOG_CRITICAL("GAME: Ground texture can not be initialized.");
		return FALSE;
	}

	if(texture2d_init(&gm->cottage_texture, "../demo/assets/cottage_texture.png", SAMPLER_MODE_DEFAULT) == FALSE) {
		LOG_CRITICAL("GAME: Cottage texture can not be initialized.");
		return FALSE;
	}

	if(texture2d_init(&gm->tree_texture, "../demo/assets/tree_texture.png", SAMPLER_MODE_DEFAULT) == FALSE) {
		LOG_CRITICAL("GAME: Tree texture can not be initialized.");
		return FALSE;
	}

	/*
	 * NOTE: Materials can be created manually, or by using an mtl file.
	 * Now materials only support values for ambient reflection, specular strength
	 * and shinyness. Only albedo textures are supported for now.
	 */
	material_properties mat_props = {0};

	mat_props.ambient_reflection = 0.8f;
	mat_props.specular_strength = 0.1f;
	mat_props.shinyness = 32.0f;

	if(material_init(&gm->ground_mtl, &gm->ground_texture, mat_props) == FALSE) {
		LOG_CRITICAL("GAME: Ground material can not be initialized.");
		return FALSE;
	}

	//NOTE: Here we load a material from a file.
	if(material_mtl_init(&gm->cottage_mtl, &gm->cottage_texture, "../demo/assets/cottage_obj.mtl") == FALSE) {
		LOG_CRITICAL("GAME: Cottage material can not be initialized.");
		return FALSE;
	}

	if(material_mtl_init(&gm->tree_material, &gm->tree_texture, "../demo/assets/DeadTree.mtl") == FALSE) {
		LOG_CRITICAL("GAME: Tree material can not be initialized.");
		return FALSE;
	}

	if(directional_light_init(&gm->light, { 10.0f, 10.0f, 50.0f }, { 1.0f, 0.8f, 1.0f }, 1.0f) == FALSE) {
		LOG_CRITICAL("GAME: Directional light can not be initialized.");
		return FALSE;
	}

	/*
	 * NOTE: Meshes can be loaded from a file, or by using functions that
	 * the engine provides for primitives(TODO: only cube for now). Meshes
	 * in the time being, require a transform that represents their position
	 * in the world, the filepath that the mesh exists in, and a material.
	 */
	transform3d ground_transform = { 
		{0.0f, -5.0f, 0.0f}, //NOTE: Position.
		{100.0f, 0.2f, 100.0f}, //NOTE: Scale
		{0.0f, 0.0f, 0.0f} //NOTE: Rotation
	};

	//NOTE: Mesh loader only supports triangulated meshes.
	mesh3d_init_obj(&gm->ground_plane, ground_transform, "../demo/assets/ground.obj", &gm->ground_mtl);

	transform3d cottage_transform = { 
		{10.0f, -5.0f, -10.0f},
		{1.0f, 1.0f, 1.0f},
		{0.0f, 0.0f, 0.0f}
	};

	mesh3d_init_obj(&gm->cottage, cottage_transform, "../demo/assets/cottage_obj.obj", &gm->cottage_mtl);

	transform3d tree_transform;

	tree_transform.position = { 5.0f, -6.0f, 5.0f };
	tree_transform.rotation= { 0.0f, 0.0f, 0.0f };
	tree_transform.scale= { 1.0f, 1.0f, 1.0f };

	mesh3d_init_obj(&gm->tree_model_1, tree_transform, "../demo/assets/DeadTree.obj", &gm->tree_material);

	tree_transform.position = { -5.0f, -6.0f, 10.0f };
	tree_transform.rotation= { 0.0f, 0.0f, 0.0f };
	tree_transform.scale= { 1.0f, 1.0f, 1.0f };

	mesh3d_init_obj(&gm->tree_model_2, tree_transform, "../demo/assets/DeadTree.obj", &gm->tree_material);

	tree_transform.position = { 7.0f, -6.0f, -30.0f };
	tree_transform.rotation= { 0.0f, 0.0f, CV_DEG_TO_RAD(50.0f) };
	tree_transform.scale= { 1.0f, 1.5f, 1.0f };

	mesh3d_init_obj(&gm->tree_model_3, tree_transform, "../demo/assets/DeadTree.obj", &gm->tree_material);

	return TRUE;
}

b8 on_event(ui8 type, void* listener, event_data data) {
	LOG_INFO("Event hit!");
	LOG_INFO("%f ctan: %f, cv_tan: %f", 45.0, tan(45.0), cv_tan(45.0));
	LOG_INFO("%f ctan: %f, cv_tan: %f", 6.43, tan(6.43), cv_tan(6.43));
	LOG_INFO("%f ctan: %f, cv_tan: %f", 21345.0, tan(21345.0), cv_tan(21345.0));
	LOG_INFO("%f ctan: %f, cv_tan: %f", -239.0, tan(-239.0), cv_tan(-239.0));
	LOG_INFO("%f ctan: %f, cv_tan: %f", 0.8923, tan(0.8923), cv_tan(0.8923));

	return TRUE;
}

b8 on_update(application* app, void* memory) {
	game_memory* gm = (game_memory*)memory;

	b8 is_fullscreen = ((game_memory*)memory)->is_fullscreen;

	//NOTE: By using the input system we can get input by the user.
	if(cv_key_released(CV_F5)) {
		//NOTE: In this example we set the window to fullscreen if f5 is pressed.
		is_fullscreen = (engine_is_fullscreen() == TRUE) ? FALSE : TRUE;
		platform_set_fullscreen(is_fullscreen);
	}

	camera_controller(app, gm);

	return TRUE;
}

//NOTE: This is a helper function that implements a camera controller.
void camera_controller(application* app, game_memory* gm) {
	f32 boost = 1.0f;

	if(cv_key_down(CV_L_SHIFT))
			boost = 1.5f;

	//NOTE: Camera translation is applied relative to the camera position and rotation.
	if(cv_key_down(CV_W))
		camera_translate(&app->main_camera, {0.0f, 0.0f, -gm->camera_speed * app->delta_time * boost});
	if(cv_key_down(CV_A))
		camera_translate(&app->main_camera, {-gm->camera_speed * app->delta_time * boost, 0.0f, 0.0f});
	if(cv_key_down(CV_S))
		camera_translate(&app->main_camera, {0.0f, 0.0f, gm->camera_speed * app->delta_time * boost});
	if(cv_key_down(CV_D))
		camera_translate(&app->main_camera, {gm->camera_speed * app->delta_time * boost, 0.0f, 0.0f});

	//NOTE: Rotation happens by the Q and E key.
	if(cv_key_down(CV_Q)) {
		camera_rotate(&app->main_camera, {0.0f, gm->rotate_speed * app->delta_time * boost, 0.0f});
	}
	else if(cv_key_down(CV_E)) {
		camera_rotate(&app->main_camera, {0.0f, -gm->rotate_speed * app->delta_time * boost, 0.0f});
	}

	return;
}

b8 on_render(application* app, void* memory) {
	game_memory* gm = (game_memory*)memory;

	//NOTE: Renderer command to clear the screen to a selected color.
	renderer_clear_screen({0.765f, 0.765f, 0.929f, 1.0f});

	//NOTE: Right now we can only have one light.
	directional_light_bind(&gm->light, camera_get_position(&app->main_camera));

	mesh3d_draw(&gm->ground_plane);
	mesh3d_draw(&gm->cottage);
	mesh3d_draw(&gm->tree_model_1);
	mesh3d_draw(&gm->tree_model_2);
	mesh3d_draw(&gm->tree_model_3);

	return TRUE;
}

b8 on_shutdown(application* app, void* memory) {
	game_memory* gm = (game_memory*)memory;

	//TODO: This is a temporary measure to prevent resources from being.
	//freed while GPU is still executing commands.
	renderer_flush_gpu();

	//NOTE: Shutdown all the resources used.
	directional_light_shutdown(&gm->light);

	mesh3d_shutdown(&gm->ground_plane);
	mesh3d_shutdown(&gm->cottage);
	mesh3d_shutdown(&gm->tree_model_1);
	mesh3d_shutdown(&gm->tree_model_2);
	mesh3d_shutdown(&gm->tree_model_3);

	material_shutdown(&gm->ground_mtl);
	material_shutdown(&gm->cottage_mtl);
	material_shutdown(&gm->tree_material);

	texture2d_shutdown(&gm->ground_texture);
	texture2d_shutdown(&gm->cottage_texture);
	texture2d_shutdown(&gm->tree_texture);

	camera_shutdown(&app->main_camera);

	platform_free(memory, sizeof(game_memory), TRUE);

	LOG_INFO("GAME SHUTDOWN");

	return TRUE;
}
