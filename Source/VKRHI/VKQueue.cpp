#include <VKRHI/VKQueue.h>

#include <VKRHI/VKDevice.h>
#include <VKRHI/VKCommandBuffer.h>
#include <VKRHI/VKFence.h>

#include <vector>

void VKQueue::CreateQueue(IDevice* _device, Type _queueType)
{
	const VkDevice lDevice = _device->CastToVK()->GetLogicalDevice();
	const VkPhysicalDevice pDevice = _device->CastToVK()->GetPhysicalDevice();

	_device->SetGraphicsQueue(this);

	Families families = VKQueue::GetQueueFamilies(pDevice);

	vkGetDeviceQueue(lDevice, 0, 0, &m_Queue);
}

void VKQueue::DestroyQueue(IDevice* _device)
{}

void VKQueue::SubmitCommandBuffer(std::span<ICommandBuffer*> _commandBuffers, std::span<const SyncPoint> _waitPoints, std::span<const SyncPoint> _signalPoints)
{
	std::vector<VkSemaphoreSubmitInfo> waitPointsInfo(_waitPoints.size());
	for (size_t i = 0; i < waitPointsInfo.size(); ++i)
	{
		waitPointsInfo[i].sType			=	VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
		waitPointsInfo[i].semaphore		=	_waitPoints[i].fence->CastToVK()->GetRaw();
		waitPointsInfo[i].value			=	_waitPoints[i].fenceValue;
		waitPointsInfo[i].stageMask		=	VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
	}

	std::vector<VkCommandBufferSubmitInfo> cmdBuffersInfo(_commandBuffers.size());
	for (size_t i = 0; i < cmdBuffersInfo.size(); ++i)
	{
		cmdBuffersInfo[i].sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
		cmdBuffersInfo[i].commandBuffer = _commandBuffers[i]->CastToVK()->GetRaw();
	}

	std::vector<VkSemaphoreSubmitInfo> signalPointsInfo(_signalPoints.size());
	for (size_t i = 0; i < signalPointsInfo.size(); ++i)
	{
		signalPointsInfo[i].sType		=	VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
		signalPointsInfo[i].semaphore	=	_signalPoints[i].fence->CastToVK()->GetRaw();
		signalPointsInfo[i].value		=	_signalPoints[i].fenceValue;
		signalPointsInfo[i].stageMask	=	VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
	}

	const VkSubmitInfo2 submitInfo{
		.sType						=	VK_STRUCTURE_TYPE_SUBMIT_INFO_2,

		.waitSemaphoreInfoCount		=	static_cast<uint32_t>(waitPointsInfo.size()),
		.pWaitSemaphoreInfos		=	waitPointsInfo.data(),

		.commandBufferInfoCount		=	static_cast<uint32_t>(cmdBuffersInfo.size()),
		.pCommandBufferInfos		=	cmdBuffersInfo.data(),

		.signalSemaphoreInfoCount	=	static_cast<uint32_t>(signalPointsInfo.size()),
		.pSignalSemaphoreInfos		=	signalPointsInfo.data()
	};

	vkQueueSubmit2(m_Queue, 1, &submitInfo, VK_NULL_HANDLE);
}

void VKQueue::WaitIdle()
{
	vkQueueWaitIdle(m_Queue);
}

VKQueue::Families VKQueue::GetQueueFamilies(VkPhysicalDevice _physicalDevice)
{
	Families families{};

	uint32_t queueFamilyCount = 0;
	vkGetPhysicalDeviceQueueFamilyProperties(_physicalDevice, &queueFamilyCount, nullptr);

	std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
	vkGetPhysicalDeviceQueueFamilyProperties(_physicalDevice, &queueFamilyCount, queueFamilies.data());

	const size_t familySize = queueFamilies.size();
	for (size_t i = 0; i < familySize; ++i)
	{
		const VkQueueFamilyProperties& queueFamily = queueFamilies[i];

		if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
		{
			families.graphicsFamily = i;
			families.graphicsQueueCount = queueFamily.queueCount;
		}
		else if (queueFamily.queueFlags & VK_QUEUE_COMPUTE_BIT)
		{
			families.computeFamily = i;
			families.computeQueueCount = queueFamily.queueCount;
		}
		else if (queueFamily.queueFlags & VK_QUEUE_TRANSFER_BIT)
		{ 
			families.transferFamily = i;
			families.transferQueueCount = queueFamily.queueCount;
		}
	}

	return families;
}