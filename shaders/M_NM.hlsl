// M_NM -- the normal-mapped material (TRndMaterial_NormalMap): diffuse texture, specular map (red specular and blue
// self-illumination when mEnableParallaxSelfIllum.x is set, a colour specular otherwise) and a two-channel
// tangent-space normal map, lit by the shared framework. Pixel shaders are named by sunlight, projector count and
// lightmap (PS_011: no sunlight, one projector, lightmapped).
#include "Material.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
float2 mNormalAndParallaxScale : register(c106);
float mSpecularPower : register(c107);
sampler2D texture0 : register(s0);
sampler2D specularMap : register(s1);
sampler2D normalMap : register(s2);

struct PS_INPUT
{
	float3 worldPos : TEXCOORD4;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD5;
	half4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	half4 normal : TEXCOORD1;
	half4 binormal : TEXCOORD2;
	half3 tangent : TEXCOORD3;
};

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
	half4 specular = tex2D(specularMap, input.texCoord.xy);
	surface.specular = mEnableParallaxSelfIllum.x ? specular.r : specular.rgb;
	surface.selfIllum = specular.b * mEnableParallaxSelfIllum.x;
	surface.specularPower = mSpecularPower;
	return surface;
}

#include "MaterialLighting.hlsli"

VS_LIT(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define LIT_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return LitPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool: same instructions; the pak numbers the HalfVector/SpecularPower group (1e-10, -1e-4, 1, 0) first and (2, -1, basis) last
LIT_PS(0, 1, 0) // SHADER: ps_3_0 PS_010
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool: same instructions, def groups (1, -5, 0, -0) and (2, -1, basis) swapped
LIT_PS(0, 2, 0) // SHADER: ps_3_0 PS_020
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool: same instructions, def groups in another order
LIT_PS(0, 3, 0) // SHADER: ps_3_0 PS_030
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 matches SHADERS.PAK; the low build: literal pool order (same instructions)
LIT_PS(0, 4, 0) // SHADER: ps_3_0 PS_040
LIT_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool: same instructions, def groups in another order (also the low build)
LIT_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 sunlight: the pak computes the baked-sunlight lerp before the edge test and repeats the colour lrp in both branches; ours lerps after endif
LIT_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 sunlight lrp placement (as PS_100) and the lightmapped literal pool
LIT_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 sunlight: the pak computes the baked-sunlight lerp before the edge test and repeats the colour lrp in both branches; ours lerps after endif
LIT_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 sunlight lrp placement (as PS_100) and the lightmapped literal pool
LIT_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 sunlight: the pak computes the baked-sunlight lerp before the edge test and repeats the colour lrp in both branches; ours lerps after endif
LIT_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 sunlight lrp placement (as PS_100) and the lightmapped literal pool
LIT_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 sunlight: the pak computes the baked-sunlight lerp before the edge test and repeats the colour lrp in both branches; ours lerps after endif
LIT_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 sunlight lrp placement (as PS_100) and the lightmapped literal pool
LIT_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 sunlight: the pak computes the baked-sunlight lerp before the edge test and repeats the colour lrp in both branches; ours lerps after endif
LIT_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 sunlight lrp placement (as PS_100) and the lightmapped literal pool
