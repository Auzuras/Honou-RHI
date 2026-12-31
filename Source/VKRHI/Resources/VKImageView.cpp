#include <VKRHI/Resources/VKImageView.h>

#include <VKRHI/VKDevice.h>
#include <VKRHI/Resources/VKImage.h>

void VKImageView::CreateImageView(IDevice* _device, IImage* _image, Type _type)
{
	IImageView::CreateImageView(_device, _image, _type);

	VkDevice device = _device->CastToVK()->GetLogicalDevice();
	VkImage image = _image->CastToVK()->GetRaw();

	const VkImageViewCreateInfo imageViewCI{
		.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
		.image = image,
		.viewType = VK_IMAGE_VIEW_TYPE_2D,
		.format = MapToVkFormat(_image->GetFormat()),
		.subresourceRange = {
			.aspectMask = _image->GetFormat() == IImage::Format::HOUNOU_FORMAT_D32_FLOAT_S8_UINT
		? static_cast<VkImageAspectFlags>(VK_IMAGE_ASPECT_DEPTH_BIT)
		: static_cast<VkImageAspectFlags>(VK_IMAGE_ASPECT_COLOR_BIT),
			.levelCount = 1,
			.layerCount = 1
		}
	};

	vkCreateImageView(device, &imageViewCI, nullptr, &m_ImageView);
}

void VKImageView::DestroyImageView(IDevice* _device)
{
	IImageView::DestroyImageView(_device);

	VkDevice device = _device->CastToVK()->GetLogicalDevice();
	vkDestroyImageView(device, m_ImageView, nullptr);
	m_ImageView = VK_NULL_HANDLE;
}