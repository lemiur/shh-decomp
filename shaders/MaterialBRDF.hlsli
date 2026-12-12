// MaterialBRDF.hlsli -- the BRDF variant of the lit-material framework, used by the BRDF materials in place of
// MaterialLighting.hlsli's own pixel function. Instead of the Blinn-Phong terms, each light looks up a diffuse and a
// specular response in BRDF textures, addressed by the view term (u, N.V mapped to [0, 1]) and the light term (v, N.L
// mapped the same way); the vertex light and the lightmap give diffuse light only, and the view lookup scales the
// alpha.
// The material file supplies, before including this header, its constants, PS_INPUT, struct Surface (with a float
// viewCoord), GetSurface, and the lookups: BRDFCoord(surface, lightTerm) maps N.L to the lookup coordinate,
// AddBRDFLight(surface, brdfCoord, colour, diffuse, specular) adds one light's responses, and
// BRDFAlpha(surface, input, brdfCoord) returns the view lookup's alpha (and may finish the surface, as the layered
// materials' blends do). MaterialLighting.hlsli calls the first two under SURFACE_BRDF; BRDFPixel is the pixel
// function. The material's switches, besides MaterialLighting.hlsli's (CUSTOM_MULTIPLIERS, CUSTOM_LIGHTMAP_COORD,
// CUSTOM_BAKED_LIGHT, LINEAR_POINT_FALLOFF):
// - FLAT_SURFACE: no normal map (M_BRDF, M_LMASKBRDF). The surface is read before the eye vector, and the lightmap is
//   weighed by the vertex normal's facing to the first basis direction alone (LightmapCoord, texCoord.zw by default).
// - NO_LIGHTMAP: the material takes no lightmap; a lightmapped renderable shows red diffuse and blue specular light.
// - CUSTOM_FOG_COORD: the material's FogCoord, where the fog factor is not binormal.w.
// - CUSTOM_FINAL_COLOUR: the material's FinalColour(surface, colour, fog), defined after this header, applies the fog
//   and whatever follows it.
// - MATERIAL_PIXEL: the material writes its own pixel function on LightSurface and BRDFPixel is left out.
#define SURFACE_BRDF
#ifndef MATERIAL_PIXEL
#define MATERIAL_PIXEL
#define BRDF_PIXEL
#endif
#if defined(FLAT_SURFACE) || defined(NO_LIGHTMAP)
#define CUSTOM_BAKED_LIGHT
#endif
#include "MaterialLighting.hlsli"

#ifdef CUSTOM_BAKED_LIGHT
// The framework's vertex light (or ambient cube), for the materials that bake their lightmap otherwise.
void VertexLight(PS_INPUT input, Surface surface, out half3 diffuse, out half3 specular, out half occlusion,
	out half bakedVisibility, out half bakedSunlight)
{
	half lightAmount = max(dot(surface.normal, input.lightDir.xyz), 0);
	diffuse = lightAmount * input.lightColour.rgb * mAmbTintAndLerp.rgb + mAmbAdd;
	specular = 0;
	occlusion = input.normal.w;
	bakedVisibility = input.lightDir.w;
	bakedSunlight = input.lightColour.w;
}
#endif

#if defined(FLAT_SURFACE) && !defined(NO_LIGHTMAP)
#ifndef CUSTOM_LIGHTMAP_COORD
float2 LightmapCoord(PS_INPUT input)
{
	return input.texCoord.zw;
}
#endif

// Without a normal map the three directional lightmaps are weighed alike, by the normal's facing to the first basis
// direction.
void BakedLight(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bLightmap, out half3 diffuse,
	out half3 specular, out half occlusion, out half bakedVisibility, out half bakedSunlight)
{
	if (bLightmap)
	{
		float2 lightmapCoord = LightmapCoord(input);
		half3 lightmap0 = tex2D(lightMap, lightmapCoord).rgb;
		half3 lightmap1 = tex2D(lightMap, lightmapCoord + float2(0.5, 0)).rgb;
		half3 lightmap2 = tex2D(lightMap, lightmapCoord + float2(0, 0.5)).rgb;
		half4 lightmap3 = tex2D(lightMap, lightmapCoord + 0.5);
		bakedVisibility = lightmap3.z * 2;
		half weight = dot(surface.normal, BUMP_BASIS_0);
		diffuse = weight * lightmap0 + weight * lightmap1;
		diffuse += weight * lightmap2;
		diffuse *= 2;
		specular = 0;
		occlusion = lightmap3.x;
		bakedSunlight = lightmap3.y;
	}
	else
		VertexLight(input, surface, diffuse, specular, occlusion, bakedVisibility, bakedSunlight);
}
#endif

#ifdef NO_LIGHTMAP
// Nothing baked for the projectors and the sunlight either.
void BakedLight(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bLightmap, out half3 diffuse,
	out half3 specular, out half occlusion, out half bakedVisibility, out half bakedSunlight)
{
	if (bLightmap)
	{
		diffuse = half3(1, 0, 0);
		specular = half3(0, 0, 1);
		occlusion = 1;
		bakedVisibility = 0;
		bakedSunlight = 0;
	}
	else
		VertexLight(input, surface, diffuse, specular, occlusion, bakedVisibility, bakedSunlight);
}
#endif

// The fog factor rides in binormal.w; the materials without a tangent frame pass it in a texture coordinate.
#ifndef CUSTOM_FOG_COORD
float FogCoord(PS_INPUT input)
{
	return input.binormal.w;
}
#endif

half3 EyeDir(PS_INPUT input)
{
	float3 toEye = mEyePos.xyz - input.worldPos;
	return toEye * rsqrt(dot(toEye, toEye));
}

#ifdef BRDF_PIXEL
#ifdef CUSTOM_FINAL_COLOUR
float4 FinalColour(Surface surface, half4 colour, float fog);
#endif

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

// Scale and bias for mapping the two dot products from [-1, 1] to the lookup texture.
#ifndef BRDF_HALF_RANGE
#define BRDF_HALF_RANGE 0.5
#endif

float4 BRDFPixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
#ifdef FLAT_SURFACE
	Surface surface = GetSurface(input);
	half3 eyeDir = EyeDir(input);
#else
	half3 eyeDir = EyeDir(input);
	Surface surface = GetSurface(input);
#endif
#ifdef REFLECTION_CUBE
	half3 reflection = texCUBE(cubeMap, reflect(-eyeDir, surface.normal)).rgb;
#endif
	// The lightmap keeps no light direction: its lookup takes the light term of a light at right angles.
	float2 brdfCoord = float2(dot(-surface.normal, eyeDir),
		bLightmap ? 0 : dot(surface.normal, -input.lightDir.xyz)) * BRDF_HALF_RANGE + BRDF_HALF_RANGE;
	surface.viewCoord = brdfCoord.x;
	half brdfAlpha = BRDFAlpha(surface, input, brdfCoord);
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
#ifdef REFLECTION_CUBE
	reflection *= mCubeMultiplier.rgb;
	colour.rgb += surface.specular * reflection * light;
#endif
	colour.rgb = lerp(colour.rgb, albedo.rgb, surface.selfIllum);
	colour.a = albedo.a * input.colour.a;
	colour.a *= brdfAlpha;
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(FogCoord(input), mFogConstants.x, mFogConstants.y);
#ifdef CUSTOM_FINAL_COLOUR
	return FinalColour(surface, colour, fog);
#else
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
#endif
}
#endif
