#include <VKRHI/VKBindingGroup.h>

#include <VKRHI/VKDevice.h>
#include <VKRHI/Allocators/VKBindingGroupAllocator.h>
#include <VKRHI/Resources/VKBuffer.h>
#include <VKRHI/Resources/VKBufferView.h>
#include <VKRHI/Resources/VKImage.h>
#include <VKRHI/Resources/VKImageView.h>
#include <VKRHI/Resources/VKSampler.h>

void VKBindingGroup::CreateBindingGroup(IDevice* _device, IPipeline* _pipeline, uint32_t _set)
{
	_device->GetBindingGroupDefaultAllocator()->AllocateBindingGroup(_device, this, _pipeline, _set);
}

void VKBindingGroup::DestroyBindingGroup(IDevice* _device)
{
	_device->GetBindingGroupDefaultAllocator()->FreeBindingGroup(_device, this);
}

void VKBindingGroup::Update(IDevice* _device, IBufferView* _bufferView, uint32_t _binding, bool _storage) const
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();
	const VkDescriptorBufferInfo bufferInfo = _bufferView->CastToVK()->GetRaw();

	VkWriteDescriptorSet descriptorWrite{
		.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
		.dstSet = m_BindingGroupHandle,
		.dstBinding = _binding,
		.dstArrayElement = 0,
		.descriptorCount = 1,
		.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
		.pBufferInfo = &bufferInfo
	};

	vkUpdateDescriptorSets(lDevice, 1, &descriptorWrite, 0, nullptr);
}

void VKBindingGroup::Update(IDevice* _device, IImageView* _imageView, uint32_t _binding, bool _storage) const
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	const VkDescriptorImageInfo imageInfo{
		.imageView		=	_imageView->CastToVK()->GetRaw(),
		.imageLayout	=	_storage ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL
	};

	const VkWriteDescriptorSet descriptorWrite{
		.sType				=	VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
		.dstSet				=	m_BindingGroupHandle,
		.dstBinding			=	_binding,
		.dstArrayElement	=	0,
		.descriptorCount	=	1,
		.descriptorType		=	_storage ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
		.pImageInfo			=	&imageInfo
	};

	vkUpdateDescriptorSets(lDevice, 1, &descriptorWrite, 0, nullptr);
}

void VKBindingGroup::Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	const VkDescriptorImageInfo samplerInfo{
		.sampler = _sampler->CastToVK()->GetRaw()
	};

	const VkWriteDescriptorSet descriptorWrite{
		.sType				=	VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
		.dstSet				=	m_BindingGroupHandle,
		.dstBinding			=	_binding,
		.dstArrayElement	=	0,
		.descriptorCount	=	1,
		.descriptorType		=	VK_DESCRIPTOR_TYPE_SAMPLER,
		.pImageInfo			=	&samplerInfo
	};

	vkUpdateDescriptorSets(lDevice, 1, &descriptorWrite, 0, nullptr);
}