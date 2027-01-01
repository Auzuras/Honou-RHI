#include <DX12RHI/Resources/DX12Image.h>

#include <DX12RHI/DX12Device.h>

static D3D12_RESOURCE_FLAGS ToDX12ImageUsage(uint64_t _usage)
{
    D3D12_RESOURCE_FLAGS flags = D3D12_RESOURCE_FLAG_NONE;

    if (_usage & (uint64_t)IImage::Usage::HOUNOU_USAGE_COLOR_ATTACHMENT)
        flags |= D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
    if (_usage & (uint64_t)IImage::Usage::HOUNOU_USAGE_DEPTH_STENCIL_ATTACHMENT)
        flags |= D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;
    if (_usage & (uint64_t)IImage::Usage::HOUNOU_USAGE_STORAGE)
        flags |= D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    return flags;
}

void DX12Image::CreateImage(IDevice* _device, const Description& _description)
{
	p_Width = _description.width; p_Height = _description.height; p_ChannelCount = _description.channelCount;
	p_Format = _description.format;
	p_Layout = Layout::UNDEFINED;

	Microsoft::WRL::ComPtr<ID3D12Device> device = _device->CastToDX12()->GetRaw();

	const D3D12_HEAP_PROPERTIES heap{
		.Type = D3D12_HEAP_TYPE_DEFAULT
	};

	const D3D12_RESOURCE_DESC resourceDesc{
		.Dimension			=	D3D12_RESOURCE_DIMENSION_TEXTURE2D,
		.Alignment			=	0,
		.Width				=	_description.width,
		.Height				=	_description.height,
		.DepthOrArraySize	=	1,
		.MipLevels			=	1,
		.Format				=	MapToDX12Format(_description.format),
		.SampleDesc = {
			.Count			=	1,
			.Quality		=	0
		},
		.Layout				=	D3D12_TEXTURE_LAYOUT_UNKNOWN,
		.Flags				=	ToDX12ImageUsage(static_cast<uint64_t>(_description.usage))
	};

	const D3D12_CLEAR_VALUE depthClear{ .Format = MapToDX12Format(_description.format), .DepthStencil = { 1.0f, 0 } };
	HRESULT result = device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &resourceDesc, D3D12_RESOURCE_STATE_COMMON, &depthClear, IID_PPV_ARGS(&m_Image));

	if (FAILED(result))
	{
		// TODO: log
	}
	else
	{

	}
}

void DX12Image::DestroyImage(IDevice* _device)
{
	m_Image = nullptr;
}

void DX12Image::SetName(IDevice* _device, const char* _name)
{
	//_device->CastToDX12()->GetRaw()->SetName(_name);
}

void DX12Image::CreateSwapChainImage(IDevice* _device, ID3D12Resource* _image, const Description& _description)
{
	p_Width = _description.width; p_Height = _description.height; p_ChannelCount = _description.channelCount;
	p_Format = _description.format;

	m_Image = _image;
}

void DX12Image::DestroySwapChainImage(IDevice* _device)
{
	m_Image = nullptr;
}