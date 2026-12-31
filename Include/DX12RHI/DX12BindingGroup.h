#ifndef HONOU_RHI_DX12BINDINGGROUP_H
#define HONOU_RHI_DX12BINDINGGROUP_H

#include <RHI/IBindingGroup.h>

#include <wrl.h>
#include <d3d12.h>
#include <vector>

class DX12DescriptorAllocator;

class DX12BindingGroup : public IBindingGroup
{
public:
	~DX12BindingGroup() override final = default;

	void CreateBindingGroup(IDevice* _device, IPipeline* _pipeline, uint32_t _set) override final;
	void DestroyBindingGroup(IDevice* _device) override final;

	void Update(IDevice* _device, IBufferView* _bufferView, uint32_t _binding, bool _storage = false) const override final;
	void Update(IDevice* _device, IImageView* _imageView, uint32_t _binding, bool _storage = false) const override final;
	void Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const override final;

	VKBindingGroup* CastToVK() override final { return nullptr; }
	DX12BindingGroup* CastToDX12() override final { return this; }
	OGLBindingGroup* CastToOGL() override final { return nullptr; }

	D3D12_GPU_DESCRIPTOR_HANDLE GetResourcesHandle() const { return m_ResourcesGPUHandleStart; }
	D3D12_GPU_DESCRIPTOR_HANDLE GetSamplersHandle() const { return m_SamplersGPUHandleStart; }

private:

	friend class DX12BindingGroupAllocator;

	D3D12_CPU_DESCRIPTOR_HANDLE m_ResourcesCPUHandleStart = {};
	D3D12_GPU_DESCRIPTOR_HANDLE m_ResourcesGPUHandleStart = {};
	
	D3D12_CPU_DESCRIPTOR_HANDLE m_SamplersCPUHandleStart = {};
	D3D12_GPU_DESCRIPTOR_HANDLE m_SamplersGPUHandleStart = {};
};

#endif // HONOU_RHI_DX12BINDINGGROUP_H