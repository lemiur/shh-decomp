// M_LNM -- the lerped normal-mapped material (TRndMaterial_LerpNormalMap): two M_NM layers, the first on the first
// UV set and the second on the second, blended by mLerpPercentile: textures, specular colour, self-illumination,
// specular power, normal map and colour multipliers alike.
#include "MaterialVertexDualUV.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier_0 : register(c104);
float4 mSpecularMultiplier_0 : register(c105);
float2 mNormalAndParallaxScale_0 : register(c106);
float mSpecularPower_0 : register(c107);
float4 mDiffuseMultiplier_1 : register(c108);
float4 mSpecularMultiplier_1 : register(c109);
float2 mNormalAndParallaxScale_1 : register(c110);
float mSpecularPower_1 : register(c111);
float mLerpPercentile : register(c112);
sampler2D texture0 : register(s0);
sampler2D specularMap_0 : register(s1);
sampler2D normalMap_0 : register(s2);
sampler2D texture1 : register(s3);
sampler2D specularMap_1 : register(s4);
sampler2D normalMap_1 : register(s5);

struct Surface
{
	half4 albedo;
	half3 specular;
	half selfIllum;
	half3 normal;
	half specularPower;
};

Surface GetSurface(PS_INPUT input)
{
	Surface surface;
	half4 albedo0 = tex2D(texture0, input.texCoord.xy);
	half4 specular0 = tex2D(specularMap_0, input.texCoord.xy);
	half3 specularColour0 = mEnableParallaxSelfIllum.x ? specular0.r : specular0.rgb;
	half selfIllum0 = specular0.b * mEnableParallaxSelfIllum.x;
	half4 albedo1 = tex2D(texture1, input.texCoord.zw);
	half4 specular1 = tex2D(specularMap_1, input.texCoord.zw);
	half3 specularColour1 = mEnableParallaxSelfIllum.y ? specular1.r : specular1.rgb;
	surface.albedo = lerp(albedo0, albedo1, mLerpPercentile);
	surface.specular = lerp(specularColour0, specularColour1, mLerpPercentile);
	surface.selfIllum = lerp(selfIllum0, specular1.b * mEnableParallaxSelfIllum.y, mLerpPercentile);
	surface.specularPower = lerp(mSpecularPower_0, mSpecularPower_1, mLerpPercentile);
	half4 bumpSample0 = tex2D(normalMap_0, input.texCoord.xy);
	half4 bumpSample1 = tex2D(normalMap_1, input.texCoord.zw);
	half2 bump0 = bumpSample0.yw * 2 - 1;
	half2 bump1 = bumpSample1.yw * 2 - 1;
	bump0 *= mNormalAndParallaxScale_0.x;
	bump1 *= mNormalAndParallaxScale_1.x;
	half2 bump = lerp(bump0, bump1, mLerpPercentile);
	surface.normal = normalize(bump.y * input.tangent + bump.x * input.binormal.xyz + input.normal.xyz);
	return surface;
}

// The colour multipliers, blended like the layers.
#define CUSTOM_MULTIPLIERS
half4 DiffuseMultiplier(Surface surface)
{
	return lerp(mDiffuseMultiplier_0, mDiffuseMultiplier_1, mLerpPercentile);
}

half3 SpecularMultiplier(Surface surface)
{
	return lerp(mSpecularMultiplier_0.rgb, mSpecularMultiplier_1.rgb, mLerpPercentile);
}

#define CUSTOM_LIGHTMAP_COORD
float2 LightmapCoord(PS_INPUT input) { return input.lightmapCoord; }
#include "MaterialLighting.hlsli"

VS_LIT_DUALUV(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED_DUALUV(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT_DUALUV(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED_DUALUV(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT_DUALUV(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED_DUALUV(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define LIT_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return LitPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool: same instructions, def groups in another order
LIT_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 literal pool order (same instructions)
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 matches SHADERS.PAK; the low build: literal pool order (same instructions)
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
