// M_LMASKNM_ZPP -- the alpha-tested z-prepass of the lerp-mask normal-mapped material, which takes its alpha from two
// textures blended by a mask.
#include "M_CommonPasses.hlsli"
sampler2D texture0 : register(s0);
sampler2D texture1 : register(s3);
sampler2D lerpMaskTexture : register(s6);
float2 mLerpThresholdMinMax : register(c113);

// The material's alpha: the two textures' alphas, blended by the lerp mask.
float Alpha(float4 texCoord0, float4 texCoord1)
{
	half4 maskSample = tex2D(lerpMaskTexture, texCoord1.zw);
	float mask = saturate(maskSample.y * ((maskSample.x - mLerpThresholdMinMax.x) * mLerpThresholdMinMax.y));
	half alpha0 = tex2D(texture0, texCoord0.xy).a;
	half alpha1 = tex2D(texture1, texCoord1.xy).a;
	return lerp(alpha0, alpha1, mask);
}

float4 PS_ZPPA(float4 texCoord0 : TEXCOORD0, float4 texCoord1 : TEXCOORD1) : COLOR // SHADER: ps_3_0 PS_ZPPA
{
	AlphaTest(Alpha(texCoord0, texCoord1));
	return SceneDepth(texCoord0.zw);
}
