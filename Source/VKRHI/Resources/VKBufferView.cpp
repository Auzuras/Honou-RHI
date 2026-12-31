#include <VKRHI/Resources/VKBufferView.h>

#include <VKRHI/VKDevice.h>
#include <VKRHI/Resources/VKBuffer.h>

void VKBufferView::CreateBufferView(IDevice* _device, IBuffer* _buffer, Type _viewType)
{
	IBufferView::CreateBufferView(_device, _buffer, _viewType);

	VkBuffer buffer = _buffer->CastToVK()->GetRaw();

	// Keep it with a buffer info
	// VkBufferView is only used for texel buffers
	m_BufferInfo = {
		.buffer = buffer,
		.offset = 0,
		.range = VK_WHOLE_SIZE
	};
}

void VKBufferView::DestroyBufferView(IDevice* _device)
{
	IBufferView::DestroyBufferView(_device);

	m_BufferInfo = {};
}