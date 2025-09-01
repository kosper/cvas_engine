#include <DataStructures/dynamic_array.h>

#include <Core/cv_assert.h>
#include <Core/cv_string.h>

#include <Platform/platform_utils.h>

#define ARRAY_EXPAND_FACTOR 2
#define ARRAY_OFFSET_PTR(arr, index) ((char*)arr->data + index * arr->element_size)

//NOTE: Could use the dynamic_array_capacity_init function with a capacity of 1, but then we perform a double copy of the structure. 
dynamic_array dynamic_array_init(ui32 element_size) {
	dynamic_array array;

	array.element_size = element_size;
	array.data = platform_allocate(element_size, TRUE);
	array.capacity = 1;
	array.length = 0;

	return array;
}

dynamic_array dynamic_array_capacity_init(ui32 element_size, i32 capacity) {
	dynamic_array array;

	array.element_size = element_size;
	array.data = platform_allocate(element_size * capacity, TRUE);
	array.capacity = capacity;
	array.length = 0;

	return array;
}

void dynamic_array_free(dynamic_array* array) {
	if(array->data == NULL)
		return;

	//NOTE: Free the dynamically allocated data and reset the variables.
	platform_free(array->data, (array->capacity * array->element_size), TRUE);

	array->data = NULL;
	array->element_size = 0;
	array->capacity = 0;
	array->length = 0;

	return;
}

void dynamic_array_get(dynamic_array* array, void* element, i32 index) {
	CV_ASSERT(array->data != NULL, "dynamic_array is not inititalized.");
	CV_ASSERT(array->length > index, "Index is out of bounds.");

	//NOTE: For release builds, where asserts do not exist.
	if(index >= array->length)
		return;

	char* offset = ARRAY_OFFSET_PTR(array, index);
	memory_copy(element, (void*)offset, array->element_size);

	return;
}

void dynamic_array_set(dynamic_array* array, void* element, i32 index) {
	CV_ASSERT(array->data != NULL, "dynamic_array is not inititalized.");
	CV_ASSERT(array->length > index, "Index is out of bounds.");

	if(index >= array->length || element == NULL)
		return;

	char* offset = ARRAY_OFFSET_PTR(array, index);
	memory_copy((void*)offset, element, array->element_size);
	
	return;
}

void dynamic_array_push(dynamic_array* array, void* element) {
	CV_ASSERT(array->data != NULL, "dynamic_array is not inititalized.");

	++array->length;

	//NOTE: If length is bigger than the capacity of the array, reallocate.
	if(array->length > array->capacity) {
		i32 previous_array_size = array->capacity * array->element_size;
		array->capacity *= ARRAY_EXPAND_FACTOR;

		i32 new_array_size = array->capacity * array->element_size;
		array->data = platform_reallocate(array->data, previous_array_size, new_array_size, TRUE);

		//NOTE: Allocation could not happen for some reason.
		if(array->data == NULL)
			return;
			
	}

	i32 last_element_index = array->length - 1;
	dynamic_array_set(array, element, last_element_index);

	return;
}

void dynamic_array_pop(dynamic_array* array, void* element) {
	CV_ASSERT(array->data != NULL, "dynamic_array is not inititalized.");

	if(array->length <= 0)
		return;

	if(element != NULL) {
		i32 last_element_index = array->length - 1;
		dynamic_array_get(array, element, last_element_index);
	}

	--array->length;

	return;
}

void dynamic_array_pop_from(dynamic_array* array, void* element, i32 index) {
	CV_ASSERT(array->length > index, "Index is out of bounds.");
	CV_ASSERT(array->data != NULL, "dynamic_array is not inititalized.");

	//NOTE: For release builds, where asserts do not exist.
	if(index >= array->length)
		return;

	if(element != NULL)
		dynamic_array_get(array, element, index);

	//NOTE: Rearange the array.
	char* current_offset = ARRAY_OFFSET_PTR(array, index);
	char* last_offset = ARRAY_OFFSET_PTR(array, array->length);
	char* copy_offset = ARRAY_OFFSET_PTR(array, (index + 1));

	i32 copy_size = ((i32)(last_offset - current_offset));

	memory_copy(current_offset, copy_offset, copy_size);

	--array->length;

	return;	
}

void dynamic_array_push_to(dynamic_array* array, void* element, i32 index) {
	CV_ASSERT(array->length > index, "Index is out of bounds.");
	CV_ASSERT(array->data != NULL, "dynamic_array is not inititalized.");

	//NOTE: For release builds, where asserts do not exist.
	if(index >= array->length)
		return;	
	

	++array->length;

	//NOTE: If the length ecceeds the capacity, reallocate.	
	if(array->length > array->capacity) {
		i32 previous_array_size = array->capacity * array->element_size;
		array->capacity *= ARRAY_EXPAND_FACTOR;

		i32 new_array_size = array->capacity * array->element_size;
		array->data = platform_reallocate(array->data, previous_array_size, new_array_size, TRUE);

		//NOTE: Reallocation could not happen for some reason.
		if(array->data == NULL)
			return;
	}

	i32 copy_size =  (array->length - 1) - index;
	
	if(copy_size != 0) {
		void* copy_block = platform_allocate(copy_size * array->element_size, FALSE); 
		memory_copy(copy_block, (void*)ARRAY_OFFSET_PTR(array, index), copy_size * array->element_size);
		memory_copy((void*)ARRAY_OFFSET_PTR(array, index + 1), copy_block, copy_size * array->element_size);
		platform_free(copy_block, copy_size * array->element_size, FALSE);
	}

	dynamic_array_set(array, element, index);

	return;
}
