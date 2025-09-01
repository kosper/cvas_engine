#ifndef EVENTS_H
#define EVENTS_H

#include <Core/defines.h>
#include <DataStructures/dynamic_array.h>

typedef enum CV_EVENT_TYPE {
	CV_EVENT_WINDOW_CLOSE = 0x00,
	CV_EVENT_WINDOW_MINIMIZE = 0x01,
	CV_EVENT_WINDOW_FULLSCREEN = 0x02,
	CV_EVENT_WINDOW_RESIZE = 0x03,

	CV_EVENT_KEY_PRESS = 0x04,
	CV_EVENT_KEY_RELEASE = 0x04,
	CV_EVENT_MOUSE_BUTTON_PRESS = 0x05,
	CV_EVENT_MOUSE_BUTTON_RELEASE = 0x06,
	CV_EVENT_MOUSE_WHEEL_MOVED = 0x07,
	CV_EVENT_MOUSE_MOVED = 0x08,

	CV_EVENT_MAX = 0xFF,
} CV_EVENT_TYPE;

typedef struct event_data {
	union {
		i64 i64[2];
		i32 i32[4];
		i16 i16[8];
		i8  i8[16];
		f64 f64[2];
		f32 f32[4];
	};
} event_data;

typedef b8 (*event_callback)(ui8 type, void* listener, event_data data);

typedef struct events_s {
	dynamic_array event_dispatcher[CV_EVENT_MAX];
} events_s;

b8 events_init(events_s* ptr);
void events_shutdown(events_s* ptr);

CVAS_API b8 event_subscribe(ui8 type, void* listener, event_callback callback);
CVAS_API b8 event_unsubscribe(ui8 type, event_callback callback);
CVAS_API void event_publish(ui8 type, event_data data);

#endif
