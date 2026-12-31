#ifndef HONOU_RHI_DX12DESCRIPTORALLOCATOR_H
#define HONOU_RHI_DX12DESCRIPTORALLOCATOR_H

#include <RHI/Allocators/IBindingGroupAllocator.h>

#include <wrl.h>
#include <d3d12.h>

struct DX12HeapSubAllocator
{
	struct DX12Handles
	{
		D3D12_CPU_DESCRIPTOR_HANDLE groupCPUHandle;
		D3D12_GPU_DESCRIPTOR_HANDLE groupGPUHandle;
	};

	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> memoryHeap = nullptr;
	std::vector<uint32_t> memoryFreeSlots = {};

	uint32_t maxAllocations = 0ul;
	uint32_t currentAllocations = 0ul;
	uint32_t allocationStride = 0ul;

	DX12Handles Allocate(uint32_t _count)
	{
		DX12Handles handles{};

		handles.groupCPUHandle = memoryHeap->GetCPUDescriptorHandleForHeapStart();
		handles.groupCPUHandle.ptr += allocationStride * _count;

		handles.groupGPUHandle = memoryHeap->GetGPUDescriptorHandleForHeapStart();
		handles.groupGPUHandle.ptr += allocationStride * _count;

		return handles;
	}

	void Free(DX12Handles _handles)
	{
		_handles;
	}
};

class DX12BindingGroupAllocator : public IBindingGroupAllocator
{
public: 

	~DX12BindingGroupAllocator() override = default;

	void CreateBindingGroupAllocator(IDevice* _device) override;
	void DestroyBindingGroupAllocator(IDevice* _device) override;

	bool AllocateBindingGroup(IDevice* _device, IBindingGroup* _group, IPipeline* _pipeline, uint32_t _set) override final;
	void FreeBindingGroup(IDevice* _device, IBindingGroup* _group) override;

	VKBindingGroupAllocator* CastToVK() override { return nullptr; }
	DX12BindingGroupAllocator* CastToDX12() override { return this; }
	OGLBindingGroupAllocator* CastToOGL() override { return nullptr; }

	ID3D12DescriptorHeap* GetResourcesHeap() const { return p_ResourcesSubAllocator.memoryHeap.Get(); }
	ID3D12DescriptorHeap* GetSamplersHeap() const { return p_SamplersSubAllocator.memoryHeap.Get(); }

protected:

	DX12HeapSubAllocator::DX12Handles AllocateResources(uint32_t _count);
	void FreeResource(const DX12HeapSubAllocator::DX12Handles& _handles);

	DX12HeapSubAllocator::DX12Handles AllocateSamplers(uint32_t _count);
	void FreeSampler(const DX12HeapSubAllocator::DX12Handles& _handles);

	DX12HeapSubAllocator p_ResourcesSubAllocator = {};
	DX12HeapSubAllocator p_SamplersSubAllocator = {};
};

#endif //HONOU_RHI_DX12DESCRIPTORALLOCATOR_H
