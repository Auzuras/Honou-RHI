#include <VKRHI/VKBufferView.h>

#include <VKRHI/VKDevice.h>
#include <VKRHI/VKBuffer.h>

void VKBufferView::CreateBufferView(IDevice* _device, IBuffer* _buffer)
{
	VkDevice device = _device->CastToVK()->GetLogicalDevice();
	VkBuffer buffer = _buffer->CastToVK()->GetRaw();

	const VkBufferViewCreateInfo bufferViewCI{
		.sType = VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO,
		.buffer = buffer,
		.format = VK_FORMAT_R32_SFLOAT,
		.range = VK_WHOLE_SIZE
	};

	vkCreateBufferView(device, &bufferViewCI, nullptr, &m_BufferView);
}

void VKBufferView::DestroyBufferView(IDevice* _device)
{
	VkDevice device = _device->CastToVK()->GetLogicalDevice();
	vkDestroyBufferView(device, m_BufferView, nullptr);
	m_BufferView = VK_NULL_HANDLE;
}