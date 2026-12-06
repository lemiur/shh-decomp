// M_DNM -- the dual normal-mapped material (TRndMaterial_DualNormalMap): diffuse texture and specular map on the
// first UV set, and two normal maps, the first on the first UV set and the second on the second, scaled by
// mNormalAndParallaxScale.x and .y; the surface normal is the average of the two.
#include "Material.hlsli"

// The vertex layout: a second UV set (TEXCOORD1, through mUVBias[1]) in texCoord.zw and a second tangent frame
// (BINORMAL1, TANGENT1) behind the first, so the lightmap coordinates come from TEXCOORD2 and every interpolator
// behind the tangents moves up two; a lightmapped vertex passes its lightmap coordinates in TEXCOORD7, where an
// unlightmapped one passes its light direction.
struct VS_INPUT_DUALNM
{
	float4 position : POSITION;
	float4 normal : NORMAL;
	float4 lightDir : NORMAL1;
	float4 lightColour : COLOR1;
	float2 lightmapCoord : TEXCOORD2;
	float4 blendWeights : BLENDWEIGHT;
	float4 blendIndices : BLENDINDICES;
	float4 binormal : BINORMAL;
	float4 tangent : TANGENT;
	float4 binormal1 : BINORMAL1;
	float4 tangent1 : TANGENT1;
	float2 texCoord : TEXCOORD0;
	float2 texCoord1 : TEXCOORD1;
	float4 colour : COLOR0;
};

struct VS_OUTPUT_DUALNM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD6;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD7;
	float4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
	float4 binormal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
	float3 binormal1 : TEXCOORD4;
	float3 tangent1 : TEXCOORD5;
};

struct VS_OUTPUT_DUALNM_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD6;
	float4 colour : COLOR0;
	float2 lightmapCoord : TEXCOORD7;
	float4 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
	float4 binormal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
	float3 binormal1 : TEXCOORD4;
	float3 tangent1 : TEXCOORD5;
};

// Material.hlsli's TransformVertex, with the second tangent frame.
void TransformVertex(VS_INPUT_DUALNM input, uniform int geometry, out float4 position, out float4 worldPos,
	out float3 normal, out float3 binormal, out float3 tangent, out float3 binormal1, out float3 tangent1)
{
	normal = UnpackNormal(input.normal);
	binormal = UnpackNormal(input.binormal);
	tangent = UnpackNormal(input.tangent);
	binormal1 = UnpackNormal(input.binormal1);
	tangent1 = UnpackNormal(input.tangent1);
	if (geometry == GEOMETRY_DYNAMIC)
	{
		worldPos = float4(mul(input.position, mWorld), 1);
		position = mul(input.position, mWorldViewProj);
		normal = mul(normal, (float3x3)mWorld);
		binormal = mul(binormal, (float3x3)mWorld);
		tangent = mul(tangent, (float3x3)mWorld);
		binormal1 = mul(binormal1, (float3x3)mWorld);
		tangent1 = mul(tangent1, (float3x3)mWorld);
	}
	else if (geometry == GEOMETRY_SKINNED)
	{
		float4x3 skinning = transpose(SkinningMatrix(input.blendWeights, input.blendIndices));
		normal = mul(normal, (float3x3)skinning);
		binormal = mul(binormal, (float3x3)skinning);
		tangent = mul(tangent, (float3x3)skinning);
		binormal1 = mul(binormal1, (float3x3)skinning);
		tangent1 = mul(tangent1, (float3x3)skinning);
		worldPos = float4(mul(input.position, skinning), 1);
		position = mul(worldPos, mWorldViewProj);
	}
	else
	{
		worldPos = input.position;
		position = mul(input.position, mWorldViewProj);
	}
}

VS_OUTPUT_DUALNM VertexLitDualNM(VS_INPUT_DUALNM input, uniform int geometry)
{
	VS_OUTPUT_DUALNM output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent,
		output.binormal1, output.tangent1);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.zw = TransformUV(input.texCoord1, mUVBias[1]);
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

