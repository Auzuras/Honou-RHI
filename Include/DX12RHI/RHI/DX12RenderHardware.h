#ifndef HONOU_RHI_DX12_RENDER_HARDWARE_H
#define HONOU_RHI_DX12_RENDER_HARDWARE_H

#include <RHI/RHI/IRenderHardware.h>

class DX12RenderHardware : public IRenderHardware
{
public:
	~DX12RenderHardware() override final = default;

	IInstance* CreateInstance() override final;
	void DestroyInstance(IInstance* _instance) override final;

	IDevice* CreateDevice(IInstance* const _instance) override final;
	void DestroyDevice(IDevice* _device) override final;

	ISwapChain* CreateSwapChain(IInstance* const _instance, IDevice* const _device, const ISwapChain::Description& _description) override final;
	void DestroySwapChain(IInstance* const _instance, IDevice* const _device, ISwapChain* _swapChain) override final;

	IQueue* CreateQueue(IDevice* const _device, IQueue::Type _queueType) override final;
	void DestroyQueue(IDevice* const _device, IQueue* _queue) override final;

	IFence* CreateFence(IDevice* const _device) override final;
	void DestroyFence(IDevice* const _device, IFence* _fence) override final;

	IPipeline* CreatePipeline(IDevice* const _device, const IPipeline::GraphicsDescription& _description) override final;
	IPipeline* CreatePipeline(IDevice* const _device, const IPipeline::ComputeDescription& _description) override final;
	void DestroyPipeline(IDevice* const _device, IPipeline* _pipeline) override final;

	IShaderModule* CreateShaderModule(IDevice* const _device, const std::vector<char>& _data) override final;
	void DestroyShaderModule(IDevice* const _device, IShaderModule* _shaderModule) override final;

	IBindingGroup* CreateBindingGroup(IDevice* const _device, IPipeline* const _pipeline, uint32_t _set) override final;
	void DestroyBindingGroup(IDevice* const _device, IBindingGroup* _bindingGroup) override final;

	ICommandAllocator* CreateCommandAllocator(IDevice* const _device) override final;
	void DestroyCommandAllocator(IDevice* const _device, ICommandAllocator* _commandAllocator) override final;

	IImage* CreateImage(IDevice* const _device, const IImage::Description& _description) override final;
	void DestroyImage(IDevice* const _device, IImage* _image) override final;

	IImageView* CreateImageView(IDevice* const _device, IImage* const _image, IImageView::Type _viewType) override final;
	void DestroyImageView(IDevice* const _device, IImageView* _imageView) override final;

	IBuffer* CreateBuffer(IDevice* const _device, const IBuffer::Description& _description) override final;
	void DestroyBuffer(IDevice* const _device, IBuffer* _buffer) override final;

	IBufferView* CreateBufferView(IDevice* const _device, IBuffer* const _buffer, IBufferView::Type _viewType) override final;
	void DestroyBufferView(IDevice* const _device, IBufferView* _bufferView) override final;

	ISampler* CreateSampler(IDevice* const _device, const ISampler::Description& _description) override final;
	void DestroySampler(IDevice* const _device, ISampler* _sampler) override final;
};

#endif //HONOU_RHI_DX12_RENDER_HARDWARE_H
