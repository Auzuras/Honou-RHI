#include <DX12RHI/DX12BindingGroup.h>

#include <DX12RHI/Allocators/DX12BindingGroupAllocator.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/Resources/DX12ImageView.h>
#include <DX12RHI/Resources/DX12BufferView.h>
#include <DX12RHI/Resources/DX12Sampler.h>

void DX12BindingGroup::CreateBindingGroup(IDevice* _device, IPipeline* _pipeline, uint32_t _set)
{
	_device->GetBindingGroupDefaultAllocator()->AllocateBindingGroup(_device, this, _pipeline, _set);
}

void DX12BindingGroup::DestroyBindingGroup(IDevice* _device)
{
	_device->GetBindingGroupDefaultAllocator()->FreeBindingGroup(_device, this);
}

void DX12BindingGroup::Update(IDevice* _device, IBufferView* _bufferView, uint32_t _binding, bool _storage) const
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	
	// Handle in non shader visible heap
	D3D12_CPU_DESCRIPTOR_HANDLE samplerHandle = _bufferView->CastToDX12()->GetRaw();

	// Start handle in shader visible heap
	D3D12_CPU_DESCRIPTOR_HANDLE destHandle = m_ResourcesCPUHandleStart;
	// Offset of the binding in the memory
	destHandle.ptr += device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) * _binding;

	device->CopyDescriptorsSimple(1, destHandle, samplerHandle, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
}

void DX12BindingGroup::Update(IDevice* _device, IImageView* _imageView, uint32_t _binding, bool _storage) const
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	D3D12_CPU_DESCRIPTOR_HANDLE samplerHandle = _imageView->CastToDX12()->GetRaw();

	D3D12_CPU_DESCRIPTOR_HANDLE destHandle = m_ResourcesCPUHandleStart;
	destHandle.ptr += device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) * _binding;

	device->CopyDescriptorsSimple(1, destHandle, samplerHandle, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
}

void DX12BindingGroup::Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	D3D12_CPU_DESCRIPTOR_HANDLE samplerHandle = _sampler->CastToDX12()->GetRaw();

	D3D12_CPU_DESCRIPTOR_HANDLE destHandle = m_SamplersCPUHandleStart;
	destHandle.ptr += device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER) * (_binding - p_ResourcesCount);

	device->CopyDescriptorsSimple(1, destHandle, samplerHandle, D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);
}