VS_OUTPUT_DUALNM_LM VertexLightmappedDualNM(VS_INPUT_DUALNM input, uniform int geometry)
{
	VS_OUTPUT_DUALNM_LM output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent,
		output.binormal1, output.tangent1);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.zw = TransformUV(input.texCoord1, mUVBias[1]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
	output.colour = input.colour;
	output.lightmapCoord = input.lightmapCoord;
	return output;
}

VS_OUTPUT_DUALNM VS_DNLM0(VS_INPUT_DUALNM input) { return VertexLitDualNM(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM0
VS_OUTPUT_DUALNM_LM VS_DNLM1(VS_INPUT_DUALNM input) { return VertexLightmappedDualNM(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM1
VS_OUTPUT_DUALNM VS_SKLM0(VS_INPUT_DUALNM input) { return VertexLitDualNM(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM0
VS_OUTPUT_DUALNM_LM VS_SKLM1(VS_INPUT_DUALNM input) { return VertexLightmappedDualNM(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM1
VS_OUTPUT_DUALNM VS_STLM0(VS_INPUT_DUALNM input) { return VertexLitDualNM(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM0
VS_OUTPUT_DUALNM_LM VS_STLM1(VS_INPUT_DUALNM input) { return VertexLightmappedDualNM(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM1

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
float4 mNormalAndParallaxScale : register(c106);
float mSpecularPower : register(c107);
sampler2D texture0 : register(s0);
sampler2D specularMap : register(s1);
sampler2D normalMap0 : register(s2);
sampler2D normalMap1 : register(s3);

struct PS_INPUT
{
	float3 worldPos : TEXCOORD6;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD7;
	float2 lightmapCoord : TEXCOORD7;
	half4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	half4 normal : TEXCOORD1;
	half4 binormal : TEXCOORD2;
	half3 tangent : TEXCOORD3;
	half3 binormal1 : TEXCOORD4;
	half3 tangent1 : TEXCOORD5;
};

struct Surface
{
	half4 albedo;
	half3 specular;
	half selfIllum;
	half3 normal;
	float specularPower;
};

// The second normal map is put in the second tangent frame's tangent and the first frame's binormal.
Surface GetSurface(PS_INPUT input)
{
	Surface surface;
	surface.albedo = tex2D(texture0, input.texCoord.xy);
	half4 specular = tex2D(specularMap, input.texCoord.xy);
	surface.specular = mEnableParallaxSelfIllum.x ? specular.r : specular.rgb;
	surface.selfIllum = specular.b * mEnableParallaxSelfIllum.x;
	half4 bumpSample0 = tex2D(normalMap0, input.texCoord.xy);
	half2 bump0 = (bumpSample0.yw * 2 - 1) * mNormalAndParallaxScale.x;
	half3 normal0 = normalize(bump0.y * input.tangent + bump0.x * input.binormal.xyz + input.normal.xyz);
	half4 bumpSample1 = tex2D(normalMap1, input.texCoord.zw);
	half2 bump1 = (bumpSample1.yw * 2 - 1) * mNormalAndParallaxScale.y;
	half3 normal1 = normalize(bump1.y * input.tangent1 + bump1.x * input.binormal.xyz + input.normal.xyz);
	surface.normal = (normal0 + normal1) * 0.5;
	surface.specularPower = mSpecularPower;
	return surface;
}

// The lightmap coordinates ride in TEXCOORD7, not in texCoord.zw.
#define CUSTOM_LIGHTMAP_COORD
float2 LightmapCoord(PS_INPUT input) { return input.lightmapCoord; }
#include "MaterialLighting.hlsli"

#define LIT_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return LitPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool order (same instructions)
LIT_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 same instructions in another order or register allocation
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
LIT_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 literal pool order (same instructions); the low build: same instructions in another order or register allocation
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
LIT_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 same instructions in another order or register allocation
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
LIT_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 same instructions in another order or register allocation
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
