// M_DYNWATER -- the dynamic water material (TRndMaterial_DynamicWater), drawn over the water simulation
// (Water.hlsl, RndTextureProcedure_DynamicWater): the vertex shader lifts each vertex along its normal by the
// height texture (vertexTexture); the pixel shader takes its normal from the simulation texture (filtered by hand),
// roughens it with two scrolling ripple maps, moves the surface to the pixel's own height, and blends the lit,
// refracted diffuse texture towards the reflection (the planar reflection bent by the normal, or the cube map) by a
// Fresnel term. The water receives no shadows and its baked light carries no occlusion.
#include "MaterialVertexSecondUV.hlsli"

float mVSDisplacementScale : register(c218);
float mVSDisplacementClamp : register(c219);
sampler2D vertexTexture : register(s0);

struct WATER_VS_OUTPUT
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD5;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD6;
	float4 lightColour : COLOR1;
	float2 texCoord : TEXCOORD0;
	float3 texCoord1 : TEXCOORD1;
	float4 normal : TEXCOORD2;
	float4 binormal : TEXCOORD3;
	float3 tangent : TEXCOORD4;
};

struct WATER_VS_OUTPUT_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD5;
	float4 colour : COLOR0;
	float4 texCoord : TEXCOORD0;
	float3 texCoord1 : TEXCOORD1;
	float4 normal : TEXCOORD2;
	float4 binormal : TEXCOORD3;
	float3 tangent : TEXCOORD4;
};

float VertexDisplacement(float2 texCoord)
{
	float height = tex2Dlod(vertexTexture, float4(texCoord, 0, 0)).x;
	return clamp(height, -mVSDisplacementClamp, mVSDisplacementClamp) * mVSDisplacementScale;
}

