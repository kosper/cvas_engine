#include <Platform/console_utils.h>

#include <Core/cv_string.h>

#include <stdarg.h>

//TODO: Replace library. 
#include <stdio.h>

#define CONSOLE_MESSAGE_MAX_LENGTH Kib(4)

void console_print_color(char* message, console_font_color color) {
	HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(console, (WORD)color);

	WriteConsole(console, message, (DWORD)string_len(message), NULL, NULL);	

	#ifdef OUTPUT_TO_TERMINAL 
		OutputDebugStringA((LPCSTR)message);
	#endif

	SetConsoleTextAttribute(console, CONSOLE_COLOR_DARK_WHITE);

	return;
}

void console_print_color_list(char* format, console_font_color color, va_list args) {
	char buffer[CONSOLE_MESSAGE_MAX_LENGTH];

	vsnprintf(buffer, CONSOLE_MESSAGE_MAX_LENGTH, format, args);
	console_print_color(buffer, color);

	return;
}

void console_print_colorv(char* format, console_font_color color, ...) {
	va_list args;
	va_start(args, color);
	console_print_color_list(format, color, args);
	va_end(args);

	return;
}

void console_print(char* message) {
	HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

	WriteConsole(console, message, (DWORD)string_len(message), NULL, NULL);	

	#ifdef OUTPUT_TO_TERMINAL 
		OutputDebugStringA((LPCSTR)message);
	#endif

	return;
}

void console_print_list(char* format, va_list args) {
	char buffer[CONSOLE_MESSAGE_MAX_LENGTH];

	vsnprintf(buffer, CONSOLE_MESSAGE_MAX_LENGTH, format, args);
	console_print(buffer);

	return;
}

void console_printv(char* format, ...) {
	va_list args;
	va_start(args, format);
	console_print_list(format, args);
	va_end(args);

	return;
}
