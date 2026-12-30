#ifndef HONOU_RHI_VKDESCRIPTORALLOCATOR_H
#define HONOU_RHI_VKDESCRIPTORALLOCATOR_H

class VKDescriptorAllocator;
class DX12DescriptorAllocator;
class OGLDescriptorAllocator;

#include <RHI/Allocators/IDescriptorAllocator.h>

#include <vulkan/vulkan.h>

class VKDescriptorAllocator : public IDescriptorAllocator
{
public:
	~VKDescriptorAllocator() override final = default;

	void CreateDescriptorAllocator(IDevice* _device) override final;
	void DestroyDescriptorAllocator(IDevice* _device) override final;


	std::vector<IBindingGroup*> AllocateDescriptors(IDevice* _device, IPipeline* _pipeline, uint32_t _set, uint32_t _count) override final;
	IBindingGroup* AllocateDescriptor(IDevice* _device, IPipeline* _pipeline, uint32_t _set) override final;

	void FreeDescriptors(IDevice* _device, const std::vector<IBindingGroup*>& _descriptors) override final;
	void FreeDescriptor(IDevice* _device, IBindingGroup* _descriptor) override final;

	VKDescriptorAllocator* CastToVK() { return this; }
	DX12DescriptorAllocator* CastToDX12() { return nullptr; }
	OGLDescriptorAllocator* CastToOGL() { return nullptr; }

private:

	VkDescriptorPool m_DescriptorAllocator = VK_NULL_HANDLE;
};

#endif //HONOU_RHI_VKDESCRIPTORALLOCATOR_H
