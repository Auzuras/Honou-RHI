#include <DX12RHI/RHI/DX12RenderHardware.h>

#include <DX12RHI/DX12Instance.h>
#include <DX12RHI/DX12Device.h>

#include <DX12RHI/DX12SwapChain.h>
#include <DX12RHI/DX12Queue.h>
#include <DX12RHI/DX12Fence.h>
#include <DX12RHI/DX12Pipeline.h>
#include <DX12RHI/DX12ShaderModule.h>
#include <DX12RHI/DX12BindingGroup.h>

#include <DX12RHI/Allocators/DX12CommandAllocator.h>
#include <DX12RHI/Allocators/DX12BindingGroupAllocator.h>

#include <DX12RHI/Resources/DX12Image.h>
#include <DX12RHI/Resources/DX12ImageView.h>
#include <DX12RHI/Resources/DX12Buffer.h>
#include <DX12RHI/Resources/DX12BufferView.h>
#include <DX12RHI/Resources/DX12Sampler.h>

IInstance* DX12RenderHardware::CreateInstance()
{
	IInstance* instance = new DX12Instance();
	instance->CreateInstance();
	return instance;
}

void DX12RenderHardware::DestroyInstance(IInstance* _instance)
{
	_instance->DestroyInstance();
	delete _instance;
}

IDevice* DX12RenderHardware::CreateDevice(IInstance* const _instance)
{
	IDevice* device = new DX12Device();
	device->CreateDevice(_instance);
	return device;
}

void DX12RenderHardware::DestroyDevice(IDevice* _device)
{
	_device->DestroyDevice();
	delete _device;
}

ISwapChain* DX12RenderHardware::CreateSwapChain(IInstance* const _instance, IDevice* const _device, const ISwapChain::Description& _description)
{
	ISwapChain* swapChain = new DX12SwapChain();
	swapChain->CreateSwapChain(_instance, _device, _description);
	return swapChain;
}

void DX12RenderHardware::DestroySwapChain(IInstance* const _instance, IDevice* const _device, ISwapChain* _swapChain)
{
	_swapChain->DestroySwapChain(_instance, _device);
	delete _swapChain;
}

IQueue* DX12RenderHardware::CreateQueue(IDevice* const _device, IQueue::Type _queueType)
{
	IQueue* queue = new DX12Queue();
	queue->CreateQueue(_device, _queueType);
	return queue;
}

void DX12RenderHardware::DestroyQueue(IDevice* const _device, IQueue* _queue)
{
	_queue->DestroyQueue(_device);
	delete _queue;
}

IFence* DX12RenderHardware::CreateFence(IDevice* const _device)
{
	IFence* fence = new DX12Fence();
	fence->CreateFence(_device);
	return fence;
}

void DX12RenderHardware::DestroyFence(IDevice* const _device, IFence* _fence)
{
	_fence->DestroyFence(_device);
	delete _fence;
}

IPipeline* DX12RenderHardware::CreatePipeline(IDevice* const _device, const IPipeline::GraphicsDescription& _description)
{
	IPipeline* pipeline = new DX12Pipeline();
	pipeline->CreatePipeline(_device, _description);
	return pipeline;
}

IPipeline* DX12RenderHardware::CreatePipeline(IDevice* const _device, const IPipeline::ComputeDescription& _description)
{
	IPipeline* pipeline = new DX12Pipeline();
	pipeline->CreatePipeline(_device, _description);
	return pipeline;
}

void DX12RenderHardware::DestroyPipeline(IDevice* const _device, IPipeline* _pipeline)
{
	_pipeline->DestroyPipeline(_device);
	delete _pipeline;
}

IShaderModule* DX12RenderHardware::CreateShaderModule(IDevice* const _device, const std::vector<char>& _data)
{
	IShaderModule* shaderModule = new DX12ShaderModule();
	shaderModule->CreateShaderModule(_device, _data);
	return shaderModule;
}

void DX12RenderHardware::DestroyShaderModule(IDevice* const _device, IShaderModule* _shaderModule)
{
	_shaderModule->DestroyShaderModule(_device);
	delete _shaderModule;
}

IBindingGroup* DX12RenderHardware::CreateBindingGroup(IDevice* const _device, IPipeline* const _pipeline, uint32_t _set)
{
	IBindingGroup* bindingGroup = new DX12BindingGroup();
	bindingGroup->CreateBindingGroup(_device, _pipeline, _set);
	return bindingGroup;
}

void DX12RenderHardware::DestroyBindingGroup(IDevice* const _device, IBindingGroup* _bindingGroup)
{
	_bindingGroup->DestroyBindingGroup(_device);
	delete _bindingGroup;
}

ICommandAllocator* DX12RenderHardware::CreateCommandAllocator(IDevice* const _device)
{
	ICommandAllocator* commandAllocator = new DX12CommandAllocator();
	commandAllocator->CreateCommandAllocator(_device);
	return commandAllocator;
}

void DX12RenderHardware::DestroyCommandAllocator(IDevice* const _device, ICommandAllocator* _commandAllocator)
{
	_commandAllocator->DestroyCommandAllocator(_device);
	delete _commandAllocator;
}

IImage* DX12RenderHardware::CreateImage(IDevice* const _device, const IImage::Description& _description)
{
	IImage* image = new DX12Image();
	image->CreateImage(_device, _description);
	return image;
}

void DX12RenderHardware::DestroyImage(IDevice* const _device, IImage* _image)
{
	_image->DestroyImage(_device);
	delete _image;
}

IImageView* DX12RenderHardware::CreateImageView(IDevice* const _device, IImage* const _image, IImageView::Type _viewType)
{
	IImageView* imageView = new DX12ImageView();
	imageView->CreateImageView(_device, _image, _viewType);
	return imageView;
}

void DX12RenderHardware::DestroyImageView(IDevice* const _device, IImageView* _imageView)
{
	_imageView->DestroyImageView(_device);
	delete _imageView;
}

IBuffer* DX12RenderHardware::CreateBuffer(IDevice* const _device, const IBuffer::Description& _description)
{
	IBuffer* const buffer = new DX12Buffer();
	buffer->CreateBuffer(_device, _description);
	return buffer;
}

void DX12RenderHardware::DestroyBuffer(IDevice* const _device, IBuffer* _buffer)
{
	_buffer->DestroyBuffer(_device);
	delete _buffer;
}

IBufferView* DX12RenderHardware::CreateBufferView(IDevice* const _device, IBuffer* const _buffer, IBufferView::Type _viewType)
{
	IBufferView* bufferView = new DX12BufferView();
	bufferView->CreateBufferView(_device, _buffer, _viewType);
	return bufferView;
}

void DX12RenderHardware::DestroyBufferView(IDevice* const _device, IBufferView* _bufferView)
{
	_bufferView->DestroyBufferView(_device);
	delete _bufferView;
}

ISampler* DX12RenderHardware::CreateSampler(IDevice* const _device, const ISampler::Description& _description)
{
	ISampler* sampler = new DX12Sampler();
	sampler->CreateSampler(_device, _description);
	return sampler;
}

void DX12RenderHardware::DestroySampler(IDevice* const _device, ISampler* _sampler)
{
	_sampler->DestroySampler(_device);
	delete _sampler;
}