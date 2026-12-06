// MaterialVertexNoTangent.hlsli -- the vertex layout of the lit materials without a tangent frame (M_ST, M_BRDF):
// the fog factor rides in texCoord.z, and a lightmapped vertex passes its lightmap coordinates where an
// unlightmapped one passes its light direction. Everything else is the framework's (Material.hlsli).
#include "Material.hlsli"

struct VS_OUTPUT_NOTANGENT
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD2;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD3;
	float4 lightColour : COLOR1;
	float3 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
};

struct VS_OUTPUT_NOTANGENT_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD2;
	float4 colour : COLOR0;
	float2 lightmapCoord : TEXCOORD3;
	float3 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
};

VS_OUTPUT_NOTANGENT VertexLitNoTangent(VS_INPUT input, uniform int geometry)
{
	VS_OUTPUT_NOTANGENT output;
	float3 normal;
	float3 binormal;
	float3 tangent;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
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

VS_OUTPUT_NOTANGENT_LM VertexLightmappedNoTangent(VS_INPUT input, uniform int geometry)
{
	VS_OUTPUT_NOTANGENT_LM output;
	float3 normal;
	float3 binormal;
	float3 tangent;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.colour = input.colour;
	output.lightmapCoord = input.lightmapCoord;
	return output;
}

#define VS_LIT_NOTANGENT(name, geometry) \
	VS_OUTPUT_NOTANGENT name(VS_INPUT input) { return VertexLitNoTangent(input, geometry); }
#define VS_LIGHTMAPPED_NOTANGENT(name, geometry) \
	VS_OUTPUT_NOTANGENT_LM name(VS_INPUT input) { return VertexLightmappedNoTangent(input, geometry); }
