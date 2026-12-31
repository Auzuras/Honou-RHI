#ifndef HONOU_RHI_IBINDINGGROUP_H
#define HONOU_RHI_IBINDINGGROUP_H

class VKBindingGroup;
class DX12BindingGroup;
class OGLBindingGroup;

class IDevice;
class IPipeline;
class IBufferView;
class IImageView;
class ISampler;

#include <cstdint>

class IBindingGroup
{
public:
	virtual ~IBindingGroup() = default;

	virtual void CreateBindingGroup(IDevice* _device, IPipeline* _pipeline, uint32_t _set) = 0;
	virtual void DestroyBindingGroup(IDevice* _device) = 0;;

	virtual void Update(IDevice* _device, IBufferView* _bufferView, uint32_t _binding, bool _storage = false) const = 0;
	virtual void Update(IDevice* _device, IImageView* _imageView, uint32_t _binding, bool _storage = false) const = 0;
	virtual void Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const = 0;

	virtual VKBindingGroup* CastToVK() { return nullptr; }
	virtual DX12BindingGroup* CastToDX12() { return nullptr; }
	virtual OGLBindingGroup* CastToOGL() { return nullptr; }

protected:

	uint32_t p_ResourcesCount = 0ul;
	uint32_t p_SamplersCount = 0ul;
};

#endif //HONOU_RHI_IBINDINGGROUP_H
