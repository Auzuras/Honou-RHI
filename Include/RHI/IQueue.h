#ifndef HONOU_RHI_IQUEUE_H
#define HONOU_RHI_IQUEUE_H

class VKQueue;
class DX12Queue;
class OGLQueue;

class IDevice;
class ICommandBuffer;
class IFence;

struct SyncPoint;

#include <cstdint>
#include <span>

class IQueue
{
public:

	enum class Type : uint8_t
	{
		QUEUE_TYPE_GRAPHICS		=	0,
		QUEUE_TYPE_COMPUTE		=	1,
		QUEUE_TYPE_COPY			=	2
	};

	virtual ~IQueue() = default;

	virtual void CreateQueue(IDevice* _device, Type _queueType) = 0;
	virtual void DestroyQueue(IDevice* _device) = 0;

	virtual void SubmitCommandBuffer(std::span<ICommandBuffer*> _commandBuffers, std::span<const SyncPoint> _waitPoints, std::span<const SyncPoint> _signalPoints) = 0;

	virtual void WaitIdle() = 0;

	virtual VKQueue* CastToVK() { return nullptr; }
	virtual DX12Queue* CastToDX12() { return nullptr; }
	virtual OGLQueue* CastToOGL() { return nullptr; }
};

#endif //HONOU_RHI_VKQUEUE_H