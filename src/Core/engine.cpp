#include <Core/engine.h>
#include <Core/logger.h>
#include <Core/input.h>
#include <Core/cv_assert.h>
#include <Core/core_utils.h>

#include <Platform/platform_utils.h>
#include <DataStructures/hashmap.h>

b8 engine_init(engine_s* ptr, engine_configuration* config) {
	CV_ASSERT(engine == NULL, "Engine already initialized!");

	engine = ptr;
	engine->config = config;

	if(logger_init(&engine->logger, &config->logger) == FALSE) {
		LOG_CRITICAL("Logger could not be initialized.");
		engine_shutdown();

		return FALSE;
	}

	//NOTE: Ensure that configuration parameters have been set.
	CV_ASSERT(engine->config->on_start != NULL, "on_start function was NULL");
	CV_ASSERT(engine->config->on_update != NULL, "on_update function was NULL");
	CV_ASSERT(engine->config->on_render != NULL, "on_render function was NULL");
	CV_ASSERT(engine->config->on_shutdown != NULL, "on_shutdown function was NULL");

	engine->is_running = TRUE;
	engine->is_fullscreen = config->platform.set_fullscreen;
	engine->is_minimized = FALSE;

	#ifdef CV_DEBUG
		LOG_INFO("This is a debug build!");
	#endif

	if(events_init(&engine->events) == FALSE) {
		LOG_CRITICAL("Events could not be initialized.");
		engine_shutdown();

		return FALSE;
	}

	if(input_init(&engine->input) == FALSE) {
		LOG_CRITICAL("Input system could not be initialized.");
		engine_shutdown();

		return FALSE;
	}

	event_subscribe(CV_EVENT_WINDOW_CLOSE, NULL, engine_on_event);
	event_subscribe(CV_EVENT_WINDOW_MINIMIZE, NULL, engine_on_window_minimize);
	event_subscribe(CV_EVENT_WINDOW_RESIZE, NULL, engine_on_window_resize);
	event_subscribe(CV_EVENT_WINDOW_FULLSCREEN, NULL, engine_on_window_fullscreen);

	if(platform_window_init(&engine->platform, &engine->config->platform) == FALSE) {
		LOG_CRITICAL("Platform window could not be initialized.");
		engine_shutdown();

		return FALSE;
	}

	if(renderer_init(&engine->renderer, &engine->config->renderer) == FALSE) {
		LOG_CRITICAL("Renderer could not be initialized.");
		return FALSE;
	}
	
	renderer_viewport vp = {
		config->renderer.resolution.width, config->renderer.resolution.height,
		0, 0,
		0.0f, 1.0f
	};

	renderer_set_viewport(vp);

	renderer_scissor_rect srect = {
		0, 0, config->renderer.resolution.width, config->renderer.resolution.height
	};

	renderer_set_scissor_rect(srect);

	return TRUE;
}

b8 engine_run(void) {
	LOG_INFO("Engine Running!");
	
	engine->config->on_start(&engine->app, engine->config->memory);

	//Note: Init delta time.
	timer delta_time = timer_init();
	timer_start(&delta_time);
	
	f32 milliseconds_per_frame = 0.0f;

	if(engine->config->framerate_lock == TRUE) {
		milliseconds_per_frame = 1000.0f/(f32)engine->config->framerate_target;
		LOG_INFO("Milliseconds Per Frame: %f", milliseconds_per_frame);
	}

	renderer_resolution resolution = renderer_get_resolution();

	while(engine->is_running == TRUE) {
		//Note: Calculate delta time.
		engine->app.delta_time = timer_stop(&delta_time);
		timer_start(&delta_time);

		input_update();
		platform_handle_events();

		frame_data data = { 1 };

		if(engine->is_minimized == FALSE) {
			engine->config->on_update(&engine->app, engine->config->memory);

			renderer_begin(&engine->renderer, &data);
				engine->config->on_render(&engine->app, engine->config->memory);

				engine->renderer.set_uniform_buffer(&engine->renderer, 0, &engine->app.main_camera.buffer);
			renderer_end(&engine->renderer);
		}

		f32 frame_time = timer_stop(&delta_time) * 1000.0f;

		//NOTE: FPS Threshold, system sleep.
		if(engine->config->framerate_lock == TRUE) {
			i32 sleep_time = (i32)(milliseconds_per_frame - frame_time);

			if(sleep_time > 1)
				platform_sleep(sleep_time - 1);
		}
	}

	engine->config->on_shutdown(&engine->app, engine->config->memory);

	return TRUE;
}

b8 engine_shutdown(void) {
	LOG_INFO("Engine Terminating!");

	renderer_shutdown(&engine->renderer);
	platform_window_shutdown(&engine->platform);
	input_shutdown(&engine->input);
	events_shutdown(&engine->events);	

	allocation_metrics_print();

	logger_shutdown(&engine->logger);	

	return TRUE;
}

b8 engine_is_fullscreen(void) { return engine->is_fullscreen; }
b8 engine_is_minimized(void) { return engine->is_minimized; }

b8 engine_on_event(ui8 type, void* listener, event_data data) {
	(void)listener;
	(void)data;

	if(type == CV_EVENT_WINDOW_CLOSE)
		engine->is_running = FALSE;

	return TRUE;
}

b8 engine_on_window_minimize(ui8 type, void* listener, event_data data) {
	CV_ASSERT(type == CV_EVENT_WINDOW_MINIMIZE, "Event Type Is Wrong");

	(void)listener;
	(void)data;
	(void)type; //NOTE: To handle warning for unrefrenced parameter in Release mode.
		   
	engine->is_minimized = TRUE;
	LOG_INFO("Window minimized");
	
	return TRUE;
}

b8 engine_on_window_resize(ui8 type, void* listener, event_data data) {
	CV_ASSERT(type == CV_EVENT_WINDOW_RESIZE, "Event Type Is Wrong");
	(void)type; //NOTE: To handle warning for unrefrenced parameter in Release mode.
	(void)listener;

	if(engine->is_minimized == TRUE)
		engine->is_minimized = FALSE;

	engine->platform.config->width = data.i32[0];
	engine->platform.config->height = data.i32[1];

	//TODO: Temporary.
	renderer_viewport vp = {
		data.i32[0], data.i32[1],
		0, 0,
		0.0f, 1.0f
	};

	renderer_set_viewport(vp);

	renderer_scissor_rect srect = {
		0, 0, data.i32[0], data.i32[1]
	};

	renderer_set_scissor_rect(srect);


	return TRUE;
}

b8 engine_on_window_fullscreen(ui8 type, void* listener, event_data data) {
	CV_ASSERT(type == CV_EVENT_WINDOW_FULLSCREEN, "Event Type Is Wrong");
	(void)type; //NOTE: To handle warning for unrefrenced parameter in Release mode.
	(void)listener;
	
	engine->is_fullscreen = data.i8[0];

	if(data.i8[0] == TRUE) {
		LOG_INFO("Window became fullscreen(Borderless Window).");	
		return TRUE;
	}

	LOG_INFO("Window became windowed.");	

	return TRUE;
}
