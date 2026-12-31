#ifndef HONOU_RHI_VKIMAGEVIEW_H
#define HONOU_RHI_VKIMAGEVIEW_H

#include <RHI/Resources/IImageView.h>

#include <vulkan/vulkan.h>

class VKImageView : public IImageView
{
public:

	~VKImageView() = default;

	void CreateImageView(IDevice* _device, IImage* _image, Type _type) override final;
	void DestroyImageView(IDevice* _device) override final;

	VKImageView* CastToVK() override final { return this; }
	DX12ImageView* CastToDX12() override final { return nullptr; }
	OGLImageView* CastToOGL() override final { return nullptr; }

	VkImageView GetRaw() const { return m_ImageView; }

private:

	VkImageView m_ImageView = VK_NULL_HANDLE;
};

#endif //HONOU_RHI_VKIMAGEVIEW_H