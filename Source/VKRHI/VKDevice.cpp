#include <VKRHI/VKDevice.h>

#include <VKRHI/VKInstance.h>
#include <VKRHI/Allocators/VKBindingGroupAllocator.h>

void VKDevice::CreateDevice(IInstance* _instance)
{
	const VkInstance instance = _instance->CastToVK()->GetRaw();

	uint32_t deviceCount{ 0 };
	vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
	std::vector<VkPhysicalDevice> devices(deviceCount);
	vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

	const uint32_t selectedDevice = SelectBestDevice(devices);
	m_PhysicalDevice = devices[selectedDevice];

	uint32_t queueFamilyCount{ 0 };
	vkGetPhysicalDeviceQueueFamilyProperties(m_PhysicalDevice, &queueFamilyCount, nullptr);
	std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
	vkGetPhysicalDeviceQueueFamilyProperties(m_PhysicalDevice, &queueFamilyCount, queueFamilies.data());

	uint32_t queueFamily{ 0 };
	for (size_t i = 0; i < queueFamilyCount; ++i)
	{
		if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
		{
			queueFamily = i;
			break;
		}
	}

	std::vector<float> priorities(1, 1.0f);
	VkDeviceQueueCreateInfo queueCI{
		.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
		.queueFamilyIndex = queueFamily,
		.queueCount = 1,
		.pQueuePriorities = priorities.data()
	};

	const std::vector<const char*> deviceExtensions{ VK_KHR_SWAPCHAIN_EXTENSION_NAME };

	VkPhysicalDeviceVulkan12Features enabledVk12Features{
		.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
		.descriptorIndexing = true,
		.shaderSampledImageArrayNonUniformIndexing = true,
		.descriptorBindingVariableDescriptorCount = true,
		.runtimeDescriptorArray = true,
		.timelineSemaphore = true,
		.bufferDeviceAddress = true
	};

	const VkPhysicalDeviceVulkan13Features enabledVk13Features{
		.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
		.pNext = &enabledVk12Features,
		.synchronization2 = true,
		.dynamicRendering = true
	};

	const VkPhysicalDeviceFeatures enabledVk10Features{
		.geometryShader = VK_TRUE,
		.samplerAnisotropy = VK_TRUE
	};

	VkDeviceCreateInfo deviceCI{
		.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
		.pNext = &enabledVk13Features,
		.queueCreateInfoCount = 1,
		.pQueueCreateInfos = &queueCI,
		.enabledExtensionCount = 1,
		.ppEnabledExtensionNames = deviceExtensions.data(),
		.pEnabledFeatures = &enabledVk10Features
	};

	VkResult result = vkCreateDevice(m_PhysicalDevice, &deviceCI, nullptr, &m_LogicalDevice);

	p_BindingGroupDefaultAllocator = new VKBindingGroupAllocator();
	p_BindingGroupDefaultAllocator->CreateBindingGroupAllocator(this);
}

void VKDevice::DestroyDevice()
{
	p_BindingGroupDefaultAllocator->DestroyBindingGroupAllocator(this);
	delete p_BindingGroupDefaultAllocator;

	vkDestroyDevice(m_LogicalDevice, nullptr);
}

void VKDevice::WaitIdle()
{
	vkDeviceWaitIdle(m_LogicalDevice);
}

uint32_t VKDevice::SelectBestDevice(const std::vector<VkPhysicalDevice>& devices)
{
	// TODO: The method
	//const size_t deviceCount = devices.size();

	//VkPhysicalDeviceProperties2 deviceProperties{
	//	.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,
	//};

	//for (size_t i = 0; i < deviceCount; ++i)
	//{
	//	vkGetPhysicalDeviceProperties2(devices[0], &deviceProperties);
	//}

	return 0;
}