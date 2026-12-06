// M_DISPNM_S -- the alpha-tested shadow-map passes of the displaced normal-mapped material, which takes its alpha from
// two textures.
#include "M_CommonPasses.hlsli"
sampler2D baseTexture : register(s0);
sampler2D secondTexture : register(s2);

// The material's alpha: the product of its two textures' alphas.
half Alpha(float2 texCoord)
{
	half alpha0 = tex2D(baseTexture, texCoord).a;
	half alpha1 = tex2D(secondTexture, texCoord).a;
	return alpha0 * alpha1;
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
