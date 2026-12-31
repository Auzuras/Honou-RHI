#ifndef HONOU_RHI_VKBINDINGROUPALLOCATOR_H
#define HONOU_RHI_VKBINDINGROUPALLOCATOR_H

#include <RHI/Allocators/IBindingGroupAllocator.h>

#include <vulkan/vulkan.h>

class VKBindingGroupAllocator : public IBindingGroupAllocator
{
public:
	~VKBindingGroupAllocator() override final = default;

	void CreateBindingGroupAllocator(IDevice* _device) override final;
	void DestroyBindingGroupAllocator(IDevice* _device) override final;


	bool AllocateBindingGroup(IDevice* _device, IBindingGroup* _group, IPipeline* _pipeline, uint32_t _set) override final;
	void FreeBindingGroup(IDevice* _device, IBindingGroup* _group) override final;

	VKBindingGroupAllocator* CastToVK() { return this; }
	DX12BindingGroupAllocator* CastToDX12() { return nullptr; }
	OGLBindingGroupAllocator* CastToOGL() { return nullptr; }

private:

	VkDescriptorPool m_DescriptorAllocator = VK_NULL_HANDLE;
};

#endif //HONOU_RHI_VKBINDINGROUPALLOCATOR_H
