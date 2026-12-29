#include <DX12RHI/DX12Descriptor.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12DescriptorAllocator.h>
#include <DX12RHI/DX12Buffer.h>
#include <DX12RHI/DX12Image.h>
#include <DX12RHI/DX12Sampler.h>

void DX12Descriptor::Update(IDevice* _device, IBuffer* _buffer, uint32_t _binding, bool _storage) const
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	ID3D12Resource* const buffer = _buffer->CastToDX12()->GetRaw();

	const D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc{
			.BufferLocation = buffer->GetGPUVirtualAddress(),
			.SizeInBytes = (_buffer->GetSize() + 255) & ~255
	};

	device->CreateConstantBufferView(&cbvDesc, m_AllocatorReference->GetLastPosition());
}

void DX12Descriptor::Update(IDevice* _device, IImageView* _image, uint32_t _binding, bool _storage) const
{
	//ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	//ID3D12Resource* const image = _image->CastToDX12()->GetRaw();

	//const D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{
	//	.Format = DXGI_FORMAT_R8G8B8A8_UNORM,
	//	.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D,
	//	.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
	//	.Texture2D{
	//		.MipLevels = 1
	//	}
	//};

	//device->CreateShaderResourceView(image, &srvDesc, m_AllocatorReference->GetLastPosition());
}

void DX12Descriptor::Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	const D3D12_DESCRIPTOR_HEAP_DESC samplerDescriptorDesc{
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER,
		.NumDescriptors = 1,
		.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
	};

	// TODO: Move to sampler object
	const D3D12_SAMPLER_DESC samplerDesc{
			.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR,
			.AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
			.AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
			.AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
			.MipLODBias = 0.0f,
			.MaxAnisotropy = 1,
			.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER,
			.BorderColor = { 0.f, 0.f, 0.f, 0.f },
			.MinLOD = 0.0f,
			.MaxLOD = D3D12_FLOAT32_MAX
	};

	device->CreateSampler(&samplerDesc, m_AllocatorReference->GetLastPosition());
}