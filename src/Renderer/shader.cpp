#include <Renderer/shader.h>

#ifdef CV_WINDOWS
	#include <D3D12/d3d12_shader.h>
#endif 

#include <Core/cv_assert.h>
#include <Core/cv_string.h>
#include <Core/engine.h>
#include <Core/logger.h>

#include <Platform/platform_utils.h>

void input_assembler_init(input_assembler* assembler) {
	memory_zero(assembler->entry, sizeof(input_assembler_entry*) * MAX_ASSEMBLER_ENTRIES);
	assembler->count = 0;

	return;
}

void input_assembler_shutdown(input_assembler* assembler) {
	memory_zero(assembler->entry, sizeof(input_assembler_entry*) * MAX_ASSEMBLER_ENTRIES);
	assembler->count = 0;

	return;
}

void input_assembler_add(input_assembler* assembler, const char* name, ui32 index, RENDERER_FORMAT format, ui32 slot, ui32 alignment, ui32 flags, ui32 stride) {
	CV_ASSERT(assembler->count < 10, "Too many input assembler entries!");
	
	ui32 entry_index = assembler->count++;

	assembler->entry[entry_index].name = (i8*)name; 
	assembler->entry[entry_index].index = index; 
	assembler->entry[entry_index].format = format; 
	assembler->entry[entry_index].slot = slot; 
	assembler->entry[entry_index].alignment = alignment; 
	assembler->entry[entry_index].flags = flags; 
	assembler->entry[entry_index].stride = stride; 

	return;
}


void shader_uniform_layout_init(shader_uniform_layout* layout) {
	memory_zero(layout->uniforms, sizeof(shader_uniform) * MAX_UNIFORM_BINDINGS);
	
	layout->uniform_count = 0;

	return;
}

void shader_uniform_layout_add_descriptor_table(shader_uniform_layout* layout, enum UNIFORM_SHADER_VISIBILITY visibility, uniform_descriptor_range* range, ui32 count)  {
	CV_ASSERT(layout->uniform_count < MAX_UNIFORM_BINDINGS, "There are too many uniforms in this layout");

	ui32 index = layout->uniform_count;

	layout->uniforms[index].visibility = visibility;
	layout->uniforms[index].parameter_type= UNIFORM_PARAMETER_DESCRIPTOR_TABLE;

	layout->uniforms[index].descriptor_table.range = range;
	layout->uniforms[index].descriptor_table.count = count;

	++layout->uniform_count;

	return;
}

void shader_uniform_layout_add_parameter_constants(shader_uniform_layout* layout, enum UNIFORM_SHADER_VISIBILITY visibility, ui32 shader_register, ui32 register_space, ui32 count) {
	CV_ASSERT(layout->uniform_count < MAX_UNIFORM_BINDINGS, "There are too many uniforms in this layout");
	
	ui32 index = layout->uniform_count;

	layout->uniforms[index].visibility = visibility;

	layout->uniforms[index].parameter_type= UNIFORM_PARAMETER_CONSTANTS;

	layout->uniforms[index].uniform_constants.count = count;
	layout->uniforms[index].uniform_constants.shader_register = shader_register;
	layout->uniforms[index].uniform_constants.register_space = register_space;

	++layout->uniform_count;

	return;
}

void shader_uniform_layout_add_descriptor(shader_uniform_layout* layout, enum UNIFORM_SHADER_VISIBILITY visibility, enum UNIFORM_TYPE uniform_type, ui32 shader_register, ui32 register_space) {
	CV_ASSERT(layout->uniform_count < MAX_UNIFORM_BINDINGS, "There are too many uniforms in this layout");
	
	ui32 index = layout->uniform_count;

	layout->uniforms[index].visibility = visibility;
	layout->uniforms[index].parameter_type= UNIFORM_PARAMETER_DESCRIPTOR;

	layout->uniforms[index].descriptor.type = uniform_type;
	layout->uniforms[index].descriptor.shader_register = shader_register; 
	layout->uniforms[index].descriptor.register_space = register_space;

	++layout->uniform_count;

	return;
}

b8 shader_read_file_to_blob(shader_blob* blob, const char* filepath) {
	platform_file pf;
        
	if(platform_file_init(&pf, filepath, CV_FILE_READ, FALSE, FALSE) == FALSE) {
		LOG_ERROR("Shader %s does not exist.", filepath);
		return FALSE;
	}

	i32 file_size = platform_file_size(&pf);

	blob->size = sizeof(i8) * file_size;
	blob->ptr = platform_allocate(blob->size, TRUE);

	if(blob->ptr == NULL) {
		LOG_ERROR("Platform cannot allocate memory for file %s.", filepath);
		return FALSE;
	}

	if(platform_file_read_all(&pf, (i8*)blob->ptr) == FALSE) {
		LOG_ERROR("Cannot read shader %s.", filepath);
		return FALSE;
	}

	platform_file_shutdown(&pf);

	return TRUE;
}

