#ifndef HONOU_RHI_DX12DEVICE_H
#define HONOU_RHI_DX12DEVICE_H

#include <RHI/IDevice.h>

#include <wrl.h>
#include <d3d12.h>

#include <cstdint>

class IImage;
class ISampler;
class IBuffer;

struct DX12DescriptorHandle
{
	D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle = {};
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle = {};
};

class DX12Device : public IDevice
{
public:
	~DX12Device() override final = default;

	void CreateDevice(IInstance* _instance) override final;
	void DestroyDevice() override final;

	void WaitIdle() override final;

	VKDevice* const CastToVK() override final { return nullptr; }
	DX12Device* CastToDX12() override final { return this; }
	OGLDevice* CastToOGL() override final { return nullptr; }

	ID3D12Device* const GetRaw() const { return m_Device.Get(); }

	DX12DescriptorHandle AllocateResourceDescriptor(uint32_t _size);
	DX12DescriptorHandle AllocateSamplerDescriptor(uint32_t _size);

	DX12DescriptorHandle AllocateSRV(IImage* _image);
	DX12DescriptorHandle AllocateUAV(IImage* _image);
	DX12DescriptorHandle AllocateCBV(IBuffer* _buffer);
	DX12DescriptorHandle AllocateSampler(ISampler* _sampler);

	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_GPUResourcesHeap{};
	uint32_t m_GPUResourcesAllocations = 0ul;
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_GPUSamplersHeap{};
	uint32_t m_GPUSamplerAllocations = 0ul;

private:

	static void DebugCallback(D3D12_MESSAGE_CATEGORY _category, D3D12_MESSAGE_SEVERITY _severity, D3D12_MESSAGE_ID _id, LPCSTR _description, void* _context);

private:

	Microsoft::WRL::ComPtr<ID3D12Device> m_Device = nullptr;

	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_CPUResourcesHeap{};
	uint32_t m_CPUResourcesAllocations = 0ul;
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_CPUSamplersHeap{};
	uint32_t m_CPUSamplerAllocations = 0ul;

	DWORD m_VLayerCallbackCookie = 0;
};

#endif //HONOU_RHI_DX12DEVICE_H