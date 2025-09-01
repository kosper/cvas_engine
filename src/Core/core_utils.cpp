#include <Core/core_utils.h>
#include <Platform/platform_utils.h>

timer timer_init(void) {
	timer t;
	t.update_frequency = platform_time_update_frequency();
	t.current_time = 0;

	return t;
}

void timer_start(timer* t) {
	t->current_time = platform_time();

	return;
}

f32 timer_stop(timer* t) {
	t->time_elapsed = (f32)(platform_time() - t->current_time)/(f32)t->update_frequency;

	return t->time_elapsed;
}

f32 str_to_f32(const i8* str, ui32 buffer_size) {
	f32 rez = 0.0f;
       	f32 sign = 1.0f;

	//NOTE: Trim white spaces.
	while(*str == ' ') { ++str; --buffer_size; }

	ui32 i = 0;

	if (*str == '-'){
		--buffer_size;
		++str;
		sign = -1.0f;
	}

	b8 point_exists = FALSE;

	while(*str != '\0' && i < buffer_size){
		if (*str == '.'){
			point_exists = TRUE; 

			++i;
			++str;

			continue;
		}

		i32 d = *str - '0'; //NOTE: Convert ASCII To Number.
				  
		//NOTE: Assume that d is always between 0-9 else it probably is an empty space, in this case i do not care.
		if(d >= 0 && d <= 9) {
			//NOTE: If it is after point, calculate in which position we must add the number.
			if(point_exists == TRUE) 
				sign /= 10.0f;

			rez = rez * 10.0f + (f32)d;
		}
		else {
			break;
		}

		++i;
		++str;
	}

	return rez * sign;
}

i32 str_to_i32(const i8* str, ui32 buffer_size) {
	i32 result = 0;
	i32 sign = 1;

	while(*str == ' ') { ++str; --buffer_size; }

	if (*str == '-'){
		--buffer_size;
		++str;
		sign = -1;
	}

	ui32 i = 0;
	while(*str != '\0' && i < buffer_size){
		i32 d = *str - '0'; //NOTE: Convert ASCII To Number.
				    
		if(d >= 0 && d <= 9) {
			//NOTE: If it is after point, calculate in which position we must add the number.
			result = result * 10 + d;
		}
		else {
			break;
		}

		++i;
		++str;
	}

	return result * sign;
}
