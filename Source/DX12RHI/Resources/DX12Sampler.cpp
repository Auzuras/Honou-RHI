#include <DX12RHI/Resources/DX12Sampler.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/Allocators/DX12ResourceAllocator.h>

void DX12Sampler::CreateSampler(IDevice* _device, const Description& _samplerInfo)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	_device->GetSamplerDefaultAllocator()->AllocateSampler(_device, this);
}

void DX12Sampler::DestroySampler(IDevice* _device)
{
	m_SamplerHandle = {};
}
