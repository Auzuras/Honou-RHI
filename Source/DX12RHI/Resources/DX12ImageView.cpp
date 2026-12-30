#include <DX12RHI/Resources/DX12ImageView.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/Resources/DX12Image.h>

void DX12ImageView::CreateImageView(IDevice* _device, IImage* _image)
{
	IImageView::CreateImageView(_device, _image);

	//m_ImageViewHandle = _device->CastToDX12()->AllocateSRV(_image).cpuHandle;
}

void DX12ImageView::DestroyImageView(IDevice* _device)
{
	IImageView::DestroyImageView(_device);

	m_ImageViewHandle = {};
}