b8 shader_init(shader* ptr, const char* vs, const char* hs, const char* gs, const char* ds, const char* fs) {
	ptr->vs.ptr = NULL;
	ptr->vs.size = 0;
	ptr->hs.ptr = NULL;
	ptr->hs.size = 0;
	ptr->ds.ptr = NULL;
	ptr->ds.size= 0;
	ptr->gs.ptr = NULL;
	ptr->gs.size = 0;
	ptr->hs.ptr = NULL;
	ptr->hs.size = 0;
	ptr->fs.ptr = NULL;
	ptr->fs.size = 0;

	ptr->sampler_index = 0;

	if(vs == NULL) {
		LOG_ERROR("Vertex Shader Cannot Be NULL");
		return FALSE;
	}

	if(shader_read_file_to_blob(&ptr->vs, vs) == FALSE) {
		shader_shutdown(ptr);
		return FALSE;
	}

	if(hs != NULL)
		if(shader_read_file_to_blob(&ptr->hs, hs) == FALSE) {
			shader_shutdown(ptr);
			return FALSE;
		}

	if(ds != NULL)
		if(shader_read_file_to_blob(&ptr->ds, ds) == FALSE) {
			shader_shutdown(ptr);
			return FALSE;
		}

	if(gs != NULL)
		if(shader_read_file_to_blob(&ptr->gs, gs) == FALSE) {
			shader_shutdown(ptr);
			return FALSE;
		}

	if(fs == NULL) { 
		LOG_ERROR("Pixel Shader Cannot Be NULL");
		shader_shutdown(ptr);
		return FALSE;
	}

	if(shader_read_file_to_blob(&ptr->fs, fs) == FALSE) {
		shader_shutdown(ptr);
		return FALSE;
	}

	switch(renderer_get_backend_api()) {
		case CV_RENDERER_D3D12: {
		#ifdef CV_WINDOWS	
			ptr->init = d3d12_shader_init;			
			ptr->shutdown = d3d12_shader_shutdown;			
			ptr->set_uniform_layout = d3d12_set_root_signature;
			ptr->set_pipeline = d3d12_set_pipeline_state;
		#else
			LOG_CRITICAL("D3D12 Renderer Can Only Be Used On Windows!");
			return FALSE;
		#endif

			break;
		}
		default: {
			LOG_ERROR("Renderer Backend Is Not Supported!");
			return FALSE;
		}
	};

	ptr->init(ptr);

	return TRUE;
}

void shader_shutdown(shader* ptr) {
	ptr->shutdown(ptr);

	if(ptr->vs.ptr != NULL) {
		platform_free(ptr->vs.ptr, ptr->vs.size, TRUE);
		ptr->vs.size = 0;
	}

	if(ptr->hs.ptr != NULL) {
		platform_free(ptr->hs.ptr, ptr->hs.size, TRUE);
		ptr->hs.size = 0;
	}

	if(ptr->gs.ptr != NULL) {
		platform_free(ptr->gs.ptr, ptr->gs.size, TRUE);
		ptr->gs.size = 0;
	}

	if(ptr->ds.ptr != NULL) {
		platform_free(ptr->ds.ptr, ptr->ds.size, TRUE);
		ptr->ds.size = 0;
	}

	if(ptr->fs.ptr != NULL) {
		platform_free(ptr->fs.ptr, ptr->fs.size, TRUE);
		ptr->fs.size = 0;
	}

	for(ui32 i = 0; i < ptr->sampler_index; ++i) {
		ptr->samplers[i].shutdown(&ptr->samplers[i]);
	}

	ptr->sampler_index = 0;
	
	return;
}

b8 shader_add_sampler(shader* ptr, sampler_config config, SAMPLER_MODE mode) {
	if(ptr->sampler_index >= 8) {
		LOG_ERROR("Shader: Maximum sampler count exeeded!");
		return FALSE;
	}

	ui32 index = ptr->sampler_index;

	ptr->samplers[index].config.lod_min = config.lod_min;
	ptr->samplers[index].config.lod_max = config.lod_max;
	ptr->samplers[index].config.lod_bias = config.lod_bias;
	ptr->samplers[index].config.anisotropy_max = config.anisotropy_max;

	ptr->samplers[index].mode = mode;

	if(sampler_init(&ptr->samplers[index]) == FALSE) {
		LOG_ERROR("Shader: Could not add sampler!");
		return FALSE;
	}

	renderer_s* renderer = renderer_get();

	renderer->memory.get_sampler_handle(&renderer->memory, &ptr->samplers[index]);
	ptr->samplers[index].create(&renderer->device, &ptr->samplers[index]);

	ptr->sampler_index++;

	return TRUE;
}

SAMPLER_HANDLE shader_get_sampler(shader* ptr, SAMPLER_MODE mode) {
	for(ui32 i = 0; i < ptr->sampler_index; ++i) {
		if(ptr->samplers[i].mode == mode) {
			return ptr->samplers[i].handle;
		}
	}

	LOG_WARNING("Shader: No available sampler with this mode exists!");

	return -1; //NOTE: Invalid resource handle.
}
