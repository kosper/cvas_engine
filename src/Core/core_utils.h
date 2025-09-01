#ifndef CORE_UTILS_H
#define CORE_UTILS_H

#include <Core/defines.h>

//NOTE: Defines to convert between time.
#define SEC_TO_MS(sec)  ((f32)sec/1000.0f)
#define SEC_TO_MiS(sec) ((f32)sec/(10e6f))
#define SEC_TO_NS(sec)  ((f32)sec/(10e9f))

#define MS_TO_SEC(ms)   ((f32)ms * 1000.0f)
#define MiS_TO_SEC(mis) ((f32)mis * 10e6f)
#define NS_TO_SEC(mis)  ((f32)mis * 10e9f)

/*
 * Note: Timer structure. Used to count milliseconds between timer_start
 * and timer_stop. Alternatively, defines can be used to convert milliseconds 
 * to seconds, milliseconds to nanoseconds etc.
 */
typedef struct timer {
	//NOTE: Clock update frequency of the platform(Should not be used by client).
	i64 update_frequency; 

	//NOTE: Last time updated(Should not be used by client).
	i64 current_time;

	//NOTE: Time between timer_start and timer_stop.
	f32 time_elapsed;
} timer;

/*
 * Usage: Initialized timer, returns a timer structure.
 * Timer is a lightweight structure so instead of providing a pointer to one
 * we return a whole structure.
 */
timer timer_init(void);

/*
 * Usage: Begins counting milliseconds.
 *
 * Param(timer): Pointer to a timer structure.
 */
void timer_start(timer* t);

/*
 * Usage: Stops counting milliseconds.
 *
 * Param(timer): Pointer to a timer structure.
 */
f32 timer_stop(timer* t);

//NOTE: Converters.

/*
 * Usage: Converts a string to a float.
 *
 * Param(str): A null terminated string.
 * Param(buffer_size): The size of the string buffer(Provided for security reasons).
 *
 * Returns(f32): The float value that was derived from the string.
 */
f32 str_to_f32(const i8* str, ui32 buffer_size);
i32 str_to_i32(const i8* str, ui32 buffer_size);

#endif
