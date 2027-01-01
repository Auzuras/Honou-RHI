#ifndef HONOU_RHI_DX12PIPELINE_H
#define HONOU_RHI_DX12PIPELINE_H

#include <RHI/IPipeline.h>

#include <wrl.h>
#include <d3d12.h>

#include <vector>

class DX12Pipeline : public IPipeline
{
public:

	struct RootDescription
	{
		uint32_t resourcesCount = 0u;
		uint32_t samplerCount = 0u;
	};

	~DX12Pipeline() override final = default;

	void CreatePipeline(IDevice* _device, const GraphicsDescription& _pipelineDescription) override final;
	void CreatePipeline(IDevice* _device, const ComputeDescription& _pipelineDescription) override final;
	void DestroyPipeline(IDevice* _device) override final;

	ID3D12PipelineState* const GetRaw() { return m_Pipeline.Get(); }
	ID3D12RootSignature* const GetLayout() { return m_PipelineLayout.Get(); }
	RootDescription GetRootParameter(size_t _set) const { return m_RootParameters[_set]; }

	VKPipeline* CastToVK() override final { return nullptr; }
	DX12Pipeline* CastToDX12() override final { return this; }
	OGLPipeline* CastToOGL() override final { return nullptr; }

protected:

	bool CreatePipelineBindingGroupsLayout(IDevice* _device, const std::vector<PushConstant>& _pushConstants, const std::initializer_list<BindingGroup>& _bindingGroups) override final;

private:

	std::vector<RootDescription> m_RootParameters = {};

	Microsoft::WRL::ComPtr<ID3D12PipelineState> m_Pipeline = nullptr;
	Microsoft::WRL::ComPtr<ID3D12RootSignature> m_PipelineLayout = nullptr;
};

#endif //HONOU_RHI_DX12PIPELINE_H