#ifndef HONOU_RHI_DX12DESCRIPTOR_H
#define HONOU_RHI_DX12DESCRIPTOR_H

#include <RHI/IDescriptor.h>

#include <wrl.h>
#include <d3d12.h>

class DX12Descriptor : public IDescriptor
{
public:
	~DX12Descriptor() override final = default;

	void Update(IDevice* _device, IBuffer* _buffer, uint32_t _binding) const override final;
	void Update(IDevice* _device, IImage* _image, uint32_t _binding) const override final;
	void Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const override final;

	VKDescriptor* CastToVK() override final { return nullptr; }
	DX12Descriptor* CastToDX12() override final { return this; }
	OGLDescriptor* CastToOGL() override final { return nullptr; }

	VkDescriptorSet GetRaw() const { return m_Descriptor; }

private:
	friend class DX12DescriptorAllocator;
};

#endif //