#include <VKRHI/VKDescriptor.h>

#include <VKRHI/VKDevice.h>
#include <VKRHI/VKBuffer.h>
#include <VKRHI/VKImageView.h>
#include <VKRHI/VKSampler.h>

void VKDescriptor::Update(IDevice* _device, IBuffer* _buffer, uint32_t _binding, bool _storage) const
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	VkDescriptorBufferInfo bufferInfo{
		.buffer = _buffer->CastToVK()->GetRaw(),
		.offset = 0,
		.range = VK_WHOLE_SIZE
	};

	VkWriteDescriptorSet descriptorWrite{
		.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
		.pNext = nullptr,
		.dstSet = m_Descriptor,
		.dstBinding = _binding,
		.dstArrayElement = 0,
		.descriptorCount = 1,
		.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
		.pBufferInfo = &bufferInfo,
	};

	vkUpdateDescriptorSets(lDevice, 1, &descriptorWrite, 0, nullptr);

	vkUpdateDescriptorSets(lDevice, 1, &descriptorWrite, 0, nullptr);
}

void VKDescriptor::Update(IDevice* _device, IImageView* _image, uint32_t _binding, bool _storage) const
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	const VkDescriptorImageInfo imageInfo{
		.imageView		=	_image->CastToVK()->GetRaw(),
		.imageLayout	=	_storage ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL
	};

	const VkWriteDescriptorSet descriptorWrite{
		.sType				=	VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
		.dstSet				=	m_Descriptor,
		.dstBinding			=	_binding,
		.dstArrayElement	=	0,
		.descriptorCount	=	1,
		.descriptorType		=	_storage ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
		.pImageInfo			=	&imageInfo
	};

	vkUpdateDescriptorSets(lDevice, 1, &descriptorWrite, 0, nullptr);
}

void VKDescriptor::Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	const VkDescriptorImageInfo samplerInfo{
		.sampler = _sampler->CastToVK()->GetRaw()
	};

	const VkWriteDescriptorSet descriptorWrite{
		.sType				=	VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
		.dstSet				=	m_Descriptor,
		.dstBinding			=	_binding,
		.dstArrayElement	=	0,
		.descriptorCount	=	1,
		.descriptorType		=	VK_DESCRIPTOR_TYPE_SAMPLER,
		.pImageInfo			=	&samplerInfo
	};

	vkUpdateDescriptorSets(lDevice, 1, &descriptorWrite, 0, nullptr);
}