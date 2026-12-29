#ifndef HONOU_RHI_VKBUFFERVIEW_H
#define HONOU_RHI_VKBUFFERVIEW_H

#include <RHI/IBufferView.h>

#include <vulkan/vulkan.h>

class VKBufferView : public IBufferView
{
public:

	~VKBufferView() = default;

	void CreateBufferView(IDevice* _device, IBuffer* _buffer) override final;
	void DestroyBufferView(IDevice* _device) override final;

	VKBufferView* CastToVK() override final { return this; }
	DX12BufferView* CastToDX12() override final { return nullptr; }
	OGLBufferView* CastToOGL() override final { return nullptr; }

	VkBufferView GetRaw() const { return m_BufferView; }

private:

	VkBufferView m_BufferView = VK_NULL_HANDLE;
};

#endif //HONOU_RHI_VKBUFFERVIEW_H