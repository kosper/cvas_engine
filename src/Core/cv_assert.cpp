#include <Core/cv_assert.h>
#include <Platform/platform_keycodes.h>

#if defined(CV_DEBUG) && defined(CV_ASSERT_ENABLED)

void log_assert(char* message, i32 line, char* function) {
	console_print_colorv("[ASSERT] [line %d] [Function %s]: %s\n", CONSOLE_COLOR_DARK_RED, line, function, message);
	console_print("Press space bar to terminate program...\n");

	//NOTE: Get spacebar to terminate console.
	#ifdef CV_WINDOWS
	SHORT key_state = 0;

	do {
		key_state = GetAsyncKeyState(VK_SPACE);
	}
	while(!((1<<15) & key_state));
	#endif

	breakpoint();

	return;
}

#endif
