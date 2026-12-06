// M_DRNMWBRDF -- the dual-ribbon normal-mapped material with BRDF lighting (TRndMaterial_DualRibbonNormalMapWithBRDF):
// two diffuse/normal-map/diffuse-BRDF layers blended across the first UV set's u (the blend runs from the first layer
// to the second about u = 0.5, sharpened by mLerpScales.x), the first layer's specular map and specular BRDF for
// both, and two ribbon textures on the second and third UV sets: the first ribbon's colour covers the diffuse by its
// alpha, the second ribbon's alpha scales the alpha. A lightmapped renderable takes no lightmap (NO_LIGHTMAP).
#include "MaterialVertexThreeUV.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier_0 : register(c104);
float4 mSpecularMultiplier_0 : register(c105);
float2 mNormalAndParallaxScale_0 : register(c106);
float4 mDiffuseMultiplier_1 : register(c108);
float4 mLerpScales : register(c110);
sampler2D texture0 : register(s0);
sampler2D specularMap_0 : register(s1);
sampler2D normalMap_0 : register(s2);
sampler2D diffuseBRDF_0 : register(s3);
sampler2D specularBRDF_0 : register(s4);
sampler2D ribbon_0 : register(s5);
sampler2D texture1 : register(s6);
sampler2D normalMap_1 : register(s7);
sampler2D diffuseBRDF_1 : register(s8);
sampler2D ribbon_1 : register(s9);

struct Surface
{
	half4 albedo0;
	half4 albedo1;
	half3 specular;
	half selfIllum;
	half3 normal;
	float viewCoord;
	half blend;
};

Surface GetSurface(PS_INPUT input, half blend)
{
	Surface surface;
	surface.blend = blend;
	surface.albedo0 = tex2D(texture0, input.texCoord.xy);
	half4 specular = tex2D(specularMap_0, input.texCoord.xy);
	surface.specular = mEnableParallaxSelfIllum.x ? specular.r : specular.rgb;
	surface.selfIllum = specular.b * mEnableParallaxSelfIllum.x;
	surface.albedo1 = tex2D(texture1, input.texCoord.xy);
	half4 bumpSample0 = tex2D(normalMap_0, input.texCoord.xy);
	half4 bumpSample1 = tex2D(normalMap_1, input.texCoord.xy);
	half2 bump0 = bumpSample0.yw * 2 - 1;
	half2 bump1 = bumpSample1.yw * 2 - 1;
	bump0 *= mNormalAndParallaxScale_0.x;
	half2 bump = lerp(bump0, bump1, blend);
	surface.normal = normalize(bump.y * input.tangent + bump.x * input.binormal.xyz + input.normal.xyz);
	return surface;
}

half2 BRDFCoord(Surface surface, float lightTerm)
{
	return half2(surface.viewCoord, lightTerm * 0.5 + 0.5);
}

void AddBRDFLight(Surface surface, float2 brdfCoord, half3 colour, inout half3 diffuse, inout half3 specular)
{
	diffuse += colour * lerp(tex2Dlod(diffuseBRDF_0, brdfCoord.xyyy).rgb, tex2Dlod(diffuseBRDF_1, brdfCoord.xyyy).rgb,
		surface.blend);
	specular += colour * tex2Dlod(specularBRDF_0, brdfCoord.xyyy).rgb;
}

#define LINEAR_POINT_FALLOFF
#define NO_LIGHTMAP
#define MATERIAL_PIXEL
#include "MaterialBRDF.hlsli"

float4 RibbonPixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
	half4 ribbon0 = tex2D(ribbon_0, input.texCoord1.xy);
	half4 ribbon1 = tex2D(ribbon_1, input.texCoord1.zw);
	half blend = saturate((input.texCoord1.x - 0.5) * mLerpScales.x + input.texCoord1.x);
	half3 eyeDir = EyeDir(input);
	Surface surface = GetSurface(input, blend);
	float2 brdfCoord = float2(dot(-surface.normal, eyeDir),
		bLightmap ? 0 : dot(surface.normal, -input.lightDir.xyz)) * 0.5 + 0.5;
	surface.viewCoord = brdfCoord.x;
	half brdfAlpha = lerp(tex2D(diffuseBRDF_0, brdfCoord).a, tex2D(diffuseBRDF_1, brdfCoord).a, blend);
	half3 diffuse;
	half3 specular;
	half occlusion;
	LightSurface(input, surface, eyeDir, bSunlight, numProjectors, bLightmap, diffuse, specular, occlusion);
	half3 light = diffuse * occlusion + input.colour.rgb;
	specular *= occlusion;
	half4 diffuseSample = lerp(lerp(surface.albedo0, surface.albedo1, blend), ribbon0, ribbon0.a);
	half4 diffuseMultiplier = lerp(mDiffuseMultiplier_0, mDiffuseMultiplier_1, blend);
	half4 albedo = diffuseMultiplier * diffuseSample;
	half4 colour;
	half3 specularColour = surface.specular * mSpecularMultiplier_0.rgb;
	colour.rgb = albedo.rgb * light + specular * specularColour;
	colour.rgb = lerp(colour.rgb, albedo.rgb, surface.selfIllum);
	colour.a = albedo.a * input.colour.a;
	colour.a *= brdfAlpha;
	colour.a *= ribbon1.a;
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(FogCoord(input), mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}

VS_LIT_THREEUV(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED_THREEUV(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT_THREEUV(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED_THREEUV(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT_THREEUV(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED_THREEUV(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define RIBBON_PS(sunlight, projectors, lightmap) 	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR 	{ return RibbonPixel(input, sunlight, projectors, lightmap); }

RIBBON_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
RIBBON_PS(0, 0, 1) // SHADER: ps_3_0 PS_001
RIBBON_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 literal pool order (same instructions)
RIBBON_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 matches SHADERS.PAK; the low build: literal pool order (same instructions)
RIBBON_PS(0, 2, 0) // SHADER: ps_3_0 PS_020
RIBBON_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 matches SHADERS.PAK; the low build: literal pool order (same instructions)
RIBBON_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 literal pool order (same instructions)
RIBBON_PS(0, 3, 1) // SHADER: ps_3_0 PS_031
RIBBON_PS(0, 4, 0) // SHADER: ps_3_0 PS_040
RIBBON_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 matches SHADERS.PAK; the low build: literal pool order (same instructions)
RIBBON_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 framework: the sun's lerp (one lrp fewer than the pak)
RIBBON_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
RIBBON_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 framework: the sun's lerp (one lrp fewer than the pak)
RIBBON_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
RIBBON_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 framework: the sun's lerp (one lrp fewer than the pak)
RIBBON_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
RIBBON_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 framework: the sun's lerp (one lrp fewer than the pak)
RIBBON_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
RIBBON_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 framework: the sun's lerp (one lrp fewer than the pak)
RIBBON_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
