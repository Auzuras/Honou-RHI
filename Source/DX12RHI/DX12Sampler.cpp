#include <DX12RHI/DX12Sampler.h>

#include <DX12RHI/DX12Device.h>

void DX12Sampler::CreateSampler(IDevice* _device, const Description& _samplerInfo)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	// Could be reworked
	const D3D12_DESCRIPTOR_HEAP_DESC samplerDescriptorDesc{
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER,
		.NumDescriptors = 1,
		.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
	};

	device->CreateDescriptorHeap(&samplerDescriptorDesc, IID_PPV_ARGS(&m_SamplerDescriptor));

	const D3D12_SAMPLER_DESC samplerDesc{
		.Filter			=	MapSamplerFilterToDX12Format(_samplerInfo.filter),
		.AddressU		=	MapSamplerAddressModeToDX12Format(_samplerInfo.adressModeU),
		.AddressV		=	MapSamplerAddressModeToDX12Format(_samplerInfo.adressModeV),
		.AddressW		=	MapSamplerAddressModeToDX12Format(_samplerInfo.adressModeW),
		.MipLODBias		=	0.0f,
		.MaxAnisotropy	=	1,
		.ComparisonFunc =	D3D12_COMPARISON_FUNC_NEVER,
		.BorderColor	=	{ 0.f, 0.f, 0.f, 0.f },
		.MinLOD			=	0.0f,
		.MaxLOD			=	D3D12_FLOAT32_MAX
	};

	device->CreateSampler(&samplerDesc, m_SamplerDescriptor->GetCPUDescriptorHandleForHeapStart());
}

void DX12Sampler::DestroySampler(IDevice* _device)
{
	m_SamplerDescriptor = nullptr;
}
