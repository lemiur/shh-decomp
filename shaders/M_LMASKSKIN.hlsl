// M_LMASKSKIN -- the lerp-mask skin material (TRndMaterial_LerpMaskSkin): two diffuse/specular/normal-map layers
// (the second on the second UV set) blended by a lerp mask on the third UV set, lit with a skin model of its own:
// - the diffuse light wraps round the surface (mSubsurfaceWidths) and is shaped by mSubsurfacePowers;
// - light from behind is transmitted through the surface, tinted by mTransmissionColor and scaled by the subsurface
//   map's alpha (skinSubsurfaceTexture), read at a parallax offset;
// - where the surface is dim, the albedo moves towards the subsurface map's colour (mSubsurfaceColor);
// - towards the silhouette, the albedo moves towards the rim map's colour (skinRimTexture, mRimColor), as much as
//   the lights reach round the surface;
// - the upper half of the lerp mask is a bruise, which darkens the albedo and tints it by mBruiseColor.
// The layers' multipliers and parameter pairs (mSpecularPowers, mRimPowers ...) are blended as the first value plus
// the mask times the second, not lerped; only the transmission colour is lerped. The low-quality shader set
// (LOW_QUALITY_SHADERS) lights the diffuse without the wrap, so its PS_000 and PS_001 differ from the full set's.
//
// Projectors fade the shadow test over a distance in light space. The low-quality set uses the ordinary
// depth comparison instead. Rim and transmission see the light before its shadow is applied.
#include "MaterialVertexThreeUV.hlsli"

float4 mEnableParallaxSelfIllum : register(c99);
float4 mDiffuseMultiplier0 : register(c104);
float4 mSpecularMultiplier0 : register(c105);
float2 mNormalAndParallaxScale0 : register(c106);
float4 mDiffuseMultiplier1 : register(c107);
float4 mSpecularMultiplier1 : register(c108);
float2 mNormalAndParallaxScale1 : register(c109);
float3 mBruiseColor : register(c111);
float4 mSubsurfaceColor1 : register(c112);
float4 mSubsurfaceColor2 : register(c113);
float2 mSubsurfaceWidths : register(c114);
float2 mSpecularPowers : register(c115);
float2 mRimPowers : register(c116);
float2 mRimMagnitudes : register(c117);
float2 mSubsurfacePowers : register(c118);
float4 mTransmissionColor1 : register(c119);
float4 mTransmissionColor2 : register(c120);
float3 mRimColor1 : register(c121);
float3 mRimColor2 : register(c122);
float2 mShadowBiasAndFade : register(c123);
float4 mLightShadowAttenuationParams[5] : register(c124);
sampler2D texture0 : register(s0);
sampler2D specularMap0 : register(s1);
sampler2D normalMap0 : register(s2);
sampler2D texture1 : register(s3);
sampler2D specularMap1 : register(s4);
sampler2D normalMap1 : register(s5);
sampler2D skinSubsurfaceTexture : register(s6);
sampler2D skinRimTexture : register(s7);
sampler2D lerpMaskTexture : register(s8);

struct Surface
{
	half3 normal;
	half specularPower;
};

#define HALF_SUN_BLEND
#define MATERIAL_PIXEL
#include "MaterialLighting.hlsli"

half Luminance(half3 colour)
{
	return dot(colour, half3(0.265, 0.67, 0.065));
}

half3 BumpNormal(sampler2D normalMap, float2 texCoord, float scale, PS_INPUT input)
{
	half4 bumpSample = tex2D(normalMap, texCoord);
	half2 bump = (bumpSample.yw * 2 - 1) * scale;
	return normalize(bump.y * input.tangent + bump.x * input.binormal.xyz + input.normal.xyz);
}

// Convert projected depth to distance from the light before applying the bias and fade.
float LightDepth(float depth, float4 params)
{
	return (params.w * depth + params.y) / (depth * params.z + params.x);
}

float3 LightDepth(float3 depth, float4 params)
{
	return (params.w * depth + params.y) / (depth * params.z + params.x);
}

