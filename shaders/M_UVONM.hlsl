// M_UVONM -- the UVs-opacity normal-mapped material (TRndMaterial_UVsOpacityNormalMap): M_NM's surface with each
// texture on its own UV set (diffuse on the first, specular map on the second, normal map on the third), lit by the
// shared framework.
#include "Material.hlsli"

// The vertex layout: four texture coordinate sets (TEXCOORD0-3, through mUVBias[0-3]) packed in pairs into TEXCOORD0
// and TEXCOORD1, the tangent frame behind them, and the lightmap coordinates read from TEXCOORD4 and passed in
// TEXCOORD6, where an unlightmapped vertex passes its light direction.
struct VS_INPUT_UV4
{
	float4 position : POSITION;
	float4 normal : NORMAL;
	float4 lightDir : NORMAL1;
	float4 lightColour : COLOR1;
	float2 lightmapCoord : TEXCOORD4;
	float4 blendWeights : BLENDWEIGHT;
	float4 blendIndices : BLENDINDICES;
	float4 binormal : BINORMAL;
	float4 tangent : TANGENT;
	float2 texCoord : TEXCOORD0;
	float2 texCoord1 : TEXCOORD1;
	float2 texCoord2 : TEXCOORD2;
	float2 texCoord3 : TEXCOORD3;
	float4 colour : COLOR0;
};

struct VS_OUTPUT_UV4
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD5;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD6;
	float4 lightColour : COLOR1;
	float4 texCoord01 : TEXCOORD0;
	float4 texCoord23 : TEXCOORD1;
	float4 normal : TEXCOORD2;
	float4 binormal : TEXCOORD3;
	float3 tangent : TEXCOORD4;
};

struct VS_OUTPUT_UV4_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD5;
	float4 colour : COLOR0;
	float2 lightmapCoord : TEXCOORD6;
	float4 texCoord01 : TEXCOORD0;
	float4 texCoord23 : TEXCOORD1;
	float4 normal : TEXCOORD2;
	float4 binormal : TEXCOORD3;
	float3 tangent : TEXCOORD4;
};

void TransformVertex(VS_INPUT_UV4 input, uniform int geometry, out float4 position, out float4 worldPos,
	out float3 normal, out float3 binormal, out float3 tangent)
{
	normal = UnpackNormal(input.normal);
	binormal = UnpackNormal(input.binormal);
	tangent = UnpackNormal(input.tangent);
	if (geometry == GEOMETRY_DYNAMIC)
	{
		worldPos = float4(mul(input.position, mWorld), 1);
		position = mul(input.position, mWorldViewProj);
		normal = mul(normal, (float3x3)mWorld);
		binormal = mul(binormal, (float3x3)mWorld);
		tangent = mul(tangent, (float3x3)mWorld);
	}
	else if (geometry == GEOMETRY_SKINNED)
	{
		float4x3 skinning = transpose(SkinningMatrix(input.blendWeights, input.blendIndices));
		normal = mul(normal, (float3x3)skinning);
		binormal = mul(binormal, (float3x3)skinning);
		tangent = mul(tangent, (float3x3)skinning);
		worldPos = float4(mul(input.position, skinning), 1);
		position = mul(worldPos, mWorldViewProj);
	}
	else
	{
		worldPos = input.position;
		position = mul(input.position, mWorldViewProj);
	}
}

VS_OUTPUT_UV4 VertexLitUV4(VS_INPUT_UV4 input, uniform int geometry)
{
	VS_OUTPUT_UV4 output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord01.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord01.zw = TransformUV(input.texCoord1, mUVBias[1]);
	output.texCoord23.xy = TransformUV(input.texCoord2, mUVBias[2]);
	output.texCoord23.zw = TransformUV(input.texCoord3, mUVBias[3]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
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

VS_OUTPUT_UV4_LM VertexLightmappedUV4(VS_INPUT_UV4 input, uniform int geometry)
{
	VS_OUTPUT_UV4_LM output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord01.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord01.zw = TransformUV(input.texCoord1, mUVBias[1]);
	output.texCoord23.xy = TransformUV(input.texCoord2, mUVBias[2]);
	output.texCoord23.zw = TransformUV(input.texCoord3, mUVBias[3]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
	output.colour = input.colour;
	output.lightmapCoord = input.lightmapCoord;
	return output;
}

VS_OUTPUT_UV4 VS_DNLM0(VS_INPUT_UV4 input) { return VertexLitUV4(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM0
VS_OUTPUT_UV4_LM VS_DNLM1(VS_INPUT_UV4 input) { return VertexLightmappedUV4(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM1
VS_OUTPUT_UV4 VS_SKLM0(VS_INPUT_UV4 input) { return VertexLitUV4(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM0
VS_OUTPUT_UV4_LM VS_SKLM1(VS_INPUT_UV4 input) { return VertexLightmappedUV4(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM1
VS_OUTPUT_UV4 VS_STLM0(VS_INPUT_UV4 input) { return VertexLitUV4(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM0
VS_OUTPUT_UV4_LM VS_STLM1(VS_INPUT_UV4 input) { return VertexLightmappedUV4(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM1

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
	float3 worldPos : TEXCOORD5;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD6;
	float2 lightmapCoord : TEXCOORD6;
	half4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	float4 texCoord1 : TEXCOORD1;
	half4 normal : TEXCOORD2;
	half4 binormal : TEXCOORD3;
	half3 tangent : TEXCOORD4;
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
	half4 bumpSample = tex2D(normalMap, input.texCoord1.xy);
	half2 bump = (bumpSample.yw * 2 - 1) * mNormalAndParallaxScale.x;
	surface.normal = normalize(bump.y * input.tangent + bump.x * input.binormal.xyz + input.normal.xyz);
	surface.albedo = tex2D(texture0, input.texCoord.xy);
	half4 specular = tex2D(specularMap, input.texCoord.zw);
	surface.specular = mEnableParallaxSelfIllum.x ? specular.r : specular.rgb;
	surface.selfIllum = specular.b * mEnableParallaxSelfIllum.x;
	surface.specularPower = mSpecularPower;
	return surface;
}

// The lightmap coordinates ride in TEXCOORD6, not in texCoord.zw.
#define CUSTOM_LIGHTMAP_COORD
float2 LightmapCoord(PS_INPUT input) { return input.lightmapCoord; }
#include "MaterialLighting.hlsli"

#define LIT_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return LitPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool order (same instructions)
LIT_PS(0, 1, 0) // SHADER: ps_3_0 PS_010
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
LIT_PS(0, 2, 0) // SHADER: ps_3_0 PS_020
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
LIT_PS(0, 3, 0) // SHADER: ps_3_0 PS_030
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 matches SHADERS.PAK; the low build: literal pool order (same instructions)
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
