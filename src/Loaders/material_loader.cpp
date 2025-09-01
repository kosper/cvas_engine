#include <Loaders/material_loader.h>

#include <Core/logger.h>
#include <Core/cv_assert.h>
#include <Core/cv_string.h>
#include <Core/core_utils.h>

#include <Platform/platform_utils.h>

#define MAX_MTL_FILE_SIZE Kib(2)

typedef enum MTL_FILE_TOKEN {
	MTL_FILE_TOKEN_KA = 0x00,
	MTL_FILE_TOKEN_KD,
	MTL_FILE_TOKEN_KS,
	MTL_FILE_TOKEN_KE,
	MTL_FILE_TOKEN_NS,
	MTL_FILE_TOKEN_NI,
	MTL_FILE_TOKEN_D,
	MTL_FILE_TOKEN_ILLUM,
	MTL_FILE_TOKEN_UNIMPORTANT,
	MTL_FILE_TOKEN_CORRUPTED
} MTL_FILE_TOKEN;

static enum MTL_FILE_TOKEN mtl_get_next_token(i8* line) {
	switch(line[0]) {
		case 'N': {
			if(line[1] == 's' && line[2] == ' ')
				return MTL_FILE_TOKEN_NS;

			if(line[1] == 'i' && line[2] == ' ')
				return MTL_FILE_TOKEN_NI;

			return MTL_FILE_TOKEN_CORRUPTED;
		}

		case 'K': {
			if(line[1] == 'a' && line[2] == ' ')
				return MTL_FILE_TOKEN_KA;

			if(line[1] == 'd' && line[2] == ' ')
				return MTL_FILE_TOKEN_KD;

			if(line[1] == 's' && line[2] == ' ')
				return MTL_FILE_TOKEN_KS;

			if(line[1] == 'e' && line[2] == ' ')
				return MTL_FILE_TOKEN_KE;

			return MTL_FILE_TOKEN_CORRUPTED;
		}

		case 'd': {
			if(line[1] == ' ')
				return MTL_FILE_TOKEN_D;

			return MTL_FILE_TOKEN_CORRUPTED;
		}

		case 'i': {
			if(line[1] == 'l' && line[2] == 'l' 
					&& line[3] == 'u' 
					&& line[4] == 'm' 
					&& line[5] == ' ')
				return MTL_FILE_TOKEN_ILLUM;

			return MTL_FILE_TOKEN_CORRUPTED;
		}

		default:
			  break;
	}

	return MTL_FILE_TOKEN_UNIMPORTANT;
}

b8 parse_mtl_file(const char* filepath, material_file_content* content) {
	i8 file_content[MAX_MTL_FILE_SIZE] = {0};

	{
		platform_file fp = {0};

		if(platform_file_init(&fp, filepath, CV_FILE_READ, FALSE, FALSE) == FALSE) {
			LOG_ERROR("MTL Parser: Could not open file %s", filepath);
			return FALSE;
		}
		
		if(platform_file_read_all(&fp, file_content) == FALSE) {
			LOG_ERROR("MTL Parser: Could not read file %s", filepath);
			platform_file_shutdown(&fp);
			
			return FALSE;
		}

		platform_file_shutdown(&fp);
	}

	i8* line = (i8*)file_content;
	i8 line_buffer[256] = { 0 };

	while((line = (i8*)string_get_line((const char*)line, NULL, MAX_MTL_FILE_SIZE)) != NULL) {
		switch(mtl_get_next_token(line)) {
			case(MTL_FILE_TOKEN_KA): {
				char* next_float = string_get_delimeter((const char*)&line[3], ' ', (char*)line_buffer, 256);
				content->ka.x = str_to_f32(line_buffer, 256);

				next_float = string_get_delimeter(next_float, ' ', (char*)line_buffer, 256);
				content->ka.y = str_to_f32(line_buffer, 256);

				string_get_delimeter(next_float, '\n', (char*)line_buffer, 256);
				content->ka.z = str_to_f32(line_buffer, 256);

			} break;

			case(MTL_FILE_TOKEN_KD): {
				char* next_float = string_get_delimeter((const char*)&line[3], ' ', (char*)line_buffer, 256);
				content->kd.x = str_to_f32(line_buffer, 256);

				next_float = string_get_delimeter(next_float, ' ', (char*)line_buffer, 256);
				content->kd.y = str_to_f32(line_buffer, 256);

				string_get_delimeter(next_float, '\n', (char*)line_buffer, 256);
				content->kd.z = str_to_f32(line_buffer, 256);
			} break;

			case(MTL_FILE_TOKEN_KS): {
				char* next_float = string_get_delimeter((const char*)&line[3], ' ', (char*)line_buffer, 256);
				content->ks.x = str_to_f32(line_buffer, 256);

				next_float = string_get_delimeter(next_float, ' ', (char*)line_buffer, 256);
				content->ks.y = str_to_f32(line_buffer, 256);

				string_get_delimeter(next_float, '\n', (char*)line_buffer, 256);
				content->ks.z = str_to_f32(line_buffer, 256);
			} break;

			case(MTL_FILE_TOKEN_KE): {
				char* next_float = string_get_delimeter((const char*)&line[3], ' ', (char*)line_buffer, 256);
				content->ke.x = str_to_f32(line_buffer, 256);

				next_float = string_get_delimeter(next_float, ' ', (char*)line_buffer, 256);
				content->ke.y = str_to_f32(line_buffer, 256);

				string_get_delimeter(next_float, '\n', (char*)line_buffer, 256);
				content->ke.z = str_to_f32(line_buffer, 256);
			} break;

			case(MTL_FILE_TOKEN_NS): {
				string_get_delimeter((const char*)&line[3], '\n', (char*)line_buffer, 256);
				content->ns = str_to_f32(line_buffer, 256);
			} break;

			case(MTL_FILE_TOKEN_NI): {
				string_get_delimeter((const char*)&line[3], '\n', (char*)line_buffer, 256);
				content->ni = str_to_f32(line_buffer, 256);
			} break;

			case(MTL_FILE_TOKEN_D): {
				string_get_delimeter((const char*)&line[2], '\n', (char*)line_buffer, 256);
				content->d = str_to_f32(line_buffer, 256);
			}

			case(MTL_FILE_TOKEN_ILLUM): {
				string_get_delimeter((const char*)&line[6], '\n', (char*)line_buffer, 256);
				content->illum = str_to_i32(line_buffer, 256);
			} break;

			case(MTL_FILE_TOKEN_UNIMPORTANT):
				break;

			case(MTL_FILE_TOKEN_CORRUPTED):
			default:
				LOG_WARNING("MTL Parseer: Could not parse file %s", filepath);
				return FALSE;
		}
	}

	return TRUE;
}