float4 LightDepth(float4 depth, float4 params)
{
	return (params.w * depth + params.y) / (depth * params.z + params.x);
}

float SkinShadow(int i, float2 uv, float depth, float2 texelSize, float inside, float shadowed)
{
#ifdef LOW_QUALITY_SHADERS
	return FilteredShadow(uv, depth, texelSize, mLightAtlasScale.zw, inside, shadowed);
#else
	float4 params = mLightShadowAttenuationParams[i];
	float4 corners;
	float centre = FiveTapDepths(uv, texelSize, corners);
	float receiver = LightDepth(depth, params) + mShadowBiasAndFade.x;
	float4 cornerDepth = LightDepth(corners, params);
	float centreDepth = LightDepth(centre, params);
	float centreLit = saturate((centreDepth - receiver) / mShadowBiasAndFade.y);
	float4 cornerLit = saturate((cornerDepth - receiver) / mShadowBiasAndFade.y);
	float lit = inside * (centreLit + dot(cornerLit, 1));
	lit = lit * shadowed - 5 * shadowed + 5;
	float shadow;
	if (lit != 0 && lit != 5)
	{
		float top, left, centre0;
		TopDepths(uv, texelSize, top, left, centre0);
		float3 topDepth = LightDepth(float3(top, left, centre0), params);
		float4 cell00 = float4(cornerLit.x, saturate((topDepth - receiver) / mShadowBiasAndFade.y));
		float centre1, right, bottom;
		BottomDepths(uv, texelSize, centre1, right, bottom);
		float4 middleDepth = LightDepth(float4(centre1, right, left, centre0), params);
		float3 bottomDepth = LightDepth(float3(centre1, right, bottom), params);
		float4 middleLit = saturate((middleDepth - receiver) / mShadowBiasAndFade.y);
		float4 cell11 = float4(saturate((bottomDepth - receiver) / mShadowBiasAndFade.y), cornerLit.w);
		shadow = FilterCells(uv, mLightAtlasScale.zw, cornerLit, cell00, middleLit, cell11);
	}
	else
		shadow = lit * 0.2;
	return shadow;
#endif
}

// The skin terms of one light: only the diffuse and specular reflections take the shadow.
void AddSkinLight(half3 lightDir, half3 colour, half3 unshadowed, float minFacing, Surface surface, half3 eyeDir,
	half3 transmission, half width, half subsurfacePower, inout half3 diffuse, inout half3 specular, inout half rimLight)
{
	half facing = dot(lightDir, surface.normal);
	half brightness = Luminance(unshadowed);
	rimLight += smoothstep(-0.8, 1, facing) * brightness;
	half backLight = max(-facing, 0);
	diffuse += transmission * unshadowed * backLight;
#ifdef LOW_QUALITY_SHADERS
	half lightAmount = max(facing, minFacing);
#else
	float wrapped = smoothstep(-width, 1, facing);
	half bright = max(wrapped - 0.5, 0);
	half lightAmount = min(SpecularPower(wrapped - bright, subsurfacePower) + bright, 1.5);
#endif
	diffuse += colour * lightAmount;
	half3 halfVector = normalize(eyeDir + lightDir);
	specular += colour * SpecularPower(max(dot(halfVector, surface.normal), minFacing), surface.specularPower);
}

void AddSkinProjector(int i, Surface surface, float3 worldPos, half3 eyeDir, half bakedVisibility,
	half3 transmission, half width, half subsurfacePower, inout half3 diffuse, inout half3 specular, inout half rimLight)
{
	float3 toLight = mLightPos_DPMin[i].xyz - worldPos;
	float3 pointDir = toLight * rsqrt(dot(toLight, toLight));
	half3 lightDir = lerp(-mLightDir_IsSunlight[i].xyz, pointDir, mLightInfo[i].x);
	float2 uv;
	float depth, inside, shadowed;
	half3 colour = SampleProjector(i, worldPos, uv, depth, inside, shadowed);
	float shadow = SkinShadow(i, uv, depth, mLightInfo2PowFilterScale[i].zw, inside, shadowed) - mLightInfo[i].z;
	float lightScale = mLightInfo[i].z * bakedVisibility + mLightInfo[i].y;
	half3 litColour = colour * shadow * lightScale;
	litColour *= mLightColor_BorderScale[i].rgb;
	colour *= mLightColor_BorderScale[i].rgb;
	AddSkinLight(lightDir, litColour, colour, mLightPos_DPMin[i].w, surface, eyeDir, transmission, width,
		subsurfacePower, diffuse, specular, rimLight);
}

