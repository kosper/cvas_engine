#ifndef PLATFORM_H
#define PLATFORM_H

#include <Core/defines.h>

#ifdef CV_WINDOWS
	typedef HWND window_handle;
#else
	#error "Handle is not defined for this platform!"
#endif

typedef struct platform_configuration {
	ui32 width;
	ui32 height;
	ui32 x;
	ui32 y;

	char* title;
	b8 set_fullscreen;
} platform_configuration;

typedef struct platform_s {
	platform_configuration* config;
	void* internal;
} platform_s;

b8 platform_window_init(platform_s* platform_ptr, platform_configuration* config);
void platform_window_shutdown(platform_s* ptr);
void platform_handle_events(void);
window_handle platform_get_handle(void);

CVAS_API void platform_set_fullscreen(b8 enable);

CVAS_API ui32 platform_window_get_width(void);
CVAS_API ui32 platform_window_get_height(void);

#endif
