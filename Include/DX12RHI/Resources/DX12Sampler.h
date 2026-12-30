#ifndef HONOU_RHI_DX12SAMPLER_H
#define HONOU_RHI_DX12SAMPLER_H

#include <RHI/Resources/ISampler.h>

#include <wrl.h>
#include <d3d12.h>

class DX12Sampler : public ISampler
{
public:
	~DX12Sampler() override final = default;

	void CreateSampler(IDevice* _device, const Description& _samplerInfo) override final;
	void DestroySampler(IDevice* _device) override final;

	VKSampler* CastToVK() override final { return nullptr; }
	DX12Sampler* CastToDX12() override final { return this; }
	OGLSampler* CastToOGL() override final { return nullptr; }

	D3D12_CPU_DESCRIPTOR_HANDLE GetRaw() const { return m_SamplerHandle; }

private:

	friend class DX12ResourceAllocator;

	static D3D12_FILTER MapSamplerFilterToDX12Format(const Description::Filter _filter)
	{
		switch (_filter)
		{
		case Description::Filter::FILTER_LINEAR: default: return D3D12_FILTER_MIN_MAG_MIP_LINEAR;
		case Description::Filter::FILTER_NEAREST: return D3D12_FILTER_MIN_MAG_MIP_POINT; // Double check
		}
	}

	static D3D12_TEXTURE_ADDRESS_MODE MapSamplerAddressModeToDX12Format(const Description::AddressMode _adressMode)
	{
		switch (_adressMode)
		{
		case Description::AddressMode::REPEAT: default: return D3D12_TEXTURE_ADDRESS_MODE_WRAP;
		}
	}

	D3D12_CPU_DESCRIPTOR_HANDLE m_SamplerHandle = {};
};

#endif //HONOU_RHI_DX12SAMPLER_H