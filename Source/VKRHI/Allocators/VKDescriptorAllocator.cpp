#include <VKRHI/Allocators/VKDescriptorAllocator.h>

#include <VKRHI/VKDevice.h>
#include <VKRHI/VKBindingGroup.h>
#include <VKRHI/VKPipeline.h>

#include <array>
#include <vector>

void VKDescriptorAllocator::CreateDescriptorAllocator(IDevice* _device)
{
	VkDevice const device = _device->CastToVK()->GetLogicalDevice();

	const std::array<VkDescriptorPoolSize, 5> poolSizes({
		{ VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,	10ul },
		{ VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,		10ul },
		{ VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,	10ul },
		{ VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,		10ul },
		{ VK_DESCRIPTOR_TYPE_SAMPLER,			10ul }
	});

	const VkDescriptorPoolCreateInfo poolCI{
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
		.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT,
		.maxSets = 100,
		.poolSizeCount = static_cast<uint32_t>(poolSizes.size()),
		.pPoolSizes = poolSizes.data()
	};

	vkCreateDescriptorPool(device, &poolCI, nullptr, &m_DescriptorAllocator);
}

void VKDescriptorAllocator::DestroyDescriptorAllocator(IDevice* _device)
{
	VkDevice const device = _device->CastToVK()->GetLogicalDevice();

	vkDestroyDescriptorPool(device, m_DescriptorAllocator, nullptr);
}

std::vector<IBindingGroup*> VKDescriptorAllocator::AllocateDescriptors(IDevice* _device, IPipeline* _pipeline, uint32_t _set, uint32_t _count)
{
	VkDevice const device = _device->CastToVK()->GetLogicalDevice();
	VkDescriptorSetLayout const descriptorLayout = _pipeline->CastToVK()->GetDescriptorLayout(_set);

	std::vector<VkDescriptorSetLayout> layouts(_count, descriptorLayout);

	const VkDescriptorSetAllocateInfo allocateInfo{
		.sType				=	VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
		.descriptorPool		=	m_DescriptorAllocator,
		.descriptorSetCount =	_count,
		.pSetLayouts		=	layouts.data()
	};

	std::vector<VkDescriptorSet> sets(_count);
	vkAllocateDescriptorSets(device, &allocateInfo, sets.data());

	std::vector<IBindingGroup*> descriptors(_count);
	for (size_t i = 0; i < _count; ++i)
	{
		VKBindingGroup* descriptor = new VKBindingGroup();
		descriptor->m_BindingGroupHandle = sets[i];
		descriptors[i] = descriptor;
	}

	return descriptors;
}

IBindingGroup* VKDescriptorAllocator::AllocateDescriptor(IDevice* _device, IPipeline* _pipeline, uint32_t _set)
{
	return AllocateDescriptors(_device, _pipeline, _set, 1)[0];
}

void VKDescriptorAllocator::FreeDescriptors(IDevice* _device, const std::vector<IBindingGroup*>& _descriptors)
{
	for (size_t i = 0; i < _descriptors.size(); ++i)
		FreeDescriptor(_device, _descriptors[i]);
}

void VKDescriptorAllocator::FreeDescriptor(IDevice* _device, IBindingGroup* _descriptor)
{
	VkDevice const device = _device->CastToVK()->GetLogicalDevice();
	vkFreeDescriptorSets(device, m_DescriptorAllocator, 1, &_descriptor->CastToVK()->m_BindingGroupHandle);
	delete _descriptor;
}