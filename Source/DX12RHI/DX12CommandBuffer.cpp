#include <DX12RHI/DX12CommandBuffer.h>

#include <DX12RHI/Allocators/DX12CommandAllocator.h>

#include <DX12RHI/DX12Instance.h>
#include <DX12RHI/DX12Device.h>
#include <DX12RHI/Resources/DX12Buffer.h>
#include <DX12RHI/Resources/DX12Image.h>
#include <DX12RHI/Resources/DX12ImageView.h>
#include <DX12RHI/DX12Pipeline.h>
#include <DX12RHI/Allocators/DX12BindingGroupAllocator.h>
#include <DX12RHI/DX12BindingGroup.h>

D3D12_RESOURCE_STATES ToDX12Layout(IImage::Layout _layout)
{
	switch (_layout)
	{
	default:
	case IImage::Layout::UNDEFINED:					return D3D12_RESOURCE_STATE_COMMON;
	case IImage::Layout::COLOR_OPTIMAL:				return D3D12_RESOURCE_STATE_RENDER_TARGET;
	case IImage::Layout::DEPTH_OPTIMAL:				return D3D12_RESOURCE_STATE_DEPTH_WRITE;
	case IImage::Layout::DEPTH_STENCIL_OPTIMAL:		return D3D12_RESOURCE_STATE_DEPTH_WRITE;
	case IImage::Layout::SHADER_READ:				return D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
	case IImage::Layout::UNORDERED_ACCESS:			return D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
	case IImage::Layout::TRANSFER_SRC:				return D3D12_RESOURCE_STATE_COPY_SOURCE;
	case IImage::Layout::TRANSFER_DST:				return D3D12_RESOURCE_STATE_COPY_DEST;
	case IImage::Layout::PRESENT:					return D3D12_RESOURCE_STATE_PRESENT;
	}
}

void DX12CommandBuffer::Open() const
{
	m_Allocator->GetRaw()->Reset();
	m_CommandBuffer->Reset(m_Allocator->GetRaw(), nullptr);
}

void DX12CommandBuffer::Close() const
{
	m_CommandBuffer->Close();
}

void DX12CommandBuffer::Reset() const
{
	m_CommandBuffer->Reset(m_Allocator->GetRaw(), nullptr);
}

void DX12CommandBuffer::BeginRendering(IImageView* _renderTarget, IImageView* _depthTarget, uint32_t _width, uint32_t _height) const
{
	float clearColor[] = { 0.0f, 0.0f, 0.2f, 1.0f };

	D3D12_CPU_DESCRIPTOR_HANDLE rtv = _renderTarget->CastToDX12()->GetRaw();
	D3D12_CPU_DESCRIPTOR_HANDLE dsv = _depthTarget->CastToDX12()->GetRaw();

	m_CommandBuffer->OMSetRenderTargets(1, &rtv, FALSE, &dsv);
	m_CommandBuffer->ClearRenderTargetView(rtv, clearColor, 0, nullptr);
	m_CommandBuffer->ClearDepthStencilView(dsv, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);
}

void DX12CommandBuffer::EndRendering() const
{
	// No equivalent
}

void DX12CommandBuffer::BindPipeline(IPipeline* _pipeline) const
{
	ID3D12PipelineState* const pipeline = _pipeline->CastToDX12()->GetRaw();

	m_CommandBuffer->SetPipelineState(pipeline);
	m_CommandBuffer->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	switch (_pipeline->GetPipelineType())
	{
	case IPipeline::PipelineType::HOUNOU_PIPELINE_TYPE_GRAPHICS:
	default:
		m_CommandBuffer->SetGraphicsRootSignature(_pipeline->CastToDX12()->GetLayout());
		break;
	case IPipeline::PipelineType::HOUNOU_PIPELINE_TYPE_COMPUTE:
		m_CommandBuffer->SetComputeRootSignature(_pipeline->CastToDX12()->GetLayout());
	break;
	}
}

void DX12CommandBuffer::BindGlobalResources(IDevice* _device) const
{
	DX12BindingGroupAllocator* bgAlloc = _device->CastToDX12()->GetBindingGroupDefaultAllocator()->CastToDX12();
	
	ID3D12DescriptorHeap* heaps[] = {
		bgAlloc->GetResourcesHeap(),
		bgAlloc->GetSamplersHeap()
	};

	m_CommandBuffer->SetDescriptorHeaps(_countof(heaps), heaps);
}

