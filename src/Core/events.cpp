#include <Core/events.h>
#include <Core/logger.h>
#include <Core/cv_assert.h>

#include <Platform/platform_utils.h>

typedef struct event_internal {
	void* listener;
	event_callback callback;
} event_internal;

static b8 is_initialized = FALSE;
static events_s* events;

b8 events_init(events_s* ptr) {
	if(is_initialized == TRUE) {
		LOG_WARNING("Event System is already initialized!");	
		return FALSE;
	}

	events = ptr;

	for(i32 i = 0; i < CV_EVENT_MAX; ++i) 
		events->event_dispatcher[i].data = NULL;

	is_initialized = TRUE;

	return TRUE;
}

void events_shutdown(events_s* ptr) {
	if(is_initialized == FALSE) {
		LOG_WARNING("Event System is not initialized!");	
		return;
	}
	
	for(i32 i = 0; i < CV_EVENT_MAX; ++i) {
		if(ptr->event_dispatcher[i].data != NULL) {
			dynamic_array_free(&ptr->event_dispatcher[i]);	
		}
	}

	ptr = NULL;
	events = NULL;

	LOG_NOTICE("Event System Shutdown");

	return;
}

b8 event_subscribe(ui8 type, void* listener, event_callback callback) {
	CV_ASSERT(type < CV_EVENT_MAX, "Event ID is out of bounds!");

	if(events->event_dispatcher[type].data == NULL) {
		//events->event_dispatcher[type] = dynamic_array_init(sizeof(event_callback));
		events->event_dispatcher[type] = dynamic_array_init(sizeof(event_internal));
	}

	event_internal event = {
		listener,
		callback		
	};
	
	//dynamic_array_push(&events->event_dispatcher[type], (void*)&callback);
	dynamic_array_push(&events->event_dispatcher[type], (void*)&event);

	return TRUE;
}

b8 event_unsubscribe(ui8 type, event_callback callback) {
	CV_ASSERT(type < CV_EVENT_MAX, "Event ID is out of bounds!");

	for(i32 i = 0; i < dynamic_array_length(events->event_dispatcher[type]); ++i) {
		//event_callback cb = NULL;
		event_internal cb;
		dynamic_array_get(&events->event_dispatcher[type], &cb, i);

		if(cb.callback == callback) {
			dynamic_array_pop_from(&events->event_dispatcher[type], NULL, i);	
			return TRUE;
		}
	}

	return FALSE;
}

void event_publish(ui8 type, event_data data) {
	CV_ASSERT(type < CV_EVENT_MAX, "Event ID is out of bounds!");

	if(events->event_dispatcher[type].data == NULL)
		return;

	for(i32 i = 0; i < events->event_dispatcher[type].length; ++i) {
		event_internal cb;
		dynamic_array_get(&events->event_dispatcher[type], &cb, i);
		cb.callback(type, cb.listener , data);
	}

	return;
}
