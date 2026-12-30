#include <DX12RHI/Allocators/DX12DescriptorAllocator.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12Pipeline.h>
#include <DX12RHI/DX12BindingGroup.h>

void DX12DescriptorAllocator::CreateDescriptorAllocator(IDevice* _device)
{

}

void DX12DescriptorAllocator::DestroyDescriptorAllocator(IDevice* _device)
{

}

std::vector<IBindingGroup*> DX12DescriptorAllocator::AllocateDescriptors(IDevice* _device, IPipeline* _pipeline, uint32_t _set, uint32_t _count)
{
	return std::vector<IBindingGroup*>();
}

IBindingGroup* DX12DescriptorAllocator::AllocateDescriptor(IDevice* _device, IPipeline* _pipeline, uint32_t _set)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	DX12Pipeline::RootDescription rootParameter = _pipeline->CastToDX12()->GetRootParameter(_set);

	DX12DescriptorHandle resource = _device->CastToDX12()->AllocateResourceDescriptor(rootParameter.resourcesCount);
	DX12DescriptorHandle sampler = _device->CastToDX12()->AllocateSamplerDescriptor(rootParameter.samplerCount);

	DX12BindingGroup* bindingGroup = new DX12BindingGroup();

	if (rootParameter.resourcesCount > 0)
	{
		bindingGroup->m_ResourcesCPUHandleStart = resource.cpuHandle;
		bindingGroup->m_ResourcesGPUHandleStart = resource.gpuHandle;
	}

	if (rootParameter.samplerCount > 0)
	{
		bindingGroup->m_SamplersCPUHandleStart = sampler.cpuHandle;
		bindingGroup->m_SamplersGPUHandleStart = sampler.gpuHandle;
	}

	bindingGroup->p_ResourcesCount = rootParameter.resourcesCount;
	bindingGroup->p_SamplersCount = rootParameter.samplerCount;

	return bindingGroup;
}

void DX12DescriptorAllocator::FreeDescriptors(IDevice* _device, const std::vector<IBindingGroup*>& _descriptors)
{

}

void DX12DescriptorAllocator::FreeDescriptor(IDevice* _device, IBindingGroup* _descriptor)
{
	delete _descriptor;
}