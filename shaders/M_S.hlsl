// M_S -- the specular material (TRndMaterial_Specular): diffuse texture and specular map (red specular and blue
// self-illumination when mEnableParallaxSelfIllum.x is set) on the interpolated normal, without a tangent frame.
#include "MaterialVertexNoTangent.hlsli"

// The vertex input of a material without a tangent frame: the texture coordinates follow the normal. The output
// is MaterialVertexNoTangent.hlsli's layout.
struct VS_INPUT_S
{
	float4 position : POSITION;
	float4 normal : NORMAL;
	float2 texCoord : TEXCOORD0;
	float4 lightDir : NORMAL1;
	float4 lightColour : COLOR1;
	float2 lightmapCoord : TEXCOORD1;
	float4 blendWeights : BLENDWEIGHT;
	float4 blendIndices : BLENDINDICES;
	float4 colour : COLOR0;
};

void TransformVertex(VS_INPUT_S input, uniform int geometry, out float4 position, out float4 worldPos,
	out float3 normal)
{
	normal = UnpackNormal(input.normal);
	if (geometry == GEOMETRY_DYNAMIC)
	{
		worldPos = float4(mul(input.position, mWorld), 1);
		position = mul(input.position, mWorldViewProj);
		normal = mul(normal, (float3x3)mWorld);
	}
	else if (geometry == GEOMETRY_SKINNED)
	{
		float4x3 skinning = transpose(SkinningMatrix(input.blendWeights, input.blendIndices));
		normal = mul(normal, (float3x3)skinning);
		worldPos = float4(mul(input.position, skinning), 1);
		position = mul(worldPos, mWorldViewProj);
	}
	else
	{
		worldPos = input.position;
		position = mul(input.position, mWorldViewProj);
	}
}

VS_OUTPUT_NOTANGENT VertexLitS(VS_INPUT_S input, uniform int geometry)
{
	VS_OUTPUT_NOTANGENT output;
	float3 normal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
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

VS_OUTPUT_NOTANGENT_LM VertexLightmappedS(VS_INPUT_S input, uniform int geometry)
{
	VS_OUTPUT_NOTANGENT_LM output;
	float3 normal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.colour = input.colour;
	output.lightmapCoord = input.lightmapCoord;
	return output;
}

VS_OUTPUT_NOTANGENT VS_DNLM0(VS_INPUT_S input) { return VertexLitS(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM0
VS_OUTPUT_NOTANGENT_LM VS_DNLM1(VS_INPUT_S input) { return VertexLightmappedS(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM1
VS_OUTPUT_NOTANGENT VS_SKLM0(VS_INPUT_S input) { return VertexLitS(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM0
VS_OUTPUT_NOTANGENT_LM VS_SKLM1(VS_INPUT_S input) { return VertexLightmappedS(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM1
VS_OUTPUT_NOTANGENT VS_STLM0(VS_INPUT_S input) { return VertexLitS(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM0
VS_OUTPUT_NOTANGENT_LM VS_STLM1(VS_INPUT_S input) { return VertexLightmappedS(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM1

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
float mSpecularPower : register(c107);
sampler2D texture0 : register(s0);
sampler2D specularMap : register(s1);

struct PS_INPUT
{
	float3 worldPos : TEXCOORD2;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD3;
	half2 lightmapCoord : TEXCOORD3;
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
	float specularPower;
};

Surface GetSurface(PS_INPUT input)
{
	Surface surface;
	surface.albedo = tex2D(texture0, input.texCoord.xy);
	half4 specular = tex2D(specularMap, input.texCoord.xy);
	surface.specular = mEnableParallaxSelfIllum.x ? specular.r : specular.rgb;
	surface.selfIllum = specular.b * mEnableParallaxSelfIllum.x;
	surface.normal = normalize(input.normal.xyz);
	surface.specularPower = mSpecularPower;
	return surface;
}

#define CUSTOM_BAKED_LIGHT
#define MATERIAL_PIXEL
#include "MaterialLighting.hlsli"

// Without a tangent frame the surface faces each lightmap basis direction alike, at 1/sqrt(3), and the baked light
// comes along the normal. The vertex light carries no baked visibility or sunlight.
void BakedLight(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bLightmap, out half3 diffuse,
	out half3 specular, out half occlusion, out half bakedVisibility, out half bakedSunlight)
{
	if (bLightmap)
	{
		float weight = 0.57735027;
		half2 lightmapCoord = input.lightmapCoord;
		half3 lightmap0 = tex2D(lightMap, lightmapCoord).rgb * 2;
		half3 lightmap1 = tex2D(lightMap, lightmapCoord + half2(0.5, 0)).rgb * 2;
		half3 lightmap2 = tex2D(lightMap, lightmapCoord + half2(0, 0.5)).rgb * 2;
		half4 lightmap3 = tex2D(lightMap, lightmapCoord + 0.5);
		bakedVisibility = lightmap3.z * 2;
		diffuse = weight * lightmap0 + weight * lightmap1;
		diffuse += weight * lightmap2;
		half3 halfVector = HalfVector(eyeDir + surface.normal);
		specular = (lightmap0 + lightmap1 + lightmap2)
			* SpecularPower(dot(halfVector, surface.normal), surface.specularPower);
		occlusion = lightmap3.x;
		bakedSunlight = lightmap3.y;
	}
	else
	{
		half lightAmount = max(dot(surface.normal, input.lightDir.xyz), 0);
		half3 halfVector = HalfVector(eyeDir + input.lightDir.xyz);
		diffuse = lightAmount * input.lightColour.rgb * mAmbTintAndLerp.rgb + mAmbAdd;
		specular = diffuse * SpecularPower(dot(halfVector, surface.normal), surface.specularPower);
		occlusion = input.normal.w;
		bakedVisibility = 1;
		bakedSunlight = 1;
	}
}

float4 SpecularPixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
	Surface surface = GetSurface(input);
	float3 toEye = mEyePos.xyz - input.worldPos;
	half3 eyeDir = toEye * rsqrt(dot(toEye, toEye) + 1e-10);
	half3 diffuse;
	half3 specular;
	half occlusion;
	LightSurface(input, surface, eyeDir, bSunlight, numProjectors, bLightmap, diffuse, specular, occlusion);
	half3 light = diffuse * occlusion + input.colour.rgb;
	specular *= occlusion;
	half4 albedo = mDiffuseMultiplier * surface.albedo;
	half4 colour;
	half3 specularColour = surface.specular * mSpecularMultiplier.rgb;
	colour.rgb = albedo.rgb * light + specular * specularColour;
	colour.rgb = lerp(colour.rgb, albedo.rgb, surface.selfIllum);
	colour.a = albedo.a * input.colour.a;
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(input.texCoord.z, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}

#define S_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return SpecularPixel(input, sunlight, projectors, lightmap); }

S_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
S_PS(0, 0, 1) // SHADER: ps_3_0 PS_001
S_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 matches SHADERS.PAK; the low build: literal pool order (same instructions)
S_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
S_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 literal pool order (same instructions)
S_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
S_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 literal pool order (same instructions)
S_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
S_PS(0, 4, 0) // SHADER: ps_3_0 PS_040
S_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool order (same instructions)
S_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
S_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 framework: the sun's lerp (one lrp fewer than the pak); the low build: same instructions in another order or register allocation
