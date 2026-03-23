cbuffer UIConstants : register(b0)
{
    matrix Transform;
};

struct VS_INPUT
{
    float3 Position : POSITION;
    float2 TexCoord : TEXCOORD;
    float4 Color    : COLOR;
};

struct VS_OUTPUT
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD;
    float4 Color    : COLOR;
};

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    
    // Transform position
    output.Position = mul(float4(input.Position, 1.0f), Transform);
    
    // Pass through texture coordinates and color
    output.TexCoord = input.TexCoord;
    output.Color = input.Color;
    
    return output;
}
