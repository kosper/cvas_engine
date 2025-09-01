#include <Core/input.h>
#include <Core/events.h>
#include <Core/logger.h>

static b8 is_initialized = FALSE;
static input_s* input;

b8 input_init(input_s* ptr) {
	if(is_initialized == TRUE) {
		LOG_NOTICE("Input system is already initialized!");
		return FALSE;
	}

	input = ptr;

	platform_input_init();		

	for(ui8 i = 0; i < CV_MAX_KEY; ++i) {
		input->keyboard.status[i] = 0;
		input->keyboard.previous_status[i] = 0;
	}

	for(ui8 i = 0; i < CV_MAX_MOUSE_BUTTON; ++i) {
		input->mouse.status[i] = 0;
		input->mouse.previous_status[i] = 0;
	}

	input->mouse.position.x = 0;
	input->mouse.position.y = 0;

	input->mouse.previous_position.x = 0;
	input->mouse.previous_position.y = 0;
	
	input->mouse.wheel_delta = 0;

	is_initialized = TRUE;
	LOG_NOTICE("Input system initialization...");	

	return TRUE;
}

void input_shutdown(input_s* ptr) {
	LOG_NOTICE("Input subsystem shutdown...");

	if(is_initialized == FALSE)
		LOG_WARNING("Shutdown failed! System is not initialized");

	input = NULL;
	ptr = NULL;

	return;
}

void input_update(void) {
	for(ui8 i = 0; i < CV_MAX_KEY; ++i)
		input->keyboard.previous_status[i] = input->keyboard.status[i];
	
	for(ui8 i = 0; i < CV_MAX_MOUSE_BUTTON; ++i) 
		input->mouse.previous_status[i] = input->mouse.status[i];

	input->mouse.previous_position.x = input->mouse.position.x;
	input->mouse.previous_position.y = input->mouse.position.y;

	input->mouse.wheel_delta = 0;

	return;
}

void key_update(CV_KEYCODE keycode, ui8 status) {
	input->keyboard.status[keycode] = status;	
	
	event_data key_data = {0};

	key_data.i32[0] = keycode;

	if(cv_key_down(keycode)) {
		event_publish(CV_EVENT_KEY_PRESS, key_data);
		return;
	}

	event_publish(CV_EVENT_KEY_RELEASE, key_data);

	return;
}

void mouse_button_update(CV_MOUSECODE mousecode, ui8 status) {
	input->mouse.status[mousecode] = status;	
		
	event_data mouse_button_data = {0};

	mouse_button_data.i32[0] = mousecode;

	if(cv_mouse_button_down(mousecode)) {
		event_publish(CV_EVENT_MOUSE_BUTTON_PRESS, mouse_button_data);
		return;
	}

	event_publish(CV_EVENT_MOUSE_BUTTON_RELEASE, mouse_button_data);

	return;
}

void mouse_pos_update(i32 pos_x, i32 pos_y) {
	input->mouse.position.x = pos_x;
	input->mouse.position.y = pos_y;
	
	event_data mouse_pos_data = {0};

	mouse_pos_data.i32[0] = pos_x;
	mouse_pos_data.i32[1] = pos_y;
	
	event_publish(CV_EVENT_MOUSE_MOVED, mouse_pos_data);

	return;
}

void mouse_delta_update(i8 delta) {
	event_data mouse_wheel_data = {0};
	mouse_wheel_data.i8[0] = delta;

	event_publish(CV_EVENT_MOUSE_WHEEL_MOVED, mouse_wheel_data);

	input->mouse.wheel_delta = delta;

	return;
}

b8 cv_key_down(CV_KEYCODE keycode) {
	return input->keyboard.status[keycode];
}

b8 cv_key_released(CV_KEYCODE keycode) {
	return ((input->keyboard.status[keycode] == 0) && (input->keyboard.previous_status[keycode] == 1));
}

b8 cv_key_up(CV_KEYCODE keycode) {
	return (input->keyboard.status[keycode] == 0);
}

b8 cv_key_pressed(CV_KEYCODE keycode) {
	return (input->keyboard.status[keycode] && !input->keyboard.previous_status[keycode]);
}

b8 cv_mouse_button_down(CV_MOUSECODE mousecode) {
	return input->mouse.status[mousecode];
}

b8 cv_mouse_button_pressed(CV_MOUSECODE mousecode) {
	return (input->mouse.status[mousecode] && !input->mouse.previous_status[mousecode]);
}

b8 cv_mouse_button_released(CV_MOUSECODE mousecode) {
	return ((input->mouse.status[mousecode] == 0) && (input->mouse.previous_status[mousecode] == 1));
}

b8 cv_mouse_button_up(CV_MOUSECODE mousecode) {
	return (input->mouse.status[mousecode] == 0);
}

b8 cv_mouse_moved(void) {
	i32 dx = input->mouse.position.x - input->mouse.previous_position.x;
	i32 dy = input->mouse.position.y - input->mouse.previous_position.y;

	return (dx != 0 || dy != 0);
}

mouse_position get_mouse_position(void) {
	return input->mouse.position;
}

i32 get_mouse_x(void) {
	return input->mouse.position.x;
}

i32 get_mouse_y(void) {
	return input->mouse.position.y;
}

i8 get_mouse_delta(void) {
	return input->mouse.wheel_delta;
}
