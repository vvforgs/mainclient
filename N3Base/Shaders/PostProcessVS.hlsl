// Post-process vertex shader for full-screen triangle
struct VS_OUTPUT
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD0;
};

VS_OUTPUT main(uint VertexID : SV_VertexID)
{
    VS_OUTPUT output;
    
    // Generate full-screen triangle with a single draw call
    // Using vertex ID to generate positions and texture coordinates
    output.TexCoord = float2((VertexID << 1) & 2, VertexID & 2);
    output.Position = float4(output.TexCoord * float2(2, -2) + float2(-1, 1), 0, 1);
    
    return output;
}
