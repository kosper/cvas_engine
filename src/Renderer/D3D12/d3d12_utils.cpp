#include <D3D12/d3d12_defines.h>
#include <D3D12/d3d12_utils.h>

#include <Core/logger.h>

D3D12_SHADER_VISIBILITY d3d12_translate_visibility(enum UNIFORM_SHADER_VISIBILITY visibility) {
	D3D12_SHADER_VISIBILITY result = D3D12_SHADER_VISIBILITY_ALL;

	switch(visibility) {
		case UNIFORM_VISIBILITY_ALL:
			break; //NOTE: Default result;
			       
		case UNIFORM_VISIBILITY_VERTEX:
			result = D3D12_SHADER_VISIBILITY_VERTEX;
			break;

		case UNIFORM_VISIBILITY_HULL:
			result = D3D12_SHADER_VISIBILITY_HULL;
			break;

		case UNIFORM_VISIBILITY_DOMAIN:
			result = D3D12_SHADER_VISIBILITY_DOMAIN;
			break;

		case UNIFORM_VISIBILITY_GEOMETRY:
			result = D3D12_SHADER_VISIBILITY_GEOMETRY;
			break;

		case UNIFORM_VISIBILITY_FRAGMENT:
			result = D3D12_SHADER_VISIBILITY_PIXEL;
			break;

		case UNIFORM_VISIBILITY_INVALID:
		default:
			LOG_WARNING("D3D12: Shader visibility is invalid or does not exist! Returning UNIFORM_VISIBILITY_ALL.");
			break;
	};

	return result;
}

D3D12_ROOT_PARAMETER_TYPE d3d12_translate_parameter(enum UNIFORM_TYPE type) {
	D3D12_ROOT_PARAMETER_TYPE result = D3D12_ROOT_PARAMETER_TYPE_SRV;
	switch(type) {
		case UNIFORM_TYPE_TEXTURE:
			break; //NOTE: Default result.

		case UNIFORM_TYPE_UAV:
			result = D3D12_ROOT_PARAMETER_TYPE_UAV;
			break;

		case UNIFORM_TYPE_CONSTANT_BUFFER:
			result = D3D12_ROOT_PARAMETER_TYPE_CBV;
			break;

		case UNIFORM_TYPE_INVALID:
		default:
			LOG_WARNING("D3D12: Uniform type is invalid or does not exist! Returning D3D12_ROOT_PARAMETER_TYPE_SRV.");
			break;
	};

	return result;
}

D3D12_DESCRIPTOR_RANGE_TYPE d3d12_translate_descriptor_range(enum UNIFORM_TYPE type) {
	D3D12_DESCRIPTOR_RANGE_TYPE result = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;

	switch(type) {
		case UNIFORM_TYPE_TEXTURE:
			break; //NOTE: Default result.
			       
		case UNIFORM_TYPE_UAV:
			result = D3D12_DESCRIPTOR_RANGE_TYPE_UAV;
			break;

		case UNIFORM_TYPE_CONSTANT_BUFFER:
			result = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
			break;

		case UNIFORM_TYPE_SAMPLER:
			result = D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER;
			break;

		case UNIFORM_TYPE_INVALID:
		default:
			LOG_ERROR("D3D12: Uniform range type is invalid or does not exist! Returning D3D12_DESCRIPTOR_RANGE_TYPE_SRV!");
			break;
	};

	return result;
}

D3D12_FILL_MODE d3d12_translate_fill_mode(enum SHADER_FILL_MODE mode) {
	D3D12_FILL_MODE result = D3D12_FILL_MODE_SOLID;

	switch(mode) {
		case SHADER_FILL_FULL:
			break; //NOTE: Default result.
			       
		case SHADER_FILL_WIREFRAME:
			result = D3D12_FILL_MODE_WIREFRAME;
			break;

		default:
			LOG_ERROR("D3D12: fill mode does not exist, returning D3D12_FILL_MODE_SOLID!");
			break;
	};

	return result;
}

D3D12_CULL_MODE d3d12_translate_cull_mode(enum SHADER_CULL_MODE mode) {
	D3D12_CULL_MODE result = D3D12_CULL_MODE_BACK;

	switch(mode) {
		case SHADER_CULL_NONE:
			result = D3D12_CULL_MODE_NONE;
			break;

		case SHADER_CULL_FRONT:
			result = D3D12_CULL_MODE_FRONT;
			break;

		case SHADER_CULL_BACK:
			break; //NOTE: Default value.

		default:
			LOG_ERROR("D3D12: cull mode does not exist, returning D3D12_CULL_MODE_BACK!");
			break;
	};

	return result;
}

