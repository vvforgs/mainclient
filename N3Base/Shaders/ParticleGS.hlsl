cbuffer EffectConstants : register(b0)
{
    matrix World;
    matrix View;
    matrix Projection;
    float4 Color;
    float4 Parameters;  // x: time, y: intensity, z: speed, w: reserved
};

struct GS_INPUT
{
    float4 Position : SV_POSITION;
    float2 Size     : SIZE;
    float4 Color    : COLOR;
    float2 TexCoord : TEXCOORD;
};

struct GS_OUTPUT
{
    float4 Position : SV_POSITION;
    float4 Color    : COLOR;
    float2 TexCoord : TEXCOORD;
};

[maxvertexcount(4)]
void main(point GS_INPUT input[1], inout TriangleStream<GS_OUTPUT> output)
{
    float3 up = float3(0.0f, 1.0f, 0.0f);
    float3 look = -normalize(mul(float4(0.0f, 0.0f, 1.0f, 0.0f), View).xyz);
    float3 right = normalize(cross(up, look));
    
    float halfWidth = input[0].Size.x * 0.5f;
    float halfHeight = input[0].Size.y * 0.5f;
    
    float4 v[4];
    v[0] = float4(input[0].Position.xyz - halfWidth * right - halfHeight * up, 1.0f);
    v[1] = float4(input[0].Position.xyz + halfWidth * right - halfHeight * up, 1.0f);
    v[2] = float4(input[0].Position.xyz - halfWidth * right + halfHeight * up, 1.0f);
    v[3] = float4(input[0].Position.xyz + halfWidth * right + halfHeight * up, 1.0f);
    
    float2 texCoord[4] = 
    {
        float2(0.0f, 1.0f),
        float2(1.0f, 1.0f),
        float2(0.0f, 0.0f),
        float2(1.0f, 0.0f)
    };
    
    GS_OUTPUT element;
    element.Color = input[0].Color;
    
    [unroll]
    for(int i = 0; i < 4; ++i)
    {
        element.Position = mul(v[i], Projection);
        element.TexCoord = texCoord[i];
        output.Append(element);
    }
}
