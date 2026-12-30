#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12Instance.h>

#include <DX12RHI/Resources/DX12Image.h>
#include <DX12RHI/Resources/DX12Sampler.h>
#include <DX12RHI/Resources/DX12Buffer.h>

#include <dxgi1_6.h>
#include <iostream>

void DX12Device::CreateDevice(IInstance* _instance)
{
	Microsoft::WRL::ComPtr<IDXGIFactory6> factory = _instance->CastToDX12()->GetRaw();

	Microsoft::WRL::ComPtr<IDXGIAdapter3> adapter;

	HRESULT result = factory->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&adapter));
	if (FAILED(result))
	{
		// TODO: ERROR
		return;
	}

	result = D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&m_Device));
	if (FAILED(result))
	{
		// TODO: ERROR
		return;
	}

	Microsoft::WRL::ComPtr<ID3D12InfoQueue1> infoQueue = nullptr;
	result = m_Device->QueryInterface(IID_PPV_ARGS(&infoQueue));

	if (SUCCEEDED(result))
	{
		infoQueue->RegisterMessageCallback(DX12Device::DebugCallback, D3D12_MESSAGE_CALLBACK_IGNORE_FILTERS, nullptr, &m_VLayerCallbackCookie);
		infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, true);
		infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, true);
		infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, true);
	}

	const D3D12_DESCRIPTOR_HEAP_DESC cpuResourcesHeap{
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,
		.NumDescriptors = 100,
		.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE
	};

	m_Device->CreateDescriptorHeap(&cpuResourcesHeap, IID_PPV_ARGS(&m_CPUResourcesHeap));

	const D3D12_DESCRIPTOR_HEAP_DESC gpuResourcesHeap{
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,
		.NumDescriptors = 100,
		.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
	};

	m_Device->CreateDescriptorHeap(&gpuResourcesHeap, IID_PPV_ARGS(&m_GPUResourcesHeap));

	const D3D12_DESCRIPTOR_HEAP_DESC cpusSamplersHeap{
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER,
		.NumDescriptors = 100,
		.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE
	};

	m_Device->CreateDescriptorHeap(&cpusSamplersHeap, IID_PPV_ARGS(&m_CPUSamplersHeap));

	const D3D12_DESCRIPTOR_HEAP_DESC gpuSamplersHeap{
	.Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER,
	.NumDescriptors = 100,
	.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
	};

	m_Device->CreateDescriptorHeap(&gpuSamplersHeap, IID_PPV_ARGS(&m_GPUSamplersHeap));
}

void DX12Device::DestroyDevice()
{
	m_Device = nullptr;
}

void DX12Device::WaitIdle()
{

}

DX12DescriptorHandle DX12Device::AllocateResourceDescriptor(uint32_t _size)
{
	D3D12_CPU_DESCRIPTOR_HANDLE cpuHeapStart = m_GPUResourcesHeap->GetCPUDescriptorHandleForHeapStart();
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHeapStart = m_GPUResourcesHeap->GetGPUDescriptorHandleForHeapStart();

	UINT stride = m_Device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	DX12DescriptorHandle handle{};
	handle.cpuHandle.ptr = cpuHeapStart.ptr + stride * m_GPUResourcesAllocations;
	handle.gpuHandle.ptr = gpuHeapStart.ptr + stride * m_GPUResourcesAllocations;

	m_GPUResourcesAllocations += _size;

	return handle;
}

DX12DescriptorHandle DX12Device::AllocateSamplerDescriptor(uint32_t _size)
{
	D3D12_CPU_DESCRIPTOR_HANDLE cpuHeapStart = m_GPUSamplersHeap->GetCPUDescriptorHandleForHeapStart();
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHeapStart = m_GPUSamplersHeap->GetGPUDescriptorHandleForHeapStart();

	UINT stride = m_Device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);

	DX12DescriptorHandle handle{};
	handle.cpuHandle.ptr = cpuHeapStart.ptr + stride * m_GPUSamplerAllocations;
	handle.gpuHandle.ptr = gpuHeapStart.ptr + stride * m_GPUSamplerAllocations;

	m_GPUSamplerAllocations += _size;

	return handle;
}

