#ifndef MATERIAL_LOADER_H
#define MATHERIAL_LOADER_H

#include <Core/defines.h>
#include <Math/vec.h>

typedef struct material_file_content {
	vec3f ka;
	vec3f kd;
	vec3f ks;
	vec3f ke;

	f32 ns;
	f32 ni;
	f32 d;
	i32 illum;
} material_file_content;

b8 parse_mtl_file(const char* filepath, material_file_content* content);

#endif
