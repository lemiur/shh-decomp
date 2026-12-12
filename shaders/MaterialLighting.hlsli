// MaterialLighting.hlsli -- the pixel side of the lit-material framework. The including material file supplies,
// before including this header, its PS_INPUT and Surface types, GetSurface (albedo, specular colour,
// self-illumination, the per-pixel normal and the specular power) and its colour multipliers: mDiffuseMultiplier
// and mSpecularMultiplier, or, with CUSTOM_MULTIPLIERS defined, its own DiffuseMultiplier and SpecularMultiplier
// functions (the layered materials lerp their _0 and _1 multipliers). LightSurface lights the surface with the
// vertex/ambient light or the lightmap, the projectors, the sunlight and the per-pixel lights; LitPixel applies
// the multipliers, the final tint and the fog.
//
// Switches a material defines before including this header: CUSTOM_MULTIPLIERS (its own DiffuseMultiplier and
// SpecularMultiplier), CUSTOM_LIGHTMAP_COORD (its own LightmapCoord), CUSTOM_BAKED_LIGHT (its own BakedLight,
// defined after the include), MATERIAL_PIXEL (no LitPixel: its own pixel function on LightSurface),
// NO_VERTEX_BAKED_VISIBILITY (its vertex light carries no baked visibility or sunlight), SURFACE_BRDF (BRDF
// lighting through its BRDFCoord and AddBRDFLight), LINEAR_POINT_FALLOFF (point lights without the falloff power),
// HALF_SUN_BLEND (blend the baked sunlight at half precision), SKIN_LIGHTING (accumulate diffuse first),
// and, in MaterialLights.hlsli, NO_SHADOW_RECEIVE and LOW_QUALITY_SHADERS (the low-quality shader set).
#include "MaterialLights.hlsli"

void AddPointLight(int i, Surface surface, float3 worldPos, half3 eyeDir, inout half3 diffuse, inout half3 specular)
{
	float3 toLight = mLightPos_DPMin[i].xyz - worldPos;
	float invDistance = rsqrt(dot(toLight, toLight));
	float distance = 1 / invDistance;
	float3 lightDir = toLight * invDistance;
#ifdef SURFACE_BRDF
	float2 brdfCoord = BRDFCoord(surface, dot(surface.normal, -lightDir));
#endif
	half cone = dot(lightDir, -mLightDir_IsSunlight[i].xyz);
	cone = saturate(cone * mLightInfo[i].x + mLightInfo[i].y);
	half inRange = distance < mLightInfo[i].z;
#ifdef LINEAR_POINT_FALLOFF
	float attenuation = inRange * saturate(distance * mLightInfo[i].w + 1);
#else
	half attenuation = SpecularPower(inRange * saturate(distance * mLightInfo[i].w + 1), mLightInfo2PowFilterScale[i].y);
#endif
	half3 colour = cone * mLightColor_BorderScale[i].rgb;
	colour = attenuation * colour;
#ifdef SURFACE_BRDF
	AddBRDFLight(surface, brdfCoord, colour, diffuse, specular);
#else
	half3 halfVector = HalfVector(eyeDir + lightDir);
	float specularAmount = dot(halfVector, surface.normal);
	half lightAmount = max(dot(lightDir, surface.normal), 0);
	diffuse += colour * lightAmount;
	specular += colour * SpecularPower(specularAmount, surface.specularPower);
#endif
}

// The sunlight's colour: the projected colour where the sun reaches the surface, the unshadowed level where
// it is shadowed.
half3 SunColour(float3 projection, float shadow, half unshadowed)
{
	return projection * shadow + (1 - projection) * unshadowed;
}

