#include <DX12RHI/Resources/DX12BufferView.h>

#include <DX12RHI/DX12Device.h>

void DX12BufferView::CreateBufferView(IDevice* _device, IBuffer* _buffer)
{
	IBufferView::CreateBufferView(_device, _buffer);

	//m_BufferViewHandle = _device->CastToDX12()->AllocateCBV(_buffer).cpuHandle;
}

void DX12BufferView::DestroyBufferView(IDevice* _device)
{
	IBufferView::DestroyBufferView(_device);

	m_BufferViewHandle = {};
}