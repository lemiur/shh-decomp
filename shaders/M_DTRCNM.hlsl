// M_DTRCNM -- the dual-textured reflective normal-mapped material (TRndMaterial_DualTexturedReflCubeNormalMap):
// M_DTNM with a cube map reflected about the per-pixel normal, tinted by mCubeMultiplier and the specular map, and
// lit like the diffuse.
#include "MaterialVertexDualUV.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
float4 mCubeMultiplier : register(c106);
float2 mNormalAndParallaxScale : register(c107);
float mSpecularPower : register(c108);
sampler2D texture0 : register(s0);
sampler2D texture1 : register(s1);
sampler2D specularMap : register(s2);
sampler2D normalMap : register(s3);
samplerCUBE cubeMap : register(s4);

struct Surface
{
	half4 albedo;
	half3 specular;
	half selfIllum;
	half3 normal;
	float specularPower;
};

Surface GetSurface(PS_INPUT input)
{
	Surface surface;
	half4 bumpSample = tex2D(normalMap, input.texCoord.xy);
	half2 bump = (bumpSample.yw * 2 - 1) * mNormalAndParallaxScale.x;
	surface.normal = normalize(bump.y * input.tangent + bump.x * input.binormal.xyz + input.normal.xyz);
	surface.albedo = tex2D(texture0, input.texCoord.xy);
	half4 detail = tex2D(texture1, input.texCoord.zw);
	surface.albedo.rgb = lerp(surface.albedo.rgb, detail.rgb, detail.a);
	half4 specular = tex2D(specularMap, input.texCoord.xy);
	surface.specular = mEnableParallaxSelfIllum.x ? specular.r : specular.rgb;
	surface.selfIllum = specular.b * mEnableParallaxSelfIllum.x;
	surface.specularPower = mSpecularPower;
	return surface;
}

#define CUSTOM_LIGHTMAP_COORD
float2 LightmapCoord(PS_INPUT input) { return input.lightmapCoord; }
#include "MaterialLighting.hlsli"

float4 ReflectivePixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
	float3 toEye = mEyePos.xyz - input.worldPos;
	half3 eyeDir = toEye * rsqrt(dot(toEye, toEye));
	Surface surface = GetSurface(input);
	half3 reflection = texCUBE(cubeMap, reflect(-eyeDir, surface.normal)).rgb;
	half3 diffuse;
	half3 specular;
	half occlusion;
	LightSurface(input, surface, eyeDir, bSunlight, numProjectors, bLightmap, diffuse, specular, occlusion);
	half3 light = diffuse * occlusion + input.colour.rgb;
	specular *= occlusion;
	half4 albedo = mDiffuseMultiplier * surface.albedo;
	half4 colour;
	half3 specularColour = surface.specular * mSpecularMultiplier.rgb;
	colour.rgb = albedo.rgb * light + specular * specularColour;
	half3 reflectionColour = reflection * mCubeMultiplier.rgb;
	colour.rgb += surface.specular * reflectionColour * light;
	colour.rgb = lerp(colour.rgb, albedo.rgb, surface.selfIllum);
	colour.a = albedo.a * input.colour.a;
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(input.binormal.w, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}

VS_LIT_DUALUV(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED_DUALUV(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT_DUALUV(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED_DUALUV(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT_DUALUV(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED_DUALUV(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define REFLECTIVE_PS(sunlight, projectors, lightmap) 	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR 	{ return ReflectivePixel(input, sunlight, projectors, lightmap); }

REFLECTIVE_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
REFLECTIVE_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool: same instructions, def groups in another order
REFLECTIVE_PS(0, 1, 0) // SHADER: ps_3_0 PS_010
REFLECTIVE_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
REFLECTIVE_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 literal pool order (same instructions)
REFLECTIVE_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
REFLECTIVE_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 matches SHADERS.PAK; the low build: literal pool order (same instructions)
REFLECTIVE_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
REFLECTIVE_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 literal pool order (same instructions)
REFLECTIVE_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool order (same instructions)
REFLECTIVE_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
REFLECTIVE_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