void AddSkinPointLight(int i, Surface surface, float3 worldPos, half3 eyeDir, half3 transmission, half width,
	half subsurfacePower, inout half3 diffuse, inout half3 specular, inout half rimLight)
{
	float3 toLight = mLightPos_DPMin[i].xyz - worldPos;
	float invDistance = rsqrt(dot(toLight, toLight));
	half distance = 1 / invDistance;
	half3 lightDir = toLight * invDistance;
	half cone = clamp(dot(lightDir, -mLightDir_IsSunlight[i].xyz), -1, 1);
	cone = saturate(cone * mLightInfo[i].x + mLightInfo[i].y);
	half3 colour = cone * mLightColor_BorderScale[i].rgb;
	half inRange = distance < mLightInfo[i].z;
	half attenuation = inRange * saturate(distance * mLightInfo[i].w + 1);
	half falloff = pow(attenuation, mLightInfo2PowFilterScale[i].y);
	colour *= falloff;
	AddSkinLight(lightDir, colour, colour, 0, surface, eyeDir, transmission, width, subsurfacePower,
		diffuse, specular, rimLight);
}

half4 SkinPixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
	float3 toEye = mEyePos.xyz - input.worldPos;
	half3 eyeDir = toEye * rsqrt(dot(toEye, toEye));
	// The mask's middle (0.25 to 0.75) blends the layers.
	half mask = saturate(tex2D(lerpMaskTexture, input.texCoord1.zw).x);
	// The bruise: the upper half of the mask, 0.4 (darkest) to 1; outside it, 1.
	half bruiseAmount = saturate((mask - 0.5) * 2);
	half bruise = saturate(pow(bruiseAmount + step(bruiseAmount, 0), 0.5f) + 0.4);
	mask = saturate(mask * 2 - 0.5);

	Surface surface;
	half3 normal0 = BumpNormal(normalMap0, input.texCoord.xy, mNormalAndParallaxScale0.x, input);
	half3 normal1 = BumpNormal(normalMap1, input.texCoord1.xy, mNormalAndParallaxScale1.x, input);
	surface.normal = lerp(normal0, normal1, mask);
	surface.specularPower = mSpecularPowers.x + mSpecularPowers.y * mask;
	half subsurfacePower = mSubsurfacePowers.x + mSubsurfacePowers.y * mask;

	half3 diffuse;
	half3 specular;
	half occlusion;
	half bakedVisibility;
	half bakedSunlight;
	BakedLight(input, surface, eyeDir, bLightmap, diffuse, specular, occlusion, bakedVisibility, bakedSunlight);

	// The light through the surface: the subsurface map's alpha, read where the eye ray leaves the surface.
	half2 eyeTangent = half2(dot(eyeDir, input.tangent), dot(eyeDir, input.binormal.xyz));
	float parallaxScale = mNormalAndParallaxScale0.y + mNormalAndParallaxScale1.y * mask;
	float2 parallaxCoord = input.texCoord.xy + eyeTangent * parallaxScale;
	// Projector passes use implicit derivatives for thickness. The other passes read level zero.
	half thickness;
	if (numProjectors > 0)
		thickness = tex2D(skinSubsurfaceTexture, parallaxCoord).a;
	else
		thickness = tex2Dlod(skinSubsurfaceTexture, float4(parallaxCoord, 0, 0)).a;
	half3 transmission = lerp(mTransmissionColor1.rgb, mTransmissionColor2.rgb, mask);
	transmission *= thickness;
	half4 subsurfaceSample = tex2D(skinSubsurfaceTexture, input.texCoord.xy);
	float3 subsurfaceColour = mSubsurfaceColor1.rgb + mSubsurfaceColor2.rgb * mask;
	half width = mSubsurfaceWidths.x + mSubsurfaceWidths.y * mask;
	half rimPower = mRimPowers.x + mRimPowers.y * mask;
	half rimMagnitude = mRimMagnitudes.x + mRimMagnitudes.y * mask;

	half rimLight = 0;
	if (bSunlight)
	{
		half3 colour = ProjectedSunlight(input, bakedSunlight);
		AddSkinLight(-mLightDir_IsSunlight[0].xyz, colour, mLightColor_BorderScale[0].rgb, 0, surface, eyeDir,
			transmission, width, subsurfacePower, diffuse, specular, rimLight);
	}
	for (int i = 1; i <= numProjectors; i++)
		AddSkinProjector(i, surface, input.worldPos, eyeDir, bakedVisibility, transmission, width, subsurfacePower,
			diffuse, specular, rimLight);

	if (mLightData.z >= 1)
	{
		AddSkinPointLight(5, surface, input.worldPos, eyeDir, transmission, width, subsurfacePower, diffuse,
			specular, rimLight);
		if (mLightData.z >= 2)
		{
			AddSkinPointLight(6, surface, input.worldPos, eyeDir, transmission, width, subsurfacePower, diffuse,
				specular, rimLight);
			if (mLightData.z >= 3)
			{
				AddSkinPointLight(7, surface, input.worldPos, eyeDir, transmission, width, subsurfacePower,
					diffuse, specular, rimLight);
				if (mLightData.z >= 4)
				{
					AddSkinPointLight(8, surface, input.worldPos, eyeDir, transmission, width, subsurfacePower,
						diffuse, specular, rimLight);
					if (mLightData.z >= 5)
						AddSkinPointLight(9, surface, input.worldPos, eyeDir, transmission, width,
							subsurfacePower, diffuse, specular, rimLight);
				}
			}
		}
	}
	diffuse = max(diffuse, 0);
	specular = max(specular, 0);

	float eyeFacing = max(dot(eyeDir, surface.normal), 0.0f);
	half rim = saturate(rimMagnitude * SpecularPower(1 - eyeFacing, rimPower));
	rim *= rimLight;

	half4 albedo = lerp(tex2D(texture0, input.texCoord.xy), tex2D(texture1, input.texCoord1.xy), mask);
	half4 diffuseMultiplier = mDiffuseMultiplier0 + mDiffuseMultiplier1 * mask;
	half3 specularMultiplier = mSpecularMultiplier0.rgb + mSpecularMultiplier1.rgb * mask;
	half4 specular0 = tex2D(specularMap0, input.texCoord.xy);
	half4 specular1 = tex2D(specularMap1, input.texCoord1.xy);
	half3 specularColour0 = mEnableParallaxSelfIllum.x ? specular0.r : specular0.rgb;
	half3 specularColour1 = mEnableParallaxSelfIllum.y ? specular1.r : specular1.rgb;
	half3 specularColour = lerp(specularColour0, specularColour1, mask);
	half selfIllum0 = specular0.b * mEnableParallaxSelfIllum.x;
	half selfIllum1 = specular1.b * mEnableParallaxSelfIllum.y;
	half selfIllum = lerp(selfIllum0, selfIllum1, mask);

	// Dim skin takes the subsurface colour, the rim the rim colour, and a bruise darkens it.
	float darkness = 1.0f - Luminance(diffuse);
	half dim = smoothstep(0, 0.5, darkness);
	half3 subsurface = subsurfaceSample.rgb * subsurfaceColour;
	albedo.rgb = lerp(albedo.rgb, subsurface, dim);
	half3 rimColour = mRimColor1 + mRimColor2 * mask;
	rimColour *= tex2D(skinRimTexture, input.texCoord.xy).rgb;
	albedo.rgb = lerp(albedo.rgb, rimColour, saturate(rimMagnitude * rim));
	if (bruise <= 0.99)
		albedo.rgb = albedo.rgb * mBruiseColor * bruise;

	half3 light = diffuse * occlusion + input.colour.rgb;
	specular *= occlusion;
	albedo = diffuseMultiplier * albedo;
	half4 colour;
	colour.rgb = albedo.rgb * light + specular * (specularColour * specularMultiplier);
	colour.rgb = lerp(colour.rgb, albedo.rgb, selfIllum);
	colour.a = albedo.a * input.colour.a;
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(input.binormal.w, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}

