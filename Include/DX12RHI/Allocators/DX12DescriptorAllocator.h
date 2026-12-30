#ifndef HONOU_RHI_DX12DESCRIPTORALLOCATOR_H
#define HONOU_RHI_DX12DESCRIPTORALLOCATOR_H

class VKDescriptorAllocator;
class DX12DescriptorAllocator;
class OGLDescriptorAllocator;

#include <RHI/Allocators/IDescriptorAllocator.h>

#include <wrl.h>
#include <d3d12.h>

class DX12DescriptorAllocator : public IDescriptorAllocator
{
public:
	~DX12DescriptorAllocator() override final = default;

	void CreateDescriptorAllocator(IDevice* _device) override final;
	void DestroyDescriptorAllocator(IDevice* _device) override final;

	std::vector<IBindingGroup*> AllocateDescriptors(IDevice* _device, IPipeline* _pipeline, uint32_t _set, uint32_t _count) override final;
	IBindingGroup* AllocateDescriptor(IDevice* _device, IPipeline* _pipeline, uint32_t _set) override final;

	void FreeDescriptors(IDevice* _device, const std::vector<IBindingGroup*>& _descriptors) override final;
	void FreeDescriptor(IDevice* _device, IBindingGroup* _descriptor) override final;

	VKDescriptorAllocator* CastToVK() { return nullptr; }
	DX12DescriptorAllocator* CastToDX12() { return this; }
	OGLDescriptorAllocator* CastToOGL() { return nullptr; }
};

#endif //HONOU_RHI_DX12DESCRIPTORALLOCATOR_H
