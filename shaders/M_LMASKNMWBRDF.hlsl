// M_LMASKNMWBRDF -- the lerp-mask normal-mapped material with BRDF lighting (TRndMaterial_LerpMaskNormalMapWithBRDF):
// two M_NM layers (diffuse, specular map and normal map, with their own multipliers), the second on the second UV
// set, blended by the red channel of a lerp mask on the third UV set and lit through the first layer's diffuse and
// specular BRDF textures (MaterialBRDF.hlsli). Just past the mask's half way the colour, after the fog, burns dark
// red, fading out as the square root of the distance past it.
#include "MaterialVertexThreeUV.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier0 : register(c104);
float4 mSpecularMultiplier0 : register(c105);
float2 mNormalAndParallaxScale0 : register(c106);
float4 mDiffuseMultiplier1 : register(c107);
float4 mSpecularMultiplier1 : register(c108);
float2 mNormalAndParallaxScale1 : register(c109);
sampler2D texture0 : register(s0);
sampler2D specularMap0 : register(s1);
sampler2D normalMap0 : register(s2);
sampler2D diffuseBRDF0 : register(s3);
sampler2D specularBRDF0 : register(s4);
sampler2D texture1 : register(s5);
sampler2D specularMap1 : register(s6);
sampler2D normalMap1 : register(s7);
sampler2D lerpMaskTexture : register(s8);

// The layers wait in the surface until BRDFAlpha blends them, after the view lookup. The lerp mask's red channel
// blends them from a quarter to three quarters; past one half it also sets the darkening (FinalColour).
struct Surface
{
	half4 albedo;
	half3 specular;
	half selfIllum;
	half3 normal;
	float viewCoord;
	half mask;
	half darkening;
	half4 albedo1;
	half3 specular1;
	half selfIllum1;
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
	Surface surface;
	half3 normal0 = BumpNormal(normalMap0, input.texCoord.xy, mNormalAndParallaxScale0.x, input);
	half3 normal1 = BumpNormal(normalMap1, input.texCoord.xy, mNormalAndParallaxScale1.x, input);
	half mask = saturate(tex2D(lerpMaskTexture, input.texCoord1.zw).r);
	half past = saturate((mask - 0.5) * 2);
	surface.mask = saturate(mask * 2 - 0.5);
	// A pixel short of half way takes pow(1) rather than pow(0): no darkening.
	surface.darkening = saturate(pow(past + (past == 0), 0.5f) + 0.4);
	surface.normal = lerp(normal0, normal1, surface.mask);
	surface.albedo = tex2D(texture0, input.texCoord.xy);
	half4 specular0 = tex2D(specularMap0, input.texCoord.xy);
	surface.specular = mEnableParallaxSelfIllum.x ? specular0.r : specular0.rgb;
	surface.selfIllum = specular0.b * mEnableParallaxSelfIllum.x;
	surface.albedo1 = tex2D(texture1, input.texCoord1.xy);
	half4 specular1 = tex2D(specularMap1, input.texCoord1.xy);
	surface.specular1 = mEnableParallaxSelfIllum.y ? specular1.r : specular1.rgb;
	surface.selfIllum1 = specular1.b * mEnableParallaxSelfIllum.y;
	return surface;
}

float2 BRDFCoord(Surface surface, float lightTerm)
{
	return float2(surface.viewCoord, lightTerm * 0.5 + 0.5);
}

void AddBRDFLight(Surface surface, float2 brdfCoord, half3 colour, inout half3 diffuse, inout half3 specular)
{
	diffuse += colour * tex2Dlod(diffuseBRDF0, brdfCoord.xyyy).rgb;
	specular += colour * tex2Dlod(specularBRDF0, brdfCoord.xyyy).rgb;
}

half BRDFAlpha(inout Surface surface, PS_INPUT input, float2 brdfCoord)
{
	half alpha = tex2D(diffuseBRDF0, brdfCoord).a;
	surface.albedo = lerp(surface.albedo, surface.albedo1, surface.mask);
	surface.specular = lerp(surface.specular, surface.specular1, surface.mask);
	surface.selfIllum = lerp(surface.selfIllum, surface.selfIllum1, surface.mask);
	surface.diffuseMultiplier = lerp(mDiffuseMultiplier0, mDiffuseMultiplier1, surface.mask);
	surface.specularMultiplier = lerp(mSpecularMultiplier0.rgb, mSpecularMultiplier1.rgb, surface.mask);
	return alpha;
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

// The vertex light carries no baked visibility or sunlight (a MaterialLighting.hlsli switch still to come).
#define NO_VERTEX_BAKED_VISIBILITY
#define CUSTOM_FINAL_COLOUR
#include "MaterialBRDF.hlsli"

// After the fog, the colour burns towards dark red.
float4 FinalColour(Surface surface, half4 colour, float fog)
{
	float4 result = colour;
	result.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	if (surface.darkening < 1)
		result.rgb *= surface.darkening * half3(1, 0.7, 0.3);
	return result;
}

VS_LIT_THREEUV(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED_THREEUV(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT_THREEUV(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED_THREEUV(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT_THREEUV(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED_THREEUV(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define LIT_PS(sunlight, projectors, lightmap) 	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR 	{ return BRDFPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool order (same instructions)
LIT_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 literal pool order (same instructions)
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 matches SHADERS.PAK; the low build: literal pool order (same instructions)
LIT_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 matches SHADERS.PAK; the low build: literal pool order (same instructions)
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
LIT_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 literal pool order (same instructions)
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
LIT_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 literal pool order (same instructions)
LIT_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool order (same instructions)
LIT_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 framework: the sun's lerp (one lrp fewer than the pak)
LIT_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 framework: the sun's lerp (one lrp fewer than the pak)
LIT_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 framework: the sun's lerp (one lrp fewer than the pak)
LIT_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 framework: the sun's lerp (one lrp fewer than the pak)
LIT_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
LIT_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 framework: the sun's lerp (one lrp fewer than the pak)
