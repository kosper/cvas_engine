#ifndef ENGINE_H
#define ENGINE_H

#include <Core/defines.h>
#include <Core/events.h>
#include <Core/input.h>

#include <Platform/platform.h>
#include <Renderer/renderer.h>
#include <Renderer/camera.h>
				
typedef struct application {
	//NOTE: These variables can be set.
	camera main_camera;

	//NOTE: These varibles are provided by the engine and should not be changed.
	f32 delta_time;
} application;

typedef struct engine_configuration {
	platform_configuration platform;	
	logger_configuration logger;
	renderer_configuration renderer;

	b8 (*on_start)(application* app, void* memory);
	b8 (*on_update)(application* app, void* memory);
	b8 (*on_render)(application* app, void* memory);
	b8 (*on_shutdown)(application* app, void* memory);

	b8 framerate_lock;
	ui32 framerate_target;

	void* memory;
} engine_configuration;

typedef struct engine_s {
	/* 
	 * NOTE: Engine holds a pointer to the engine configuration
	 * that was initialized in main. Each subsystem holds a pointer
	 * to its own configuration inside of engine_configuration.
	 * engine_configuration* config. 
	 */
	engine_configuration* config;

	//NOTE: Systems.
	application app;

	logger_s logger;
	input_s input;
	platform_s platform;
	events_s events;
	renderer_s renderer;

	b8 is_running;
	b8 is_fullscreen;
	b8 is_minimized;
} engine_s;

static engine_s* engine;

CVAS_API b8 engine_init(engine_s* ptr, engine_configuration* config);
CVAS_API b8 engine_run(void);
CVAS_API b8 engine_shutdown(void);

CVAS_API b8 engine_is_fullscreen(void);
CVAS_API b8 engine_is_minimized(void);

b8 engine_on_event(ui8 type, void* listener, event_data data);
b8 engine_on_window_minimize(ui8 type, void* listener, event_data data);
b8 engine_on_window_resize(ui8 type, void* listener, event_data data);
b8 engine_on_window_fullscreen(ui8 type, void* listener, event_data data);

#endif
