#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <Core/defines.h>

//NOTE: Use these instead of accessing the data for readability reasons(IN MY OPINION).
#define dynamic_array_length(arr) arr.length
#define dynamic_array_capacity(arr) arr.capacity

/*
 * NOTE: This is an implementation of a dynamic array type structure. It is 
 * equivillant of a vector container in c++ STL library. When a dynamic_array
 * is first initialized, its capacity is one. After an element is pushed, if it 
 * ecceeds the capacity of the array, the array is reallocated and the capacity is 
 * scaled by a factor of 2. dynamic_array can be also be initialized with a given capacity.
 * It is very important to note that this data structure performs a lot of memory reallocations
 * especially when first used, but the allocations are exponensionally decreased as more elements
 * are pushed into the array.
 */

/*
 * dynamic_array:
 * PARAM(element_size): The size of the elements that the array holds.
 * PARAM(capacity): The total capacity of the array.
 * PARAM(length): The current length of the array.
 * PARAM(data): A pointer to the actual array.
 */
typedef struct dynamic_array {
	ui32 element_size;

	i32 capacity;
	i32 length;

	void* data;
} dynamic_array;

/*
 * Usage: Initializes a dynamic_array structure with a capacity of 1, alternatively
 * the dynamic_array_capacity_initfunction can be used to initialize an array with a
 * given starting capacity.
 *
 * PARAM(element_size): Size of the elements that the array holds.
 * PARAM(capacity): Starting capacity of the array.
 *
 * Returns: A dynamic array structure(24 bytes with the padding, no need to pass a pointer).
 */
dynamic_array dynamic_array_init(ui32 element_size);
dynamic_array dynamic_array_capacity_init(ui32 element_size, i32 capacity);

/*
 * Usage: Destroys a dynamic array, should always be used when an array is not 
 * needed.
 *
 * PARAM(array): Pointer to a dynamic_array structure.
 *
 */
void dynamic_array_free(dynamic_array* array);

/*
 * Usage: Functions to get an element or set an element from the array.
 *
 * PARAM(array): Pointer to a dynamic_array structure.
 * PARAM(element): A pointer to the element to set or get from the array.
 * PARAM(index): The index inside the array, to set or get the element.
 */
void dynamic_array_get(dynamic_array* array, void* element, i32 index);
void dynamic_array_set(dynamic_array* array, void* element, i32 index);

/*
 * Usage: Push or pop from the array. Push, pushes the element into the end of the array
 * and pop, pops the element from the end. Alternatively, you can push or pop an element to an index.
 *
 * PARAM(array): A pointer to a dynamic array structure.
 * PARAM(element): A pointer to the element to be set or pop from the array, when popping pass NULL if you don't want the element returned.
 * PARAM(index): An index that indicates the location that the element is pushed to or popped from.
 */
void dynamic_array_push(dynamic_array* array, void* element);
void dynamic_array_pop(dynamic_array* array, void* element);
void dynamic_array_push_to(dynamic_array* array, void* element, i32 index);
void dynamic_array_pop_from(dynamic_array* array, void* element, i32 index);

#endif
