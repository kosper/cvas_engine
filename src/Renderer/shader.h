#ifndef SHADER_H
#define SHADER_H

#include <Core/defines.h>
#include <Renderer/texture.h>

//NOTE: Shader API is not ready yet, i need to make these changes to be complete for now:
//TODO: Input assmebler: configure if an entry is used per vertex or per instance.
//TODO: Pipeline configuration: Configure Multiple Render Targets.
//TODO: Pipeline configuration: Output merger.
//TODO: Pipeline configuration: Antialising.

#define MAX_UNIFORM_BINDINGS 128 

struct renderer_device;

typedef enum SHADER_TYPE {
	SHADER_TYPE_DEFAULT = 0x00,
	SHADER_TYPE_MAX
} SHADER_TYPE;

//NOTE: Uniform Utils.
//NOTE: Every invalid type should be an enum value of 0 so we just zero the memory to set to an invalid type.
typedef enum UNIFORM_TYPE {
	UNIFORM_TYPE_INVALID = 0x00,
	UNIFORM_TYPE_UAV = 0x01,
	UNIFORM_TYPE_CONSTANT_BUFFER = 0x02,
	UNIFORM_TYPE_SAMPLER = 0x03,
	UNIFORM_TYPE_TEXTURE = 0x04
} UNIFORM_TYPE;	

typedef	enum UNIFORM_SHADER_VISIBILITY {
	UNIFORM_VISIBILITY_INVALID = 0x00,
	UNIFORM_VISIBILITY_VERTEX = 0x01,
	UNIFORM_VISIBILITY_HULL = 0x02,
	UNIFORM_VISIBILITY_DOMAIN = 0x03,
	UNIFORM_VISIBILITY_GEOMETRY = 0x04,
	UNIFORM_VISIBILITY_FRAGMENT = 0x05,
	UNIFORM_VISIBILITY_ALL = 0x06
} UNIFORM_SHADER_VISIBILITY;

typedef enum UNIFORM_PARAMETER_TYPE {
	UNIFORM_PARAMETER_INVALID = 0x00,
	UNIFORM_PARAMETER_DESCRIPTOR_TABLE = 0x01,
	UNIFORM_PARAMETER_CONSTANTS = 0x02,
	UNIFORM_PARAMETER_DESCRIPTOR = 0x03,
	UNIFORM_PARAMETER_SAMPLER = 0x04
} UNIFORM_PARAMETER_TYPE;

typedef struct uniform_descriptor_range {
	UNIFORM_TYPE type;	
	ui32 base_register;
	ui32 count;
	ui32 register_space;
	ui32 offset;
} uniform_descriptor_range;

typedef struct shader_uniform {
	enum UNIFORM_SHADER_VISIBILITY visibility;
	enum UNIFORM_PARAMETER_TYPE parameter_type;
	
	union {
		struct {
			uniform_descriptor_range* range; //NOTE: Passing as ptr so uniform doesn't get too big;
			ui32 count;	
		} descriptor_table;

		struct {
			ui32 count;
			ui32 shader_register;
			ui32 register_space;
		} uniform_constants;

		struct {
			enum UNIFORM_TYPE type;
			ui32 shader_register;
			ui32 register_space;
		} descriptor;

		//TODO: Implement for static samplers(d3d12).
		struct {
			ui32 shader_register;	
			ui32 register_space;
			sampler_config* config;
		} sampler;
	};
} shader_uniform;

typedef struct shader_uniform_layout {
	shader_uniform uniforms[MAX_UNIFORM_BINDINGS];
	ui32 uniform_count = 0;
} shader_uniform_layout;

void shader_uniform_layout_init(shader_uniform_layout* layout);

//NOTE: Helper functions to add uniforms.
void shader_uniform_layout_add_descriptor_table(
		shader_uniform_layout* layout, 
		enum UNIFORM_SHADER_VISIBILITY visibility,
		uniform_descriptor_range* range, 
		ui32 count
);

void shader_uniform_layout_add_parameter_constants(
		shader_uniform_layout* layout, 
		enum UNIFORM_SHADER_VISIBILITY visibility,
		ui32 shader_register,
		ui32 register_space,
		ui32 count
);

void shader_uniform_layout_add_descriptor(
		shader_uniform_layout* layout, 
		enum UNIFORM_SHADER_VISIBILITY visibility,
		enum UNIFORM_TYPE uniform_type,
		ui32 shader_register,
		ui32 register_space
);

//NOTE: Shader Pipeline.
typedef enum SHADER_CULL_MODE {
	SHADER_CULL_NONE = 0x00,
	SHADER_CULL_FRONT = 0x01,
	SHADER_CULL_BACK = 0x02
} SHADER_CULL_MODE;

typedef enum SHADER_FILL_MODE {
	SHADER_FILL_FULL = 0x00,
	SHADER_FILL_WIREFRAME = 0x01
} SHADER_FILL_MODE;

typedef enum SHADER_BLEND_MODE {
	SHADER_BLEND_OPAQUE = 0x00,
	SHADER_BLEND_ALPHA = 0x01,
	SHADER_BLEND_ADD = 0x02,
	SHADER_BLEND_MULTIPLY = 0x03
} SHADER_BLEND_MODE;

