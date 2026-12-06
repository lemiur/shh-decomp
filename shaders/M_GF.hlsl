// M_GF -- the ground-fog material (TRndMaterial_GroundFog): a normal-mapped fog surface whose alpha grows with the
// scene depth behind it, faded where it is seen edge-on and opened by the fog-hole map.
#include "Material.hlsli"

// The ground fog's vertex layouts: the fog factor rides in texCoord.z and the view depth in texCoord.w, and a
// lightmapped vertex passes its lightmap coordinates where an unlightmapped one passes its light direction.
struct GF_VS_OUTPUT
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD4;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD5;
	float4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
	float3 binormal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
};

struct GF_VS_OUTPUT_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD4;
	float4 colour : COLOR0;
	float2 lightmapCoord : TEXCOORD5;
	float4 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
	float3 binormal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
};

GF_VS_OUTPUT VertexLitGF(VS_INPUT input, uniform int geometry)
{
	GF_VS_OUTPUT output;
	float3 normal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, output.binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.texCoord.w = output.position.w;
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

GF_VS_OUTPUT_LM VertexLightmappedGF(VS_INPUT input, uniform int geometry)
{
	GF_VS_OUTPUT_LM output;
	float3 normal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, output.binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.texCoord.w = output.position.w;
	output.colour = input.colour;
	output.lightmapCoord = input.lightmapCoord;
	return output;
}

GF_VS_OUTPUT VS_DNLM0(VS_INPUT input) { return VertexLitGF(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM0
GF_VS_OUTPUT_LM VS_DNLM1(VS_INPUT input) { return VertexLightmappedGF(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM1
GF_VS_OUTPUT VS_SKLM0(VS_INPUT input) { return VertexLitGF(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM0
GF_VS_OUTPUT_LM VS_SKLM1(VS_INPUT input) { return VertexLightmappedGF(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM1
GF_VS_OUTPUT VS_STLM0(VS_INPUT input) { return VertexLitGF(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM0
GF_VS_OUTPUT_LM VS_STLM1(VS_INPUT input) { return VertexLightmappedGF(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM1

float4 mDiffuseMultiplier : register(c104);
float4 mInvViewDistMaxAlpha : register(c105);
float4 mDepthCoefficients : register(c106);
float4 mNormalParallaxScreenScale : register(c107);
float4x3 mHoleInvMatrix : register(c108);
float4x3 mParallaxRotMatrix : register(c112);
float4 mAveFogHoleDepthEdgeThreshold : register(c116);
sampler2D texture0 : register(s0);
sampler2D normalMap : register(s2);
sampler2D fogHoleMap : register(s3);
sampler2D depthMap : register(s4);

struct PS_INPUT
{
	float3 worldPos : TEXCOORD4;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD5;
	float2 lightmapCoord : TEXCOORD5;
	half4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	half4 normal : TEXCOORD1;
	half3 binormal : TEXCOORD2;
	half3 tangent : TEXCOORD3;
	float2 screenPos : VPOS;
};

struct Surface
{
	half4 albedo;
	half3 normal;
	float specularPower;
};

Surface GetSurface(PS_INPUT input)
{
	Surface surface;
	half4 bumpSample = tex2D(normalMap, input.texCoord.xy);
	half2 bump = (bumpSample.yw * 2 - 1) * mNormalParallaxScreenScale.x;
	surface.normal = normalize(bump.y * input.tangent + bump.x * input.binormal + input.normal.xyz);
	surface.albedo = tex2D(texture0, input.texCoord.xy);
	surface.specularPower = 1; // no specular: the lights' specular terms go unused
	return surface;
}

#define CUSTOM_BAKED_LIGHT
#define MATERIAL_PIXEL
#include "MaterialLighting.hlsli"

// The framework's baked light, but the lightmap (whose coordinates ride in TEXCOORD5) is doubled after the sum and
// lights no specular: the fog has none.
void BakedLight(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bLightmap, out half3 diffuse,
	out half3 specular, out half occlusion, out half bakedVisibility, out half bakedSunlight)
{
	if (bLightmap)
	{
		half3x3 tangentFrame = half3x3(input.tangent, input.binormal, input.normal.xyz);
		half3 basis0 = mul(bumpBasis[0], tangentFrame);
		half3 basis1 = mul(bumpBasis[1], tangentFrame);
		half3 basis2 = mul(bumpBasis[2], tangentFrame);
		float2 lightmapCoord = input.lightmapCoord;
		half3 lightmap0 = tex2D(lightMap, lightmapCoord).rgb;
		half3 lightmap1 = tex2D(lightMap, lightmapCoord + float2(0.5, 0)).rgb;
		half3 lightmap2 = tex2D(lightMap, lightmapCoord + float2(0, 0.5)).rgb;
		half4 lightmap3 = tex2D(lightMap, lightmapCoord + 0.5);
		bakedVisibility = lightmap3.z * 2;
		float weight0 = max(dot(basis0, surface.normal), 0.0f);
		float weight1 = max(dot(basis1, surface.normal), 0.0f);
		diffuse = weight0 * lightmap0 + weight1 * lightmap1;
		float weight2 = max(dot(basis2, surface.normal), 0.0f);
		diffuse += weight2 * lightmap2;
		diffuse *= 2;
		specular = 0;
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
		bakedVisibility = input.lightDir.w;
		bakedSunlight = input.lightColour.w;
	}
}

float4 GroundFog(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
	float2 screenCoord = input.screenPos * mNormalParallaxScreenScale.zw;
	half3 eyeDir = normalize(mEyePos.xyz - input.worldPos);
	Surface surface = GetSurface(input);
	half edge = min(dot(eyeDir, input.normal.xyz) + mAveFogHoleDepthEdgeThreshold.y, 1);
	edge = 1 - (1.0f - edge) / mAveFogHoleDepthEdgeThreshold.y;
	float sceneDepth = clamp(tex2Dlod(depthMap, float4(screenCoord, 0, 0)).x, mDepthCoefficients.z,
		mDepthCoefficients.w);
	sceneDepth = mDepthCoefficients.y / (sceneDepth - mDepthCoefficients.x);
	float fogDepth;
	if (mAveFogHoleDepthEdgeThreshold.x != 0)
	{
		// The hole map lies on the ground plane. (The lights below then see the flattened position too.)
		input.worldPos.y = 0;
		half2 holeCoord = mul(float4(input.worldPos, 1), mHoleInvMatrix).xz;
		half2 eyeTangent = half2(dot(eyeDir, input.tangent), dot(eyeDir, input.binormal));
		half hole = tex2D(fogHoleMap, holeCoord).y;
		half2 parallax = mul(float4(eyeTangent.x, 0, eyeTangent.y, 1), mParallaxRotMatrix).xz;
		holeCoord += (1.0f - hole) * mNormalParallaxScreenScale.y * parallax;
		hole = tex2D(fogHoleMap, holeCoord).y;
		fogDepth = input.texCoord.w + (1.0f - hole) * mAveFogHoleDepthEdgeThreshold.x;
	}
	else
	{
		fogDepth = input.texCoord.w;
	}
	float fogAlpha = clamp(max(sceneDepth - fogDepth, 0) * mInvViewDistMaxAlpha.x, 0, mInvViewDistMaxAlpha.y);

	half3 diffuse;
	half3 specular;
	half occlusion;
	LightSurface(input, surface, eyeDir, bSunlight, numProjectors, bLightmap, diffuse, specular, occlusion);
	half3 light = diffuse * occlusion + input.colour.rgb;
	half4 albedo = mDiffuseMultiplier * surface.albedo;
	half4 colour;
	colour.rgb = albedo.rgb * light;
	colour.a = edge * (fogAlpha * (albedo.a * input.colour.a));
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(input.texCoord.z, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}

#define GF_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return GroundFog(input, sunlight, projectors, lightmap); }

GF_PS(0, 0, 0) // SHADER-STUB: ps_3_0 PS_000 same instructions: literal pool order (c5/c6), and the fog depth and flattened y pack into r4, not r2
GF_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 same instructions in another order or register allocation
GF_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 same instructions in another order or register allocation
GF_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 same instructions in another order or register allocation
GF_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 same instructions in another order or register allocation
GF_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 same instructions in another order or register allocation
GF_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 same instructions in another order or register allocation
GF_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 same instructions in another order or register allocation
GF_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 same instructions in another order or register allocation
GF_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 same instructions in another order or register allocation
GF_PS(1, 0, 0) // SHADER-STUB: ps_3_0 PS_100 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 2, 0) // SHADER-STUB: ps_3_0 PS_120 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 3, 0) // SHADER-STUB: ps_3_0 PS_130 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 framework: the sun's lerp (one lrp fewer than the pak)
GF_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 framework: the sun's lerp (one lrp fewer than the pak)
