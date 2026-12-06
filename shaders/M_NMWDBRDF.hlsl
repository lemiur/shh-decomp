// M_NMWDBRDF -- the normal-mapped material with dual BRDF (TRndMaterial_NormalMapWithDualBRDF): M_NM's surface lit
// through two pairs of diffuse and specular BRDF textures (MaterialBRDF.hlsli), blended per pixel by the red channel
// of blendBRDF, which shares the diffuse texture's coordinates. Pixel shaders are named by sunlight, projector count
// and lightmap.
#include "Material.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
float2 mNormalAndParallaxScale : register(c106);
sampler2D texture0 : register(s0);
sampler2D specularMap : register(s1);
sampler2D normalMap : register(s2);
sampler2D diffuseBRDF_0 : register(s3);
sampler2D specularBRDF_0 : register(s4);
sampler2D diffuseBRDF_1 : register(s5);
sampler2D specularBRDF_1 : register(s6);
sampler2D blendBRDF : register(s7);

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
	float viewCoord;
	half blend;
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
	specular += colour * lerp(tex2Dlod(specularBRDF_0, brdfCoord.xyyy).rgb,
		tex2Dlod(specularBRDF_1, brdfCoord.xyyy).rgb, surface.blend);
}

half BRDFAlpha(inout Surface surface, PS_INPUT input, float2 brdfCoord)
{
	surface.blend = tex2D(blendBRDF, input.texCoord.xy).r;
	return lerp(tex2D(diffuseBRDF_0, brdfCoord).a, tex2D(diffuseBRDF_1, brdfCoord).a, surface.blend);
}

#define LINEAR_POINT_FALLOFF
#include "MaterialBRDF.hlsli"

VS_LIT(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define LIT_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return BRDFPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER: ps_3_0 PS_001
LIT_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 same instructions in another order or register allocation
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 same instructions in another order or register allocation
LIT_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 literal pool order (same instructions); the low build: same instructions in another order or register allocation
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 same instructions in another order or register allocation
LIT_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 literal pool order (same instructions); the low build: same instructions in another order or register allocation
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 same instructions in another order or register allocation
LIT_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 same instructions in another order or register allocation
LIT_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 same instructions in another order or register allocation
LIT_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 same instructions in another order or register allocation
LIT_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 literal pool order (same instructions)
LIT_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 same instructions in another order or register allocation
LIT_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 matches SHADERS.PAK; the low build: same instructions in another order or register allocation
LIT_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 same instructions in another order or register allocation
LIT_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 literal pool order (same instructions); the low build: same instructions in another order or register allocation
LIT_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 same instructions in another order or register allocation
LIT_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 matches SHADERS.PAK; the low build: same instructions in another order or register allocation
LIT_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 same instructions in another order or register allocation
LIT_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 literal pool order (same instructions); the low build: same instructions in another order or register allocation