VS_LIT_THREEUV(VS_DNLM0, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM0
VS_LIGHTMAPPED_THREEUV(VS_DNLM1, GEOMETRY_DYNAMIC) // SHADER: vs_3_0 VS_DNLM1
VS_LIT_THREEUV(VS_SKLM0, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM0
VS_LIGHTMAPPED_THREEUV(VS_SKLM1, GEOMETRY_SKINNED) // SHADER: vs_3_0 VS_SKLM1
VS_LIT_THREEUV(VS_STLM0, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM0
VS_LIGHTMAPPED_THREEUV(VS_STLM1, GEOMETRY_STATIC) // SHADER: vs_3_0 VS_STLM1

#define LIT_PS(sunlight, projectors, lightmap) \
	half4 PS_##sunlight##projectors##lightmap(PS_INPUT input) : COLOR \
	{ return SkinPixel(input, sunlight, projectors, lightmap); }

LIT_PS(0, 0, 0) // SHADER: ps_3_0 PS_000
LIT_PS(0, 0, 1) // SHADER-STUB: ps_3_0 PS_001 literal pool order (same instructions)
LIT_PS(0, 1, 0) // SHADER-STUB: ps_3_0 PS_010 literal pool order (same instructions)
LIT_PS(0, 1, 1) // SHADER-STUB: ps_3_0 PS_011 literal pool order (same instructions)
LIT_PS(0, 2, 0) // SHADER-STUB: ps_3_0 PS_020 literal pool order (same instructions)
LIT_PS(0, 2, 1) // SHADER-STUB: ps_3_0 PS_021 literal pool order (same instructions)
LIT_PS(0, 3, 0) // SHADER-STUB: ps_3_0 PS_030 literal pool order (same instructions)
LIT_PS(0, 3, 1) // SHADER-STUB: ps_3_0 PS_031 literal pool order (same instructions)
LIT_PS(0, 4, 0) // SHADER-STUB: ps_3_0 PS_040 literal pool order (same instructions)
LIT_PS(0, 4, 1) // SHADER-STUB: ps_3_0 PS_041 literal pool order (same instructions)
LIT_PS(1, 0, 0) // SHADER: ps_3_0 PS_100
LIT_PS(1, 0, 1) // SHADER-STUB: ps_3_0 PS_101 literal pool order (same instructions)
LIT_PS(1, 1, 0) // SHADER-STUB: ps_3_0 PS_110 matches SHADERS.PAK; the low build: literal pool order (same instructions)
LIT_PS(1, 1, 1) // SHADER-STUB: ps_3_0 PS_111 literal pool order (same instructions)
LIT_PS(1, 2, 0) // SHADER: ps_3_0 PS_120
LIT_PS(1, 2, 1) // SHADER-STUB: ps_3_0 PS_121 literal pool order (same instructions)
LIT_PS(1, 3, 0) // SHADER: ps_3_0 PS_130
LIT_PS(1, 3, 1) // SHADER-STUB: ps_3_0 PS_131 literal pool order (same instructions)
LIT_PS(1, 4, 0) // SHADER-STUB: ps_3_0 PS_140 matches SHADERS.PAK; the low build: literal pool order (same instructions)
LIT_PS(1, 4, 1) // SHADER-STUB: ps_3_0 PS_141 literal pool order (same instructions)
