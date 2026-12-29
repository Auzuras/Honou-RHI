#ifndef HONOU_RHI_DX12DESCRIPTOR_H
#define HONOU_RHI_DX12DESCRIPTOR_H

#include <RHI/IDescriptor.h>

#include <wrl.h>
#include <d3d12.h>
#include <vector>

class DX12DescriptorAllocator;

class DX12Descriptor : public IDescriptor
{
public:
	~DX12Descriptor() override final = default;

	void Update(IDevice* _device, IBufferView* _bufferView, uint32_t _binding, bool _storage = false) const override final;
	void Update(IDevice* _device, IImageView* _imageView, uint32_t _binding, bool _storage = false) const override final;
	void Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const override final;

	VKDescriptor* CastToVK() override final { return nullptr; }
	DX12Descriptor* CastToDX12() override final { return this; }
	OGLDescriptor* CastToOGL() override final { return nullptr; }

private:

	std::vector<D3D12_CPU_DESCRIPTOR_HANDLE> m_CBVUAVSRVHandles = {};
	std::vector<D3D12_CPU_DESCRIPTOR_HANDLE> m_SamplerHandles = {};

	DX12DescriptorAllocator* m_AllocatorReference = nullptr;
};

#endif // HONOU_RHI_DX12DESCRIPTOR_H