void DX12CommandBuffer::SetViewport(float _width, float _height) const
{
	const D3D12_VIEWPORT viewport{
		.TopLeftX	=	0.f,
		.TopLeftY	=	0.f,
		.Width		=	_width,
		.Height		=	_height,
		.MinDepth	=	0.f,
		.MaxDepth	=	1.f
	};

	m_CommandBuffer->RSSetViewports(1, &viewport);
}

void DX12CommandBuffer::SetScissor(uint32_t _width, uint32_t _height) const
{
	const D3D12_RECT scissor{
		.left	=	0,
		.top	=	0,
		.right	=	static_cast<LONG>(_width),
		.bottom =	static_cast<LONG>(_height)
	};

	m_CommandBuffer->RSSetScissorRects(1, &scissor);
}

void DX12CommandBuffer::AddMemoryBarrier(IImage* _image, MemoryBarrierInfo _memoryBarrier) const
{
	DX12Image* dxImage = _image->CastToDX12();
	ID3D12Resource* const image = _image->CastToDX12()->GetRaw();

	if (dxImage->p_Layout == _memoryBarrier.imageLayout)
	{
		return;
	}

	const D3D12_RESOURCE_BARRIER barrier{
		.Type	=	D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
		.Flags	=	D3D12_RESOURCE_BARRIER_FLAG_NONE,
		.Transition{
			.pResource		=	image,
			.Subresource	=	D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,
			.StateBefore	=	ToDX12Layout(dxImage->p_Layout),
			.StateAfter		=	ToDX12Layout(_memoryBarrier.imageLayout)
		}
	};

	m_CommandBuffer->ResourceBarrier(1, &barrier);

	dxImage->p_Layout = _memoryBarrier.imageLayout;
}

void DX12CommandBuffer::Copy(IImage* _destination, IImage* _source) const
{
	ID3D12Resource* const dst = _destination->CastToDX12()->GetRaw();
	ID3D12Resource* const src = _source->CastToDX12()->GetRaw();

	const D3D12_TEXTURE_COPY_LOCATION dstLocation{
		.pResource			=	dst,
		.Type				=	D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
		.SubresourceIndex	=	0
	};

	const D3D12_TEXTURE_COPY_LOCATION srcLocation{
		.pResource			=	src,
		.Type				=	D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
		.SubresourceIndex	=	0
	};

	const D3D12_BOX sourceBox{
		0, 
		0, 
		0,
		std::min(_source->GetWidth(), _destination->GetWidth()),
		std::min(_source->GetHeight(), _destination->GetHeight()),
		1
	};

	m_CommandBuffer->CopyTextureRegion(&dstLocation, 0, 0, 0, &srcLocation, &sourceBox);
}

void DX12CommandBuffer::Copy(IImage* _destination, IBuffer* _source) const
{
	const D3D12_RESOURCE_DESC textDesc = _destination->CastToDX12()->GetRaw()->GetDesc();
	
	const uint32_t width = _destination->GetWidth();
	const uint32_t height = _destination->GetHeight();

	const D3D12_TEXTURE_COPY_LOCATION src{
		.pResource = _source->CastToDX12()->GetRaw(),
		.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT,
		.PlacedFootprint{
			.Offset = 0u,
			.Footprint{
				.Format = textDesc.Format,
				.Width = static_cast<UINT>(width),
				.Height = static_cast<UINT>(height),
				.Depth = 1,
				.RowPitch = static_cast<UINT>(width * 4),
			}
		}
	};
	
	const D3D12_TEXTURE_COPY_LOCATION dst{
		.pResource = _destination->CastToDX12()->GetRaw(),
		.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
		.SubresourceIndex = 0
	};
	
	m_CommandBuffer->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
}

void DX12CommandBuffer::Copy(IBuffer* _destination, IImage* _source) const
{

}

void DX12CommandBuffer::Copy(IBuffer* _destination, IBuffer* _source) const
{
	ID3D12Resource* const dst = _destination->CastToDX12()->GetRaw();
	ID3D12Resource* const src = _source->CastToDX12()->GetRaw();

	const UINT64 size = std::min(0, 0);

	m_CommandBuffer->CopyBufferRegion(dst, 0, src, 0, size);
}

