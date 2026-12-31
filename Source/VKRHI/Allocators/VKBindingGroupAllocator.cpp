#include <VKRHI/Allocators/VKBindingGroupAllocator.h>

#include <VKRHI/VKDevice.h>
#include <VKRHI/VKBindingGroup.h>
#include <VKRHI/VKPipeline.h>

#include <array>
#include <vector>

void VKBindingGroupAllocator::CreateBindingGroupAllocator(IDevice* _device)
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

void VKBindingGroupAllocator::DestroyBindingGroupAllocator(IDevice* _device)
{
	VkDevice const device = _device->CastToVK()->GetLogicalDevice();

	vkDestroyDescriptorPool(device, m_DescriptorAllocator, nullptr);
}

bool VKBindingGroupAllocator::AllocateBindingGroup(IDevice* _device, IBindingGroup* _group, IPipeline* _pipeline, uint32_t _set)
{
	VkDevice const device = _device->CastToVK()->GetLogicalDevice();
	VkDescriptorSetLayout const descriptorLayout = _pipeline->CastToVK()->GetDescriptorLayout(_set);

	const VkDescriptorSetAllocateInfo allocateInfo{
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
		.descriptorPool = m_DescriptorAllocator,
		.descriptorSetCount = 1,
		.pSetLayouts = &descriptorLayout
	};

	VkDescriptorSet set{};
	vkAllocateDescriptorSets(device, &allocateInfo, &set);

	VKBindingGroup* bindingGroup = new VKBindingGroup();
	bindingGroup->m_BindingGroupHandle = set;

	return true;
}

void VKBindingGroupAllocator::FreeBindingGroup(IDevice* _device, IBindingGroup* _group)
{
	VkDevice const device = _device->CastToVK()->GetLogicalDevice();
	vkFreeDescriptorSets(device, m_DescriptorAllocator, 1, &_group->CastToVK()->m_BindingGroupHandle);
	delete _group;
}