// Constant Buffer for transformation matrices
cbuffer TransformBuffer : register(b0)
{
    matrix World;
    matrix View;
    matrix Projection;
};

// Input vertex structure
struct VS_INPUT
{
    float3 Position : POSITION;
    float3 Normal   : NORMAL;
    float2 TexCoord : TEXCOORD0;
    float4 Color    : COLOR0;
};

// Output vertex structure
struct VS_OUTPUT
{
    float4 Position     : SV_POSITION;
    float3 WorldPos     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float4 Color        : COLOR0;
};

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    
    // Transform position to world space
    float4 worldPos = mul(float4(input.Position, 1.0f), World);
    output.WorldPos = worldPos.xyz;
    
    // Transform position to clip space
    output.Position = mul(worldPos, View);
    output.Position = mul(output.Position, Projection);
    
    // Transform normal to world space
    output.Normal = mul(input.Normal, (float3x3)World);
    output.Normal = normalize(output.Normal);
    
    output.TexCoord = input.TexCoord;
    output.Color = input.Color;
    
    return output;
}
