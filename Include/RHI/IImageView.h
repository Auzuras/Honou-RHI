#ifndef HONOU_RHI_IIMAGEVIEW_H
#define HONOU_RHI_IIMAGEVIEW_H

class IDevice;
class IImage;

class VKImageView;
class DX12ImageView;
class OGLImageView;

class IImageView
{
public:

	virtual ~IImageView() = default;

	virtual void CreateImageView(IDevice* _device, IImage* _image)
	{
		_device;
		p_ImageReference = _image;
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

protected:

	IImage* p_ImageReference = nullptr;
};

#endif //HONOU_RHI_IIMAGEVIEW_H