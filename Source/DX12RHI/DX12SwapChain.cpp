#include <DX12RHI/DX12SwapChain.h>

#include <DX12RHI/DX12Instance.h>
#include <DX12RHI/DX12Device.h>
#include <DX12RHI/Resources/DX12Image.h>
#include <DX12RHI/DX12Queue.h>
#include <DX12RHI/DX12Fence.h>

#include <string>
#include <iostream>

void DX12SwapChain::CreateSwapChain(IInstance* _instance, IDevice* _device, const Description& _description)
{
	// SwapChain creation
	Microsoft::WRL::ComPtr<IDXGIFactory6> instance = _instance->CastToDX12()->GetRaw();
	Microsoft::WRL::ComPtr<ID3D12Device> device = _device->CastToDX12()->GetRaw();

	const DXGI_SWAP_CHAIN_DESC1 scDesc{
		.Width			=	_description.width,
		.Height			=	_description.height,
		.Format			=	DXGI_FORMAT_R8G8B8A8_UNORM,
		.Stereo			=	false,
		.SampleDesc = {
			.Count		=	1,
			.Quality	=	0
		},
		.BufferUsage	=	DXGI_USAGE_RENDER_TARGET_OUTPUT,
		.BufferCount	=	ISwapChain::MAX_FRAMES_IN_FLIGHT,
		.Scaling		=	DXGI_SCALING_STRETCH,
		.SwapEffect		=	DXGI_SWAP_EFFECT_FLIP_DISCARD,
		.AlphaMode		=	DXGI_ALPHA_MODE_UNSPECIFIED,
		.Flags			=	0
	};

	// TODO: CHANGE IT FOR A PRESENTATION QUEUE?
	Microsoft::WRL::ComPtr<IDXGISwapChain1> sc1;
	HRESULT result = instance->CreateSwapChainForHwnd(_device->GetGraphicsQueue()->CastToDX12()->GetRaw(), _description.hwnd, &scDesc, nullptr, nullptr, &sc1);

	if (FAILED(result))
	{

	}
	else
	{

	}

	result = sc1.As(&m_SwapChain);

	if (FAILED(result))
	{

	}
	else
	{

	}

	CreateSwapChainImages(_device, _description.width, _description.height);

	CreateSwapChainSyncObjects(_device);
}

void DX12SwapChain::RecreateSwapChain(IDevice* _device, const Description& _description)
{
	DestroySwapChainImages(_device);

	HRESULT hr = m_SwapChain->ResizeBuffers(ISwapChain::MAX_FRAMES_IN_FLIGHT, _description.width, _description.height, DXGI_FORMAT_R8G8B8A8_UNORM, 0);

	CreateSwapChainImages(_device, _description.width, _description.height);
}

void DX12SwapChain::DestroySwapChain(IInstance* _instance, IDevice* _device)
{
	DestroySwapChainImages(_device);

	m_SwapChain = nullptr;
}

uint32_t DX12SwapChain::Acquire(IDevice* _device, uint32_t _frameIndex)
{
	p_CurrentImageIndex = m_SwapChain->GetCurrentBackBufferIndex();

	const UINT64 fenceValue = m_SwapChainFenceValues[p_CurrentImageIndex];
	if (fenceValue != 0 && m_SwapChainFence->GetCompletedValue() < fenceValue)
	{
		m_SwapChainFence->SetEventOnCompletion(fenceValue, m_SwapChainEvent);
		WaitForSingleObjectEx(m_SwapChainEvent, INFINITE, FALSE);
	}

	return p_CurrentImageIndex;
}

void DX12SwapChain::Present(IDevice* _device, IQueue* _presentQueue, uint32_t _frameIndex)
{
	ID3D12CommandQueue* const queue = _presentQueue->CastToDX12()->GetRaw();
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	HRESULT result = m_SwapChain->Present(1, 0);
	const UINT64 fenceValue = m_NextFenceValue++;
	result = queue->Signal(m_SwapChainFence.Get(), fenceValue);

	m_SwapChainFenceValues[p_CurrentImageIndex] = fenceValue;
}

std::vector<SyncPoint> DX12SwapChain::GetWaitPoints(uint32_t _frameIndex)
{
	return std::vector<SyncPoint>();
}

std::vector<SyncPoint> DX12SwapChain::GetSignalPoints(uint32_t _frameIndex)
{
	return std::vector<SyncPoint>();
}

void DX12SwapChain::CreateSwapChainImages(IDevice* _device, uint32_t _width, uint32_t _height)
{
	const IImage::Description desc{
		.width = _width,
		.height = _height,
		.format = IImage::Format::HONOU_FORMAT_B8G8R8A8_UNORM
	};

	for (size_t i = 0; i < ISwapChain::MAX_FRAMES_IN_FLIGHT; ++i)
	{
		Microsoft::WRL::ComPtr<ID3D12Resource> cImage;
		const HRESULT result = m_SwapChain->GetBuffer(i, IID_PPV_ARGS(&cImage));

		if (FAILED(result))
		{

		}
		else
		{
			DX12Image* image = new DX12Image();
			image->CreateSwapChainImage(_device, cImage.Get(), desc);
			std::string name = "Hounou RHI - Swap Chain Image " + std::to_string(i);
			image->SetName(_device, name.c_str());
			p_SwapChainImages.push_back(image);
		}
	}

	p_SwapChainImagesCount = p_SwapChainImages.size();
}

void DX12SwapChain::DestroySwapChainImages(IDevice* _device)
{
	for (size_t i = 0; i < p_SwapChainImagesCount; ++i)
	{
		p_SwapChainImages[i]->CastToDX12()->DestroySwapChainImage(_device);
		delete p_SwapChainImages[i];
	}

	p_SwapChainImages.clear();
}

void DX12SwapChain::CreateSwapChainSyncObjects(IDevice* _device)
{
	Microsoft::WRL::ComPtr<ID3D12Device> device = _device->CastToDX12()->GetRaw();

	const HRESULT result = device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_SwapChainFence));
	m_SwapChainEvent = CreateEvent(nullptr, false, false, nullptr);

	m_NextFenceValue = 1u;

	for (UINT i = 0; i < ISwapChain::MAX_FRAMES_IN_FLIGHT; ++i)
	{
		m_SwapChainFenceValues[i] = 0u;
	}
}

void DX12SwapChain::DestroySwapChainSyncObjects(IDevice* _device)
{
	m_SwapChainFence = nullptr;
	m_SwapChainEvent = nullptr;
}
