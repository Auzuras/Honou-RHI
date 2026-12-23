#ifndef HONOU_RHI_IPIPELINE_H
#define HONOU_RHI_IPIPELINE_H

class VKPipeline;
class DX12Pipeline;
class OGLPipeline;

class IDevice;
class IShaderModule;

#include <span>

class IPipeline
{
public:

	enum class ShaderStage : int8_t
	{
		HOUNOU_SHADER_STAGE_VERTEX,
		HOUNOU_SHADER_STAGE_FRAGMENT,
		HOUNOU_SHADER_STAGE_ALL,
	};

	struct Binding
	{
		uint32_t slot	= 0ul;
		uint32_t count	= 1ul;
		ShaderStage shaderStage = ShaderStage::HOUNOU_SHADER_STAGE_ALL;
	};

	struct BindingSpaceDescription
	{
		std::span<const Binding> Bindings = {};
	};

	struct LayoutDescription
	{
		std::span<BindingSpaceDescription> BindingSpaces = {};

		uint32_t    pushConstantSize = 0;
		ShaderStage pushConstantShaderStage = ShaderStage::HOUNOU_SHADER_STAGE_ALL;
	};
	
	struct ShaderDescription
	{
		IShaderModule* shader = nullptr;
		const char* entryPoint = "main";
	};

	struct GraphicsDescription
	{
		BindingSpaceDescription Bindings;

		ShaderDescription vertexShader;
		ShaderDescription fragmentShader;
	};

	struct ComputeDescription
	{
		BindingSpaceDescription Bindings;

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

	PipelineType p_PipelineType = PipelineType::HOUNOU_PIPELINE_TYPE_GRAPHICS;
};

#endif //HONOU_RHI_IPIPELINE_H