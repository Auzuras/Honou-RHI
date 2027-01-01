#include <VKRHI/RHI/VKRenderHardware.h>

#include <VKRHI/VKInstance.h>
#include <VKRHI/VKDevice.h>

#include <VKRHI/VKSwapChain.h>
#include <VKRHI/VKQueue.h>
#include <VKRHI/VKFence.h>
#include <VKRHI/VKPipeline.h>
#include <VKRHI/VKShaderModule.h>
#include <VKRHI/VKBindingGroup.h>

#include <VKRHI/Allocators/VKCommandAllocator.h>
#include <VKRHI/Allocators/VKBindingGroupAllocator.h>

#include <VKRHI/Resources/VKImage.h>
#include <VKRHI/Resources/VKImageView.h>
#include <VKRHI/Resources/VKBuffer.h>
#include <VKRHI/Resources/VKBufferView.h>
#include <VKRHI/Resources/VKSampler.h>

IInstance* VKRenderHardware::CreateInstance()
{
	IInstance* instance = new VKInstance();
	instance->CreateInstance();
	return instance;
}

void VKRenderHardware::DestroyInstance(IInstance* _instance)
{
	_instance->DestroyInstance();
	delete _instance;
}

IDevice* VKRenderHardware::CreateDevice(IInstance* const _instance)
{
	IDevice* device = new VKDevice();
	device->CreateDevice(_instance);
	return device;
}

void VKRenderHardware::DestroyDevice(IDevice* _device)
{
	_device->DestroyDevice();
	delete _device;
}

ISwapChain* VKRenderHardware::CreateSwapChain(IInstance* const _instance, IDevice* const _device, const ISwapChain::Description& _description)
{
	ISwapChain* swapChain = new VKSwapChain();
	swapChain->CreateSwapChain(_instance, _device, _description);
	return swapChain;
}

void VKRenderHardware::DestroySwapChain(IInstance* const _instance, IDevice* const _device, ISwapChain* _swapChain)
{
	_swapChain->DestroySwapChain(_instance, _device);
	delete _swapChain;
}

IQueue* VKRenderHardware::CreateQueue(IDevice* const _device, IQueue::Type _queueType)
{
	IQueue* queue = new VKQueue();
	queue->CreateQueue(_device, _queueType);
	return queue;
}

void VKRenderHardware::DestroyQueue(IDevice* const _device, IQueue* _queue)
{
	_queue->DestroyQueue(_device);
	delete _queue;
}

IFence* VKRenderHardware::CreateFence(IDevice* const _device)
{
	IFence* fence = new VKFence();
	fence->CreateFence(_device);
	return fence;
}

void VKRenderHardware::DestroyFence(IDevice* const _device, IFence* _fence)
{
	_fence->DestroyFence(_device);
	delete _fence;
}

IPipeline* VKRenderHardware::CreatePipeline(IDevice* const _device, const IPipeline::GraphicsDescription& _description)
{
	IPipeline* pipeline = new VKPipeline();
	pipeline->CreatePipeline(_device, _description);
	return pipeline;
}

IPipeline* VKRenderHardware::CreatePipeline(IDevice* const _device, const IPipeline::ComputeDescription& _description)
{
	IPipeline* pipeline = new VKPipeline();
	pipeline->CreatePipeline(_device, _description);
	return pipeline;
}

void VKRenderHardware::DestroyPipeline(IDevice* const _device, IPipeline* _pipeline)
{
	_pipeline->DestroyPipeline(_device);
	delete _pipeline;
}

IShaderModule* VKRenderHardware::CreateShaderModule(IDevice* const _device, const std::vector<char>& _data)
{
	IShaderModule* shaderModule = new VKShaderModule();
	shaderModule->CreateShaderModule(_device, _data);
	return shaderModule;
}

void VKRenderHardware::DestroyShaderModule(IDevice* const _device, IShaderModule* _shaderModule)
{
	_shaderModule->DestroyShaderModule(_device);
	delete _shaderModule;
}

IBindingGroup* VKRenderHardware::CreateBindingGroup(IDevice* const _device, IPipeline* const _pipeline, uint32_t _set)
{
	IBindingGroup* bindingGroup = new VKBindingGroup();
	bindingGroup->CreateBindingGroup(_device, _pipeline, _set);
	return bindingGroup;
}

void VKRenderHardware::DestroyBindingGroup(IDevice* const _device, IBindingGroup* _bindingGroup)
{
	_bindingGroup->DestroyBindingGroup(_device);
	delete _bindingGroup;
}

ICommandAllocator* VKRenderHardware::CreateCommandAllocator(IDevice* const _device)
{
	ICommandAllocator* commandAllocator = new VKCommandAllocator();
	commandAllocator->CreateCommandAllocator(_device);
	return commandAllocator;
}

void VKRenderHardware::DestroyCommandAllocator(IDevice* const _device, ICommandAllocator* _commandAllocator)
{
	_commandAllocator->DestroyCommandAllocator(_device);
	delete _commandAllocator;
}

IImage* VKRenderHardware::CreateImage(IDevice* const _device, const IImage::Description& _description)
{
	IImage* image = new VKImage();
	image->CreateImage(_device, _description);
	return image;
}

void VKRenderHardware::DestroyImage(IDevice* const _device, IImage* _image)
{
	_image->DestroyImage(_device);
	delete _image;
}

IImageView* VKRenderHardware::CreateImageView(IDevice* const _device, IImage* const _image, IImageView::Type _viewType)
{
	IImageView* imageView = new VKImageView();
	imageView->CreateImageView(_device, _image, _viewType);
	return imageView;
}

void VKRenderHardware::DestroyImageView(IDevice* const _device, IImageView* _imageView)
{
	_imageView->DestroyImageView(_device);
	delete _imageView;
}

IBuffer* VKRenderHardware::CreateBuffer(IDevice* const _device, const IBuffer::Description& _description)
{
	IBuffer* const buffer = new VKBuffer();
	buffer->CreateBuffer(_device, _description);
	return buffer;
}

void VKRenderHardware::DestroyBuffer(IDevice* const _device, IBuffer* _buffer)
{
	_buffer->DestroyBuffer(_device);
	delete _buffer;
}

IBufferView* VKRenderHardware::CreateBufferView(IDevice* const _device, IBuffer* const _buffer, IBufferView::Type _viewType)
{
	IBufferView* bufferView = new VKBufferView();
	bufferView->CreateBufferView(_device, _buffer, _viewType);
	return bufferView;
}

void VKRenderHardware::DestroyBufferView(IDevice* const _device, IBufferView* _bufferView)
{
	_bufferView->DestroyBufferView(_device);
	delete _bufferView;
}

ISampler* VKRenderHardware::CreateSampler(IDevice* const _device, const ISampler::Description& _description)
{
	ISampler* sampler = new VKSampler();
	sampler->CreateSampler(_device, _description);
	return sampler;
}

void VKRenderHardware::DestroySampler(IDevice* const _device, ISampler* _sampler)
{
	_sampler->DestroySampler(_device);
	delete _sampler;
}