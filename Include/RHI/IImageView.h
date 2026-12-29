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

	virtual void CreateImageView(IDevice* _device, IImage* _image) = 0;
	virtual void DestroyImageView(IDevice* _device) = 0;

	virtual VKImageView* CastToVK() { return nullptr; }
	virtual DX12ImageView* CastToDX12() { return nullptr; }
	virtual OGLImageView* CastToOGL() { return nullptr; }
};

#endif //HONOU_RHI_IIMAGEVIEW_H