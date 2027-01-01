#ifndef HONOU_RHI_IPIPELINE_H
#define HONOU_RHI_IPIPELINE_H

class VKPipeline;
class DX12Pipeline;
class OGLPipeline;

class IDevice;
class IShaderModule;

#include <vector>

class IPipeline
{
public:

	enum class ShaderStage : int8_t
	{
		HOUNOU_SHADER_STAGE_VERTEX,
		HOUNOU_SHADER_STAGE_FRAGMENT,
		HOUNOU_SHADER_STAGE_COMPUTE,
		HOUNOU_SHADER_STAGE_ALL
	};

	enum class BindingType : int8_t
	{
		HOUNOU_BINDING_TYPE_TEXTURE_SRV,
		HOUNOU_BINDING_TYPE_TEXTURE_UAV,
		HOUNOU_BINDING_TYPE_UNIFORM_BUFFER,
		HOUNOU_BINDING_TYPE_SAMPLER,
	};

	struct Binding
	{
		uint32_t count				=	1ul;
		BindingType type			=	BindingType::HOUNOU_BINDING_TYPE_UNIFORM_BUFFER;
		ShaderStage shaderStage		=	ShaderStage::HOUNOU_SHADER_STAGE_ALL;
	};

	struct BindingGroup
	{
		std::initializer_list<Binding> bindings;
	};

	struct PushConstant
	{
		uint32_t offset = 0;
		uint32_t size = 0;
		ShaderStage shaderStage;
	};

	struct ShaderDescription
	{
		IShaderModule* shader = nullptr;
		const char* entryPoint = "main";
	};

	struct GraphicsDescription
	{
		std::vector<PushConstant> pushConstants;
		std::initializer_list<BindingGroup> bindingGroups;

		ShaderDescription vertexShader;
		ShaderDescription fragmentShader;
	};

	struct ComputeDescription
	{
		std::vector<PushConstant> pushConstants;
		std::initializer_list<BindingGroup> bindingGroups;

		ShaderDescription computeShader;
	};

	enum class PipelineType
	{
		HOUNOU_PIPELINE_TYPE_GRAPHICS	=	0,
		HOUNOU_PIPELINE_TYPE_COMPUTE	=	1,
	};

	virtual ~IPipeline() = default;

	virtual void CreatePipeline(IDevice* _device, const GraphicsDescription& _pipelineDescription) = 0;
	virtual void CreatePipeline(IDevice* _device, const ComputeDescription& _pipelineDescription) = 0;
	virtual void DestroyPipeline(IDevice* _device) = 0;

	PipelineType GetPipelineType() { return p_PipelineType; }

	virtual VKPipeline* CastToVK() { return nullptr; }
	virtual DX12Pipeline* CastToDX12() { return nullptr; }
	virtual OGLPipeline* CastToOGL() { return nullptr; }

protected:

	virtual bool CreatePipelineBindingGroupsLayout(IDevice* _device, const std::vector<PushConstant>& _pushConstants,const std::initializer_list<BindingGroup>& _bindingGroups) = 0;

protected:

	PipelineType p_PipelineType = PipelineType::HOUNOU_PIPELINE_TYPE_GRAPHICS;
};

#endif //HONOU_RHI_IPIPELINE_H