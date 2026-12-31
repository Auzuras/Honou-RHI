#include <DX12RHI/Resources/DX12ImageView.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/Resources/DX12Image.h>

#include <DX12RHI/Allocators/DX12ResourceAllocator.h>

void DX12ImageView::CreateImageView(IDevice* _device, IImage* _image, Type _type)
{
	IImageView::CreateImageView(_device, _image, _type);

	// TODO: Make general allocator containing all allocators to facilitate the getter

	switch (p_ViewType)
	{
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_RTV:
		_device->GetRTVDefaultAllocator()->AllocateImageView(_device, _image, this);
		break;
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_DSV:
		_device->GetDSVDefaultAllocator()->AllocateImageView(_device, _image, this);
		break;
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_SRV:
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_UAV:
	default:
		_device->GetResourceDefaultAllocator()->AllocateImageView(_device, _image, this);
		break;
	}
}

void DX12ImageView::DestroyImageView(IDevice* _device)
{
	IImageView::DestroyImageView(_device);

	switch (p_ViewType)
	{
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_RTV:
		_device->GetRTVDefaultAllocator()->FreeImageView(_device, this);
		break;
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_DSV:
		_device->GetDSVDefaultAllocator()->FreeImageView(_device, this);
		break;
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_SRV:
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_UAV:
	default:
		_device->GetResourceDefaultAllocator()->FreeImageView(_device, this);
		break;
	}

	m_ImageViewHandle = {};
}