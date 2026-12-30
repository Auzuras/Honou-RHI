#ifndef HONOU_RHI_IBUFFERVIEW_H
#define HONOU_RHI_IBUFFERVIEW_H

class IDevice;
class IBuffer;

class VKBufferView;
class DX12BufferView;
class OGLBufferView;

#include <cstdint>

class IBufferView
{
public:

	enum class Type : uint8_t
	{
		HOUNOU_IMAGE_VIEW_TYPE_CBV = 0,
		HOUNOU_IMAGE_VIEW_TYPE_SRV = 1,
		HOUNOU_IMAGE_VIEW_TYPE_UAV = 2
	};

	virtual ~IBufferView() = default;

	virtual void CreateBufferView(IDevice* _device, IBuffer* _buffer)
	{
		_device;
		p_BufferReference = _buffer;
	}

	virtual void DestroyBufferView(IDevice* _device)
	{
		_device;
		p_BufferReference = nullptr;
	}

	virtual VKBufferView* CastToVK() = 0;
	virtual DX12BufferView* CastToDX12() = 0;
	virtual OGLBufferView* CastToOGL() = 0;

	IBuffer* GetBuffer() const { return p_BufferReference; }

protected:

	IBuffer* p_BufferReference = nullptr;
};

#endif //HONOU_RHI_IBUFFERVIEW_H