#ifndef HONOU_RHI_DX12BUFFERVIEW_H
#define HONOU_RHI_DX12BUFFERVIEW_H

#include <RHI/Resources/IBufferView.h>

#include <d3d12.h>

class DX12BufferView : public IBufferView
{
public:

	~DX12BufferView() = default;

	void CreateBufferView(IDevice* _device, IBuffer* _buffer, Type _viewType) override final;
	void DestroyBufferView(IDevice* _device) override final;

	VKBufferView* CastToVK() override final { return nullptr; }
	DX12BufferView* CastToDX12() override final { return this; }
	OGLBufferView* CastToOGL() override final { return nullptr; }

	D3D12_CPU_DESCRIPTOR_HANDLE GetRaw() const { return m_BufferViewHandle; }

private:

	friend class DX12ResourceAllocator;

	D3D12_CPU_DESCRIPTOR_HANDLE m_BufferViewHandle = {};
};

#endif //HONOU_RHI_DX12BUFFERVIEW_H