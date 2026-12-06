// MaterialVertexSecondUV.hlsli -- the vertex input of M_DYNWATER and M_LMASKBRDF, which carry a second UV set
// (TEXCOORD1, through mUVBias[1]): the lightmap coordinates follow the UV sets, in TEXCOORD2. Each material writes
// its own output layout; the transform is Material.hlsli's.
#include "Material.hlsli"

struct VS_INPUT_UV2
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

// Material.hlsli's TransformVertex for this input.
void TransformVertex(VS_INPUT_UV2 input, uniform int geometry, out float4 position, out float4 worldPos,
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
