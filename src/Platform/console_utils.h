#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

#include <Core/defines.h>

#if defined(CV_WINDOWS)

typedef enum {
	CONSOLE_COLOR_BLACK = 0x00,
	CONSOLE_COLOR_DARK_BLUE = 0x01,
	CONSOLE_COLOR_DARK_GREEN = 0x02,
	CONSOLE_COLOR_DARK_CYAN = 0x03,
	CONSOLE_COLOR_DARK_RED = 0x04,
	CONSOLE_COLOR_DARK_MAGENTA = 0x05,
	CONSOLE_COLOR_DARK_YELLOW = 0x06,
	CONSOLE_COLOR_DARK_WHITE = 0x07,
	CONSOLE_COLOR_BRIGHT_BLACK = 0x08,
	CONSOLE_COLOR_BRIGHT_BLUE = 0x09,
	CONSOLE_COLOR_BRIGHT_GREEN = 0x0A,
	CONSOLE_COLOR_BRIGHT_CYAN = 0x0B,
	CONSOLE_COLOR_BRIGHT_RED = 0x0C,
	CONSOLE_COLOR_BRIGHT_MAGENTA = 0x0D,
	CONSOLE_COLOR_BRIGHT_YELLOW = 0x0E,
	CONSOLE_COLOR_WHITE = 0x0F,
} console_font_color;

#endif

void console_print_color(char* message, console_font_color color);
void console_print_color_list(char* message, console_font_color color, va_list args); 
void console_print_colorv(char* message, console_font_color color, ...); 

void console_print(char* message);
void console_print_list(char* message, va_list args); 
void console_printv(char* message, ...); 

#endif
