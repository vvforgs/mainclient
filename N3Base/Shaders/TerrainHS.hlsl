#include "Common.hlsli"

// Constant Buffer for tessellation factors
cbuffer cbTessellation : register(b0)
{
    float g_MinDistance;
    float g_MaxDistance;
    float g_MinTessFactor;
    float g_MaxTessFactor;
    float g_TerrainHeightScale;
    float3 padding;
}

// Input control point
struct HS_INPUT
{
    float3 Position     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float2 TexCoord1    : TEXCOORD1;
    float4 Color        : COLOR;
};

// Output control point
struct HS_CONTROL_POINT
{
    float3 Position     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float2 TexCoord1    : TEXCOORD1;
    float4 Color        : COLOR;
};

// Output patch constant data
struct HS_CONSTANT_DATA_OUTPUT
{
    float EdgeTessFactor[4]    : SV_TessFactor;
    float InsideTessFactor[2]  : SV_InsideTessFactor;
};

// Calculate tessellation factor based on distance
float CalculateTessFactor(float3 p)
{
    float d = distance(p, g_CameraPosition.xyz);
    float s = saturate((d - g_MinDistance) / (g_MaxDistance - g_MinDistance));
    return lerp(g_MaxTessFactor, g_MinTessFactor, s);
}

// Patch Constant Function
HS_CONSTANT_DATA_OUTPUT CalcHSPatchConstants(
    InputPatch<HS_INPUT, 4> ip,
    uint PatchID : SV_PrimitiveID)
{
    HS_CONSTANT_DATA_OUTPUT Output;
    
    // Calculate tessellation factors for edges
    float3 e0 = 0.5f * (ip[0].Position + ip[1].Position);
    float3 e1 = 0.5f * (ip[1].Position + ip[2].Position);
    float3 e2 = 0.5f * (ip[2].Position + ip[3].Position);
    float3 e3 = 0.5f * (ip[3].Position + ip[0].Position);
    
    Output.EdgeTessFactor[0] = CalculateTessFactor(e0);
    Output.EdgeTessFactor[1] = CalculateTessFactor(e1);
    Output.EdgeTessFactor[2] = CalculateTessFactor(e2);
    Output.EdgeTessFactor[3] = CalculateTessFactor(e3);
    
    // Calculate tessellation factors for inside
    float3 center = 0.25f * (ip[0].Position + ip[1].Position + 
                            ip[2].Position + ip[3].Position);
    float insideTess = CalculateTessFactor(center);
    
    Output.InsideTessFactor[0] = insideTess;
    Output.InsideTessFactor[1] = insideTess;
    
    return Output;
}

[domain("quad")]
[partitioning("fractional_even")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(4)]
[patchconstantfunc("CalcHSPatchConstants")]
HS_CONTROL_POINT main(
    InputPatch<HS_INPUT, 4> ip,
    uint i : SV_OutputControlPointID,
    uint PatchID : SV_PrimitiveID)
{
    HS_CONTROL_POINT Output;
    
    // Simply pass through control points
    Output.Position = ip[i].Position;
    Output.Normal = ip[i].Normal;
    Output.TexCoord = ip[i].TexCoord;
    Output.TexCoord1 = ip[i].TexCoord1;
    Output.Color = ip[i].Color;
    
    return Output;
}