typedef enum SHADER_TOPOLOGY {
	SHADER_TOPOLOGY_TRIANGLE = 0x00,
	SHADER_TOPOLOGY_LINE = 0x01,
	SHADER_TOPOLOGY_POINT = 0x02,
	SHADER_TOPOLOGY_PATCH = 0x03
} SHADER_PRIMITIVE_TOPOLOGY;

//NOTE: Use, CV_FORMAT(COUNT_OF_ELEMENTS)_(TYPE).
typedef enum RENDERER_FORMAT {
	//NOTE: ui32.
	RENDERER_FORMAT_UI32_1 = 0x01,
	RENDERER_FORMAT_UI32_2 = 0x02,
	RENDERER_FORMAT_UI32_3 = 0x03,
	RENDERER_FORMAT_UI32_4 = 0x04,

	//NOTE: i32.
	RENDERER_FORMAT_I32_1 = 0x05,
	RENDERER_FORMAT_I32_2 = 0x06,
	RENDERER_FORMAT_I32_3 = 0x07,
	RENDERER_FORMAT_I32_4 = 0x08,

	//NOTE: f32.
	RENDERER_FORMAT_F32_1 = 0x09,
	RENDERER_FORMAT_F32_2 = 0x0A,
	RENDERER_FORMAT_F32_3 = 0x0B,
	RENDERER_FORMAT_F32_4 = 0x0C,

	//NOTE: f64	
	RENDERER_FORMAT_I16_1 = 0x0D,
	RENDERER_FORMAT_I16_2 = 0x0E,
	RENDERER_FORMAT_I16_3 = 0x0F, 
	RENDERER_FORMAT_I16_4 = 0x10,

	RENDERER_FORMAT_UI16_1 = 0x11,
	RENDERER_FORMAT_UI16_2 = 0x12,
	RENDERER_FORMAT_UI16_3 = 0x13, 
	RENDERER_FORMAT_UI16_4 = 0x14,

	RENDERER_FORMAT_I8_1 = 0x15,
	RENDERER_FORMAT_I8_2 = 0x16,
	RENDERER_FORMAT_I8_3 = 0x17, 
	RENDERER_FORMAT_I8_4 = 0x18,

	RENDERER_FORMAT_UI8_1 = 0x19,
	RENDERER_FORMAT_UI8_2 = 0x1A,
	RENDERER_FORMAT_UI8_3 = 0x1B, 
	RENDERER_FORMAT_UI8_4 = 0x1C,
} RENDERER_FORMAT;

/*
 * NOTE: This is a very d3d12=centric approah, as everything in this 
 * implementation, maybe we will change this as we introduce more renderer
 * api's.
*/

/*
 * PARAM(name): Name of the entry.
 * PARAM(index): The index is bound to.
 * PARAM(format): The format of the entry.
 * PARAM(slot): The slot that is bound to.
 * PARAM(alignment): Alignment between the data.
 * PARAM(flags): Not used.
 * PARAM(stride): The stride between this and the next vertex object.
 */
typedef struct input_assembler_entry {
	i8* name;
	ui32 index;
	RENDERER_FORMAT format;	
	ui32 slot;
	ui32 alignment;
	ui32 flags; //TODO: For now is not used.
	ui32 stride;
} input_assembler_entry;

#define MAX_ASSEMBLER_ENTRIES 16

/*
 * NOTE: Input assembler, used in the input layout.
 */
typedef struct input_assembler {
	input_assembler_entry entry[MAX_ASSEMBLER_ENTRIES];
	ui32 count;
} input_assembler;

void input_assembler_init(input_assembler* assembler);
void input_assembler_shutdown(input_assembler* assembler);
void input_assembler_add(input_assembler* assembler, const char* name, ui32 index,
		RENDERER_FORMAT format, 
		ui32 slot, ui32 alignment, 
		ui32 flags, ui32 stride);

typedef struct shader_pipeline_configuration {
	input_assembler* assembler;

	SHADER_CULL_MODE cull_mode;
	SHADER_FILL_MODE fill_mode;
	SHADER_BLEND_MODE blend_mode;
	SHADER_TOPOLOGY topology;
} shader_pipeline_configuration;

//NOTE: Shader Utils.
typedef struct shader_blob {
	void* ptr;
	ui32 size;
} shader_blob;


//NOTE: For now i support only compiled shaders.
typedef struct shader {
	shader_blob vs;	//NOTE: Vertex Shader.
	shader_blob hs;	//NOTE: Hull Shader. (GLSL: does not exist).
	shader_blob ds;	//NOTE: Domain-Tessalation Shader.
	shader_blob gs;	//NOTE: Geometry Shader.
	shader_blob fs;	//NOTE: Pixel Shader.

	void* internal;

	sampler samplers[8];
	ui32 sampler_index;

	b8 (*init)(shader* ptr);
	void (*shutdown)(shader* ptr);
	b8 (*set_uniform_layout)(renderer_device* device, shader* ptr, shader_uniform_layout* layout);
	b8 (*set_pipeline)(renderer_device* device, shader* ptr, shader_pipeline_configuration* config);
} shader;

b8 shader_init(shader* ptr, const char* vs, const char* hs, const char* gs, const char* ds, const char* fs);
void shader_shutdown(shader* ptr);

b8 shader_add_sampler(shader* ptr, sampler_config config, SAMPLER_MODE mode);
SAMPLER_HANDLE shader_get_sampler(shader* ptr, SAMPLER_MODE mode);

#endif
