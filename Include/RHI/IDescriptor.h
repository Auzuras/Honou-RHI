#ifndef HONOU_RHI_IDESCRIPTOR_H
#define HONOU_RHI_IDESCRIPTOR_H

class VKDescriptor;
class DX12Descriptor;
class OGLDescriptor;

class IDevice;
class IBufferView;
class IImageView;
class ISampler;

#include <cstdint>

class IDescriptor
{
public:
	virtual ~IDescriptor() = default;

	virtual void Update(IDevice* _device, IBufferView* _bufferView, uint32_t _binding, bool _storage = false) const = 0;
	virtual void Update(IDevice* _device, IImageView* _imageView, uint32_t _binding, bool _storage = false) const = 0;
	virtual void Update(IDevice* _device, ISampler* _sampler, uint32_t _binding) const = 0;

	virtual VKDescriptor* CastToVK() { return nullptr; }
	virtual DX12Descriptor* CastToDX12() { return nullptr; }
	virtual OGLDescriptor* CastToOGL() { return nullptr; }
};

#endif //HONOU_RHI_IDESCRIPTOR_H
