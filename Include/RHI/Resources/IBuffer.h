#ifndef HONOU_RHI_IBUFFER_H
#define HONOU_RHI_IBUFFER_H

#include <cstdint>

class VKBuffer;
class DX12Buffer;
class OGLBuffer;

class IDevice;

class IBuffer
{
public:

	enum class Layout : uint64_t
	{
		UNDEFINED
	};

	enum class Usage : uint64_t
	{
		USAGE_NONE,
		USAGE_VERTEX_BUFFER = 0,
		USAGE_INDEX_BUFFER = 1,
		USAGE_UNIFORM_BUFFER = 2,
		USAGE_TRANSFER_SRC = 3,
		USAGE_TRANSFER_DST = 4
	};

	struct Description
	{
		Usage usage		=	Usage::USAGE_NONE;
		size_t size		=	0;
		size_t stride	=	0;
		void* data		=	nullptr;
	};

	virtual ~IBuffer() = default;

	virtual void CreateBuffer(IDevice* _device, const Description& _description) = 0;
	virtual void DestroyBuffer(IDevice* _device) = 0;

	virtual void SetName(IDevice* _device, const char* _name) = 0;

	virtual void UpdateBufferMemory(IDevice* _device, void* _data, size_t _size) = 0;

	virtual VKBuffer* const CastToVK() { return nullptr; }
	virtual DX12Buffer* CastToDX12() { return nullptr; }
	virtual OGLBuffer* CastToOGL() { return nullptr; }

	size_t GetSize() const { return p_Description.size; }
	size_t GetStride() const { return p_Description.stride; }

protected:

	Description p_Description{};
};

#endif //HONOU_RHI_IBUFFER_H
