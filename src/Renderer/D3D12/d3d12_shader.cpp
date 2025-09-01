#include <D3D12/d3d12_shader.h>
#include <D3D12/d3d12_utils.h>
#include <D3D12/d3d12_device.h>

#include <Platform/platform_utils.h>
#include <Core/logger.h>
#include <Core/cv_assert.h>

b8 d3d12_shader_init(shader* ptr) {
	ptr->internal = platform_allocate(sizeof(d3d12_shader), TRUE);

	if(ptr->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for d3d12 shader.");
		return FALSE;
	}

	d3d12_shader* ishader = (d3d12_shader*)ptr->internal;

	ishader->rs = NULL;
	ishader->pso = NULL;

	return TRUE;
}

void d3d12_shader_shutdown(shader* ptr) {
	d3d12_shader* ishader = (d3d12_shader*)ptr->internal;
	
	if(ptr->internal != NULL) {
		if(ishader->rs != NULL)
			ishader->rs->Release();

		if(ishader->pso != NULL)
			ishader->pso->Release();

		platform_free(ptr->internal, sizeof(d3d12_shader), TRUE);
	}

	return;
}

b8 d3d12_set_root_signature(renderer_device* device, shader* ptr, shader_uniform_layout* layout) {
	D3D12_ROOT_PARAMETER root_params[MAX_UNIFORM_BINDINGS];

	//TODO: Handle invalid parameters.
	for(ui32 i = 0; i < layout->uniform_count; ++i) {
		switch(layout->uniforms[i].parameter_type) {
			case UNIFORM_PARAMETER_DESCRIPTOR_TABLE: {
				/*
				* NOTE: Each descriptor table can have multiple entries. This means that we can
				* have multiple descriptor tables with multiple entries each. To handle this problem
				* i dynamically allocate a table for each table provided by the user. And free pointers
				* after the layout is created.
				*/
				ui32 count = layout->uniforms[i].descriptor_table.count;	
				D3D12_DESCRIPTOR_RANGE* descriptor_table = (D3D12_DESCRIPTOR_RANGE*)platform_allocate(sizeof(D3D12_DESCRIPTOR_RANGE) * count, TRUE);

				if(descriptor_table == NULL) {
					LOG_ERROR("Platform: Could not allocate memory for decriptor table.");
					return FALSE;
				}

				//NOTE: Set every table entry's parameters.
				for(ui32 j = 0; j < count; ++j) {
					descriptor_table[j].RangeType = d3d12_translate_descriptor_range(layout->uniforms[i].descriptor_table.range[j].type);
					descriptor_table[j].NumDescriptors = layout->uniforms[i].descriptor_table.range[j].count;
					descriptor_table[j].BaseShaderRegister = layout->uniforms[i].descriptor_table.range[j].base_register;
					descriptor_table[j].RegisterSpace = layout->uniforms[i].descriptor_table.range[j].register_space;
					descriptor_table[j].OffsetInDescriptorsFromTableStart = layout->uniforms[i].descriptor_table.range[j].offset;
				}

				root_params[i].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE; 			
				root_params[i].DescriptorTable.pDescriptorRanges = descriptor_table;		
				root_params[i].DescriptorTable.NumDescriptorRanges = count;

				break;
			}
			case UNIFORM_PARAMETER_CONSTANTS:
				root_params[i].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS; 			
				root_params[i].Constants.ShaderRegister = layout->uniforms[i].uniform_constants.shader_register; 			
				root_params[i].Constants.RegisterSpace = layout->uniforms[i].uniform_constants.register_space; 			
				root_params[i].Constants.Num32BitValues = layout->uniforms[i].uniform_constants.count; 			

				break;
			case UNIFORM_PARAMETER_DESCRIPTOR:
				root_params[i].ParameterType = d3d12_translate_parameter(layout->uniforms[i].descriptor.type);
				root_params[i].Descriptor.ShaderRegister = layout->uniforms[i].descriptor.shader_register; 			
				root_params[i].Descriptor.RegisterSpace= layout->uniforms[i].descriptor.register_space; 			

				break;
			case UNIFORM_PARAMETER_INVALID:
			default:
				LOG_ERROR("D3D12: Parameter %d is invalid!", i);
				return FALSE;
		};

		root_params[i].ShaderVisibility = d3d12_translate_visibility(layout->uniforms[i].visibility);
	}

	d3d12_shader* ishader = (d3d12_shader*)ptr->internal;
	d3d12_device* idevice = (d3d12_device*)device->internal;

	D3D12_ROOT_SIGNATURE_DESC root_signature_desc = {};
	root_signature_desc.NumParameters = layout->uniform_count;
	root_signature_desc.pParameters = root_params;
	root_signature_desc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

	//NOTE: Serialize root signature and print errors if any exist.
	ID3DBlob* serialized_root_signature = NULL;
	ID3DBlob* error_blob = NULL;

	if(D3D12SerializeRootSignature(&root_signature_desc, D3D_ROOT_SIGNATURE_VERSION_1, &serialized_root_signature, &error_blob) != S_OK) {
		if(error_blob != NULL)
			LOG_ERROR("D3D12: Could not Serialize Root Signature, %s!", error_blob->GetBufferPointer());
		else 
			LOG_ERROR("D3D12: Could not Serialize Root Signature, uknown error!");

		return FALSE;
	}

	if(serialized_root_signature != NULL)
		serialized_root_signature->Release();

	if(error_blob != NULL)
		error_blob->Release();

	if(idevice->device->CreateRootSignature(0, serialized_root_signature->GetBufferPointer(), serialized_root_signature->GetBufferSize(), __uuidof(ID3D12RootSignature), (void**)&ishader->rs) != S_OK) {
		LOG_ERROR("D3D12: Could not create root signature!");
		return FALSE;
	}

	for(ui32 i = 0; i < layout->uniform_count; ++i) {
		if(root_params[i].ParameterType == D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE)
			platform_free((void*)root_params[i].DescriptorTable.pDescriptorRanges, sizeof(D3D12_DESCRIPTOR_RANGE) * root_params[i].DescriptorTable.NumDescriptorRanges, TRUE);
	}

	return TRUE;
}