half3 ProjectedSunlight(PS_INPUT input, half bakedSunlight)
{
	float3 position = mul(float4(input.worldPos, 1), mLightMtx[0]).xyz;
	float2 uv = min(max(position.xy, mLightSdwAtlasClamp[0].xy), mLightSdwAtlasClamp[0].zw);
	float4 projection = tex2D(projectorMap, uv * mLightColAtlasMap[0].zw + mLightColAtlasMap[0].xy);
	// unshadowed is the level where the sun is shadowed: the border level, or the sunlight baked into the lightmap
	// or the vertices.
	half3 colour;
#ifdef NO_SHADOW_RECEIVE
	half unshadowed = lerp(mLightColor_BorderScale[0].w, bakedSunlight, mLightDir_IsSunlight[0].w);
	colour = SunColour(projection.rgb, 1, unshadowed);
#else
	float4 cornerLit;
	float lit = FiveTapLit(uv, position.z, mLightInfo2PowFilterScale[0].zw, cornerLit);
#if defined(SURFACE_BRDF) || defined(HALF_SUN_BLEND)
	// Round the difference to half before applying the sunlight weight.
	half towardsBaked = bakedSunlight - mLightColor_BorderScale[0].w;
	half unshadowed = mLightDir_IsSunlight[0].w * towardsBaked + mLightColor_BorderScale[0].w;
#else
	half unshadowed = lerp(mLightColor_BorderScale[0].w, bakedSunlight, mLightDir_IsSunlight[0].w);
#endif
#ifdef LOW_QUALITY_SHADERS
	colour = SunColour(projection.rgb, lit * 0.2, unshadowed);
#else
	// Unlike FilteredShadow, the colour is blended in each branch of the edge test.
	if (lit != 0 && lit != 5)
		colour = SunColour(projection.rgb,
			EdgeShadow(uv, position.z, mLightInfo2PowFilterScale[0].zw, mLightAtlasScale.zw, cornerLit), unshadowed);
	else
		colour = SunColour(projection.rgb, lit * 0.2, unshadowed);
#endif
#endif
	colour *= mLightColor_BorderScale[0].rgb;
	return colour;
}

void AddSunlight(PS_INPUT input, Surface surface, half3 eyeDir, half bakedSunlight, inout half3 diffuse,
	inout half3 specular)
{
	float3 lightDir = -mLightDir_IsSunlight[0].xyz;
#ifdef SURFACE_BRDF
	float2 brdfCoord = BRDFCoord(surface, dot(surface.normal, -lightDir));
#else
	half lightAmount = max(dot(lightDir, surface.normal), 0);
#endif
	half3 colour = ProjectedSunlight(input, bakedSunlight);
#ifdef SURFACE_BRDF
	AddBRDFLight(surface, brdfCoord, colour, diffuse, specular);
#else
	half3 halfVector = HalfVector(eyeDir + lightDir);
#ifdef SKIN_LIGHTING
	diffuse += colour * lightAmount;
	specular += colour * SpecularPower(dot(halfVector, surface.normal), surface.specularPower);
#else
	float specularAmount = dot(halfVector, surface.normal);
	diffuse += colour * lightAmount;
	specular += colour * SpecularPower(specularAmount, surface.specularPower);
#endif
#endif
}

// Project the light onto the surface. Skin also uses this colour before the shadow and baked visibility.
half3 SampleProjector(int i, float3 surfacePos, out float2 uv, out float depth, out float inside, out float shadowed)
{
	float4 worldPos = float4(surfacePos, 1);
	half attenuation = SpecularPower(dot(worldPos, mLightAttn[i]), mLightInfo2PowFilterScale[i].y);
	float4 projected = mul(worldPos, mLightMtx[i]);
	float3 position = projected.xyz / projected.w;
	depth = position.z;
	shadowed = mLightInfo[i].w <= 0.5;
	uv = min(max(position.xy, mLightSdwAtlasClamp[i].xy), mLightSdwAtlasClamp[i].zw);
	float2 projectorCoord = uv * mLightColAtlasMap[i].zw + mLightColAtlasMap[i].xy;
	inside = (position.z >= 0) * (position.z <= 1);
	float4 projection = tex2D(projectorMap, projectorCoord);
	return attenuation * projection.rgb * inside;
}

void AddProjector(int i, PS_INPUT input, Surface surface, half3 eyeDir, half bakedVisibility, inout half3 diffuse,
	inout half3 specular)
{
#ifdef SURFACE_BRDF
	// The BRDF light term takes the direction the light travels.
	float3 fromLight = input.worldPos - mLightPos_DPMin[i].xyz;
	half3 lightTravel = lerp(mLightDir_IsSunlight[i].xyz, fromLight * rsqrt(dot(fromLight, fromLight)), mLightInfo[i].x);
#else
	float3 toLight = mLightPos_DPMin[i].xyz - input.worldPos;
	float3 pointDir = toLight * rsqrt(dot(toLight, toLight));
	half3 lightDir = lerp(-mLightDir_IsSunlight[i].xyz, pointDir, mLightInfo[i].x);
	half lightAmount = max(dot(lightDir, surface.normal), mLightPos_DPMin[i].w);
#endif
	float2 uv;
	float depth, inside, shadowed;
	half3 colour = SampleProjector(i, input.worldPos, uv, depth, inside, shadowed);
#ifndef NO_SHADOW_RECEIVE
	float shadow = FilteredShadow(uv, depth, mLightInfo2PowFilterScale[i].zw, mLightAtlasScale.zw, inside,
		shadowed) - mLightInfo[i].z;
#endif
	// A subtractive light (mLightInfo.z = 1, y = 0) takes away the light baked into the vertices or the lightmap.
	float lightScale = mLightInfo[i].z * bakedVisibility + mLightInfo[i].y;
#ifdef NO_SHADOW_RECEIVE
	float shadow = 1 - mLightInfo[i].z;
#endif
	colour = colour * shadow * lightScale;
	colour *= mLightColor_BorderScale[i].rgb;
#ifdef SURFACE_BRDF
	AddBRDFLight(surface, BRDFCoord(surface, dot(surface.normal, lightTravel)), colour, diffuse, specular);
#else
	half3 halfVector = HalfVector(eyeDir + lightDir);
	half specularAmount = max(dot(halfVector, surface.normal), mLightPos_DPMin[i].w);
	diffuse += colour * lightAmount;
	specular += colour * SpecularPower(specularAmount, surface.specularPower);
#endif
}

