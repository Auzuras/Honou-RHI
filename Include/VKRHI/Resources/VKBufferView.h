#ifndef HONOU_RHI_VKBUFFERVIEW_H
#define HONOU_RHI_VKBUFFERVIEW_H

#include <RHI/Resources/IBufferView.h>

#include <vulkan/vulkan.h>

class VKBufferView : public IBufferView
{
public:

	~VKBufferView() = default;

	void CreateBufferView(IDevice* _device, IBuffer* _buffer, Type _viewType) override final;
	void DestroyBufferView(IDevice* _device) override final;

	VKBufferView* CastToVK() override final { return this; }
	DX12BufferView* CastToDX12() override final { return nullptr; }
	OGLBufferView* CastToOGL() override final { return nullptr; }

	VkDescriptorBufferInfo GetRaw() const { return m_BufferInfo; }

private:

	VkDescriptorBufferInfo m_BufferInfo = {};
};

#endif //HONOU_RHI_VKBUFFERVIEW_H