b8 d3d12_set_pipeline_state(renderer_device* device, shader* ptr, shader_pipeline_configuration* config) {
	d3d12_device* idevice = (d3d12_device*)device->internal;
	d3d12_shader* ishader = (d3d12_shader*)ptr->internal;

	if(ishader->rs == NULL) {
		LOG_ERROR("D3D12: Root Signature must be created before the pipeline.");
		return FALSE;
	}

	D3D12_INPUT_ELEMENT_DESC input_elements[MAX_ASSEMBLER_ENTRIES] = {0};

	for(ui32 i = 0; i < config->assembler->count; ++i) {
		input_elements[i].SemanticName = (LPCSTR)config->assembler->entry[i].name;
		input_elements[i].SemanticIndex = config->assembler->entry[i].index;
		input_elements[i].Format = d3d12_translate_renderer_format(config->assembler->entry[i].format);
		input_elements[i].InputSlot = config->assembler->entry[i].slot;
		input_elements[i].AlignedByteOffset = config->assembler->entry[i].alignment;
		input_elements[i].InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA; //TODO: Not configured.
		input_elements[i].InstanceDataStepRate = config->assembler->entry[i].stride;
	}

	D3D12_GRAPHICS_PIPELINE_STATE_DESC description = {};

	description.InputLayout.pInputElementDescs = input_elements;	
	description.InputLayout.NumElements = config->assembler->count;	

	description.pRootSignature = ishader->rs;
	description.VS.pShaderBytecode = ptr->vs.ptr;
	description.VS.BytecodeLength= ptr->vs.size;
	description.PS.pShaderBytecode = ptr->fs.ptr;
	description.PS.BytecodeLength = ptr->fs.size;
	description.HS.pShaderBytecode = ptr->hs.ptr;
	description.HS.BytecodeLength= ptr->hs.size;
	description.DS.pShaderBytecode = ptr->gs.ptr;
	description.DS.BytecodeLength= ptr->gs.size;
	description.GS.pShaderBytecode = ptr->ds.ptr;
	description.GS.BytecodeLength= ptr->ds.size;
	//pipeline_desc.StreamOutput.pSODeclaration.Stream = ;	
	//pipeline_desc.StreamOutput.pSODeclaration.SemanticName = ;	
	//pipeline_desc.StreamOutput.pSODeclaration.SemanticIndex = ;	
	//pipeline_desc.StreamOutput.pSODeclaration.startComponent = ;	
	//pipeline_desc.StreamOutput.pSODeclaration.ComponentCount = ;	
	//pipeline_desc.StreamOutput.pSODeclaration.OutputSlot = ;	
	//pipeline_desc.StreamOutput.NumEntries = ;
	//pipeline_desc.StreamOutput.pBufferStrides = ;
	//pipeline_desc.StreamOutput.NumStrides = ;
	//pipeline_desc.StreamOutput.RasterizedStream = ;
	description.BlendState.AlphaToCoverageEnable = FALSE;
	description.BlendState.IndependentBlendEnable = FALSE;
	//TODO: Configure:
	description.BlendState.RenderTarget[0].BlendEnable = FALSE;
	description.BlendState.RenderTarget[0].LogicOpEnable = FALSE;
	description.BlendState.RenderTarget[0].SrcBlend = D3D12_BLEND_ONE;
	description.BlendState.RenderTarget[0].DestBlend = D3D12_BLEND_ZERO;
	description.BlendState.RenderTarget[0].BlendOp = D3D12_BLEND_OP_ADD;
	description.BlendState.RenderTarget[0].SrcBlendAlpha = D3D12_BLEND_ONE;
	description.BlendState.RenderTarget[0].DestBlendAlpha = D3D12_BLEND_ZERO;
	description.BlendState.RenderTarget[0].BlendOpAlpha = D3D12_BLEND_OP_ADD;
	description.BlendState.RenderTarget[0].LogicOp = D3D12_LOGIC_OP_NOOP;
	description.BlendState.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;

	description.SampleMask = UINT_MAX;

	description.RasterizerState.FillMode = d3d12_translate_fill_mode(config->fill_mode); 
	description.RasterizerState.CullMode = d3d12_translate_cull_mode(config->cull_mode);
	description.RasterizerState.FrontCounterClockwise = TRUE;
	description.RasterizerState.DepthBias = 0;
	description.RasterizerState.DepthBiasClamp = 0.0f;
	description.RasterizerState.SlopeScaledDepthBias = 0.0f; 
	description.RasterizerState.DepthClipEnable = TRUE;
	description.RasterizerState.MultisampleEnable = FALSE; 
	description.RasterizerState.AntialiasedLineEnable = FALSE;
	description.RasterizerState.ForcedSampleCount = 0; 
	description.RasterizerState.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;

	description.DepthStencilState.DepthEnable = TRUE; 
	description.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
	description.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL;
	description.DepthStencilState.StencilEnable = FALSE;

	description.PrimitiveTopologyType = d3d12_translate_shader_topology(config->topology); 

	description.NumRenderTargets = 1;
	description.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;

	description.DSVFormat = DXGI_FORMAT_D32_FLOAT;

	description.SampleDesc.Count = 1;	
	description.SampleDesc.Quality = 0;	
	description.NodeMask = 0;	

	description.Flags = D3D12_PIPELINE_STATE_FLAG_NONE;

	#ifdef CV_DEBUG
		description.Flags &= D3D12_PIPELINE_STATE_FLAG_TOOL_DEBUG;
	#endif

	if(idevice->device->CreateGraphicsPipelineState(&description, __uuidof(ID3D12PipelineState), (void**)&ishader->pso) != S_OK) {
		LOG_ERROR("D3D12: Could not create pipeline state.");	
		return FALSE;
	}

	return TRUE;
}
