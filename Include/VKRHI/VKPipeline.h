#ifndef HONOU_RHI_VKPIPELINE_H
#define HONOU_RHI_VKPIPELINE_H

#include <RHI/IPipeline.h>

#include <vulkan/vulkan.h>
#include <array>
#include <vector>

class VKPipeline : public IPipeline
{
public:
	~VKPipeline() override final = default;

	void CreatePipeline(IDevice* _device, const GraphicsDescription& _pipelineDescription) override final;
	void CreatePipeline(IDevice* _device, const ComputeDescription& _pipelineDescription) override final;
	void DestroyPipeline(IDevice* _device) override final;

	VkPipeline GetRaw() const { return m_Pipeline; }
	VkPipelineLayout GetLayout() const { return m_PipelineLayout; }
	VkDescriptorSetLayout GetDescriptorLayout(size_t _set) const { return m_DescriptorSetLayouts[_set]; }

	VKPipeline* CastToVK() override final { return this; }
	DX12Pipeline* CastToDX12() override final { return nullptr; }
	OGLPipeline* CastToOGL() override final { return nullptr; }

protected:

	bool CreatePipelineBindingGroupsLayout(IDevice* _device, const std::vector<PushConstant>& _pushConstants, const std::initializer_list<BindingGroup>& _bindingGroups) override final;

private:

	std::vector<VkDescriptorSetLayout> m_DescriptorSetLayouts = {};
	VkPipelineLayout m_PipelineLayout = VK_NULL_HANDLE;
	VkPipeline m_Pipeline = VK_NULL_HANDLE;
};

#endif //HONOU_RHI_VKPIPELINE_H