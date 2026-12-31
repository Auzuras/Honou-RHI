#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12Instance.h>

#include <DX12RHI/Resources/DX12Image.h>
#include <DX12RHI/Resources/DX12Sampler.h>
#include <DX12RHI/Resources/DX12Buffer.h>

#include <DX12RHI/Allocators/DX12BindingGroupAllocator.h>
#include <DX12RHI/Allocators/DX12ResourceAllocator.h>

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

	p_BindingGroupDefaultAllocator = new DX12BindingGroupAllocator();

	p_BindingGroupDefaultAllocator->CreateBindingGroupAllocator(this);


	p_RTVDefaultAllocator = new DX12ResourceAllocator();
	IResourceAllocator::Description rtvDesc{
		.allocatorType = IResourceAllocator::Type::HOUNOU_VIEW_ALLOCATOR_TYPE_RTV,
		.maxAllocations = 100
	};

	p_RTVDefaultAllocator->CreateResourceAllocator(this, rtvDesc);

	p_DSVDefaultAllocator = new DX12ResourceAllocator();
	IResourceAllocator::Description dsvDesc{
		.allocatorType = IResourceAllocator::Type::HOUNOU_VIEW_ALLOCATOR_TYPE_DSV,
		.maxAllocations = 100
	};

	p_DSVDefaultAllocator->CreateResourceAllocator(this, dsvDesc);
	
	p_ResourceDefaultAllocator = new DX12ResourceAllocator();
	IResourceAllocator::Description resourceDesc{
		.allocatorType = IResourceAllocator::Type::HOUNOU_VIEW_ALLOCATOR_TYPE_CBV_SRV_UAV,
		.maxAllocations = 100
	};

	p_ResourceDefaultAllocator->CreateResourceAllocator(this, resourceDesc);

	p_SamplerDefaultAllocator = new DX12ResourceAllocator();
	IResourceAllocator::Description samplerDesc{
		.allocatorType = IResourceAllocator::Type::HOUNOU_VIEW_ALLOCATOR_TYPE_SAMPLER,
		.maxAllocations = 100
	};

	p_SamplerDefaultAllocator->CreateResourceAllocator(this, samplerDesc);
}

void DX12Device::DestroyDevice()
{
	m_Device = nullptr;

	p_BindingGroupDefaultAllocator->DestroyBindingGroupAllocator(this);
	delete p_BindingGroupDefaultAllocator;

	p_RTVDefaultAllocator->DestroyResourceAllocator(this);
	delete p_RTVDefaultAllocator;

	p_DSVDefaultAllocator->DestroyResourceAllocator(this);
	delete p_DSVDefaultAllocator;

	p_ResourceDefaultAllocator->DestroyResourceAllocator(this);
	delete p_ResourceDefaultAllocator;

	p_SamplerDefaultAllocator->DestroyResourceAllocator(this);
	delete p_SamplerDefaultAllocator;
}

void DX12Device::WaitIdle()
{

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