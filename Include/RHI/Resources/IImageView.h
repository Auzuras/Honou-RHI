#ifndef HONOU_RHI_IIMAGEVIEW_H
#define HONOU_RHI_IIMAGEVIEW_H

class IDevice;
class IImage;

class VKImageView;
class DX12ImageView;
class OGLImageView;

#include <cstdint>

class IImageView
{
public:

	enum class Type : uint8_t
	{
		HOUNOU_IMAGE_VIEW_TYPE_SRV = 0,
		HOUNOU_IMAGE_VIEW_TYPE_UAV = 1,
		HOUNOU_IMAGE_VIEW_TYPE_RTV = 2,
		HOUNOU_IMAGE_VIEW_TYPE_DSV = 3
	};

	virtual ~IImageView() = default;

	virtual void CreateImageView(IDevice* _device, IImage* _image, Type _type)
	{
		_device;
		p_ImageReference = _image;
		p_ViewType = _type;
	}

	virtual void DestroyImageView(IDevice* _device)
	{
		_device;
		p_ImageReference = nullptr;
	}

	virtual VKImageView* CastToVK() = 0;
	virtual DX12ImageView* CastToDX12() = 0;
	virtual OGLImageView* CastToOGL() = 0;

	IImage* GetImage() const { return p_ImageReference; }
	Type GetViewType() const { return p_ViewType; }

protected:

	IImage* p_ImageReference = nullptr;
	Type p_ViewType = Type::HOUNOU_IMAGE_VIEW_TYPE_SRV;
};

#endif //HONOU_RHI_IIMAGEVIEW_H