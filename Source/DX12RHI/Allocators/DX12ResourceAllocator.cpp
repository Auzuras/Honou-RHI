#include <DX12RHI/Allocators/DX12ResourceAllocator.h>

#include <DX12RHI/DX12Device.h>

#include <DX12RHI/Resources/DX12Image.h>
#include <DX12RHI/Resources/DX12ImageView.h>
#include <DX12RHI/Resources/DX12Buffer.h>
#include <DX12RHI/Resources/DX12BufferView.h>
#include <DX12RHI/Resources/DX12Sampler.h>

D3D12_DESCRIPTOR_HEAP_TYPE MapHeapTypeToDX12(IResourceAllocator::Type _heapType)
{
	switch (_heapType)
	{
	case IResourceAllocator::Type::HOUNOU_VIEW_ALLOCATOR_CBV_SRV_UAV:	return D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
	case IResourceAllocator::Type::HOUNOU_VIEW_ALLOCATOR_TYPE_SAMPLER:	return D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER;
	case IResourceAllocator::Type::HOUNOU_VIEW_ALLOCATOR_TYPE_RTV:		return D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	case IResourceAllocator::Type::HOUNOU_VIEW_ALLOCATOR_TYPE_DSV:		return D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
	default:															return D3D12_DESCRIPTOR_HEAP_TYPE_NUM_TYPES;
	}
}

void DX12ResourceAllocator::CreateResourceAllocator(IDevice* _device, const Description& _description)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	p_MaxAllocations = _description.maxAllocations;
	p_AllocatorType = _description.allocatorType;

	const D3D12_DESCRIPTOR_HEAP_DESC descriptorHeapDesc{
		.Type				=	MapHeapTypeToDX12(p_AllocatorType),
		.NumDescriptors		=	p_MaxAllocations,
		.Flags				=	D3D12_DESCRIPTOR_HEAP_FLAG_NONE
	};

	device->CreateDescriptorHeap(&descriptorHeapDesc, IID_PPV_ARGS(&p_ViewHeap));

	p_ViewStride = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
}

void DX12ResourceAllocator::DestroyResourceAllocator(IDevice* _device)
{
	p_ViewHeap = nullptr;
	p_FreeSlots.clear();
}

IImageView* DX12ResourceAllocator::AllocateImageView(IDevice* _device, IImage* _image, IImageView::Type _viewType)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	ID3D12Resource* const image = _image->CastToDX12()->GetRaw();
	const DXGI_FORMAT imageFormat = image->GetDesc().Format;

	const D3D12_CPU_DESCRIPTOR_HANDLE imageViewHandle = AllocateView();

	switch (_viewType)
	{
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_SRV:
	{
		// TODO: Assert heap type

		const D3D12_SHADER_RESOURCE_VIEW_DESC desc{
			.Format						= imageFormat,
			.ViewDimension				= D3D12_SRV_DIMENSION_TEXTURE2D,
			.Shader4ComponentMapping	= D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
			.Texture2D{ 
				.MipLevels				= 0
			}
		};

		device->CreateShaderResourceView(image, &desc, imageViewHandle);

		break;
	}
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_UAV:
	{
		// TODO: Assert heap type

		const D3D12_UNORDERED_ACCESS_VIEW_DESC desc{
			.Format			= imageFormat,
			.ViewDimension	= D3D12_UAV_DIMENSION_TEXTURE2D,
			.Texture2D{ 
				.MipSlice	= 0 
			}
		};
		device->CreateUnorderedAccessView(image, nullptr, &desc, imageViewHandle);

		break;
	}
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_RTV:
	{
		// TODO: Assert heap type

		const D3D12_RENDER_TARGET_VIEW_DESC desc{
			.Format			= imageFormat,
			.ViewDimension	= D3D12_RTV_DIMENSION_TEXTURE2D,
			.Texture2D{
				.MipSlice	= 0
			}
		};

		device->CreateRenderTargetView(image, &desc, imageViewHandle);

		break;
	}
	case IImageView::Type::HOUNOU_IMAGE_VIEW_TYPE_DSV:
	{
		// TODO: Assert heap type

		const D3D12_DEPTH_STENCIL_VIEW_DESC desc{
			.Format			= imageFormat,
			.ViewDimension	= D3D12_DSV_DIMENSION_TEXTURE2D,
			.Texture2D{
				.MipSlice	= 0 
			}
		};

		device->CreateDepthStencilView(image, &desc, imageViewHandle);
		break;
	}
	default:
	{
		// TODO: Assert view type
		break;
	}
	}

	DX12ImageView* imageView = new DX12ImageView();
	imageView->m_ImageViewHandle = imageViewHandle;
	return imageView;
}

