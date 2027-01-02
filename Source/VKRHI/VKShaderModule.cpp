#include <VKRHI/VKShaderModule.h>

#include <Config/Config.h>

#include <VKRHI/VKDevice.h>

void VKShaderModule::CreateShaderModule(IDevice* _device, const std::vector<char>& _data)
{
	const VkDevice ldevice = _device->CastToVK()->GetLogicalDevice();

	VkShaderModuleCreateInfo shaderModuleCI{
		.sType		=	VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
		.codeSize	=	_data.size(),
		.pCode		=	reinterpret_cast<const uint32_t*>(_data.data())
	};

	const VkResult result = vkCreateShaderModule(ldevice, &shaderModuleCI, nullptr, &m_ShaderModule);
	HOUNOU_ASSERT(result == VK_SUCCESS, L"Failed to create shader module!");

	HOUNOU_INFO(Vulkan, L"Shader module successfully created!", L"");
}

void VKShaderModule::DestroyShaderModule(IDevice* _device)
{
	const VkDevice ldevice = _device->CastToVK()->GetLogicalDevice();
	vkDestroyShaderModule(ldevice, m_ShaderModule, nullptr);

	HOUNOU_INFO(Vulkan, L"Shader module destroyed!", L"");
}