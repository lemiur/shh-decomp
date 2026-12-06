// M_LMASKNM -- the lerp-mask normal-mapped material (TRndMaterial_LerpMaskNormalMap): two complete M_NM layers (diffuse,
// specular map and normal map, with their own multipliers and specular power), the second on the second UV set,
// blended by a lerp mask on the third UV set whose red channel is remapped by mLerpThresholdMinMax and scaled by
// its green channel.
#include "MaterialVertexThreeUV.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier0 : register(c104);
float4 mSpecularMultiplier0 : register(c105);
float2 mNormalAndParallaxScale0 : register(c106);
float mSpecularPower0 : register(c107);
float4 mDiffuseMultiplier1 : register(c108);
float4 mSpecularMultiplier1 : register(c109);
float2 mNormalAndParallaxScale1 : register(c110);
float mSpecularPower1 : register(c111);
float2 mLerpThresholdMinMax : register(c113);
sampler2D texture0 : register(s0);
sampler2D specularMap0 : register(s1);
sampler2D normalMap0 : register(s2);
sampler2D texture1 : register(s3);
sampler2D specularMap1 : register(s4);
sampler2D normalMap1 : register(s5);
sampler2D lerpMaskTexture : register(s6);

struct Surface
{
	half4 albedo;
	half3 specular;
	half selfIllum;
	half3 normal;
	half specularPower;
	half4 diffuseMultiplier;
	half3 specularMultiplier;
};

half3 BumpNormal(sampler2D normalMap, float2 texCoord, float scale, PS_INPUT input)
{
	half4 bumpSample = tex2D(normalMap, texCoord);
	half2 bump = (bumpSample.yw * 2 - 1) * scale;
	return normalize(bump.y * input.tangent + bump.x * input.binormal.xyz + input.normal.xyz);
}

Surface GetSurface(PS_INPUT input)
{
	half3 normal0 = BumpNormal(normalMap0, input.texCoord.xy, mNormalAndParallaxScale0.x, input);
	half3 normal1 = BumpNormal(normalMap1, input.texCoord1.xy, mNormalAndParallaxScale1.x, input);
	half4 albedo0 = tex2D(texture0, input.texCoord.xy);
	half4 specular0 = tex2D(specularMap0, input.texCoord.xy);
	half3 specularColour0 = mEnableParallaxSelfIllum.x ? specular0.r : specular0.rgb;
	half selfIllum0 = specular0.b * mEnableParallaxSelfIllum.x;
	half4 albedo1 = tex2D(texture1, input.texCoord1.xy);
	half4 specular1 = tex2D(specularMap1, input.texCoord1.xy);
	half3 specularColour1 = mEnableParallaxSelfIllum.y ? specular1.r : specular1.rgb;
	half selfIllum1 = specular1.b * mEnableParallaxSelfIllum.y;
	half4 maskSample = tex2D(lerpMaskTexture, input.texCoord1.zw);
	half mask = saturate(maskSample.y * ((maskSample.x - mLerpThresholdMinMax.x) * mLerpThresholdMinMax.y));

	Surface surface;
	surface.normal = lerp(normal0, normal1, mask);
	surface.albedo = lerp(albedo0, albedo1, mask);
	surface.specular = lerp(specularColour0, specularColour1, mask);
	surface.selfIllum = lerp(selfIllum0, selfIllum1, mask);
	surface.diffuseMultiplier = lerp(mDiffuseMultiplier0, mDiffuseMultiplier1, mask);
	surface.specularMultiplier = lerp(mSpecularMultiplier0.rgb, mSpecularMultiplier1.rgb, mask);
	surface.specularPower = lerp(mSpecularPower0, mSpecularPower1, mask);
	return surface;
}

// The colour multipliers, blended like the layers.
#define CUSTOM_MULTIPLIERS
half4 DiffuseMultiplier(Surface surface)
{
	return surface.diffuseMultiplier;
}

half3 SpecularMultiplier(Surface surface)
{
	return surface.specularMultiplier;
}

#include "MaterialLighting.hlsli"

VS_LIT_THREEUV(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED_THREEUV(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT_THREEUV(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED_THREEUV(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT_THREEUV(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED_THREEUV(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define LIT_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return LitPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool order (same instructions)
LIT_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 literal pool order (same instructions)
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
LIT_PS(0, 2, 0) // SHADER: ps_3_0 PS_020
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
LIT_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 matches SHADERS.PAK; the low build: literal pool order (same instructions)
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
LIT_PS(0, 4, 0) // SHADER: ps_3_0 PS_040
LIT_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool order (same instructions)
LIT_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
