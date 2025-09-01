#ifndef MAIN_H
#define MAIN_H

#include <Core/defines.h>
#include <Core/cv_assert.h>
#include <Core/engine.h>
#include <Core/logger.h>

#include <Platform/platform_utils.h>


/*
 * NOTE: This is the entry of the engine. Every action that needs to happen
 * before initializing the engine, belongs in this file.
 */

/* Usage: On the client side, this is the first function being called.
 * In this function the user sets the configuration of the engine.
 *
 * PARAM(config): A pointer to the configuration of the engine, provided to the user.
 * (CHECK engine.h FOR THE CONFIGIRATION PARAMETERS).
 */
extern b8 engine_config(engine_configuration* config);

/* 
 * ------------------------IGNORE------------------------------------------
 * TODO: Find a way to terminate from cmd
 * #ifdef CV_WINDOWS
 * int WinMain(HINSTANCE hinstance, HINSTANCE h_previous, LPSTR cmd, int show_cmd) {
 * #endif
 * ------------------------IGNORE------------------------------------------
*/

int main() {
	//NOTE: Make sure every type size is as intended.
	CV_ASSERT(sizeof(ui8) == 1,"Unsigned char must be 1 byte!");
	CV_ASSERT(sizeof(i8) == 1,"Signed char must be 1 byte!");
	CV_ASSERT(sizeof(ui16) == 2,"Unsigned short must be 2 bytes!");
	CV_ASSERT(sizeof(ui16) == 2,"Signed short must be 2 bytes!");
	CV_ASSERT(sizeof(ui32) == 4,"Unsigned int must be 4 bytes!");
	CV_ASSERT(sizeof(i32) == 4,"Signed int must be 4 bytes!");
	CV_ASSERT(sizeof(ui64) == 8,"Unsigned long long must be 8 bytes!");
	CV_ASSERT(sizeof(i64) == 8,"Sgned long long must be 8 bytes!");
	CV_ASSERT(sizeof(f32) == 4,"Float must be 4 bytes!");
	CV_ASSERT(sizeof(f64) == 8,"Double must be 8 bytes!");

	engine_s ptr;
	engine_configuration config;

	//NOTE: Initializing default parameters for configuration.
	config.platform.width = 0;
	config.platform.height = 0;
	config.platform.x = 0;
	config.platform.y = 0;

	config.platform.title = NULL;
	config.platform.set_fullscreen = FALSE;

	config.logger.write_to_file = FALSE;
	config.logger.filepath = NULL;

	config.renderer.backend = CV_RENDERER_D3D12;
	config.renderer.resolution.width = 0;
	config.renderer.resolution.height = 0;
	config.renderer.triple_buffering = TRUE;

	config.on_start = NULL;
	config.on_update = NULL;
	config.on_render = NULL;
	config.on_shutdown = NULL;

	config.framerate_lock = TRUE;
	config.framerate_target = 60;
	config.memory = NULL;

	allocation_metrics_init();

	//NOTE: Engine configuration from client.
	engine_config(&config);

	if(engine_init(&ptr, &config) == FALSE) {
		LOG_CRITICAL("Engine failed to initialize!");	
		return -1;
	}

	if(engine_run() == FALSE) {
		LOG_CRITICAL("Engine stopped running!");	
		return -1;
	}

	if(engine_shutdown() == FALSE) {
		LOG_CRITICAL("Engine failed to shutdown!");
		return -1;
	}

	return 0;
}

#endif
