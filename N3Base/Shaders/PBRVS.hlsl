// PBR vertex shader
cbuffer WorldParams : register(b0)
{
    matrix World;
    matrix View;
    matrix Projection;
}

// Vertex input
struct VS_INPUT
{
    float3 Position : POSITION;
    float3 Normal : NORMAL;
    float2 TexCoord : TEXCOORD0;
    float3 Tangent : TANGENT;
    float3 Bitangent : BITANGENT;
};

// Vertex output
struct VS_OUTPUT
{
    float4 Position : SV_Position;
    float3 WorldPos : POSITION;
    float3 Normal : NORMAL;
    float2 TexCoord : TEXCOORD0;
    float3 Tangent : TANGENT;
    float3 Bitangent : BITANGENT;
};

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    
    // Calculate position
    float4 worldPos = mul(float4(input.Position, 1.0f), World);
    output.WorldPos = worldPos.xyz;
    output.Position = mul(worldPos, mul(View, Projection));
    
    // Transform normal and tangent space
    output.Normal = normalize(mul(input.Normal, (float3x3)World));
    output.Tangent = normalize(mul(input.Tangent, (float3x3)World));
    output.Bitangent = normalize(mul(input.Bitangent, (float3x3)World));
    
    // Pass through texture coordinates
    output.TexCoord = input.TexCoord;
    
    return output;
}
