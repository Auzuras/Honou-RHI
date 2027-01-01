#include <DX12RHI/DX12Pipeline.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12ShaderModule.h>

#include <Helpers/Vertex.h>

void DX12Pipeline::CreatePipeline(IDevice* _device, const GraphicsDescription& _pipelineDescription)
{
	p_PipelineType = PipelineType::HOUNOU_PIPELINE_TYPE_GRAPHICS;

	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	CreatePipelineBindingGroupsLayout(_device, _pipelineDescription.pushConstants, _pipelineDescription.bindingGroups);

	const D3D12_VIEWPORT viewport{
		.TopLeftX = 0.f,
		.TopLeftY = 0.f,
		.Width = 1920.f,
		.Height = 1080.f,
		.MinDepth = 0.f,
		.MaxDepth = 1.f
	};

	const D3D12_RECT scissor{
		.left = 0,
		.top = 0,
		.right = 1920,
		.bottom = 1080
	};

	const D3D12_RENDER_TARGET_BLEND_DESC rtBlendDesc{
		.BlendEnable	=	false,
		.LogicOpEnable	=	false,

		.SrcBlend		=	D3D12_BLEND_ONE,
		.DestBlend		=	D3D12_BLEND_ZERO,
		.BlendOp		=	D3D12_BLEND_OP_ADD,

		.SrcBlendAlpha	=	D3D12_BLEND_ONE,
		.DestBlendAlpha =	D3D12_BLEND_ZERO,
		.BlendOpAlpha	=	D3D12_BLEND_OP_ADD,

		.LogicOp		=	D3D12_LOGIC_OP_NOOP,

		.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL
	};

	const D3D12_BLEND_DESC blendDesc{
		.AlphaToCoverageEnable		=	false,
		.IndependentBlendEnable		=	false,

		.RenderTarget{
			rtBlendDesc
		}
	};

	const D3D12_RASTERIZER_DESC rasterizerDesc{
		.FillMode				=	D3D12_FILL_MODE_SOLID,
		.CullMode				=	D3D12_CULL_MODE_BACK,
		.FrontCounterClockwise	=	FALSE,
		.DepthBias				=	D3D12_DEFAULT_DEPTH_BIAS,
		.DepthBiasClamp			=	D3D12_DEFAULT_DEPTH_BIAS_CLAMP,
		.SlopeScaledDepthBias	=	D3D12_DEFAULT_SLOPE_SCALED_DEPTH_BIAS,
		.DepthClipEnable		=	TRUE,
		.MultisampleEnable		=	FALSE,
		.AntialiasedLineEnable	=	FALSE,
		.ForcedSampleCount		=	0,
		.ConservativeRaster		=	D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF
	};

	const D3D12_DEPTH_STENCIL_DESC depthStencDesc{
		.DepthEnable		=	TRUE,
		.DepthWriteMask		=	D3D12_DEPTH_WRITE_MASK_ALL,
		.DepthFunc			=	D3D12_COMPARISON_FUNC_LESS_EQUAL,
		.StencilEnable		=	FALSE,
		.StencilReadMask	=	D3D12_DEFAULT_STENCIL_READ_MASK,
		.StencilWriteMask	=	D3D12_DEFAULT_STENCIL_WRITE_MASK,
		.FrontFace{
			.StencilFailOp		=	D3D12_STENCIL_OP_KEEP,
			.StencilDepthFailOp =	D3D12_STENCIL_OP_KEEP,
			.StencilPassOp		=	D3D12_STENCIL_OP_KEEP,
			.StencilFunc		=	D3D12_COMPARISON_FUNC_ALWAYS,
		},
		.BackFace{
			.StencilFailOp		=	D3D12_STENCIL_OP_KEEP,
			.StencilDepthFailOp =	D3D12_STENCIL_OP_KEEP,
			.StencilPassOp		=	D3D12_STENCIL_OP_KEEP,
			.StencilFunc		=	D3D12_COMPARISON_FUNC_ALWAYS,
		}
	};

	const D3D12_INPUT_ELEMENT_DESC inputDescs[]{
		{
			.SemanticName			=	"POSITION",
			.SemanticIndex			=	0,
			.Format					=	DXGI_FORMAT_R32G32B32_FLOAT,
			.InputSlot				=	0,
			.AlignedByteOffset		=	offsetof(Vertex, position),
			.InputSlotClass			=	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
			.InstanceDataStepRate	=	0
		},
		{
			.SemanticName			=	"NORMAL",
			.SemanticIndex			=	0,
			.Format					=	DXGI_FORMAT_R32G32B32_FLOAT,
			.InputSlot				=	0,
			.AlignedByteOffset		=	offsetof(Vertex, normal),
			.InputSlotClass			=	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
			.InstanceDataStepRate	=	0
		},
		{
			.SemanticName			=	"TEXCOORD",
			.SemanticIndex			=	0,
			.Format					=	DXGI_FORMAT_R32G32_FLOAT,
			.InputSlot				=	0,
			.AlignedByteOffset		=	offsetof(Vertex, textCoords),
			.InputSlotClass			=	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
			.InstanceDataStepRate	=	0
		}
	};

	const D3D12_INPUT_LAYOUT_DESC inputDesc{
		.pInputElementDescs		=	inputDescs,
		.NumElements			=	_countof(inputDescs)
	};

	ID3DBlob* const vertexShaderModule = _pipelineDescription.vertexShader.shader->CastToDX12()->GetRaw();
	ID3DBlob* const pixelShaderModule = _pipelineDescription.fragmentShader.shader->CastToDX12()->GetRaw();

	const D3D12_GRAPHICS_PIPELINE_STATE_DESC graphicsPipelineDesc{
		.pRootSignature = m_PipelineLayout.Get(),

		.VS{
			.pShaderBytecode = vertexShaderModule->GetBufferPointer(),
			.BytecodeLength = vertexShaderModule->GetBufferSize()
		},
		.PS{
			.pShaderBytecode = pixelShaderModule->GetBufferPointer(),
			.BytecodeLength = pixelShaderModule->GetBufferSize()
		},

		.StreamOutput{},
		.BlendState = blendDesc,
		.SampleMask = UINT_MAX,

		.RasterizerState = rasterizerDesc,
		.DepthStencilState = depthStencDesc,
		.InputLayout = inputDesc,

		.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE,

		.NumRenderTargets = 1,
		.RTVFormats{
			DXGI_FORMAT_R8G8B8A8_UNORM
		},
		.DSVFormat = DXGI_FORMAT_D32_FLOAT_S8X24_UINT,

		.SampleDesc{
			.Count = 1,
			.Quality = 0
		},

		.NodeMask = 0,

		.CachedPSO{
			.pCachedBlob = nullptr,
			.CachedBlobSizeInBytes = 0
		},

		.Flags = D3D12_PIPELINE_STATE_FLAG_NONE
	};

	HRESULT result = device->CreateGraphicsPipelineState(&graphicsPipelineDesc, IID_PPV_ARGS(&m_Pipeline));

	if (FAILED(result))
	{

	}
}

