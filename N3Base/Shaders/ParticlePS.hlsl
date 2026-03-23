Texture2D ParticleTexture : register(t0);
SamplerState ParticleSampler : register(s0);

struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float4 Color    : COLOR;
    float2 TexCoord : TEXCOORD;
};

float4 main(PS_INPUT input) : SV_Target
{
    float4 texColor = ParticleTexture.Sample(ParticleSampler, input.TexCoord);
    return texColor * input.Color;
}
