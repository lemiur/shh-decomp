// MaterialVertexThreeUV.hlsli -- the vertex layout of the lit materials that blend several texture layers
// (M_DRNMWBRDF, M_DTNMWBT, M_LMASKNM, M_LMASKNMWBRDF, M_LMASKSKIN, M_TTNM): Material.hlsli's tangent-frame vertex with
// two more UV sets (TEXCOORD1 and TEXCOORD2, transformed by mUVBias[1] and mUVBias[2]), which reach the pixel shader
// packed in TEXCOORD1. The lightmap coordinates come from TEXCOORD3, and the interpolators after TEXCOORD0 move up
// one register. Everything else is the framework's (Material.hlsli).
#include "Material.hlsli"

struct VS_INPUT_THREEUV
{
	float4 position : POSITION;
	float4 normal : NORMAL;
	float4 lightDir : NORMAL1;
	float4 lightColour : COLOR1;
	float2 lightmapCoord : TEXCOORD3;
	float4 blendWeights : BLENDWEIGHT;
	float4 blendIndices : BLENDINDICES;
	float4 binormal : BINORMAL;
	float4 tangent : TANGENT;
	float2 texCoord : TEXCOORD0;
	float2 texCoord1 : TEXCOORD1;
	float2 texCoord2 : TEXCOORD2;
	float4 colour : COLOR0;
};

struct VS_OUTPUT_THREEUV
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD5;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD6;
	float4 lightColour : COLOR1;
	float2 texCoord : TEXCOORD0;
	float4 texCoord1 : TEXCOORD1;
	float4 normal : TEXCOORD2;
	float4 binormal : TEXCOORD3;
	float3 tangent : TEXCOORD4;
};

struct VS_OUTPUT_THREEUV_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD5;
	float4 colour : COLOR0;
	float4 texCoord : TEXCOORD0;
	float4 texCoord1 : TEXCOORD1;
	float4 normal : TEXCOORD2;
	float4 binormal : TEXCOORD3;
	float3 tangent : TEXCOORD4;
};

void TransformVertex(VS_INPUT_THREEUV input, uniform int geometry, out float4 position, out float4 worldPos,
	out float3 normal, out float3 binormal, out float3 tangent)
{
	normal = UnpackNormal(input.normal);
	binormal = UnpackNormal(input.binormal);
	tangent = UnpackNormal(input.tangent);
	if (geometry == GEOMETRY_DYNAMIC)
	{
		worldPos = float4(mul(input.position, mWorld), 1);
		position = mul(input.position, mWorldViewProj);
		normal = mul(normal, (float3x3)mWorld);
		binormal = mul(binormal, (float3x3)mWorld);
		tangent = mul(tangent, (float3x3)mWorld);
	}
	else if (geometry == GEOMETRY_SKINNED)
	{
		float4x3 skinning = transpose(SkinningMatrix(input.blendWeights, input.blendIndices));
		normal = mul(normal, (float3x3)skinning);
		binormal = mul(binormal, (float3x3)skinning);
		tangent = mul(tangent, (float3x3)skinning);
		worldPos = float4(mul(input.position, skinning), 1);
		position = mul(worldPos, mWorldViewProj);
	}
	else
	{
		worldPos = input.position;
		position = mul(input.position, mWorldViewProj);
	}
}

VS_OUTPUT_THREEUV VertexLitThreeUV(VS_INPUT_THREEUV input, uniform int geometry)
{
	VS_OUTPUT_THREEUV output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord1.xy = TransformUV(input.texCoord1, mUVBias[1]);
	output.texCoord1.zw = TransformUV(input.texCoord2, mUVBias[2]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
	output.colour = input.colour;
	if (geometry == GEOMETRY_STATIC)
	{
		output.lightDir = float4(UnpackNormal(input.lightDir), input.lightDir.w / 255);
		output.lightColour = float4(input.lightColour.rgb * 2, input.lightColour.a);
	}
	else
	{
		output.lightDir = float4(normal, 1);
		output.lightColour = float4(AmbientCube(normal), 1);
	}
	return output;
}

VS_OUTPUT_THREEUV_LM VertexLightmappedThreeUV(VS_INPUT_THREEUV input, uniform int geometry)
{
	VS_OUTPUT_THREEUV_LM output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord1.xy = TransformUV(input.texCoord1, mUVBias[1]);
	output.texCoord1.zw = TransformUV(input.texCoord2, mUVBias[2]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
	output.colour = input.colour;
	output.texCoord.zw = input.lightmapCoord;
	return output;
}

#define VS_LIT_THREEUV(name, geometry) \
	VS_OUTPUT_THREEUV name(VS_INPUT_THREEUV input) { return VertexLitThreeUV(input, geometry); }
#define VS_LIGHTMAPPED_THREEUV(name, geometry) \
	VS_OUTPUT_THREEUV_LM name(VS_INPUT_THREEUV input) { return VertexLightmappedThreeUV(input, geometry); }

// The pixel side of the layout. texCoord carries the first UV set and, lightmapped, the lightmap coordinates;
// texCoord1 the second and third UV sets.
struct PS_INPUT
{
	float3 worldPos : TEXCOORD5;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD6;
	half4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	float4 texCoord1 : TEXCOORD1;
	half4 normal : TEXCOORD2;
	half4 binormal : TEXCOORD3;
	half3 tangent : TEXCOORD4;
};