void DX12Pipeline::CreatePipeline(IDevice* _device, const ComputeDescription& _pipelineDescription)
{
	p_PipelineType = PipelineType::HOUNOU_PIPELINE_TYPE_COMPUTE;

	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	CreatePipelineBindingGroupsLayout(_device, _pipelineDescription.pushConstants, _pipelineDescription.bindingGroups);

	ID3DBlob* const computeShaderModule = _pipelineDescription.computeShader.shader->CastToDX12()->GetRaw();

	const D3D12_COMPUTE_PIPELINE_STATE_DESC computePipelineDesc{
		.pRootSignature = m_PipelineLayout.Get(),

		.CS = {
			.pShaderBytecode = computeShaderModule->GetBufferPointer(),
			.BytecodeLength = computeShaderModule->GetBufferSize()
		},

		.NodeMask = 0,

		.CachedPSO{
			.pCachedBlob = nullptr,
			.CachedBlobSizeInBytes = 0
		},

		.Flags = D3D12_PIPELINE_STATE_FLAG_NONE
	};

	HRESULT result = device->CreateComputePipelineState(&computePipelineDesc, IID_PPV_ARGS(&m_Pipeline));

	if (FAILED(result))
	{

	}
}

void DX12Pipeline::DestroyPipeline(IDevice* _Device)
{
	m_Pipeline = nullptr;
}

