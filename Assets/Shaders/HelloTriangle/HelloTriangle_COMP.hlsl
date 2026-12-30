RWTexture2D<float4> image : register(u0, space0);

static const float2 positions[3] =
{
    float2( 0.0, -0.5),
    float2( 0.5,  0.5),
    float2(-0.5,  0.5)
};

static const float3 colors[3] =
{
    float3(1.0, 0.0, 0.0),
    float3(0.0, 1.0, 0.0),
    float3(0.0, 0.0, 1.0)
};

float D()
{
    return (positions[1].y - positions[2].y) * (positions[0].x - positions[2].x)
         + (positions[2].x - positions[1].x) * (positions[0].y - positions[2].y);
}

float Lambda0(float d, float x, float y)
{
    return ((positions[1].y - positions[2].y) * (x - positions[2].x)
          + (positions[2].x - positions[1].x) * (y - positions[2].y)) / d;
}

float Lambda1(float d, float x, float y)
{
    return ((positions[2].y - positions[0].y) * (x - positions[2].x)
          + (positions[0].x - positions[2].x) * (y - positions[2].y)) / d;
}

float Lambda2(float lambda0, float lambda1)
{
    return 1.0 - lambda0 - lambda1;
}

float3 SampleColor(float lambda0, float lambda1, float lambda2)
{
    return lambda0 * colors[0]
         + lambda1 * colors[1]
         + lambda2 * colors[2];
}

bool IsInTriangle(float lambda0, float lambda1, float lambda2)
{
    return lambda0 >= 0.0
        && lambda1 >= 0.0
        && lambda2 >= 0.0;
}

[numthreads(16, 16, 1)]
void main(uint3 dispatchThreadID : SV_DispatchThreadID)
{
    uint2 textCoord = dispatchThreadID.xy;

    uint width, height;
    image.GetDimensions(width, height);

    if (textCoord.x >= width || textCoord.y >= height)
        return;

    float2 p = (float2(textCoord) + 0.5) / float2(width, height);
    p = p * 2.0 - 1.0;

    float d = D();

    float lambda0 = Lambda0(d, p.x, p.y);
    float lambda1 = Lambda1(d, p.x, p.y);
    float lambda2 = Lambda2(lambda0, lambda1);

    if (!IsInTriangle(lambda0, lambda1, lambda2))
    {
        image[textCoord] = float4(0.3, 0.0, 0.0, 1.0);
        return;
    }

    image[textCoord] = float4(SampleColor(lambda0, lambda1, lambda2), 1.0);
}