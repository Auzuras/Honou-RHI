#include <DX12RHI/DX12ImageView.h>

void DX12ImageView::CreateImageView(IDevice* _device, IImage* _image)
{
	IImageView::CreateImageView(_device, _image);
}

void DX12ImageView::DestroyImageView(IDevice* _device)
{
	IImageView::DestroyImageView(_device);
}