#ifndef HONOU_RHI_IVIEWALLOCATOR_H
#define HONOU_RHI_IVIEWALLOCATOR_H

#include <cstdint>
#include <vector>

class VKViewAllocator;
class DX12ViewAllocator;
class OGLViewAllocator;

class IDevice;
class IImageView;
class IBufferView;

class IViewAllocator
{
public:
	virtual ~IViewAllocator() = default;

	virtual void CreateViewAllocator(IDevice* _device) = 0;
	virtual void DestroyViewAllocator(IDevice* _device) = 0;

	virtual VKViewAllocator* const CastToVK() { return nullptr; }
	virtual DX12ViewAllocator* CastToDX12() { return nullptr; }
	virtual OGLViewAllocator* CastToOGL() { return nullptr; }
};

#endif //HONOU_RHI_IVIEWALLOCATOR_H
