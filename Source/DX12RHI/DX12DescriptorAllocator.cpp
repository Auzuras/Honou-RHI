#include <DX12RHI/DX12DescriptorAllocator.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12Descriptor.h>

void DX12DescriptorAllocator::CreateDescriptorAllocator(IDevice* _device)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	const D3D12_DESCRIPTOR_HEAP_DESC descriptorHeapDesc{
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,
		.NumDescriptors = 1,
		.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
	};

	m_HandleIncrementSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	device->CreateDescriptorHeap(&descriptorHeapDesc, IID_PPV_ARGS(&m_DescriptorHeap));
}

void DX12DescriptorAllocator::DestroyDescriptorAllocator(IDevice* _device)
{
	m_DescriptorHeap = nullptr;
}

std::vector<IDescriptor*> DX12DescriptorAllocator::AllocateDescriptors(IDevice* _device, IPipeline* _pipeline, uint32_t _set, uint32_t _count)
{
	return std::vector<IDescriptor*>();
}

IDescriptor* DX12DescriptorAllocator::AllocateDescriptor(IDevice* _device, IPipeline* _pipeline, uint32_t _set)
{
	return nullptr;
}

void DX12DescriptorAllocator::FreeDescriptors(IDevice* _device, const std::vector<IDescriptor*>& _descriptors)
{

}

void DX12DescriptorAllocator::FreeDescriptor(IDevice* _device, IDescriptor* _descriptor)
{

}

D3D12_CPU_DESCRIPTOR_HANDLE DX12DescriptorAllocator::GetLastPosition() const
{
	D3D12_CPU_DESCRIPTOR_HANDLE position = m_DescriptorHeap->GetCPUDescriptorHandleForHeapStart();
	position.ptr += m_HandleIncrementSize * m_AllocatedViews;
	return position;
}