#include <DataStructures/hashmap.h>

#include <Core/logger.h>
#include <Core/cv_assert.h>
#include <Core/cv_string.h>

#include <Platform/platform_utils.h>
#include <Math/math_utils.h>

#define HASHMAP_SEED 0x12345678
#define MAP_OFFSET_PTR(map, index) ((char*)map->values + index * map->value_size)

/*
 * TODO:
 * 	-Maybe allocate all keys on the heap when hashmap is initialized.
 * 	-Change variable names to match dynamic_array and vice versa.
 */

hashmap hashmap_init(ui32 capacity, ui32 value_size) {
	hashmap map = {0};

	map.capacity = capacity;
	map.value_size = value_size;

	i32 total_size_values = capacity * value_size;
	i32 total_size_keys = capacity * sizeof(char*);

	map.values = (void*)platform_allocate(total_size_values, TRUE);

	if(map.values == NULL) {
		LOG_ERROR("Hashmap: Could not allocate memeory for values");
		return map;
	}

	map.keys = (char**)platform_allocate(total_size_keys, TRUE);

	if(map.keys == NULL) {
		LOG_ERROR("Hashmap: Could not allocate memeory for keys");
		return map;
	}

	memory_set(map.keys, 0, total_size_keys);
	memory_set(map.values, 0, total_size_values);

	return map;
}

void hashmap_shutdown(hashmap* map) {
	if(map->keys == NULL || map->values == NULL) {
		LOG_WARNING("Hashmap: has not been initialized.");
		return;
	}

	ui32 total_size_values = map->capacity * map->value_size;
	ui32 total_size_keys = map->capacity * sizeof(char*);

	for(ui32 i = 0; i < map->capacity; ++i) {
		if(map->keys[i] != NULL) {
			ui32 str_size = string_len(map->keys[i]);
			platform_free(map->keys[i], str_size + 1, TRUE);
		}
	}

	platform_free(map->values, total_size_values, TRUE);
	platform_free(map->keys, total_size_keys, TRUE);

	return;
}

void hashmap_add(hashmap* map, const char* key, void* value) {
	CV_ASSERT(value != NULL, "Value cannot be NULL");
	CV_ASSERT(key != NULL, "Key cannot be NULL");

	ui64 hash = hash_large_prime(key, HASHMAP_SEED);
	ui32 table_index = hash % map->capacity;

	if(map->keys[table_index] != NULL) {
		LOG_WARNING("Hashmap: Collision on key: %s", key);

		b8 empty_cell_found = FALSE;

		for(ui32 i = table_index + 1; i < map->capacity; ++i) {
			if(map->keys[i] == NULL) {
				table_index = i;
				empty_cell_found = TRUE;
				break;
			}
		}

		if(empty_cell_found == FALSE) {
			LOG_WARNING("Hashmap: cant add key: %s, no empty cells found.", key);
			return;
		}
	}

	ui32 key_len = string_len(key);

	if(key_len >= MAX_KEY_LENGTH) {
		LOG_WARNING("Hashmap: key %s exceeds max key length!", key);
		return;
	}

	map->keys[table_index] = (char*)platform_allocate(sizeof(char) * key_len + 1, TRUE);

	if(map->keys[table_index] == NULL) {
		LOG_WARNING("Hashmap: Could not allocate memory for key %s!", key);
		return;
	}

	memory_copy(map->keys[table_index], (void*)key, key_len);
	map->keys[table_index][key_len] = '\0';

	char* table_offset = MAP_OFFSET_PTR(map, table_index);

	memory_copy(table_offset, value, map->value_size);

	LOG_DEBUG("%s[%d]: %d", map->keys[table_index], table_index, *(i32*)MAP_OFFSET_PTR(map, table_index));

	return;
}

