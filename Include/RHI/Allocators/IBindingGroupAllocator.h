#ifndef HONOU_RHI_IBINDINGGROUPALLOCATOR_H
#define HONOU_RHI_IBINDINGGROUPALLOCATOR_H

#include <cstdint>

#include <vector>

class VKBindingGroupAllocator;
class DX12BindingGroupAllocator;
class OGLBindingGroupAllocator;

class IDevice;
class IPipeline;
class IBindingGroup;

class IBindingGroupAllocator
{
public:
	virtual ~IBindingGroupAllocator() = default;

	virtual void CreateBindingGroupAllocator(IDevice* _device) = 0;
	virtual void DestroyBindingGroupAllocator(IDevice* _device) = 0;

	virtual bool AllocateBindingGroup(IDevice* _device, IBindingGroup* _group, IPipeline* _pipeline, uint32_t _set) = 0;
	virtual void FreeBindingGroup(IDevice* _device, IBindingGroup* _group) = 0;

	virtual VKBindingGroupAllocator* CastToVK() { return nullptr; }
	virtual DX12BindingGroupAllocator* CastToDX12() { return nullptr; }
	virtual OGLBindingGroupAllocator* CastToOGL() { return nullptr; }
};

#endif //HONOU_RHI_IBINDINGGROUPALLOCATOR_H
