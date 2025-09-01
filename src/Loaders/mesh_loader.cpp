#include <Loaders/mesh_loader.h>

#include <Core/cv_string.h>
#include <Core/core_utils.h>
#include <Core/cv_assert.h>
#include <Core/logger.h>

#include <Platform/platform_utils.h>

//#define MAX_FILE_BUFFER_SIZE Kib(60)

#define MAX_FILE_VERTICES Kib(4)
#define MAX_FILE_TEXCOORDS Kib(4)

typedef struct added_face {
	i32 vx_index;
	i32 tx_index;
	i32 nm_index;
	i32 id_index;
} added_face;

typedef struct vertex_content_helper {
	f32 vertices[MAX_FILE_VERTICES][3];
	ui32 total_vertices;

	f32 texcoords[MAX_FILE_TEXCOORDS][2];	
	ui32 total_texcoords;

	f32 normals[MAX_FILE_VERTICES][3];	
	ui32 total_normals;

	//NOTE: Used for calculating indices.
	added_face faces[MAX_FILE_VERTICES];
	ui32 total_faces; 
} vertex_content_helper;

typedef enum OBJ_FILE_TOKEN {
	OBJ_FILE_TOKEN_POINT = 0x00,
	OBJ_FILE_TOKEN_TEXCOORD,
	OBJ_FILE_TOKEN_NORMAL,
	OBJ_FILE_TOKEN_FACE,
	OBJ_FILE_TOKEN_UNIMPORTANT,
	OBJ_FILE_TOKEN_CORRUPTED
} OBJ_FILE_TOKEN;

static enum OBJ_FILE_TOKEN obj_get_next_token(const char* line) {
	switch(line[0]) {
		case 'v':	
			if(line[1] == 'n') {
				if(line[2] != ' ')
					return OBJ_FILE_TOKEN_CORRUPTED;

				return OBJ_FILE_TOKEN_NORMAL;
			}
			else if(line[1] == 't') {
				if(line[2] != ' ')
					return OBJ_FILE_TOKEN_CORRUPTED;

				return OBJ_FILE_TOKEN_TEXCOORD;
			}
			else if(line[1] == ' ')
				return OBJ_FILE_TOKEN_POINT;
			
			break;
		case 'f':
			if(line[1] == ' ')
				return OBJ_FILE_TOKEN_FACE;

			break;
		default:
			break;
	}

	return OBJ_FILE_TOKEN_UNIMPORTANT;
}

