// M_DISPNM -- the displaced normal-mapped material (TRndMaterial_DisplacedNormalMap): the normal-mapped material
// (M_NM) whose texture coordinates are first moved by a displacement map (s3, filtered by hand). Each of its texels
// holds the coordinates to sample the other textures at (xy), an ambient occlusion term (z, scaled by
// mAmbientOcclusionRange) and an opacity (w); the occlusion and the opacity apply after the fog.
#include "Material.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
float2 mNormalAndParallaxScale : register(c106);
float mSpecularPower : register(c107);
float mAmbientOcclusionRange : register(c108);
float4 mDisplacementTextureScales : register(c109);
sampler2D texture0 : register(s0);
sampler2D specularMap : register(s1);
sampler2D normalMap : register(s2);
sampler2D displacementMap : register(s3);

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

// Bilinear filtering of the displacement map: mDisplacementTextureScales holds its size (xy) and texel size (zw).
half4 SampleDisplacement(float2 texCoord)
{
	half2 weight = frac(texCoord * mDisplacementTextureScales.xy);
	half2 base = texCoord - weight * mDisplacementTextureScales.zw;
	half4 sample00 = tex2D(displacementMap, base);
	half4 sample10 = tex2D(displacementMap, base + float2(mDisplacementTextureScales.z, 0));
	half4 sample01 = tex2D(displacementMap, base + float2(0, mDisplacementTextureScales.w));
	half4 sample11 = tex2D(displacementMap, base + mDisplacementTextureScales.zw);
	return lerp(lerp(sample00, sample10, weight.x), lerp(sample01, sample11, weight.x), weight.y);
}

float4 DisplacedPixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
	half4 displacement = SampleDisplacement(input.texCoord.xy);
	// The displacement takes effect where it moves the coordinates by more than six texels, fully from nine.
	half fade = length(displacement.xy - input.texCoord.xy) * mDisplacementTextureScales.x - 6;
	fade = clamp(fade / 3, 0.0f, 0.999);
	half2 texCoord = lerp(input.texCoord.xy, displacement.xy, fade);
	input.texCoord.xy = texCoord;
	float4 colour = LitPixel(input, bSunlight, numProjectors, bLightmap);
	colour.rgb *= displacement.z * mAmbientOcclusionRange;
	colour.a *= displacement.w;
	return colour;
}

VS_LIT(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define LIT_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return DisplacedPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER: ps_3_0 PS_001
LIT_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 literal pool order (same instructions)
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
LIT_PS(0, 2, 0) // SHADER: ps_3_0 PS_020
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
LIT_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 matches SHADERS.PAK; the low build: literal pool order (same instructions)
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
LIT_PS(0, 4, 0) // SHADER: ps_3_0 PS_040
LIT_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool order (same instructions)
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
