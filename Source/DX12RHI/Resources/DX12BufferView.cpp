#include <DX12RHI/Resources/DX12BufferView.h>

#include <DX12RHI/DX12Device.h>
#include <DX12RHI/Allocators/DX12ResourceAllocator.h>

void DX12BufferView::CreateBufferView(IDevice* _device, IBuffer* _buffer, Type _viewType)
{
	IBufferView::CreateBufferView(_device, _buffer, _viewType);

	// TODO: Make general allocator containing all allocators to facilitate the getter
	_device->GetResourceDefaultAllocator()->AllocateBufferView(_device, _buffer, this);
}

void DX12BufferView::DestroyBufferView(IDevice* _device)
{
	IBufferView::DestroyBufferView(_device);

	_device->GetResourceDefaultAllocator()->FreeBufferView(_device, this);

	m_BufferViewHandle = {};
}