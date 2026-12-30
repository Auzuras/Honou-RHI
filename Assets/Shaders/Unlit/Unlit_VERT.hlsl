struct ModelCB
{
    float4x4 model;
};

#ifdef VULKAN
[[vk::push_constant]]
ConstantBuffer<ModelCB> modelCB;
#else
ConstantBuffer<ModelCB> modelCB : register(b0, space0);
#endif

cbuffer CameraUBO : register(b0, space1)
{
    float4x4 view;
    float4x4 projection;
    float4x4 viewProjection;

    float4 cameraPosition;
};

struct VertexShaderInput
{
    float3 Position     :   POSITION;
    float3 Normal       :   NORMAL;
    float2 TexCoords    :   TEXCOORD;
};

struct VertexShaderOutput
{
    float4 Position     :   SV_Position;
    float2 TexCoords    :   TEXCOORD;
};

VertexShaderOutput main(VertexShaderInput IN)
{
    VertexShaderOutput OUT;

    OUT.TexCoords = IN.TexCoords;

    float4 worldPos = mul(modelCB.model, float4(IN.Position, 1.0f));    
    OUT.Position = mul(viewProjection, worldPos);

    return OUT;
}