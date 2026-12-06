// M_Common -- the passes every material shares: the depth pass (PCD), the shadow-map passes (SR, and SDR, which
// also tests against the static shadow map), the z-prepass (ZPP), their alpha-tested variants (A, A3 for three
// UV sets), and the full-screen copies of a colour or a depth texture.
float4x4 mWorldViewProj : register(c0);
float4 mSkinningMatrices[180] : register(c14);
float4 mPixelCorrectionOffset : register(c194);
float4x2 mUVBias[4] : register(c195);
sampler2D baseTexture : register(s0);

#include "M_CommonPasses.hlsli"

// A texture coordinate through the material's UV transform for that set.
float2 BiasUV(float2 texCoord, int set)
{
	return mul(float3(texCoord, 1), (float3x2)mUVBias[set]);
}

struct VS_INPUT
{
	float4 position : POSITION;
	float4 blendWeights : BLENDWEIGHT;
	float4 blendIndices : BLENDINDICES;
	float2 texCoord0 : TEXCOORD0;
	float2 texCoord1 : TEXCOORD1;
	float2 texCoord2 : TEXCOORD2;
};

// One row of the blended bone matrix: each bone is three float4 rows of mSkinningMatrices.
float4 BlendedBoneRow(float4 indices, float4 weights, int row)
{
	return mSkinningMatrices[indices.x + row] * weights.x + mSkinningMatrices[indices.y + row] * weights.y
		+ mSkinningMatrices[indices.z + row] * weights.z + mSkinningMatrices[indices.w + row] * weights.w;
}

// The position skinned by up to four bones.
float4 SkinnedPosition(VS_INPUT input)
{
	float4 indices = input.blendIndices * 3;
	float4 position;
	position.x = dot(input.position, BlendedBoneRow(indices, input.blendWeights, 0));
	position.y = dot(input.position, BlendedBoneRow(indices, input.blendWeights, 1));
	position.z = dot(input.position, BlendedBoneRow(indices, input.blendWeights, 2));
	position.w = 1;
	return position;
}

struct VS_DEPTH
{
	float4 position : POSITION;
	float2 depth : TEXCOORD0;
};

// The depth passes interpolate the projected z and w; the pixel shader divides.
VS_DEPTH DepthVS(float4 position)
{
	VS_DEPTH output;
	output.position = mul(position, mWorldViewProj);
	output.depth = output.position.zw;
	return output;
}

VS_DEPTH VS_PCDU(VS_INPUT input) // SHADER: vs_3_0 VS_PCDU
{
	return DepthVS(input.position);
}

VS_DEPTH VS_PCDS(VS_INPUT input) // SHADER: vs_3_0 VS_PCDS
{
	return DepthVS(SkinnedPosition(input));
}

