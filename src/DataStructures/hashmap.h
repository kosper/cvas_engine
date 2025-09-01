#ifndef HASHMAP_H
#define HASHMAP_H

#include <Core/defines.h>

#define MAX_KEY_LENGTH 64

typedef struct hashmap {
	ui32 capacity;
	ui32 value_size;

	char** keys;
	void* values;
} hashmap;

hashmap hashmap_init(ui32 capacity, ui32 value_size);
void hashmap_shutdown(hashmap* map);

void hashmap_add(hashmap* map, const char* key, void* value);
void hashmap_delete(hashmap* map, const char* key, void* out);

b8 hashmap_key_exists(hashmap* map, const char* key);
void hashmap_value_get(hashmap* map, const char* key, void* out);
void hashmap_value_set(hashmap* map, const char* key, void* value);

#endif
