// Shadow map vertex shader
cbuffer WorldParams : register(b0)
{
    matrix World;
    matrix LightViewProj;
}

// Vertex input
struct VS_INPUT
{
    float3 Position : POSITION;
};

// Vertex output
struct VS_OUTPUT
{
    float4 Position : SV_Position;
    float4 DepthPosition : TEXCOORD0;
};

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    
    // Transform to light space
    float4 worldPos = mul(float4(input.Position, 1.0f), World);
    output.Position = mul(worldPos, LightViewProj);
    output.DepthPosition = output.Position;
    
    return output;
}