// Where a lightmapped vertex passes its lightmap coordinates: texCoord.zw, unless the material defines
// CUSTOM_LIGHTMAP_COORD and its own LightmapCoord (the dual-UV materials pass them apart). Only the default
// BakedLight reads them.
#if !defined(CUSTOM_LIGHTMAP_COORD) && !defined(CUSTOM_BAKED_LIGHT)
float2 LightmapCoord(PS_INPUT input)
{
	return input.texCoord.zw;
}
#endif

// The baked light: the vertex light (or the ambient cube) or the lightmap, with the occlusion and the baked
// visibility and sunlight terms that the projectors and the sunlight scale by. A material that bakes its light
// otherwise defines CUSTOM_BAKED_LIGHT and its own BakedLight after including this header.
#ifdef CUSTOM_BAKED_LIGHT
void BakedLight(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bLightmap, out half3 diffuse,
	out half3 specular, out half occlusion, out half bakedVisibility, out half bakedSunlight);
#else
void BakedLight(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bLightmap, out half3 diffuse,
	out half3 specular, out half occlusion, out half bakedVisibility, out half bakedSunlight)
{
	if (bLightmap)
	{
		half3x3 tangentFrame = half3x3(input.tangent, input.binormal.xyz, input.normal.xyz);
		half3 basis0 = mul(BUMP_BASIS_0, tangentFrame);
		half3 basis1 = mul(BUMP_BASIS_1, tangentFrame);
		half3 basis2 = mul(BUMP_BASIS_2, tangentFrame);
		float2 lightmapCoord = LightmapCoord(input);
#ifdef SURFACE_BRDF
		half3 lightmap0 = tex2D(lightMap, lightmapCoord).rgb;
		half3 lightmap1 = tex2D(lightMap, lightmapCoord + float2(0.5, 0)).rgb;
		half3 lightmap2 = tex2D(lightMap, lightmapCoord + float2(0, 0.5)).rgb;
#else
		half3 lightmap0 = tex2D(lightMap, lightmapCoord).rgb / 0.5;
		half3 lightmap1 = tex2D(lightMap, lightmapCoord + float2(0.5, 0)).rgb / 0.5;
		half3 lightmap2 = tex2D(lightMap, lightmapCoord + float2(0, 0.5)).rgb / 0.5;
#endif
		half4 lightmap3 = tex2D(lightMap, lightmapCoord + 0.5);
		bakedVisibility = lightmap3.z * 2;
		const float3 minWeight = 0;
		float3 weight;
		weight.x = max(dot(basis0, surface.normal), minWeight.x);
		weight.y = max(dot(basis1, surface.normal), minWeight.y);
		diffuse = weight.x * lightmap0 + weight.y * lightmap1;
		weight.z = max(dot(basis2, surface.normal), minWeight.z);
		diffuse += weight.z * lightmap2;
#ifdef SURFACE_BRDF
		diffuse *= 2;
		specular = 0;
#else
		const half luminanceBias = 0.01;
		const half3 luminanceWeights = half3(0.299, 0.587, 0.114);
		half luminance0 = dot(lightmap0, luminanceWeights) + luminanceBias;
		half luminance1 = dot(lightmap1, luminanceWeights) + luminanceBias;
		half luminance2 = dot(lightmap2, luminanceWeights) + luminanceBias;
		half3 lightDir = normalize(basis0 * luminance0 + basis1 * luminance1 + basis2 * luminance2);
		half3 halfVector = HalfVector(eyeDir + lightDir);
		specular = (lightmap0 + lightmap1 + lightmap2)
			* SpecularPower(dot(halfVector, input.normal.xyz), surface.specularPower);
#endif
		occlusion = lightmap3.x;
		bakedSunlight = lightmap3.y;
	}
	else
	{
		half lightAmount = max(dot(surface.normal, input.lightDir.xyz), 0);
		half3 halfVector = HalfVector(eyeDir + input.lightDir.xyz);
		diffuse = lightAmount * input.lightColour.rgb * mAmbTintAndLerp.rgb + mAmbAdd;
#ifdef SURFACE_BRDF
		specular = 0;
#else
		specular = diffuse * SpecularPower(dot(halfVector, surface.normal), surface.specularPower);
#endif
		occlusion = input.normal.w;
#ifdef NO_VERTEX_BAKED_VISIBILITY
		bakedVisibility = 0;
		bakedSunlight = 0;
#else
		bakedVisibility = input.lightDir.w;
		bakedSunlight = input.lightColour.w;
#endif
	}
}
#endif

