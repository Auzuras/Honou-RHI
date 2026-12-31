#ifndef HONOU_RHI_DX12IMAGEVIEW_H
#define HONOU_RHI_DX12IMAGEVIEW_H

#include <RHI/Resources/IImageView.h>

#include <d3d12.h>

class DX12ImageView : public IImageView
{
public:

	~DX12ImageView() = default;

	void CreateImageView(IDevice* _device, IImage* _image, Type _type) override final;
	void DestroyImageView(IDevice* _device) override final;

	VKImageView* CastToVK() override final { return nullptr; }
	DX12ImageView* CastToDX12() override final { return this; }
	OGLImageView* CastToOGL() override final { return nullptr; }

	D3D12_CPU_DESCRIPTOR_HANDLE GetRaw() const { return m_ImageViewHandle; }

private:

	friend class DX12ResourceAllocator;

	D3D12_CPU_DESCRIPTOR_HANDLE m_ImageViewHandle = {};
};

#endif //HONOU_RHI_IIMAGEVIEW_H