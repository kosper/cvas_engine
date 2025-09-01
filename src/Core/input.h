#ifndef INPUT_H
#define INPUT_H

#include <Core/defines.h>
#include <Platform/platform_keycodes.h>

typedef struct mouse_position {
	i32 x, y;
} mouse_position;

typedef struct mouse_status {
	mouse_position position;
	mouse_position previous_position;
	
	ui8 status[CV_MAX_MOUSE_BUTTON];
	ui8 previous_status[CV_MAX_MOUSE_BUTTON];

	i8 wheel_delta;
} mouse_status;

typedef struct keyboard_status {
	ui8 status[CV_MAX_KEY];
	ui8 previous_status[CV_MAX_KEY];
} keyboard_status;

typedef struct input_s{
	keyboard_status keyboard;	
	mouse_status mouse;
} input_s;

b8 input_init(input_s* ptr);
void input_shutdown(input_s* ptr);

void input_update(void);

void key_update(CV_KEYCODE keycode, ui8 status);

void mouse_button_update(CV_MOUSECODE, ui8 status);
void mouse_pos_update(i32 pos_x, i32 pos_y);
void mouse_delta_update(i8 delta);

CVAS_API b8 cv_key_down(CV_KEYCODE keycode);
CVAS_API b8 cv_key_pressed(CV_KEYCODE keycode);
CVAS_API b8 cv_key_released(CV_KEYCODE keycode);
CVAS_API b8 cv_key_up(CV_KEYCODE keycode);
CVAS_API b8 cv_mouse_button_down(CV_MOUSECODE mousecode);
CVAS_API b8 cv_mouse_button_pressed(CV_MOUSECODE mousecode);
CVAS_API b8 cv_mouse_button_released(CV_MOUSECODE mousecode);
CVAS_API b8 cv_mouse_button_up(CV_MOUSECODE mousecode);
CVAS_API b8 cv_mouse_moved(void);

CVAS_API mouse_position get_mouse_position(void);
CVAS_API i32 get_mouse_x(void);
CVAS_API i32 get_mouse_y(void);
CVAS_API i8 get_mouse_delta(void);

#endif