IBufferView* DX12ResourceAllocator::AllocateBufferView(IDevice* _device, IBuffer* _buffer, IBufferView::Type _viewType)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();
	ID3D12Resource* const buffer = _buffer->CastToDX12()->GetRaw();

	const D3D12_CPU_DESCRIPTOR_HANDLE bufferViewHandle = AllocateView();

	switch (_viewType)
	{
	case IBufferView::Type::HOUNOU_IMAGE_VIEW_TYPE_CBV:
	{
		// TODO: Assert heap type

		const D3D12_CONSTANT_BUFFER_VIEW_DESC desc{
			.BufferLocation = buffer->GetGPUVirtualAddress(),
			.SizeInBytes	= static_cast<UINT>(buffer->GetDesc().Width)
		};

		device->CreateConstantBufferView(&desc, bufferViewHandle);

		break;
	}
	case IBufferView::Type::HOUNOU_IMAGE_VIEW_TYPE_SRV:
	{
		// TODO: Assert heap type

		const D3D12_SHADER_RESOURCE_VIEW_DESC desc{
			.Format						= DXGI_FORMAT_UNKNOWN,
			.ViewDimension				= D3D12_SRV_DIMENSION_BUFFER,
			.Shader4ComponentMapping	= D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
			.Buffer{
				.FirstElement			= 0,
				.NumElements			= static_cast<UINT>(buffer->GetDesc().Width / _buffer->GetStride()),
				.StructureByteStride	= static_cast<UINT>(_buffer->GetStride())
			}
		};
		device->CreateShaderResourceView(buffer, &desc, bufferViewHandle);

		break;
	}
	case IBufferView::Type::HOUNOU_IMAGE_VIEW_TYPE_UAV:
	{
		// TODO: Assert heap type

		const D3D12_UNORDERED_ACCESS_VIEW_DESC desc{
			.Format						= DXGI_FORMAT_UNKNOWN,
			.ViewDimension				= D3D12_UAV_DIMENSION_BUFFER,
			.Buffer{
				.FirstElement			= 0,
				.NumElements			= static_cast<UINT>(buffer->GetDesc().Width / _buffer->GetStride()),
				.StructureByteStride	= static_cast<UINT>(_buffer->GetStride())
			}
		};
		device->CreateUnorderedAccessView(buffer, nullptr, &desc, bufferViewHandle);

		break;
	}
	default:
	{
		// TODO: Assert view type
		break;
	}
	}

	DX12BufferView* bufferView = new DX12BufferView();
	bufferView->m_BufferViewHandle = bufferViewHandle;
	return bufferView;
}

ISampler* DX12ResourceAllocator::AllocateSampler(IDevice* _device)
{
	ID3D12Device* const device = _device->CastToDX12()->GetRaw();

	const D3D12_CPU_DESCRIPTOR_HANDLE samplerViewHandle = AllocateView();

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

	device->CreateSampler(&samplerDesc, samplerViewHandle);

	DX12Sampler* sampler = new DX12Sampler();
	sampler->m_SamplerHandle = samplerViewHandle;
	return sampler;
}

void DX12ResourceAllocator::FreeImageView(IDevice* _device, IImageView* _view)
{
	FreeView(_view->CastToDX12()->GetRaw());
	delete _view;
}

void DX12ResourceAllocator::FreeBufferView(IDevice* _device, IBufferView* _view)
{
	FreeView(_view->CastToDX12()->GetRaw());
	delete _view;
}

void DX12ResourceAllocator::FreeSampler(IDevice* _device, ISampler* _view)
{
	FreeView(_view->CastToDX12()->GetRaw());
	delete _view;
}

D3D12_CPU_DESCRIPTOR_HANDLE DX12ResourceAllocator::AllocateView()
{
	uint32_t index;
	if (!p_FreeSlots.empty())
	{
		index = p_FreeSlots.back();
		p_FreeSlots.pop_back();
	}
	else
	{
		// Assert capacity
		index = p_ViewAllocations++;
	}

	D3D12_CPU_DESCRIPTOR_HANDLE viewHandle = p_ViewHeap->GetCPUDescriptorHandleForHeapStart();
	viewHandle.ptr += p_ViewStride * index;

	return viewHandle;
}

void DX12ResourceAllocator::FreeView(D3D12_CPU_DESCRIPTOR_HANDLE _handle)
{
	const D3D12_CPU_DESCRIPTOR_HANDLE start = p_ViewHeap->GetCPUDescriptorHandleForHeapStart();
	p_FreeSlots.push_back(static_cast<uint32_t>((_handle.ptr - start.ptr) / p_ViewStride));
}