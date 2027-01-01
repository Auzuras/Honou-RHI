#include <DX12RHI/DX12Queue.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12CommandBuffer.h>

#include <vector>

void DX12Queue::CreateQueue(IDevice* _device, Type _queueType)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	const D3D12_COMMAND_QUEUE_DESC cmdQueueDesc{
		.Type = MapToDX12Type(_queueType),
		.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE
	};

	HRESULT result = device->CreateCommandQueue(&cmdQueueDesc, IID_PPV_ARGS(&m_Queue));
	if (FAILED(result))
	{
	}

	_device->SetGraphicsQueue(this);

	result = device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_QueueFence));

	if (FAILED(result))
	{
	}
}

void DX12Queue::DestroyQueue(IDevice* _device)
{
	m_Queue = nullptr;
}

void DX12Queue::SubmitCommandBuffer(std::span<ICommandBuffer*> _commandBuffers, std::span<const SyncPoint> _waitPoints, std::span<const SyncPoint> _signalPoints)
{
	std::vector<ID3D12CommandList*> cmdLists(_commandBuffers.size());
	for (size_t i = 0; i < cmdLists.size(); ++i)
	{
		cmdLists[i] = _commandBuffers[i]->CastToDX12()->GetRaw();
	}

	m_Queue->ExecuteCommandLists(1, cmdLists.data());
}

void DX12Queue::WaitIdle()
{
	// Similar implementation DX12Fence
	m_Queue->Signal(m_QueueFence.Get(), m_QueueFenceValue);

	m_QueueFence->SetEventOnCompletion(m_QueueFenceValue, m_QueueEvent);
	WaitForSingleObject(m_QueueEvent, INFINITE);

	++m_QueueFenceValue;
}