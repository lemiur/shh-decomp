// MaterialVertexDualUV.hlsli -- the vertex layout of the lit materials with two texture coordinate sets
// (M_DTNM, M_DTRCNM, M_LNM, M_LNMWBRDF): the second set (TEXCOORD1) goes through mUVBias[1] into texCoord.zw, so a
// lightmapped vertex reads its lightmap coordinates from TEXCOORD2 and passes them in TEXCOORD5, where an
// unlightmapped one passes its light direction. Everything else is the framework's (Material.hlsli).
#include "Material.hlsli"

struct VS_INPUT_DUALUV
{
	float4 position : POSITION;
	float4 normal : NORMAL;
	float4 lightDir : NORMAL1;
	float4 lightColour : COLOR1;
	float2 lightmapCoord : TEXCOORD2;
	float4 blendWeights : BLENDWEIGHT;
	float4 blendIndices : BLENDINDICES;
	float4 binormal : BINORMAL;
	float4 tangent : TANGENT;
	float2 texCoord : TEXCOORD0;
	float2 texCoord1 : TEXCOORD1;
	float4 colour : COLOR0;
};

struct VS_OUTPUT_DUALUV
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD4;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD5;
	float4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
	float4 binormal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
};

struct VS_OUTPUT_DUALUV_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD4;
	float4 colour : COLOR0;
	float2 lightmapCoord : TEXCOORD5;
	float4 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
	float4 binormal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
};

// Material.hlsli's TransformVertex for this input layout.
void TransformVertex(VS_INPUT_DUALUV input, uniform int geometry, out float4 position, out float4 worldPos,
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

VS_OUTPUT_DUALUV VertexLitDualUV(VS_INPUT_DUALUV input, uniform int geometry)
{
	VS_OUTPUT_DUALUV output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.zw = TransformUV(input.texCoord1, mUVBias[1]);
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

VS_OUTPUT_DUALUV_LM VertexLightmappedDualUV(VS_INPUT_DUALUV input, uniform int geometry)
{
	VS_OUTPUT_DUALUV_LM output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.zw = TransformUV(input.texCoord1, mUVBias[1]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
	output.colour = input.colour;
	output.lightmapCoord = input.lightmapCoord;
	return output;
}

// The pixel side of the layout. TEXCOORD5 is the light direction (half) in an unlightmapped pixel shader and the
// lightmap coordinates (full precision) in a lightmapped one, so it is read through two members.
struct PS_INPUT
{
	float3 worldPos : TEXCOORD4;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD5;
	float2 lightmapCoord : TEXCOORD5;
	half4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	half4 normal : TEXCOORD1;
	half4 binormal : TEXCOORD2;
	half3 tangent : TEXCOORD3;
};

#define VS_LIT_DUALUV(name, geometry) \
	VS_OUTPUT_DUALUV name(VS_INPUT_DUALUV input) { return VertexLitDualUV(input, geometry); }
#define VS_LIGHTMAPPED_DUALUV(name, geometry) \
	VS_OUTPUT_DUALUV_LM name(VS_INPUT_DUALUV input) { return VertexLightmappedDualUV(input, geometry); }