b8 parse_obj_file(const char* filepath, mesh_file_content* mesh_data) {
	//NOTE: Read entire file content.
	i8* buffer = NULL;
	i32 buffer_size = 0; //NOTE: Used in platform_free

	{	
		platform_file fhandle;

		if(platform_file_init(&fhandle, filepath, CV_FILE_READ, FALSE, FALSE) == FALSE) {
			LOG_ERROR("OBJ Parser: Could not open file %s", filepath);
			return FALSE;
		}

		buffer_size = sizeof(i8) * platform_file_size(&fhandle) + 1;
		buffer = (i8*)platform_allocate(buffer_size, TRUE);

		if(buffer == NULL) {
			LOG_ERROR("OBJ Parser: Could not allocate memory for content buffer");	
			return FALSE;
		}

		if(platform_file_read_all(&fhandle, (i8*)buffer) == FALSE) {
			platform_free(buffer, buffer_size, TRUE);

			platform_file_shutdown(&fhandle);
			LOG_ERROR("OBJ Parser: Could not read file %s", filepath);	

			return FALSE;
		}

		buffer[buffer_size] = '\0';

		platform_file_shutdown(&fhandle);
	}

	char* next_line = (char*)buffer;

	char line[256] = {0};
	char content[256] = {0};

	vertex_content_helper content_helper;
	memory_set(&content_helper, 0, sizeof(content_helper));	

	memory_set(mesh_data, 0, sizeof(mesh_file_content));

	while((next_line = string_get_line(next_line, line, 256)) != NULL) {
		switch(obj_get_next_token(line)) {
			case OBJ_FILE_TOKEN_POINT: {
				ui32 points_index = content_helper.total_vertices;
				CV_ASSERT(points_index < MAX_FILE_VERTICES, "Too many vertices!");

				char* next_float = string_get_delimeter(&line[2], ' ', content, 256);
				content_helper.vertices[points_index][0] = str_to_f32((i8*)content, 256);
						      
				next_float = string_get_delimeter(next_float, ' ', content, 256);
				content_helper.vertices[points_index][1] = str_to_f32((i8*)content, 256);

				next_float = string_get_delimeter(next_float, '\n', content, 256);
				content_helper.vertices[points_index][2] = str_to_f32((i8*)content, 256);

				++content_helper.total_vertices;
			} break;
			case OBJ_FILE_TOKEN_TEXCOORD: {
				ui32 texcoord_index = content_helper.total_texcoords;
				CV_ASSERT(texcoord_index < MAX_FILE_TEXCOORDS, "Too many texture coordinates!");

				char* next_float = string_get_delimeter(&line[3], ' ', content, 256);
				content_helper.texcoords[texcoord_index][0] = str_to_f32((i8*)content, 256);
						      
				next_float = string_get_delimeter(next_float, '\n', content, 256);
				content_helper.texcoords[texcoord_index][1] = str_to_f32((i8*)content, 256);

				++content_helper.total_texcoords;
			} break; 
			case OBJ_FILE_TOKEN_NORMAL: {
				ui32 normal_index = content_helper.total_normals;
				CV_ASSERT(normal_index < MAX_FILE_VERTICES, "Too many normals!");

				char* next_float = string_get_delimeter(&line[3], ' ', content, 256);
				content_helper.normals[normal_index][0] = str_to_f32((i8*)content, 256);

				next_float = string_get_delimeter(next_float, ' ', content, 256);
				content_helper.normals[normal_index][1] = str_to_f32((i8*)content, 256);

				next_float = string_get_delimeter(next_float, '\n', content, 256);
				content_helper.normals[normal_index][2] = str_to_f32((i8*)content, 256);

				++content_helper.total_normals;
			} break;
			case OBJ_FILE_TOKEN_FACE: {
				char* next_int = &line[2];	

				for(i32 i = 0; i < 3; ++i) {
					next_int = string_get_delimeter(next_int, '/', content, 256);	
					i32 vertex_index = str_to_i32((i8*)content, 256);

					next_int = string_get_delimeter(next_int, '/', content, 256);	
					i32 texture_index = str_to_i32((i8*)content, 256);

					next_int = string_get_delimeter(next_int, ' ', content, 256);	
					i32 normal_index = str_to_i32((i8*)content, 256);

					b8 face_exists = FALSE;
					i32 existing_index = 0;

					for(ui32 face = 0; face < content_helper.total_faces; ++face) {
						if(content_helper.faces[face].vx_index == vertex_index && content_helper.faces[face].tx_index == texture_index && content_helper.faces[face].nm_index == normal_index) {
							face_exists = TRUE;
							existing_index = content_helper.faces[face].id_index;

							mesh_data->indices[mesh_data->total_indices] = existing_index;	
							++mesh_data->total_indices;

							break;
						}	
					}

					if(face_exists == TRUE) {
						continue;	
					}

					ui32 vertex_array_index = mesh_data->total_vertices;

					mesh_data->vertices[vertex_array_index].points[0] = content_helper.vertices[vertex_index - 1][0];
					mesh_data->vertices[vertex_array_index].points[1] = content_helper.vertices[vertex_index - 1][1];
					mesh_data->vertices[vertex_array_index].points[2] = content_helper.vertices[vertex_index - 1][2];
					
					mesh_data->vertices[vertex_array_index].texcoords2d[0] = content_helper.texcoords[texture_index - 1][0];
					mesh_data->vertices[vertex_array_index].texcoords2d[1] = content_helper.texcoords[texture_index - 1][1];

					mesh_data->vertices[vertex_array_index].normals[0] = content_helper.normals[normal_index - 1][0];
					mesh_data->vertices[vertex_array_index].normals[1] = content_helper.normals[normal_index - 1][1];
					mesh_data->vertices[vertex_array_index].normals[2] = content_helper.normals[normal_index - 1][2];
					
					mesh_data->indices[mesh_data->total_indices] = vertex_array_index;
					
					CV_ASSERT(content_helper.total_faces < MAX_FILE_VERTICES, "Too many faces!");

					content_helper.faces[content_helper.total_faces].vx_index = vertex_index;
					content_helper.faces[content_helper.total_faces].tx_index = texture_index;
					content_helper.faces[content_helper.total_faces].nm_index = normal_index;
					content_helper.faces[content_helper.total_faces].id_index = vertex_array_index;

					++mesh_data->total_vertices;
					++mesh_data->total_indices;
					++content_helper.total_faces;
				}
			} break;
			case OBJ_FILE_TOKEN_UNIMPORTANT: break;
			case OBJ_FILE_TOKEN_CORRUPTED: {
				LOG_ERROR("Mesh Loader: OBJ File %s is corrupted!", filepath);	
				return FALSE;
			};
			
			default:
				break;
		}
	}

	platform_free(buffer, buffer_size, TRUE);

	return TRUE;
}
