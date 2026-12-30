#ifndef HONOU_RHI_RESOURCEALLOCATOR_H
#define HONOU_RHI_RESOURCEALLOCATOR_H

#include <cstdint>

#include <RHI/Resources/IImageView.h>
#include <RHI/Resources/IBufferView.h>

class VKResourceAllocator;
class DX12ResourceAllocator;
class OGLResourceAllocator;

class IDevice;
class IImage;
class IBuffer;
class ISampler;

class IResourceAllocator
{
public:

	enum class Type : uint8_t
	{
		HOUNOU_VIEW_ALLOCATOR_CBV_SRV_UAV = 0,
		HOUNOU_VIEW_ALLOCATOR_TYPE_SAMPLER = 1,
		HOUNOU_VIEW_ALLOCATOR_TYPE_RTV = 2,
		HOUNOU_VIEW_ALLOCATOR_TYPE_DSV = 3
	};

	struct Description
	{
		Type allocatorType = Type::HOUNOU_VIEW_ALLOCATOR_CBV_SRV_UAV;
		uint64_t maxAllocations = 100u;
	};

	virtual ~IResourceAllocator() = default;

	virtual void CreateResourceAllocator(IDevice* _device, const Description& _description) = 0;
	virtual void DestroyResourceAllocator(IDevice* _device) = 0;

	virtual IImageView* AllocateImageView(IDevice* _device, IImage* _image, IImageView::Type _viewType) = 0;
	virtual IBufferView* AllocateBufferView(IDevice* _device, IBuffer* _buffer, IBufferView::Type _viewType) = 0;
	virtual ISampler* AllocateSampler(IDevice* _device) = 0;

	virtual void FreeImageView(IDevice* _device, IImageView* _view) = 0;
	virtual void FreeBufferView(IDevice* _device, IBufferView* _view) = 0;
	virtual void FreeSampler(IDevice* _device, ISampler* _view) = 0;

	virtual VKResourceAllocator* CastToVK() { return nullptr; }
	virtual DX12ResourceAllocator* CastToDX12() { return nullptr; }
	virtual OGLResourceAllocator* CastToOGL() { return nullptr; }

protected:

	Type p_AllocatorType = Type::HOUNOU_VIEW_ALLOCATOR_CBV_SRV_UAV;
};

#endif //HONOU_RHI_RESOURCEALLOCATOR_H
