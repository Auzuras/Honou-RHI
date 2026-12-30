#ifndef HONOU_RHI_DX12VIEWALLOCATOR_H
#define HONOU_RHI_DX12VIEWALLOCATOR_H

#include <RHI/Allocators/IResourceAllocator.h>

#include <wrl.h>
#include <d3d12.h>

#include <vector>

class DX12ResourceAllocator : public IResourceAllocator
{
public:
	~DX12ResourceAllocator() override final = default;

	void CreateResourceAllocator(IDevice* _device, const Description& _description) override;
	void DestroyResourceAllocator(IDevice* _device) override;

	IImageView* AllocateImageView(IDevice* _device, IImage* _image, IImageView::Type _viewType) override;
	IBufferView* AllocateBufferView(IDevice* _device, IBuffer* _buffer, IBufferView::Type _viewType) override;
	ISampler* AllocateSampler(IDevice* _device) override;

	void FreeImageView(IDevice* _device, IImageView* _view) override;
	void FreeBufferView(IDevice* _device, IBufferView* _view) override;
	void FreeSampler(IDevice* _device, ISampler* _view) override;

	VKResourceAllocator* CastToVK() override { return nullptr; }
	DX12ResourceAllocator* CastToDX12() override { return this; }
	OGLResourceAllocator* CastToOGL() override { return nullptr; }

protected:

	virtual D3D12_CPU_DESCRIPTOR_HANDLE AllocateView();
	virtual void FreeView(D3D12_CPU_DESCRIPTOR_HANDLE _handle);

protected:
	uint32_t p_MaxAllocations = 0ul;

	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> p_ViewHeap = nullptr;
	uint32_t p_ViewAllocations = 0ul;
	uint32_t p_ViewStride = 0ul;

	std::vector<uint32_t> p_FreeSlots = {};
};

#endif //HONOU_RHI_DX12VIEWALLOCATOR_H
