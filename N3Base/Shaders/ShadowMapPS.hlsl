// Shadow map pixel shader
struct PS_INPUT
{
    float4 Position : SV_Position;
    float4 DepthPosition : TEXCOORD0;
};

float4 main(PS_INPUT input) : SV_Target
{
    // Output depth
    float depth = input.DepthPosition.z / input.DepthPosition.w;
    return float4(depth, 0.0f, 0.0f, 1.0f);
}