float4 PS_PCDR(float2 depth : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_PCDR
{
	return SceneDepth(depth);
}

struct VS_DEPTH_ALPHA
{
	float4 position : POSITION;
	float4 texCoord : TEXCOORD0;
};

VS_DEPTH_ALPHA DepthAlphaVS(float4 position, float2 texCoord)
{
	VS_DEPTH_ALPHA output;
	output.position = mul(position, mWorldViewProj);
	output.texCoord.xy = BiasUV(texCoord, 0);
	output.texCoord.zw = output.position.zw;
	return output;
}

struct VS_DEPTH_ALPHA3
{
	float4 position : POSITION;
	float4 texCoord0 : TEXCOORD0;
	float4 texCoord1 : TEXCOORD1;
};

VS_DEPTH_ALPHA3 DepthAlpha3VS(float4 position, float2 texCoord0, float2 texCoord1, float2 texCoord2)
{
	VS_DEPTH_ALPHA3 output;
	output.position = mul(position, mWorldViewProj);
	output.texCoord0.xy = BiasUV(texCoord0, 0);
	output.texCoord1.xy = BiasUV(texCoord1, 1);
	output.texCoord1.zw = BiasUV(texCoord2, 2);
	output.texCoord0.zw = output.position.zw;
	return output;
}

VS_DEPTH VS_SRU(VS_INPUT input) // SHADER: vs_3_0 VS_SRU
{
	return DepthVS(input.position);
}

VS_DEPTH VS_SRS(VS_INPUT input) // SHADER: vs_3_0 VS_SRS
{
	return DepthVS(SkinnedPosition(input));
}

VS_DEPTH_ALPHA VS_SRUA(VS_INPUT input) // SHADER: vs_3_0 VS_SRUA
{
	return DepthAlphaVS(input.position, input.texCoord0);
}

VS_DEPTH_ALPHA VS_SRSA(VS_INPUT input) // SHADER: vs_3_0 VS_SRSA
{
	return DepthAlphaVS(SkinnedPosition(input), input.texCoord0);
}

VS_DEPTH_ALPHA3 VS_SRUA3(VS_INPUT input) // SHADER: vs_3_0 VS_SRUA3
{
	return DepthAlpha3VS(input.position, input.texCoord0, input.texCoord1, input.texCoord2);
}

VS_DEPTH_ALPHA3 VS_SRSA3(VS_INPUT input) // SHADER: vs_3_0 VS_SRSA3
{
	return DepthAlpha3VS(SkinnedPosition(input), input.texCoord0, input.texCoord1, input.texCoord2);
}

// The alpha the alpha-tested passes test: the base texture's.
half Alpha(float2 texCoord)
{
	return tex2D(baseTexture, texCoord).a;
}

float4 PS_SR(float2 depth : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_SR
{
	return ShadowDepth(depth);
}

float4 PS_SDR(float2 depth : TEXCOORD0, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_SDR
{
	float4 result = ShadowDepth(depth);
	StaticShadowTest(result, screenPos);
	return result;
}

float4 PS_SRA(float4 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_SRA
{
	float4 result = ShadowDepth(texCoord.zw);
	AlphaTest(Alpha(texCoord.xy));
	return result;
}

float4 PS_SDRA(float4 texCoord : TEXCOORD0, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_SDRA
{
	float4 result = ShadowDepth(texCoord.zw);
	AlphaTest(Alpha(texCoord.xy));
	StaticShadowTest(result, screenPos);
	return result;
}

VS_DEPTH VS_ZPPU(VS_INPUT input) // SHADER: vs_3_0 VS_ZPPU
{
	return DepthVS(input.position);
}

VS_DEPTH VS_ZPPS(VS_INPUT input) // SHADER: vs_3_0 VS_ZPPS
{
	return DepthVS(SkinnedPosition(input));
}

VS_DEPTH_ALPHA VS_ZPPUA(VS_INPUT input) // SHADER: vs_3_0 VS_ZPPUA
{
	return DepthAlphaVS(input.position, input.texCoord0);
}

VS_DEPTH_ALPHA VS_ZPPSA(VS_INPUT input) // SHADER: vs_3_0 VS_ZPPSA
{
	return DepthAlphaVS(SkinnedPosition(input), input.texCoord0);
}

VS_DEPTH_ALPHA3 VS_ZPPUA3(VS_INPUT input) // SHADER: vs_3_0 VS_ZPPUA3
{
	return DepthAlpha3VS(input.position, input.texCoord0, input.texCoord1, input.texCoord2);
}

VS_DEPTH_ALPHA3 VS_ZPPSA3(VS_INPUT input) // SHADER: vs_3_0 VS_ZPPSA3
{
	return DepthAlpha3VS(SkinnedPosition(input), input.texCoord0, input.texCoord1, input.texCoord2);
}

float4 PS_ZPP(float2 depth : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_ZPP
{
	return SceneDepth(depth);
}

float4 PS_ZPPA(float4 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_ZPPA
{
	AlphaTest(Alpha(texCoord.xy));
	return SceneDepth(texCoord.zw);
}

struct VS_THRU
{
	float4 position : POSITION;
	float2 texCoord : TEXCOORD0;
};

VS_THRU VS_Thru(float4 position : POSITION, float2 texCoord : TEXCOORD0) // SHADER: vs_3_0 VS_Thru
{
	VS_THRU output;
	output.position = position + mPixelCorrectionOffset;
	output.texCoord = BiasUV(texCoord, 0);
	return output;
}

float4 PS_CopyCol(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_CopyCol
{
	return tex2D(baseTexture, texCoord);
}

void PS_CopyDepth(float2 texCoord : TEXCOORD0, out float4 colour : COLOR, out float depth : DEPTH) // SHADER: ps_3_0 PS_CopyDepth
{
	colour = 0;
	depth = tex2D(baseTexture, texCoord).x;
}
