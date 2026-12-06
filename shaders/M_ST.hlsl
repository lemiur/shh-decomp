// M_ST -- the single-texture material (TRndMaterial_SingleTexture): one diffuse texture lit by the baked vertex
// light or the lightmap, with no normal map and no dynamic lights.
//
// The permutation scheme every lit material file follows (LoadMaterialShaders and SetMaterialShaders in
// RndMaterialShaders_DX9.hpp):
// - VS_<geometry>LM<lightmap>: geometry is the renderable's TRndMaterialGeomHint, DN unskinned dynamic (mWorld
//   transforms it), SK skinned dynamic (mSkinningMatrices, already in world space) or ST unskinned static (stored
//   in world space); LM1 when the renderable is lightmapped. An LM0 vertex carries its light to the pixel shader:
//   static geometry a baked direction (NORMAL1) and colour (COLOR1), dynamic geometry its normal and the ambient
//   cube's colour (mVtxAmbColours). An LM1 vertex carries the lightmap coordinates (TEXCOORD1) instead.
// - PS_<sunlight><projectors><lightmap>: sunlight 0/1, the number of projected lights 0 to 4, lightmap 0/1
//   (s_colorPixelShaders[bUseSunlight][numProjectors][bUseLightmaps]). This material ignores the first two digits,
//   so its ten PS_xy0 and its ten PS_xy1 are each one shader.
#include "MaterialVertexNoTangent.hlsli"
#include "M_Unlit.hlsli"

float4 mAmbTintAndLerp : register(c96);
float3 mAmbAdd : register(c97);
sampler2D lightMap : register(s9);

VS_LIT_NOTANGENT(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED_NOTANGENT(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT_NOTANGENT(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED_NOTANGENT(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT_NOTANGENT(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED_NOTANGENT(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

struct PS_INPUT
{
	half4 colour : COLOR0;
	half4 lighting : TEXCOORD3; // the light direction, or the lightmap coordinates
	half4 lightColour : COLOR1;
	half3 texCoord : TEXCOORD0;
	half4 normal : TEXCOORD1;
};

// The three directional lightmaps sit in three quarters of the atlas, the occlusion in the fourth. A surface
// without a normal map faces each basis direction alike, at 1/sqrt(3).
half3 FlatLightmap(half2 lightmapCoord)
{
	float weight = 0.57735027;
	half3 lightmap0 = tex2D(lightMap, lightmapCoord).rgb;
	half3 lightmap1 = tex2D(lightMap, lightmapCoord + half2(0.5, 0)).rgb;
	half3 lightmap2 = tex2D(lightMap, lightmapCoord + half2(0, 0.5)).rgb;
	half occlusion = tex2D(lightMap, lightmapCoord + 0.5).x;
	half3 light = weight * lightmap0 + weight * lightmap1;
	light += weight * lightmap2;
	return light * occlusion;
}

half4 SingleTexture(PS_INPUT input, uniform bool bLightmap)
{
	half3 light;
	if (bLightmap)
	{
		light = FlatLightmap(input.lighting.xy) * 2 + input.colour.rgb;
	}
	else
	{
		half4 normal = input.normal;
		light = max(dot(normal.xyz, input.lighting.xyz), 0) * input.lightColour.rgb * mAmbTintAndLerp.rgb + mAmbAdd;
		light = light * normal.w + input.colour.rgb;
	}
	half4 albedo = tex2D(texture0, input.texCoord.xy);
	albedo *= mDiffuseMultiplier;
	half4 colour;
	colour.rgb = light * albedo.rgb;
	colour.a = albedo.a * input.colour.a;
	return FinalColour(colour, input.texCoord.z);
}

#define ST_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR { return SingleTexture(input, lightmap); }

ST_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
ST_PS(0, 0, 1) // SHADER: ps_3_0 PS_001
ST_PS(0, 1, 0) // SHADER: ps_3_0 PS_010
ST_PS(0, 1, 1) // SHADER: ps_3_0 PS_011
ST_PS(0, 2, 0) // SHADER: ps_3_0 PS_020
ST_PS(0, 2, 1) // SHADER: ps_3_0 PS_021
ST_PS(0, 3, 0) // SHADER: ps_3_0 PS_030
ST_PS(0, 3, 1) // SHADER: ps_3_0 PS_031
ST_PS(0, 4, 0) // SHADER: ps_3_0 PS_040
ST_PS(0, 4, 1) // SHADER: ps_3_0 PS_041
ST_PS(1, 0, 0) // SHADER: ps_3_0 PS_100
ST_PS(1, 0, 1) // SHADER: ps_3_0 PS_101
ST_PS(1, 1, 0) // SHADER: ps_3_0 PS_110
ST_PS(1, 1, 1) // SHADER: ps_3_0 PS_111
ST_PS(1, 2, 0) // SHADER: ps_3_0 PS_120
ST_PS(1, 2, 1) // SHADER: ps_3_0 PS_121
ST_PS(1, 3, 0) // SHADER: ps_3_0 PS_130
ST_PS(1, 3, 1) // SHADER: ps_3_0 PS_131
ST_PS(1, 4, 0) // SHADER: ps_3_0 PS_140
ST_PS(1, 4, 1) // SHADER: ps_3_0 PS_141
