#ifndef HONOU_RHI_IDEVICE_H
#define HONOU_RHI_IDEVICE_H

class VKDevice;
class DX12Device;
class OGLDevice;

class IInstance;
class IQueue;
class IBindingGroupAllocator;
class IResourceAllocator;

class IDevice
{
public:
	virtual ~IDevice() = default;

	virtual void CreateDevice(IInstance* _instance) = 0;
	virtual void DestroyDevice() = 0;

	virtual void WaitIdle() = 0;

	void SetGraphicsQueue(IQueue* _queue) { m_GraphicsQueueRef = _queue; }
	IQueue* GetGraphicsQueue() const { return m_GraphicsQueueRef; }

	IBindingGroupAllocator* GetBindingGroupDefaultAllocator() const { return p_BindingGroupDefaultAllocator; }

	IResourceAllocator* GetRTVDefaultAllocator() const { return p_RTVDefaultAllocator; }
	IResourceAllocator* GetDSVDefaultAllocator() const { return p_DSVDefaultAllocator; }
	IResourceAllocator* GetResourceDefaultAllocator() const { return p_ResourceDefaultAllocator; }
	IResourceAllocator* GetSamplerDefaultAllocator() const { return p_SamplerDefaultAllocator; }

	virtual VKDevice* const CastToVK() { return nullptr; }
	virtual DX12Device* CastToDX12() { return nullptr; }
	virtual OGLDevice* CastToOGL() { return nullptr; }

protected:

	IBindingGroupAllocator* p_BindingGroupDefaultAllocator = nullptr;

	IResourceAllocator* p_RTVDefaultAllocator = nullptr;
	IResourceAllocator* p_DSVDefaultAllocator = nullptr;
	IResourceAllocator* p_ResourceDefaultAllocator = nullptr;
	IResourceAllocator* p_SamplerDefaultAllocator = nullptr;

private:

	IQueue* m_GraphicsQueueRef = nullptr;
};

#endif //HONOU_RHI_IDEVICE_H