DX12DescriptorHandle DX12Device::AllocateSRV(IImage* _image)
{
	ID3D12Resource* const image = _image->CastToDX12()->GetRaw();

	const D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{
		.Format = MapToDX12Format(_image->GetFormat()),
		.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D,
		.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
		.Texture2D{
			.MipLevels = 1
		}
	};

	D3D12_CPU_DESCRIPTOR_HANDLE cpuHeapStart = m_CPUResourcesHeap->GetCPUDescriptorHandleForHeapStart();
	UINT stride = m_Device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	DX12DescriptorHandle handle{};
	handle.cpuHandle.ptr = cpuHeapStart.ptr + stride * m_CPUResourcesAllocations;

	m_Device->CreateShaderResourceView(image, &srvDesc, handle.cpuHandle);

	++m_CPUResourcesAllocations;

	return handle;
}

DX12DescriptorHandle DX12Device::AllocateUAV(IImage* _image)
{
	ID3D12Resource* const image = _image->CastToDX12()->GetRaw();

	const D3D12_UNORDERED_ACCESS_VIEW_DESC uavDesc{
		.Format = MapToDX12Format(_image->GetFormat()),
		.ViewDimension = D3D12_UAV_DIMENSION_TEXTURE2D,
		.Texture2D = {
			.MipSlice = 0,
			.PlaneSlice = 0
		}
	};

	D3D12_CPU_DESCRIPTOR_HANDLE cpuHeapStart = m_CPUResourcesHeap->GetCPUDescriptorHandleForHeapStart();
	UINT stride = m_Device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	DX12DescriptorHandle handle{};
	handle.cpuHandle.ptr = cpuHeapStart.ptr + stride * m_CPUResourcesAllocations;

	m_Device->CreateUnorderedAccessView(image, nullptr, &uavDesc, handle.cpuHandle);

	++m_CPUResourcesAllocations;

	return handle;
}

DX12DescriptorHandle DX12Device::AllocateCBV(IBuffer* _buffer)
{
	ID3D12Resource* const buffer = _buffer->CastToDX12()->GetRaw();

	const D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc{
		.BufferLocation = buffer->GetGPUVirtualAddress(),
		.SizeInBytes = static_cast<UINT>(buffer->GetDesc().Width)
	};

	D3D12_CPU_DESCRIPTOR_HANDLE cpuHeapStart = m_CPUResourcesHeap->GetCPUDescriptorHandleForHeapStart();
	UINT stride = m_Device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	DX12DescriptorHandle handle{};
	handle.cpuHandle.ptr = cpuHeapStart.ptr + stride * m_CPUResourcesAllocations;

	m_Device->CreateConstantBufferView(&cbvDesc, handle.cpuHandle);

	++m_CPUResourcesAllocations;

	return handle;
}

DX12DescriptorHandle DX12Device::AllocateSampler(ISampler* _sampler)
{
	const D3D12_SAMPLER_DESC samplerDesc{
		.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR,
		.AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
		.AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
		.AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
		.MipLODBias = 0.0f,
		.MaxAnisotropy = 1,
		.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER,
		.BorderColor = { 0.f, 0.f, 0.f, 0.f },
		.MinLOD = 0.0f,
		.MaxLOD = D3D12_FLOAT32_MAX
	};

	D3D12_CPU_DESCRIPTOR_HANDLE cpuHeapStart = m_CPUSamplersHeap->GetCPUDescriptorHandleForHeapStart();
	UINT stride = m_Device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);

	DX12DescriptorHandle handle{};
	handle.cpuHandle.ptr = cpuHeapStart.ptr + stride * m_CPUSamplerAllocations;

	m_Device->CreateSampler(&samplerDesc, handle.cpuHandle);

	++m_CPUSamplerAllocations;

	return handle;
}

void DX12Device::DebugCallback(D3D12_MESSAGE_CATEGORY _category, D3D12_MESSAGE_SEVERITY _severity, D3D12_MESSAGE_ID _id, LPCSTR _description, void* _context)
{
	switch (_severity)
	{
	case D3D12_MESSAGE_SEVERITY_CORRUPTION:
	case D3D12_MESSAGE_SEVERITY_ERROR:
	case D3D12_MESSAGE_SEVERITY_WARNING:
	case D3D12_MESSAGE_SEVERITY_MESSAGE:
		std::cout << _severity << " " << _description << "\n\n";
		break;
	}
}