#include <DX12RHI/DX12ImageView.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12Image.h>

void DX12ImageView::CreateImageView(IDevice* _device, IImage* _image)
{
	IImageView::CreateImageView(_device, _image);

	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	ID3D12Resource* const image = _image->CastToDX12()->GetRaw();
}

void DX12ImageView::DestroyImageView(IDevice* _device)
{
	IImageView::DestroyImageView(_device);

	m_ViewHandle = {};
}