D3D12_PRIMITIVE_TOPOLOGY_TYPE d3d12_translate_shader_topology(enum SHADER_TOPOLOGY topology) {
	D3D12_PRIMITIVE_TOPOLOGY_TYPE result = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

	switch(topology) {
		case SHADER_TOPOLOGY_TRIANGLE:
			break; //NOTE: Default value.

		case SHADER_TOPOLOGY_LINE:
			result = D3D12_PRIMITIVE_TOPOLOGY_TYPE_LINE; 
			break;

		case SHADER_TOPOLOGY_POINT:
			result = D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT; 
			break;

		case SHADER_TOPOLOGY_PATCH:
			result = D3D12_PRIMITIVE_TOPOLOGY_TYPE_PATCH;
			break;
		default:
			LOG_ERROR("D3D12: cull mode does not exist, returning D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE!");
			break;
	};

	return result;
}

//TODO: Create an array instead of switching for every type???
DXGI_FORMAT d3d12_translate_renderer_format(enum RENDERER_FORMAT format) {
	DXGI_FORMAT result = DXGI_FORMAT_R32G32B32A32_FLOAT;

	switch(format) {
		case RENDERER_FORMAT_UI32_1:
			result = DXGI_FORMAT_R32_UINT;
			break; 

		case RENDERER_FORMAT_UI32_2:
			result = DXGI_FORMAT_R32G32_UINT;
			break;

		case RENDERER_FORMAT_UI32_3:
			result = DXGI_FORMAT_R32G32B32_UINT;
			break;

		case RENDERER_FORMAT_UI32_4:
			result = DXGI_FORMAT_R32G32B32A32_UINT;
			break;

		case RENDERER_FORMAT_I32_1:
			result = DXGI_FORMAT_R32_SINT;
			break;

		case RENDERER_FORMAT_I32_2:
			result = DXGI_FORMAT_R32G32_SINT;
			break;

		case RENDERER_FORMAT_I32_3:
			result = DXGI_FORMAT_R32G32B32_SINT;
			break;

		case RENDERER_FORMAT_I32_4:
			result = DXGI_FORMAT_R32G32B32A32_SINT;
			break;	
			
		case RENDERER_FORMAT_F32_1:
			result = DXGI_FORMAT_R32_FLOAT;
			break;

		case RENDERER_FORMAT_F32_2:
			result = DXGI_FORMAT_R32G32_FLOAT;
			break;

		case RENDERER_FORMAT_F32_3:
			result = DXGI_FORMAT_R32G32B32_FLOAT;
			break;

		case RENDERER_FORMAT_F32_4:
			result = DXGI_FORMAT_R32G32B32A32_FLOAT;
			break; //NOTE: No need to set, it already is the default result.
		case RENDERER_FORMAT_I16_1:
			result = DXGI_FORMAT_R16_SINT;
			break;
		case RENDERER_FORMAT_I16_2:
			result = DXGI_FORMAT_R16G16_SINT;
			break;
		case RENDERER_FORMAT_I16_3: //Note :Does not exist, we return the padded version.
		case RENDERER_FORMAT_I16_4:
			result = DXGI_FORMAT_R16G16B16A16_SINT;
			break; 

		case RENDERER_FORMAT_UI16_1:
			result = DXGI_FORMAT_R16_UINT;
			break;
		case RENDERER_FORMAT_UI16_2:
			result = DXGI_FORMAT_R16G16_UINT;
			break;
		case RENDERER_FORMAT_UI16_3:
		case RENDERER_FORMAT_UI16_4:
			result = DXGI_FORMAT_R16G16B16A16_UINT;
			break;
		case RENDERER_FORMAT_I8_1:
			result = DXGI_FORMAT_R8_SINT;
			break;
		case RENDERER_FORMAT_I8_2:
			result = DXGI_FORMAT_R8G8_SINT;
			break;
		case RENDERER_FORMAT_I8_3: //NOTE: Does not exist, we return the padded version.
		case RENDERER_FORMAT_I8_4:
			result = DXGI_FORMAT_R8G8B8A8_SINT;
			break;
		case RENDERER_FORMAT_UI8_1:
			result = DXGI_FORMAT_R8_UINT;
			break;
		case RENDERER_FORMAT_UI8_2:
			result = DXGI_FORMAT_R8G8_UINT;
			break;
		case RENDERER_FORMAT_UI8_3: //NOTE: Does not exist, we return the padded version.
		case RENDERER_FORMAT_UI8_4:
			result = DXGI_FORMAT_R8G8B8A8_UINT;
			break;
		default:
			LOG_ERROR("D3D12: format does not exist, returning DXGI_FORMAT_R32G32B32A32_FLOAT!");
			break;
	};

	return result;
}

