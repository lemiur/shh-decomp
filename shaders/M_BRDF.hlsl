// M_BRDF -- the BRDF material (TRndMaterial_BRDF): a diffuse texture and a specular map (red specular, blue
// self-illumination) lit through two lookup textures indexed by the facing of the vertex normal to the eye and to
// each light, diffuseBRDF for the diffuse light and specularBRDF for the specular (MaterialBRDF.hlsli). No normal
// map (FLAT_SURFACE): the vertex layout is M_ST's (MaterialVertexNoTangent.hlsli).
#include "MaterialVertexNoTangent.hlsli"

float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
sampler2D texture0 : register(s0);
sampler2D specularMap : register(s1);
sampler2D diffuseBRDF : register(s2);
sampler2D specularBRDF : register(s3);

struct PS_INPUT
{
	float3 worldPos : TEXCOORD2;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD3;
	float2 lightmapCoord : TEXCOORD3;
	half4 lightColour : COLOR1;
	half3 texCoord : TEXCOORD0;
	half4 normal : TEXCOORD1;
};

struct Surface
{
	half4 albedo;
	half3 specular;
	half selfIllum;
	half3 normal;
	float viewCoord;
};

Surface GetSurface(PS_INPUT input)
{
	Surface surface;
	surface.albedo = tex2D(texture0, input.texCoord.xy);
	half4 specular = tex2D(specularMap, input.texCoord.xy);
	surface.specular = specular.r;
	surface.selfIllum = specular.b;
	surface.normal = input.normal.xyz;
	return surface;
}

float2 BRDFCoord(Surface surface, float lightTerm)
{
	return float2(surface.viewCoord, lightTerm * 0.5 + 0.5);
}

void AddBRDFLight(Surface surface, float2 brdfCoord, half3 colour, inout half3 diffuse, inout half3 specular)
{
	diffuse += colour * tex2Dlod(diffuseBRDF, brdfCoord.xyyy).rgb;
	specular += colour * tex2Dlod(specularBRDF, brdfCoord.xyyy).rgb;
}

half BRDFAlpha(inout Surface surface, PS_INPUT input, float2 brdfCoord)
{
	return tex2D(diffuseBRDF, brdfCoord).a;
}

// The fog rides in texCoord.z, and the lightmap coordinates in TEXCOORD3 where an unlightmapped vertex passes its
// light direction.
float FogCoord(PS_INPUT input)
{
	return input.texCoord.z;
}

float2 LightmapCoord(PS_INPUT input)
{
	return input.lightmapCoord;
}

#define FLAT_SURFACE
#define CUSTOM_FOG_COORD
#define CUSTOM_LIGHTMAP_COORD
#include "MaterialBRDF.hlsli"

VS_LIT_NOTANGENT(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED_NOTANGENT(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT_NOTANGENT(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED_NOTANGENT(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT_NOTANGENT(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED_NOTANGENT(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define BRDF_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return BRDFPixel(input, sunlight, projectors, lightmap); }

BRDF_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
BRDF_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool order (same instructions)
BRDF_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 literal pool order (same instructions)
BRDF_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
BRDF_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 literal pool order (same instructions)
BRDF_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
BRDF_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 literal pool order (same instructions)
BRDF_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
BRDF_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 literal pool order (same instructions)
BRDF_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool order (same instructions)
BRDF_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 framework: the sun's lerp (one lrp fewer than the pak)
BRDF_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 framework: the sun's lerp (one lrp fewer than the pak)
