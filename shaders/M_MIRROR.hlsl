// M_MIRROR -- the mirror material (TRndMaterial_Mirror): the planar reflection, sampled at the pixel's screen
// position, bent by a normal map, sharpened by a contrast curve, blurred towards grazing angles, and modulated by
// the diffuse texture. It takes no light, so its twenty pixel shaders are one; its vertex shaders are the
// normal-mapped materials' (M_NM's).
#include "Material.hlsli"
#include "M_Unlit.hlsli"

float4 mEyePos : register(c0);
float2 mNormalAndParallaxScale : register(c105);
float4 mContrastParams : register(c106);
float4 mBlurParams : register(c107);
float4 mInvScreenSize : register(c108);
float4x3 mView : register(c109);
sampler2D normalMap : register(s1);
sampler2D reflectionTexture : register(s2);

VS_LIT(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

struct PS_INPUT
{
	float3 worldPos : TEXCOORD4;
	half4 colour : COLOR0;
	float2 texCoord : TEXCOORD0;
	float3 normal : TEXCOORD1;
	half4 binormal : TEXCOORD2;
	half3 tangent : TEXCOORD3;
};

half3 BumpedNormal(half2 bump, half3 normal, half3 binormal, half3 tangent)
{
	return normalize(bump.y * tangent + bump.x * binormal + normal);
}

half4 Mirror(PS_INPUT input, float2 screenPos)
{
	half4 bumpSample = tex2D(normalMap, input.texCoord);
	half2 bump = (bumpSample.yw * 2 - 1) * mNormalAndParallaxScale.x;
	half3 normal = BumpedNormal(bump, input.normal, input.binormal.xyz, input.tangent);

	// Offset the reflection by how far the bumped normal turns from the vertex normal across the screen.
	float2 distortion;
	distortion.x = dot(normal, mView._m00_m10_m20) - dot(input.normal, mView._m00_m10_m20);
	distortion.y = dot(normal, mView._m01_m11_m21) - dot(input.normal, mView._m01_m11_m21);
	distortion *= float2(0.05, -0.05);
	float2 reflectionCoord = screenPos * mInvScreenSize.xy + distortion;

	half3 eyeDir = normalize(mEyePos.xyz - input.worldPos);
	half facing = dot(normal, eyeDir);
	half blur = saturate(pow(facing, mBlurParams.y));
	blur *= mBlurParams.x;
	float fresnel = saturate(pow(1.0f - facing, mContrastParams.z));
	half4 reflection = tex2Dlod(reflectionTexture, float4(reflectionCoord, 0, blur));
	reflection.rgb = pow(reflection.rgb, mContrastParams.x);
	reflection.rgb *= mContrastParams.y;
	reflection.rgb *= fresnel;

	half4 albedo = tex2D(texture0, input.texCoord);
	albedo.rgb *= reflection.rgb;
	albedo *= mDiffuseMultiplier;
	half4 colour;
	colour.rgb = albedo.rgb * (input.colour.rgb + 1);
	colour.a = albedo.a * input.colour.a;
	return FinalColour(colour, input.binormal.w);
}

#define MIRROR_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input, float2 screenPos : VPOS) : COLOR \
	{ return Mirror(input, screenPos); }

MIRROR_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
MIRROR_PS(0, 0, 1) // SHADER: ps_3_0 PS_001
MIRROR_PS(0, 1, 0) // SHADER: ps_3_0 PS_010
MIRROR_PS(0, 1, 1) // SHADER: ps_3_0 PS_011
MIRROR_PS(0, 2, 0) // SHADER: ps_3_0 PS_020
MIRROR_PS(0, 2, 1) // SHADER: ps_3_0 PS_021
MIRROR_PS(0, 3, 0) // SHADER: ps_3_0 PS_030
MIRROR_PS(0, 3, 1) // SHADER: ps_3_0 PS_031
MIRROR_PS(0, 4, 0) // SHADER: ps_3_0 PS_040
MIRROR_PS(0, 4, 1) // SHADER: ps_3_0 PS_041
MIRROR_PS(1, 0, 0) // SHADER: ps_3_0 PS_100
MIRROR_PS(1, 0, 1) // SHADER: ps_3_0 PS_101
MIRROR_PS(1, 1, 0) // SHADER: ps_3_0 PS_110
MIRROR_PS(1, 1, 1) // SHADER: ps_3_0 PS_111
MIRROR_PS(1, 2, 0) // SHADER: ps_3_0 PS_120
MIRROR_PS(1, 2, 1) // SHADER: ps_3_0 PS_121
MIRROR_PS(1, 3, 0) // SHADER: ps_3_0 PS_130
MIRROR_PS(1, 3, 1) // SHADER: ps_3_0 PS_131
MIRROR_PS(1, 4, 0) // SHADER: ps_3_0 PS_140
MIRROR_PS(1, 4, 1) // SHADER: ps_3_0 PS_141
