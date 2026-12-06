// ProjToUV -- renders a projection (a decal or a blood splat) into a mesh's texture: the vertex shader places each
// vertex at its UV position in the render target and passes on its world position and normal, and the pixel
// shader projects the world position through the projector's matrix to sample the projected texture. One vertex
// shader per UV set (UV0 to UV2), unskinned (NSK) or skinned (SK).
float4x3 mWorld : register(c4);
float4 mSkinningMatrices[180] : register(c14);
float4x4 m_ProjectionMatrix : register(c104);
float4 m_ColorMultiplier : register(c109);
sampler2D texture0 : register(s0);

struct VS_INPUT
{
	float4 position : POSITION;
	float4 normal : NORMAL;
	float2 texCoord0 : TEXCOORD0;
	float2 texCoord1 : TEXCOORD1;
	float2 texCoord2 : TEXCOORD2;
	float4 blendWeights : BLENDWEIGHT;
	float4 blendIndices : BLENDINDICES;
};

struct VS_OUTPUT
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD4;
	float3 normal : TEXCOORD1;
};

float3 UnpackNormal(float4 normal)
{
	return (normal.xyz - 127) / 128;
}

VS_OUTPUT ProjToUV(VS_INPUT input, uniform bool bSkinned, uniform int uvSet)
{
	VS_OUTPUT output;
	if (bSkinned)
	{
		float3 normal = UnpackNormal(input.normal);
		float4 indices = input.blendIndices * 3;
		float4 weights = input.blendWeights;
		float4 row0 = mSkinningMatrices[indices.x] * weights.x + mSkinningMatrices[indices.y] * weights.y
			+ mSkinningMatrices[indices.z] * weights.z + mSkinningMatrices[indices.w] * weights.w;
		float4 row1 = mSkinningMatrices[indices.x + 1] * weights.x + mSkinningMatrices[indices.y + 1] * weights.y
			+ mSkinningMatrices[indices.z + 1] * weights.z + mSkinningMatrices[indices.w + 1] * weights.w;
		float4 row2 = mSkinningMatrices[indices.x + 2] * weights.x + mSkinningMatrices[indices.y + 2] * weights.y
			+ mSkinningMatrices[indices.z + 2] * weights.z + mSkinningMatrices[indices.w + 2] * weights.w;
		output.worldPos = float4(dot(input.position, row0), dot(input.position, row1), dot(input.position, row2), 1);
		output.normal = float3(dot(normal, row0.xyz), dot(normal, row1.xyz), dot(normal, row2.xyz));
	}
	else
	{
		output.worldPos = float4(mul(input.position, mWorld), 1);
		output.normal = mul(UnpackNormal(input.normal), (float3x3)mWorld);
	}
	float2 texCoord = uvSet == 0 ? input.texCoord0 : uvSet == 1 ? input.texCoord1 : input.texCoord2;
	output.position = float4((texCoord - 0.5) * float2(2, -2), 0, 1);
	return output;
}

VS_OUTPUT VS_NSKUV0(VS_INPUT input) { return ProjToUV(input, false, 0); } // SHADER: vs_3_0 VS_NSKUV0
VS_OUTPUT VS_NSKUV1(VS_INPUT input) { return ProjToUV(input, false, 1); } // SHADER: vs_3_0 VS_NSKUV1
VS_OUTPUT VS_NSKUV2(VS_INPUT input) { return ProjToUV(input, false, 2); } // SHADER: vs_3_0 VS_NSKUV2
VS_OUTPUT VS_SKUV0(VS_INPUT input) { return ProjToUV(input, true, 0); } // SHADER: vs_3_0 VS_SKUV0
VS_OUTPUT VS_SKUV1(VS_INPUT input) { return ProjToUV(input, true, 1); } // SHADER: vs_3_0 VS_SKUV1
VS_OUTPUT VS_SKUV2(VS_INPUT input) { return ProjToUV(input, true, 2); } // SHADER: vs_3_0 VS_SKUV2

half4 PS_(float4 worldPos : TEXCOORD4) : COLOR // SHADER: ps_3_0 PS_
{
	half2 uv = mul(worldPos, m_ProjectionMatrix).xy;
	return tex2D(texture0, uv) * m_ColorMultiplier;
}
