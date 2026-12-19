#include <VKRHI/VKFence.h>

#include <VKRHI/VKInstance.h>
#include <VKRHI/VKDevice.h>

void VKFence::CreateFence(IDevice* _device)
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	const VkSemaphoreTypeCreateInfo semaphoreTypeCI{
		.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO,
		.semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE,
		.initialValue = 0
	};

	const VkSemaphoreCreateInfo semaphoreCI{
		.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
		.pNext = &semaphoreTypeCI
	};

	vkCreateSemaphore(lDevice, &semaphoreCI, nullptr, &m_Semaphore);
}

void VKFence::DestroyFence(IDevice* _device)
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();
	vkDestroySemaphore(lDevice, m_Semaphore, nullptr);
}

void VKFence::SetName(IDevice* _device, const char* _name)
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	const VkDebugUtilsObjectNameInfoEXT objectNameInfo{
		.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
		.objectType = VK_OBJECT_TYPE_SEMAPHORE,
		.objectHandle = reinterpret_cast<uint64_t>(m_Semaphore),
		.pObjectName = _name
	};

	Hounou::Internal::vkSetDebugUtilsObjectNameEXT(lDevice, &objectNameInfo);
}

void VKFence::SignalGPU(IDevice* _device, uint64_t _value)
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	const VkSemaphoreSignalInfo semaphoreSignalInfo{
		.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SIGNAL_INFO,
		.semaphore = m_Semaphore, 
		.value = _value
	};

	vkSignalSemaphore(lDevice, &semaphoreSignalInfo);
}

void VKFence::WaitCPU(IDevice* _device, uint64_t _value)
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	uint64_t completedValue = GetCompletedValue(_device);

	if (completedValue >= _value)
		return;

	const VkSemaphoreWaitInfo semaphoreWaitInfo{
		.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO,
		.semaphoreCount = 1, 
		.pSemaphores = &m_Semaphore,
		.pValues = &_value
	};

	const VkResult result = vkWaitSemaphores(lDevice, &semaphoreWaitInfo, UINT64_MAX);
}

uint64_t VKFence::GetCompletedValue(IDevice* _device)
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();

	uint64_t completedValue = 0;
	vkGetSemaphoreCounterValue(lDevice, m_Semaphore, &completedValue);

	return completedValue;
}