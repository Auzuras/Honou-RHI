#ifndef HONOU_RHI_IBUFFERVIEW_H
#define HONOU_RHI_IBUFFERVIEW_H

class IDevice;
class IBuffer;

class VKBufferView;
class DX12BufferView;
class OGLBufferView;

class IBufferView
{
public:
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