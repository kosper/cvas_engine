#ifndef MESH_LOADER_H
#define MESH_LOADDER_H

#include <Core/defines.h>

/*
 * TODO: * This is not a good strategy,
 * objects may contain more than 4 kib of points or indices, 
 * in the future vertices will be allocated on the heap to prevent
 * stack overflows.
 */

#define MAX_VERTEX_ARRAY_OBJECTS Kib(4)
#define MAX_INDEX_ARRAY_OBJECTS Kib(4)

//TODO: Move to another file and change to primitives.
typedef struct vertex3d {
	f32 points[3];
	f32 texcoords2d[2]; 
	f32 normals[3]; 
} vertex3d;

typedef struct mesh_file_content {
	vertex3d vertices[MAX_VERTEX_ARRAY_OBJECTS];
	ui32 total_vertices;

	i32 indices[MAX_INDEX_ARRAY_OBJECTS];
	ui32 total_indices;
} mesh_file_content;

b8 parse_obj_file(const char* filepath, mesh_file_content* mesh_data);

#endif