// The dynamic lights: the sunlight, the projectors and the per-pixel lights.
void AddDynamicLights(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bSunlight, uniform int numProjectors,
	half bakedVisibility, half bakedSunlight, inout half3 diffuse, inout half3 specular)
{
	if (bSunlight)
		AddSunlight(input, surface, eyeDir, bakedSunlight, diffuse, specular);
	for (int i = 1; i <= numProjectors; i++)
		AddProjector(i, input, surface, eyeDir, bakedVisibility, diffuse, specular);

	if (mLightData.z >= 1)
	{
		AddPointLight(5, surface, input.worldPos, eyeDir, diffuse, specular);
		if (mLightData.z >= 2)
		{
			AddPointLight(6, surface, input.worldPos, eyeDir, diffuse, specular);
			if (mLightData.z >= 3)
			{
				AddPointLight(7, surface, input.worldPos, eyeDir, diffuse, specular);
				if (mLightData.z >= 4)
				{
					AddPointLight(8, surface, input.worldPos, eyeDir, diffuse, specular);
					if (mLightData.z >= 5)
						AddPointLight(9, surface, input.worldPos, eyeDir, diffuse, specular);
				}
			}
		}
	}
}

// Lights the surface: the vertex/ambient light or the lightmap, the sunlight, the projectors and the per-pixel
// lights. A material whose final colour differs from LitPixel's builds its own pixel function on this.
void LightSurface(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bSunlight, uniform int numProjectors,
	uniform bool bLightmap, out half3 diffuse, out half3 specular, out half occlusion)
{
	half bakedVisibility;
	half bakedSunlight;
	BakedLight(input, surface, eyeDir, bLightmap, diffuse, specular, occlusion, bakedVisibility, bakedSunlight);
	AddDynamicLights(input, surface, eyeDir, bSunlight, numProjectors, bakedVisibility, bakedSunlight, diffuse,
		specular);
	diffuse = max(diffuse, 0);
	specular = max(specular, 0);
}

// A material with its own pixel function on LightSurface defines MATERIAL_PIXEL.
#ifndef MATERIAL_PIXEL
#ifndef CUSTOM_MULTIPLIERS
half4 DiffuseMultiplier(Surface surface)
{
	return mDiffuseMultiplier;
}

half3 SpecularMultiplier(Surface surface)
{
	return mSpecularMultiplier.rgb;
}
#endif

float4 LitPixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
	float3 toEye = mEyePos.xyz - input.worldPos;
	half3 eyeDir = toEye * rsqrt(dot(toEye, toEye));
	Surface surface = GetSurface(input);
	half3 diffuse;
	half3 specular;
	half occlusion;
	LightSurface(input, surface, eyeDir, bSunlight, numProjectors, bLightmap, diffuse, specular, occlusion);
	half4 diffuseMultiplier = DiffuseMultiplier(surface);
	half3 specularMultiplier = SpecularMultiplier(surface);
	half3 light = diffuse * occlusion + input.colour.rgb;
	specular *= occlusion;
	half4 albedo = diffuseMultiplier * surface.albedo;
	half4 colour;
	half3 specularColour = surface.specular * specularMultiplier;
	colour.rgb = albedo.rgb * light + specular * specularColour;
	colour.rgb = lerp(colour.rgb, albedo.rgb, surface.selfIllum);
	colour.a = albedo.a * input.colour.a;
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(input.binormal.w, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}
#endif
