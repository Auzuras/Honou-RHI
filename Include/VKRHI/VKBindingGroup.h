#ifndef HONOU_RHI_VKDESCRIPTOR_H
#define HONOU_RHI_VKDESCRIPTOR_H

#include <RHI/IBindingGroup.h>

#include <vulkan/vulkan.h>

class VKBindingGroup : public IBindingGroup
{
public:
	~VKBindingGroup() override final = default;

	void CreateBindingGroup(IDevice* _device, IPipeline* _pipeline, uint32_t _set) override final;
	void DestroyBindingGroup(IDevice* _device) override final;

	void Update(IDevice* _device, IBufferView* _bufferView, uint32_t _binding, bool _storage = false) const override final;
	void Update(IDevice* _device, IImageView* _imageView, uint32_t _binding, bool _storage = false) const override final;
	void Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const override final;

	VKBindingGroup* CastToVK() override final { return this; }
	DX12BindingGroup* CastToDX12() override final { return nullptr; }
	OGLBindingGroup* CastToOGL() override final { return nullptr; }

	VkDescriptorSet GetRaw() const { return m_BindingGroupHandle; }

private:
	friend class VKBindingGroupAllocator;

	VkDescriptorSet m_BindingGroupHandle = VK_NULL_HANDLE;
};

#endif //HONOU_RHI_VKDESCRIPTOR_H