void hashmap_delete(hashmap* map, const char* key, void* out) {
	CV_ASSERT(key != NULL, "Key cannot be NULL");

	ui64 hash = hash_large_prime(key, HASHMAP_SEED);
	ui32 table_index = hash % map->capacity;

	if(map->keys[table_index] == NULL || string_equals(key, map->keys[table_index], MAX_KEY_LENGTH) == FALSE) {
		LOG_WARNING("Hashmap: key %s does not exist and cannot be deleted.", key);

		b8 cell_found = FALSE;

		for(ui32 i = table_index + 1; i < map->capacity; ++i) {
			if(string_equals(map->keys[i], key, MAX_KEY_LENGTH) == TRUE) {
				table_index = i;
				cell_found = TRUE;

				break;
			}
		}

		if(cell_found == FALSE) {
			LOG_WARNING("Hashmap: cant delete key: %s, not found.", key);
			return;
		}
	}

	ui32 key_len = string_len(key);
	platform_free(map->keys[table_index], key_len + 1, TRUE);

	map->keys[table_index] = NULL;

	char* table_offset = MAP_OFFSET_PTR(map, table_index);

	if(out != NULL)
		memory_copy(out, table_offset, map->value_size);

	memory_set(table_offset, 0, map->value_size);

	return;
}

b8 hashmap_key_exists(hashmap* map, const char* key) {
	CV_ASSERT(key != NULL, "Key cannot be NULL");

	ui64 hash = hash_large_prime(key, HASHMAP_SEED);
	ui32 table_index = hash % map->capacity;

	if(map->keys[table_index] == NULL) {
		if(map->keys[table_index] == NULL || string_equals(key, map->keys[table_index], MAX_KEY_LENGTH) == FALSE) {
			for(ui32 i = table_index + 1; i < map->capacity; ++i) {
				if(string_equals(map->keys[i], key, MAX_KEY_LENGTH) == TRUE)
					return TRUE;
			}
		}

		return FALSE;
	}

	return TRUE;
}

void hashmap_value_get(hashmap* map, const char* key, void* out) {
	CV_ASSERT(out != NULL, "Output cannot be NULL");
	CV_ASSERT(key != NULL, "Key cannot be NULL");

	ui64 hash = hash_large_prime(key, HASHMAP_SEED);
	ui32 table_index = hash % map->capacity;

	if(map->keys[table_index] == NULL || string_equals(key, map->keys[table_index], MAX_KEY_LENGTH) == FALSE) {
		b8 cell_found = FALSE;

		for(ui32 i = table_index + 1; i < map->capacity; ++i) {
			if(string_equals(map->keys[i], key, MAX_KEY_LENGTH) == TRUE) {
				table_index = i;
				cell_found = TRUE;

				break;
			}
		}

		if(cell_found == FALSE) {
			LOG_WARNING("Hashmap: key %s, not found.", key);
			return;
		}
	}

	char* table_offset = MAP_OFFSET_PTR(map, table_index);
	memory_copy(out, table_offset, map->value_size);

	return;
}

void hashmap_value_set(hashmap* map, const char* key, void* value) {
	CV_ASSERT(value != NULL, "Value cannot be NULL");
	CV_ASSERT(key != NULL, "Key cannot be NULL");

	ui64 hash = hash_large_prime(key, HASHMAP_SEED);
	ui32 table_index = hash % map->capacity;

	if(map->keys[table_index] == NULL || string_equals(key, map->keys[table_index], MAX_KEY_LENGTH) == FALSE) {
		LOG_WARNING("Hashmap: key %s does not exist and cannot be deleted.", key);

		b8 cell_found = FALSE;

		for(ui32 i = table_index + 1; i < map->capacity; ++i) {
			if(string_equals(map->keys[i], key, MAX_KEY_LENGTH) == TRUE) {
				table_index = i;
				cell_found = TRUE;

				break;
			}
		}

		if(cell_found == FALSE) {
			LOG_WARNING("Hashmap: key %s, not found.", key);
			return;
		}
	}

	char* table_offset = MAP_OFFSET_PTR(map, table_index);
	memory_copy(table_offset, value, map->value_size);

	return;
}
