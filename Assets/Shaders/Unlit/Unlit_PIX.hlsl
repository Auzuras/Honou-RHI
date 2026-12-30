Texture2D albedoTexture         :   register(t0, space2);
Texture2D emissiveTexture       :   register(t1, space2);
SamplerState linearSampler      :   register(s2, space2);

struct PixelShaderInput
{
    float4 Position     :   SV_Position;
    float2 TexCoords    :   TEXCOORD;
};

float4 main(PixelShaderInput IN) : SV_Target
{
    return albedoTexture.Sample(linearSampler, IN.TexCoords) + emissiveTexture.Sample(linearSampler, IN.TexCoords);
}
