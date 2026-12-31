#include <DX12RHI/Allocators/DX12BindingGroupAllocator.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12Pipeline.h>
#include <DX12RHI/DX12BindingGroup.h>

void DX12BindingGroupAllocator::CreateBindingGroupAllocator(IDevice* _device)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	// Resources (CBV SRV UAV) shader visible heap
	{
		p_ResourcesSubAllocator.maxAllocations = 1000;

		const D3D12_DESCRIPTOR_HEAP_DESC descriptorHeapDesc{
			.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,
			.NumDescriptors = p_ResourcesSubAllocator.maxAllocations,
			.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
		};

		device->CreateDescriptorHeap(&descriptorHeapDesc, IID_PPV_ARGS(&p_ResourcesSubAllocator.memoryHeap));

		p_ResourcesSubAllocator.memoryHeap->SetName(L"Shader Visible Resource Heap");

		p_ResourcesSubAllocator.allocationStride = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
	}

	// Sampler shader visible heap
	{
		p_SamplersSubAllocator.maxAllocations = 1000;

		const D3D12_DESCRIPTOR_HEAP_DESC descriptorHeapDesc{
			.Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER,
			.NumDescriptors = p_SamplersSubAllocator.maxAllocations,
			.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
		};

		device->CreateDescriptorHeap(&descriptorHeapDesc, IID_PPV_ARGS(&p_SamplersSubAllocator.memoryHeap));

		p_SamplersSubAllocator.memoryHeap->SetName(L"Shader Visible Sampler Heap");

		p_SamplersSubAllocator.allocationStride = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);
	}
}

void DX12BindingGroupAllocator::DestroyBindingGroupAllocator(IDevice* _device)
{
	p_ResourcesSubAllocator.memoryHeap = nullptr;
	p_ResourcesSubAllocator.memoryFreeSlots.clear();

	p_SamplersSubAllocator.memoryHeap = nullptr;
	p_SamplersSubAllocator.memoryFreeSlots.clear();
}

bool DX12BindingGroupAllocator::AllocateBindingGroup(IDevice* _device, IBindingGroup* _group, IPipeline* _pipeline, uint32_t _set)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	DX12Pipeline::RootDescription rootParameter = _pipeline->CastToDX12()->GetRootParameter(_set);

	DX12HeapSubAllocator::DX12Handles resourcesHandle = AllocateResources(rootParameter.resourcesCount);
	DX12HeapSubAllocator::DX12Handles samplersHandle = AllocateSamplers(rootParameter.samplerCount);

	DX12BindingGroup* bindingGroup = _group->CastToDX12();

	if (rootParameter.resourcesCount > 0)
	{
		bindingGroup->m_ResourcesCPUHandleStart = resourcesHandle.groupCPUHandle;
		bindingGroup->m_ResourcesGPUHandleStart = resourcesHandle.groupGPUHandle;
	}

	if (rootParameter.samplerCount > 0)
	{
		bindingGroup->m_SamplersCPUHandleStart = samplersHandle.groupCPUHandle;
		bindingGroup->m_SamplersGPUHandleStart = samplersHandle.groupGPUHandle;
	}

	bindingGroup->p_ResourcesCount = rootParameter.resourcesCount;
	bindingGroup->p_SamplersCount = rootParameter.samplerCount;

	return true;
}

void DX12BindingGroupAllocator::FreeBindingGroup(IDevice* _device, IBindingGroup* _group)
{
}

DX12HeapSubAllocator::DX12Handles DX12BindingGroupAllocator::AllocateResources(uint32_t _count)
{
	return p_ResourcesSubAllocator.Allocate(_count);
}

void DX12BindingGroupAllocator::FreeResource(const DX12HeapSubAllocator::DX12Handles& _handles)
{

}

DX12HeapSubAllocator::DX12Handles DX12BindingGroupAllocator::AllocateSamplers(uint32_t _count)
{
	return p_SamplersSubAllocator.Allocate(_count);
}

void DX12BindingGroupAllocator::FreeSampler(const DX12HeapSubAllocator::DX12Handles& _handles)
{

}