WATER_VS_OUTPUT VertexLitWater(VS_INPUT_UV2 input, uniform int geometry)
{
	WATER_VS_OUTPUT output;
	float3 direction = UnpackNormal(input.normal);
	float displacement = VertexDisplacement(input.texCoord);
	input.position.xyz += direction * displacement;
	output.texCoord1.z = displacement;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord1.xy = TransformUV(input.texCoord1, mUVBias[1]);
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

WATER_VS_OUTPUT_LM VertexLightmappedWater(VS_INPUT_UV2 input, uniform int geometry)
{
	WATER_VS_OUTPUT_LM output;
	float3 direction = UnpackNormal(input.normal);
	float displacement = VertexDisplacement(input.texCoord);
	input.position.xyz += direction * displacement;
	output.texCoord1.z = displacement;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.texCoord1.xy = TransformUV(input.texCoord1, mUVBias[1]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
	output.colour = input.colour;
	output.texCoord.zw = input.lightmapCoord;
	return output;
}

WATER_VS_OUTPUT VS_DNLM0(VS_INPUT_UV2 input) { return VertexLitWater(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM0
WATER_VS_OUTPUT_LM VS_DNLM1(VS_INPUT_UV2 input) { return VertexLightmappedWater(input, GEOMETRY_DYNAMIC); } // SHADER: vs_3_0 VS_DNLM1
WATER_VS_OUTPUT VS_SKLM0(VS_INPUT_UV2 input) { return VertexLitWater(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM0
WATER_VS_OUTPUT_LM VS_SKLM1(VS_INPUT_UV2 input) { return VertexLightmappedWater(input, GEOMETRY_SKINNED); } // SHADER: vs_3_0 VS_SKLM1
WATER_VS_OUTPUT VS_STLM0(VS_INPUT_UV2 input) { return VertexLitWater(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM0
WATER_VS_OUTPUT_LM VS_STLM1(VS_INPUT_UV2 input) { return VertexLightmappedWater(input, GEOMETRY_STATIC); } // SHADER: vs_3_0 VS_STLM1

float mPSDisplacementScale : register(c104);
float mPSDisplacementClamp : register(c105);
float4 mDiffuseMultiplier : register(c106);
float4 mSpecularMultiplier : register(c107);
float mSpecularPower : register(c108);
float mRefractionDisplacementScale : register(c109);
float4 mInvScreenSize : register(c110);
float4x3 mView : register(c111);
float2 mNormalAttenuationMinMax : register(c119);
float2 mNormalMapDisplacementAndScale : register(c120);
float4 mNormalMapUVScaleAndOffset : register(c121);
float4 mNormalMap2UVScaleAndOffset : register(c122);
float3 mPlanarReflectionParameters : register(c124);
float mReflectionFresnelPower : register(c125);
float mUseCubeMap : register(c126);
float4 mSimTextureSizes : register(c127);
sampler2D diffuse : register(s0);
samplerCUBE cubeMap : register(s2);
sampler2D normalMap : register(s5);
sampler2D normalMap2 : register(s6);
sampler2D simulationTexture : register(s7);
sampler2D reflectionMap : register(s8);

struct PS_INPUT
{
	float3 worldPos : TEXCOORD5;
	half4 colour : COLOR0;
	half4 lightDir : TEXCOORD6;
	half4 lightColour : COLOR1;
	float4 texCoord : TEXCOORD0;
	float3 texCoord1 : TEXCOORD1;
	float4 normal : TEXCOORD2;
	half4 binormal : TEXCOORD3;
	float3 tangent : TEXCOORD4;
	float2 screenPos : VPOS;
};

// The water's surface. Its colour is the refracted diffuse texture (albedo), lit, then blended towards the
// reflection by the Fresnel term (selfIllum), and the surface lies displaced from the interpolated vertex position.
struct Surface
{
	half4 albedo;
	half3 specular; // LitPixel's; the water's highlights take mSpecularMultiplier alone
	half selfIllum;
	half3 normal;
	float specularPower;
	float3 position;
	half3 reflection;
};

// The simulation texture holds floats, which the hardware does not filter: filter it here.
float4 SampleSimulation(float2 texCoord)
{
	float2 texel = texCoord * mSimTextureSizes.xy;
	float2 weight = frac(texel);
	float2 origin = (texel - weight) * mSimTextureSizes.zw;
	float4 sample00 = tex2D(simulationTexture, origin);
	float4 sample10 = tex2D(simulationTexture, origin + float2(mSimTextureSizes.z, 0));
	float4 sample01 = tex2D(simulationTexture, origin + float2(0, mSimTextureSizes.w));
	float4 sample11 = tex2D(simulationTexture, origin + mSimTextureSizes.zw);
	return lerp(lerp(sample00, sample10, weight.x), lerp(sample01, sample11, weight.x), weight.y);
}

float3 TangentToWorld(float3 v, PS_INPUT input)
{
	return v.x * input.tangent + v.z * input.normal.xyz + v.y * input.binormal.xyz;
}

// A ripple map holds x in alpha and y in green. The w lane keeps the scaled x, so the two ripples are summed and
// normalised as four-component vectors.
float4 RippleNormal(sampler2D map, float2 texCoord)
{
	float4 normal = (tex2D(map, texCoord).wyzw * 2 - 1) * mNormalMapDisplacementAndScale.y;
	normal.z = 1;
	normal.xyz = normalize(normal.xyz);
	return normal;
}

// Defined after the lighting header, whose mEyePos it reads.
Surface GetSurface(PS_INPUT input);

#define NO_SHADOW_RECEIVE
#include "MaterialLighting.hlsli"

// Builds the surface the pixel shows: the simulation's wave normal, roughened by two scrolling ripple maps where
// the water moves, the displaced position, the refracted diffuse texture and the reflection (the planar
// reflection, bent by the normal, or the cube map).
Surface GetSurface(PS_INPUT input)
{
	Surface surface;
	float4 simulation = SampleSimulation(input.texCoord.xy);
	float3 waveNormal = normalize(TangentToWorld(simulation.xyz, input));
	float attenuation = smoothstep(mNormalAttenuationMinMax.x, mNormalAttenuationMinMax.y, abs(simulation.w));
	float2 rippleOffset = waveNormal.xz * mNormalMapDisplacementAndScale.x;
	float4 ripple0 = RippleNormal(normalMap,
		input.texCoord1.xy * mNormalMapUVScaleAndOffset.xy + rippleOffset + mNormalMapUVScaleAndOffset.zw);
	float4 ripple1 = RippleNormal(normalMap2,
		input.texCoord1.xy * mNormalMap2UVScaleAndOffset.xy + rippleOffset + mNormalMap2UVScaleAndOffset.zw);
	float3 ripple = normalize(ripple0 + ripple1).xyz * attenuation;
	float3 normal = normalize(waveNormal + TangentToWorld(ripple, input));
	surface.normal = normal;
	// The vertex shader displaced the vertex by its own sample of the height (texCoord1.z); move to this pixel's.
	float displacement = clamp(simulation.w, -mPSDisplacementClamp, mPSDisplacementClamp) * mPSDisplacementScale
		- input.texCoord1.z;
	surface.position = input.worldPos + normal * displacement;
	float3 toEye = mEyePos.xyz - surface.position;
	half3 eyeDir = toEye * rsqrt(dot(toEye, toEye));

	float4 cubeReflection = texCUBE(cubeMap, reflect(-eyeDir, normal));
	float facing = dot(normal, eyeDir);
	surface.selfIllum = saturate(SpecularPower(1 - facing, mReflectionFresnelPower));
	surface.albedo = tex2D(diffuse, input.texCoord1.xy + normal.xz * mRefractionDisplacementScale);

	// Offset the planar reflection by how far the normal turns from the vertex normal across the screen.
	float2 vertexView = mul(input.normal.xyz, (float3x2)mView);
	float2 normalView = mul(normal, (float3x2)mView);
	float2 distortion;
	distortion.x = normalView.x - vertexView.x;
	distortion.y = -(normalView.y - vertexView.y);
	float2 reflectionCoord = input.screenPos * mInvScreenSize.xy + distortion * mPlanarReflectionParameters.x;
	float sharpness = SpecularPower(facing, mPlanarReflectionParameters.y);
	half blur = saturate(sharpness) * mPlanarReflectionParameters.z;
	half3 planarReflection = tex2Dlod(reflectionMap, float4(reflectionCoord, 0, blur)).rgb;
	surface.reflection = lerp(planarReflection, cubeReflection.rgb, mUseCubeMap);
	surface.specularPower = mSpecularPower;
	return surface;
}

// The water's baked light carries no occlusion and no baked visibility: the lightmap is read along the normal (the
// surface has no tangent-space bump to weight the three directions by), and a vertex brings only its light.
float4 WaterPixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors,
	uniform bool bLightmap)
{
	Surface surface = GetSurface(input);
	input.worldPos = surface.position;
	float3 toEye = mEyePos.xyz - input.worldPos;
	half3 eyeDir = toEye * rsqrt(dot(toEye, toEye));

	half3 diffuseLight;
	half3 specularLight;
	half bakedSunlight;
	if (bLightmap)
	{
		half2 lightmapCoord = input.texCoord.zw;
		half3 lightmap0 = tex2D(lightMap, lightmapCoord).rgb * 2;
		half3 lightmap1 = tex2D(lightMap, lightmapCoord + half2(0.5, 0)).rgb * 2;
		half3 lightmap2 = tex2D(lightMap, lightmapCoord + half2(0, 0.5)).rgb * 2;
		half4 lightmap3 = tex2D(lightMap, lightmapCoord + 0.5);
		float weight = 0.57735027;
		diffuseLight = weight * lightmap0 + weight * lightmap1;
		diffuseLight += weight * lightmap2;
		half3 halfVector = HalfVector(eyeDir + surface.normal);
		specularLight = (lightmap0 + lightmap1 + lightmap2)
			* SpecularPower(dot(halfVector, surface.normal), surface.specularPower);
		bakedSunlight = lightmap3.y;
	}
	else
	{
		half lightAmount = max(dot(surface.normal, input.lightDir.xyz), 0);
		diffuseLight = lightAmount * input.lightColour.rgb * mAmbTintAndLerp.rgb + mAmbAdd;
		specularLight = 0;
		bakedSunlight = 0;
	}
	AddDynamicLights(input, surface, eyeDir, bSunlight, numProjectors, 1, bakedSunlight, diffuseLight, specularLight);
	diffuseLight = max(diffuseLight, 0);
	specularLight = max(specularLight, 0);

	half3 light = diffuseLight + input.colour.rgb;
	half4 albedo = surface.albedo * mDiffuseMultiplier;
	half4 colour;
	colour.rgb = albedo.rgb * light + specularLight * mSpecularMultiplier.rgb;
	colour.a = albedo.a * input.colour.a;
	colour.rgb = lerp(colour.rgb, surface.reflection, surface.selfIllum);
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(input.binormal.w, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}

#define WATER_PS(sunlight, projectors, lightmap) \
	float4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return WaterPixel(input, sunlight, projectors, lightmap); }

WATER_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
WATER_PS(0, 0, 1) // SHADER: ps_3_0 PS_001
WATER_PS(0, 1, 0) // SHADER: ps_3_0 PS_010
WATER_PS(0, 1, 1) // SHADER: ps_3_0 PS_011
WATER_PS(0, 2, 0) // SHADER: ps_3_0 PS_020
WATER_PS(0, 2, 1) // SHADER: ps_3_0 PS_021
WATER_PS(0, 3, 0) // SHADER: ps_3_0 PS_030
WATER_PS(0, 3, 1) // SHADER: ps_3_0 PS_031
WATER_PS(0, 4, 0) // SHADER: ps_3_0 PS_040
WATER_PS(0, 4, 1) // SHADER: ps_3_0 PS_041
WATER_PS(1, 0, 0) // SHADER: ps_3_0 PS_100
WATER_PS(1, 0, 1) // SHADER: ps_3_0 PS_101
WATER_PS(1, 1, 0) // SHADER: ps_3_0 PS_110
WATER_PS(1, 1, 1) // SHADER: ps_3_0 PS_111
WATER_PS(1, 2, 0) // SHADER: ps_3_0 PS_120
WATER_PS(1, 2, 1) // SHADER: ps_3_0 PS_121
WATER_PS(1, 3, 0) // SHADER: ps_3_0 PS_130
WATER_PS(1, 3, 1) // SHADER: ps_3_0 PS_131
WATER_PS(1, 4, 0) // SHADER: ps_3_0 PS_140
WATER_PS(1, 4, 1) // SHADER: ps_3_0 PS_141
