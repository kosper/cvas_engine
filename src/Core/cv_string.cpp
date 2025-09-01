#include <Core/cv_string.h>
#include <Core/cv_assert.h>

//NOTE: String utils.

ui32 string_len(const char* str) {
	CV_ASSERT(str != NULL, "String pointer is null!");
	ui32 len = 0;

	for(const char* c = str; *c != '\0'; ++c)
		++len;

	return len;
}

char* string_get_line(const char* str, char* buffer, ui32 buffer_size) {	
	return string_get_delimeter(str, '\n', buffer, buffer_size);
}

char* string_get_delimeter(const char* str, char delimeter, char* buffer, ui32 buffer_size) {
	char* next_byte = (char*)str;
	
	for(ui32 i = 0; i < buffer_size; ++i) {
		if(str[i] == delimeter) {
			next_byte = (char*)(&str[i] + 1);	

			if(buffer != NULL)
				buffer[i] = '\0';

			break;
		}
		//NOTE: It doesn't make sense to return the byt after '\0'.
		else if(str[i] == '\0') { 
			if(buffer != NULL)
				buffer[i] = '\0';

			return NULL;
			//break;
		}

		if(buffer != NULL)
			buffer[i] = str[i];
	}

	return next_byte;
}

b8 string_equals(const char* str1, const char* str2, ui32 max_size) {
	ui32 i = 0;

	while(TRUE) {
		if(i >= max_size)
			return FALSE;

		if(str1[i] != str2[i])
			return FALSE;

		if(str1[i] == '\0' && str2[i] == '\0')
			break;
		
		++i;
	}

	return TRUE;
}

//NOTE: Memory utils.

void memory_copy(void* dest, void* src, ui32 size) {
	CV_ASSERT(dest != NULL, "Destination pointer is null!");
	CV_ASSERT(src != NULL, "Source pointer is null!");

	for(ui32 i = 0; i < size; i++)
		((ui8*)dest)[i] = ((ui8*)src)[i];

	return;
}

void memory_set(void* dest, i8 value, ui32 size) {
	CV_ASSERT(dest != NULL, "Destination pointer is null!");

	for(ui32 i = 0; i < size; i++)
		((ui8*)dest)[i] = (ui8)value;	

	return;
}

void memory_zero(void* dest, ui32 size) {
	memory_set(dest, 0, size);
	return;
}

b8 memory_compare(void* bl_1, void* bl_2, ui32 size) {
	CV_ASSERT(bl_1 != NULL, "Block 1 pointer is null!");
	CV_ASSERT(bl_2 != NULL, "Block 2 pointer is null!");

	for(ui32 i = 0; i < size; ++i)
		if(((ui8*)bl_1)[i] != ((ui8*)bl_2)[i])
			return FALSE;


	return TRUE;
}
