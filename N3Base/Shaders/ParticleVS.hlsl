cbuffer EffectConstants : register(b0)
{
    matrix World;
    matrix View;
    matrix Projection;
    float4 Color;
    float4 Parameters;  // x: time, y: intensity, z: speed, w: reserved
};

struct VS_INPUT
{
    float3 Position : POSITION;
    float2 Size     : SIZE;
    float4 Color    : COLOR;
    float2 TexCoord : TEXCOORD;
};

struct VS_OUTPUT
{
    float4 Position : SV_POSITION;
    float2 Size     : SIZE;
    float4 Color    : COLOR;
    float2 TexCoord : TEXCOORD;
};

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    
    // Transform position
    float4 worldPos = mul(float4(input.Position, 1.0f), World);
    float4 viewPos = mul(worldPos, View);
    output.Position = mul(viewPos, Projection);
    
    // Pass through other attributes
    output.Size = input.Size;
    output.Color = input.Color * Color;
    output.TexCoord = input.TexCoord;
    
    return output;
}
