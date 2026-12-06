// M_LMASKBRDF -- the lerp-mask BRDF material (TRndMaterial_LerpMaskBRDF): two layers, each a diffuse texture, a
// specular map (red specular, blue self-illumination), its multipliers and its pair of BRDF lookup textures, blended
// by a mask texture whose channel mLerpTextureReadMask picks. The second layer and the mask read the second UV set.
// The BRDF lighting is M_BRDF's (MaterialBRDF.hlsli, FLAT_SURFACE: no normal map, each light looked up by the facing
// of the vertex normal to the eye and to the light), with the point lights' linear falloff. Its vertex layout has no
// tangent frame, the second UV set in texCoord1.xy and the fog in texCoord1.z.
#include "MaterialVertexSecondUV.hlsli"

// The vertex layouts: a lightmapped vertex passes its lightmap coordinates in texCoord.zw where an unlightmapped one
// passes its light.
struct LMB_VS_OUTPUT
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD3;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD4;
	float4 lightColour : COLOR1;
	float2 texCoord : TEXCOORD0;
	float3 texCoord1 : TEXCOORD1;
	float4 normal : TEXCOORD2;
};

struct LMB_VS_OUTPUT_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD3;
	float4 colour : COLOR0;
	float4 texCoord : TEXCOORD0;
	float3 texCoord1 : TEXCOORD1;
	float4 normal : TEXCOORD2;
};

LMB_VS_OUTPUT VertexLit(VS_INPUT_UV2 input, uniform int geometry)
{
	LMB_VS_OUTPUT output;
	float3 normal;
	float3 binormal;
	float3 tangent;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord1.xy = TransformUV(input.texCoord1, mUVBias[1]);
	output.texCoord1.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.colour = input.colour;
	if (geometry == GEOMETRY_STATIC)
	{
		output.lightDir = float4(UnpackNormal(input.lightDir), input.lightDir.w / 255);
		output.lightColour = float4(input.lightColour.rgb * 2, input.lightColour.a);
	}
	else
	{
		output.lightDir = float4(normal, 1);
		output.lightColour = float4(AmbientCube(normal), 1);
	}
	return output;
}

LMB_VS_OUTPUT_LM VertexLightmapped(VS_INPUT_UV2 input, uniform int geometry)
{
	LMB_VS_OUTPUT_LM output;
	float3 normal;
	float3 binormal;
	float3 tangent;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord1.xy = TransformUV(input.texCoord1, mUVBias[1]);
	output.texCoord1.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.colour = input.colour;
	output.texCoord.zw = input.lightmapCoord;
	return output;
}

LMB_VS_OUTPUT VS_DNLM0(VS_INPUT_UV2 input) { return VertexLit(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM0
LMB_VS_OUTPUT_LM VS_DNLM1(VS_INPUT_UV2 input) { return VertexLightmapped(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM1
LMB_VS_OUTPUT VS_SKLM0(VS_INPUT_UV2 input) { return VertexLit(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM0
LMB_VS_OUTPUT_LM VS_SKLM1(VS_INPUT_UV2 input) { return VertexLightmapped(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM1
LMB_VS_OUTPUT VS_STLM0(VS_INPUT_UV2 input) { return VertexLit(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM0
LMB_VS_OUTPUT_LM VS_STLM1(VS_INPUT_UV2 input) { return VertexLightmapped(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM1

float4 mDiffuseMultiplier0 : register(c104);
float4 mSpecularMultiplier0 : register(c105);
float4 mDiffuseMultiplier1 : register(c107);
float4 mSpecularMultiplier1 : register(c108);
float4 mLerpTextureReadMask : register(c110);
sampler2D texture0 : register(s0);
sampler2D specularMap0 : register(s1);
sampler2D diffuseBRDF0 : register(s2);
sampler2D specularBRDF0 : register(s3);
sampler2D texture1 : register(s4);
sampler2D specularMap1 : register(s5);
sampler2D diffuseBRDF1 : register(s6);
sampler2D specularBRDF1 : register(s7);
sampler2D lerpMaskTexture : register(s8);

struct PS_INPUT
{
	float3 worldPos : TEXCOORD3;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD4;
	half4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	half3 texCoord1 : TEXCOORD1;
	half4 normal : TEXCOORD2;
};

// Both layers wait in the surface until BRDFAlpha reads the mask, after the view lookups.
struct Surface
{
	half4 albedo;
	half3 specular;
	half selfIllum;
	half3 normal;
	float viewCoord;
	half4 albedo1;
	half4 specularSample0;
	half4 specularSample1;
	half mask;
	half4 diffuseMultiplier;
	half3 specularMultiplier;
};

Surface GetSurface(PS_INPUT input)
{
	Surface surface;
	surface.albedo = tex2D(texture0, input.texCoord.xy);
	surface.albedo1 = tex2D(texture1, input.texCoord1.xy);
	surface.specularSample0 = tex2D(specularMap0, input.texCoord.xy);
	surface.specularSample1 = tex2D(specularMap1, input.texCoord1.xy);
	surface.normal = input.normal.xyz;
	return surface;
}

half2 BRDFCoord(Surface surface, float lightTerm)
{
	return half2(surface.viewCoord, lightTerm * 0.5 + 0.5);
}

void AddBRDFLight(Surface surface, float2 brdfCoord, half3 colour, inout half3 diffuse, inout half3 specular)
{
	diffuse += colour * lerp(tex2Dlod(diffuseBRDF0, brdfCoord.xyyy).rgb, tex2Dlod(diffuseBRDF1, brdfCoord.xyyy).rgb,
		surface.mask);
	specular += colour * lerp(tex2Dlod(specularBRDF0, brdfCoord.xyyy).rgb, tex2Dlod(specularBRDF1, brdfCoord.xyyy).rgb,
		surface.mask);
}

// The mask picks its channel by mLerpTextureReadMask; it blends every term of the two layers.
half BRDFAlpha(inout Surface surface, PS_INPUT input, float2 brdfCoord)
{
	half4 ambient0 = tex2D(diffuseBRDF0, brdfCoord);
	half4 ambient1 = tex2D(diffuseBRDF1, brdfCoord);
	surface.mask = dot(tex2D(lerpMaskTexture, input.texCoord1.xy), mLerpTextureReadMask);
	surface.albedo = lerp(surface.albedo, surface.albedo1, surface.mask);
	half4 specular = lerp(surface.specularSample0, surface.specularSample1, surface.mask);
	surface.specular = specular.r;
	surface.selfIllum = specular.b;
	half alpha = lerp(ambient0.a, ambient1.a, surface.mask);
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

float FogCoord(PS_INPUT input)
{
	return input.texCoord1.z;
}

#define FLAT_SURFACE
#define CUSTOM_FOG_COORD
#define LINEAR_POINT_FALLOFF
#include "MaterialBRDF.hlsli"

#define LMASKBRDF_PS(sunlight, projectors, lightmap) 	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR 	{ return BRDFPixel(input, sunlight, projectors, lightmap); }

LMASKBRDF_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LMASKBRDF_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool order (same instructions)
LMASKBRDF_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 literal pool order (same instructions)
LMASKBRDF_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
LMASKBRDF_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 literal pool order (same instructions)
LMASKBRDF_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
LMASKBRDF_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 literal pool order (same instructions)
LMASKBRDF_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
LMASKBRDF_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 literal pool order (same instructions)
LMASKBRDF_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool order (same instructions)
LMASKBRDF_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 framework: the sun's lerp (one lrp fewer than the pak)
LMASKBRDF_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 framework: the sun's lerp (one lrp fewer than the pak)
