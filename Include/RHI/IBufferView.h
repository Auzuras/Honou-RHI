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

	virtual void CreateBufferView(IDevice* _device, IBuffer* _buffer) = 0;
	virtual void DestroyBufferView(IDevice* _device) = 0;

	virtual VKBufferView* CastToVK() { return nullptr; }
	virtual DX12BufferView* CastToDX12() { return nullptr; }
	virtual OGLBufferView* CastToOGL() { return nullptr; }
};

#endif //HONOU_RHI_IBUFFERVIEW_H