bool DX12Pipeline::CreatePipelineBindingGroupsLayout(IDevice* _device, const std::vector<PushConstant>& _pushConstants, const std::initializer_list<BindingGroup>& _bindingGroups)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	const bool doesShaderContainsConstants = _pushConstants.size() > 0;

	std::vector<std::vector<D3D12_DESCRIPTOR_RANGE1>> ranges{};
	std::vector<D3D12_ROOT_PARAMETER1> parameters{};

	for (size_t i = 0; i < _pushConstants.size(); ++i)
	{
		const D3D12_ROOT_PARAMETER1 pushConstants{
			.ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS,
			.Constants{
				.ShaderRegister = 0,
				.RegisterSpace = 0,
				.Num32BitValues = _pushConstants[i].size / 4ul
			},
			.ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX
		};

		parameters.push_back(pushConstants);
	}

	if (doesShaderContainsConstants)
	{
		m_RootParameters.push_back({});
	}

	size_t group = 0 + doesShaderContainsConstants;
	// Loop over all groups ( DX12 = Spaces | VK = Set )
	for (const BindingGroup& currentGroup : _bindingGroups)
	{
		std::vector<D3D12_DESCRIPTOR_RANGE1> resourceRanges{};
		std::vector<D3D12_DESCRIPTOR_RANGE1> samplerRanges{};

		size_t binding = 0;

		RootDescription desc{};

		// Loop over all bindings
		for (const Binding& currentBinding : currentGroup.bindings)
		{
			D3D12_DESCRIPTOR_RANGE1 range{};

			switch (currentBinding.type)
			{
			case IPipeline::BindingType::HOUNOU_BINDING_TYPE_TEXTURE_SRV:
			default:
				range.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
				desc.resourcesCount += currentBinding.count;
				break;
			case IPipeline::BindingType::HOUNOU_BINDING_TYPE_TEXTURE_UAV:
				range.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_UAV;
				desc.resourcesCount += currentBinding.count;
				break;
			case IPipeline::BindingType::HOUNOU_BINDING_TYPE_UNIFORM_BUFFER:
				range.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
				desc.resourcesCount += currentBinding.count;
				break;
			case IPipeline::BindingType::HOUNOU_BINDING_TYPE_SAMPLER:
				range.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER;
				desc.samplerCount += currentBinding.count;
				break;
			}

			range.NumDescriptors = 1;
			range.BaseShaderRegister = binding;
			range.RegisterSpace = group;
			range.Flags = D3D12_DESCRIPTOR_RANGE_FLAG_NONE;
			range.OffsetInDescriptorsFromTableStart = D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;

			if (currentBinding.type == IPipeline::BindingType::HOUNOU_BINDING_TYPE_SAMPLER)
			{
				samplerRanges.push_back(range);
			}
			else
			{
				resourceRanges.push_back(range);
			}

			++binding;
		}

		m_RootParameters.push_back(desc);

		++group;
		if (resourceRanges.size() > 0)
		{
			ranges.push_back(resourceRanges);

			const D3D12_ROOT_PARAMETER1 resourcesParameter{
				.ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE,
				.DescriptorTable{
					.NumDescriptorRanges = static_cast<UINT>(ranges.back().size()),
					.pDescriptorRanges = ranges.back().data()
				},
				.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL
			};

			parameters.push_back(resourcesParameter);
		}

		if (samplerRanges.size() > 0)
		{
			ranges.push_back(samplerRanges);

			const D3D12_ROOT_PARAMETER1 samplersParameter{
				.ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE,
				.DescriptorTable{
					.NumDescriptorRanges = static_cast<UINT>(ranges.back().size()),
					.pDescriptorRanges = ranges.back().data()
				},
				.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL
			};

			parameters.push_back(samplersParameter);
		}

		resourceRanges.clear();
		samplerRanges.clear();
	}

	const D3D12_VERSIONED_ROOT_SIGNATURE_DESC rootDesc{
		.Version = D3D_ROOT_SIGNATURE_VERSION_1_1,
		.Desc_1_1{
			.NumParameters = static_cast<UINT>(parameters.size()),
			.pParameters = parameters.data(),
			.NumStaticSamplers = 0,
			.pStaticSamplers = nullptr,
			.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
		}
	};

	Microsoft::WRL::ComPtr<ID3D10Blob> signature;
	Microsoft::WRL::ComPtr<ID3D10Blob> error;

	HRESULT result = D3D12SerializeVersionedRootSignature(&rootDesc, &signature, &error);

	if (FAILED(result))
	{
		if (error)
		{

		}
	}

	result = device->CreateRootSignature(0, signature->GetBufferPointer(), signature->GetBufferSize(), IID_PPV_ARGS(&m_PipelineLayout));

	if (FAILED(result))
	{
		if (error)
		{

		}
	}

	return true;
}