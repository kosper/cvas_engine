#ifndef CV_STRING_H
#define CV_STRING_H

#include <Core/defines.h>

//NOTE: String utils.

/*
 * Usage: Returns the length of a NULL terminated string.
 *
 * Param(str): A pointer to a null terminated string.
 * Return(ui32): The length of the string.
 */

ui32 string_len(const char* str);

/*
 * Usage: Gets a line from the string and puts it into the buffer(if buffer is not NULL).
 * The function assumes that the buffer capacity is enough.
 *
 * Param(str): The string.
 * Param(buffer) The buffer to save the line.
 *
 * Return(char*): Pointer to the byte after the new line.
 */
char* string_get_line(const char* str, char* buffer, ui32 buffer_size);
char* string_get_delimeter(const char* str, char delimeter, char* buffer, ui32 buffer_size);

/*
 * Usage: Compares two strings.
 *
 * Param(str1): First string.
 * Param(str2): Second string.
 * Param(max_size): Maximum size of the two strings.
 *
 * Return(b8): Returns TRUE if the two strings are equal, otherwise FALSE.
 */
b8 string_equals(const char* str1, const char* str2, ui32 max_size);

//NOTE: Memory utils. These functions are not safe.

/*
 * Usage: Copies data from one block of memory to another.
 *
 * Param(dest): Pointer to the destination block.
 * Param(src): Pointer to the source block.
 * Param(size): Size in bytes to copy.
 */
void memory_copy(void* dest, void* src, ui32 size);

/*
 * Usage: Sets a block of memory to a specific value.
 * 
 * Param(dest): Pointer to the destination block.
 * Param(value): The value to be copied.
 * Param(size): Size in bytes to copy.
 */
void memory_set(void* dest, i8 value, ui32 size);

/*
 * Usage: Sets a block of memory to zero.
 * 
 * Param(dest): Pointer to the destination block.
 * Param(size): Size in bytes to copy.
 */
void memory_zero(void* dest, ui32 size);

/*
 * Usage: Compares two block of memories.
 *
 * Param(bl_1): Pointer to the first block of memory.
 * Param(bl_2): Pointer to the second block of memory.
 * Param(size): Size in bytes to compare.
 *
 * Return(b8): TRUE if the two blocks are the same, false otherwise.
 */
b8 memory_compare(void* bl_1, void* bl_2, ui32 size);

#endif
