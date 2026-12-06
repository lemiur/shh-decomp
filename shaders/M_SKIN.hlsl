// M_SKIN -- the skin material (TRndMaterial_Skin): the normal-mapped material (M_NM) with the skin lighting of
// MaterialSkin.hlsli, whose rim light is tinted by a rim lighting map (s3) and whose subsurface light by a subsurface
// lighting map (s4; its alpha scales the light from behind). mSkinParams holds the rim width, the rim light's wrap
// round the surface and the subsurface width.
#include "Material.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
float2 mNormalAndParallaxScale : register(c106);
float mSpecularPower : register(c107);
sampler2D texture0 : register(s0);
sampler2D specularMap : register(s1);
sampler2D normalMap : register(s2);
sampler2D rimLightingMap : register(s3);
sampler2D subsurfaceLightingMap : register(s4);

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
	half3 rim;
	half4 subsurface;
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
	surface.rim = tex2D(rimLightingMap, input.texCoord.xy).rgb;
	surface.subsurface = tex2D(subsurfaceLightingMap, input.texCoord.xy);
	return surface;
}

#include "MaterialLighting.hlsli"
#include "MaterialSkin.hlsli"

VS_LIT(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define LIT_PS(sunlight, projectors, lightmap) \
	half4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return SkinPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool order (same instructions)
LIT_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 same instructions in another order or register allocation; the low build: literal pool order (same instructions)
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 same instructions in another order or register allocation; the low build: literal pool order (same instructions)
LIT_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 same instructions in another order or register allocation; the low build: literal pool order (same instructions)
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 same instructions in another order or register allocation; the low build: literal pool order (same instructions)
LIT_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 same instructions in another order or register allocation; the low build: literal pool order (same instructions)
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 same instructions in another order or register allocation; the low build: literal pool order (same instructions)
LIT_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 same instructions in another order or register allocation; the low build: literal pool order (same instructions)
LIT_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 same instructions in another order or register allocation; the low build: literal pool order (same instructions)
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
