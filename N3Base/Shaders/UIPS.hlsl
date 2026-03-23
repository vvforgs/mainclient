Texture2D UITexture : register(t0);
SamplerState UISampler : register(s0);

struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD;
    float4 Color    : COLOR;
};

float4 main(PS_INPUT input) : SV_Target
{
    float4 texColor = UITexture.Sample(UISampler, input.TexCoord);
    return texColor * input.Color;
}