void DX12CommandBuffer::BindVertexBuffer(IBuffer* const _vertexBuffer) const
{
	ID3D12Resource* const vertexBuffer = _vertexBuffer->CastToDX12()->GetRaw();

	const D3D12_VERTEX_BUFFER_VIEW vertexBufferView{
		.BufferLocation		=	vertexBuffer->GetGPUVirtualAddress(),
		.SizeInBytes		=	static_cast<UINT>(_vertexBuffer->GetSize()),
		.StrideInBytes		=	static_cast<UINT>(_vertexBuffer->GetStride())
	};

	m_CommandBuffer->IASetVertexBuffers(0, 1, &vertexBufferView);
}

void DX12CommandBuffer::BindIndexBuffer(IBuffer* const _indexBuffer) const
{
	ID3D12Resource* const indexBuffer = _indexBuffer->CastToDX12()->GetRaw();

	const D3D12_INDEX_BUFFER_VIEW indexBufferView{
		.BufferLocation		=	indexBuffer->GetGPUVirtualAddress(),
		.SizeInBytes		=	static_cast<UINT>(_indexBuffer->GetSize()),
		.Format				=	DXGI_FORMAT_R16_UINT
	};

	m_CommandBuffer->IASetIndexBuffer(&indexBufferView);
}

void DX12CommandBuffer::BindConstants(IPipeline* _pipeline, uint32_t _offset, uint32_t _size, void* _data) const
{
	switch (_pipeline->GetPipelineType())
	{
	case IPipeline::PipelineType::HOUNOU_PIPELINE_TYPE_GRAPHICS:
	default:
		m_CommandBuffer->SetGraphicsRoot32BitConstants(0, _size / sizeof(uint32_t), _data, 0);
		break;
	case IPipeline::PipelineType::HOUNOU_PIPELINE_TYPE_COMPUTE:
		m_CommandBuffer->SetComputeRoot32BitConstants(0, _size / sizeof(uint32_t), _data, 0);
		break;
	}
}

void DX12CommandBuffer::BindBindingGroup(IPipeline* _pipeline, IBindingGroup* _bindingGroup, uint32_t _index) const
{
	DX12BindingGroup* bindingGroup = _bindingGroup->CastToDX12();



	switch (_pipeline->GetPipelineType())
	{
	case IPipeline::PipelineType::HOUNOU_PIPELINE_TYPE_GRAPHICS:
	default:
		if (bindingGroup->GetResourcesHandle().ptr != 0)
		{
			m_CommandBuffer->SetGraphicsRootDescriptorTable(_index, bindingGroup->GetResourcesHandle());
		}

		if (bindingGroup->GetSamplersHandle().ptr != 0)
		{
			m_CommandBuffer->SetGraphicsRootDescriptorTable(_index + 1, bindingGroup->GetSamplersHandle());
		}
		break;
	case IPipeline::PipelineType::HOUNOU_PIPELINE_TYPE_COMPUTE:
		if (bindingGroup->GetResourcesHandle().ptr != 0)
		{
			m_CommandBuffer->SetComputeRootDescriptorTable(_index, bindingGroup->GetResourcesHandle());
		}

		if (bindingGroup->GetSamplersHandle().ptr != 0)
		{
			m_CommandBuffer->SetComputeRootDescriptorTable(_index + 1, bindingGroup->GetSamplersHandle());
		}
		break;
	}
}

void DX12CommandBuffer::Draw(uint32_t _vertexCount) const
{
	m_CommandBuffer->DrawInstanced(_vertexCount, 1, 0, 0);
}

void DX12CommandBuffer::DrawIndexed(uint32_t _indexCount) const
{
	m_CommandBuffer->DrawIndexedInstanced(_indexCount, 1, 0, 0, 0);
}

void DX12CommandBuffer::Dispatch(uint32_t _groupCountX, uint32_t _groupCountY, uint32_t _groupCountZ) const
{
	m_CommandBuffer->Dispatch(_groupCountX, _groupCountY, _groupCountZ);
}

void DX12CommandBuffer::DrawIndexedIndirect(IBuffer* _buffer, uint32_t _offset) const
{

}

void DX12CommandBuffer::DispatchIndirect(IBuffer* _buffer, uint32_t _offset) const
{

}

void DX12CommandBuffer::AddLabel(const char* _name, const std::array<float, 4>& _color) const
{
	//m_CommandBuffer->BeginEvent(0, _name, static_cast<UINT>(std::strlen(_name) + 1));
}

void DX12CommandBuffer::EndLabel() const
{
	//m_CommandBuffer->EndEvent();
}
