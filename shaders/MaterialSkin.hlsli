// MaterialSkin.hlsli -- the skin lighting (TRndMaterial_Skin; M_SKIN), on MaterialLighting.hlsli. Besides the
// diffuse and specular light, every projector and per-pixel light adds three skin terms:
// - rim light, where the surface turns away from the eye, from the light wrapped round the surface by
//   mSkinParams.y and narrowed by mSkinParams.x (the rim width), tinted by the material's rim lighting map;
// - scattered light, strongest where the light grazes the surface (its width mSkinParams.z);
// - back light, through the surface from behind, scaled by the subsurface lighting map's alpha.
// The last two are the subsurface light, tinted by the subsurface lighting map. mLightInfo2PowFilterScale.x is each
// light's share of the skin terms. The sunlight lights skin as any surface. The including material supplies
// Surface with rim (the rim lighting map's colour) and subsurface (the subsurface lighting map) besides the
// framework's fields.
float4 mSkinParams : register(c108);
float4 mRimLightingMultiplier : register(c109);
float4 mSubsurfaceLightingMultiplier : register(c110);

// The skin terms of one light: colour is the light's colour at the surface before its shadow, facing the cosine
// between the light and the surface normal.
void AddSkinLight(half3 colour, half scale, float facing, half3 normal, half3 eyeDir, inout half3 rim,
	inout half3 scatter, inout half3 backLight)
{
	float eyeFacing = max(dot(eyeDir, normal), 0.0f);
	half wrapped = max((facing + mSkinParams.y) / (1 + mSkinParams.y), 0);
	rim += colour * (wrapped * scale) * SpecularPower(1 - eyeFacing, mSkinParams.x);
	colour *= scale;
	scatter += colour * pow(max(1 - abs(facing), 0.001), mSkinParams.z);
	backLight += colour * (facing < 0 ? -facing : 0);
}

// AddPointLight for skin: its distance attenuation is a plain power, and it adds the skin terms.
void AddSkinPointLight(int i, Surface surface, float3 worldPos, half3 eyeDir, inout half3 diffuse,
	inout half3 specular, inout half3 rim, inout half3 scatter, inout half3 backLight)
{
	float3 toLight = mLightPos_DPMin[i].xyz - worldPos;
	float invDistance = rsqrt(dot(toLight, toLight));
	float distance = 1 / invDistance;
	float3 lightDir = toLight * invDistance;
	half cone = dot(lightDir, -mLightDir_IsSunlight[i].xyz);
	cone = saturate(cone * mLightInfo[i].x + mLightInfo[i].y);
	half inRange = distance < mLightInfo[i].z;
	float attenuation = pow(inRange * saturate(distance * mLightInfo[i].w + 1), mLightInfo2PowFilterScale[i].y);
	half3 colour = cone * mLightColor_BorderScale[i].rgb;
	colour = attenuation * colour;
	half3 halfVector = HalfVector(eyeDir + lightDir);
	float specularAmount = dot(halfVector, surface.normal);
	half lightAmount = max(dot(lightDir, surface.normal), 0);
	diffuse += colour * lightAmount;
	specular += colour * SpecularPower(specularAmount, surface.specularPower);
	// The skin terms take the spot light's axis for the light's direction.
	half facing = dot(mLightDir_IsSunlight[i].xyz, surface.normal);
	AddSkinLight(colour, mLightInfo2PowFilterScale[i].x, facing, surface.normal, eyeDir, rim, scatter, backLight);
}

// AddProjector for skin, adding the skin terms.
void AddSkinProjector(int i, PS_INPUT input, Surface surface, half3 eyeDir, half bakedVisibility,
	inout half3 diffuse, inout half3 specular, inout half3 rim, inout half3 scatter, inout half3 backLight)
{
	float3 toLight = mLightPos_DPMin[i].xyz - input.worldPos;
	float3 pointDir = toLight * rsqrt(dot(toLight, toLight));
	half3 lightDir = lerp(-mLightDir_IsSunlight[i].xyz, pointDir, mLightInfo[i].x);
	half facing = dot(lightDir, surface.normal);
	half lightAmount = max(facing, mLightPos_DPMin[i].w);
	float4 worldPos = float4(input.worldPos, 1);
	half attenuation = SpecularPower(dot(worldPos, mLightAttn[i]), mLightInfo2PowFilterScale[i].y);
	float4 projected = mul(worldPos, mLightMtx[i]);
	float3 position = projected.xyz / projected.w;
	float shadowed = mLightInfo[i].w <= 0.5;
	float2 uv = min(max(position.xy, mLightSdwAtlasClamp[i].xy), mLightSdwAtlasClamp[i].zw);
	float2 projectorCoord = uv * mLightColAtlasMap[i].zw + mLightColAtlasMap[i].xy;
	float inside = (position.z >= 0) * (position.z <= 1);
	float4 projection = tex2D(projectorMap, projectorCoord);
	half3 colour = attenuation * projection.rgb * inside;
	float shadow = FilteredShadow(uv, position.z, mLightInfo2PowFilterScale[i].zw, mLightAtlasScale.xz, inside,
		shadowed) - mLightInfo[i].z;
	float lightScale = mLightInfo[i].z * bakedVisibility + mLightInfo[i].y;
	half3 litColour = colour * shadow * lightScale;
	litColour *= mLightColor_BorderScale[i].rgb;
	half3 halfVector = HalfVector(eyeDir + lightDir);
	half specularAmount = max(dot(halfVector, surface.normal), mLightPos_DPMin[i].w);
	diffuse += litColour * lightAmount;
	specular += litColour * SpecularPower(specularAmount, surface.specularPower);
	colour *= mLightColor_BorderScale[i].rgb;
	AddSkinLight(colour, mLightInfo2PowFilterScale[i].x, facing, surface.normal, eyeDir, rim, scatter, backLight);
}

// LightSurface for skin: the projectors are those the frame has (mLightData.y, up to four), whatever the shader's
// projector count, so the skin's PS_x1x to PS_x4x are one shader.
void LightSkin(PS_INPUT input, Surface surface, half3 eyeDir, uniform bool bSunlight, uniform int numProjectors,
	uniform bool bLightmap, out half3 diffuse, out half3 specular, out half occlusion, out half3 rim,
	out half3 subsurface)
{
	half bakedVisibility;
	half bakedSunlight;
	BakedLight(input, surface, eyeDir, bLightmap, diffuse, specular, occlusion, bakedVisibility, bakedSunlight);

	if (bSunlight)
		AddSunlight(input, surface, eyeDir, bakedSunlight, diffuse, specular);

	rim = 0;
	half3 scatter = 0;
	half3 backLight = 0;
	if (numProjectors > 0)
	{
		for (int i = 1; i <= 4 && i <= mLightData.y; i++)
			AddSkinProjector(i, input, surface, eyeDir, bakedVisibility, diffuse, specular, rim, scatter, backLight);
	}

	if (mLightData.z >= 1)
	{
		AddSkinPointLight(5, surface, input.worldPos, eyeDir, diffuse, specular, rim, scatter, backLight);
		if (mLightData.z >= 2)
		{
			AddSkinPointLight(6, surface, input.worldPos, eyeDir, diffuse, specular, rim, scatter, backLight);
			if (mLightData.z >= 3)
			{
				AddSkinPointLight(7, surface, input.worldPos, eyeDir, diffuse, specular, rim, scatter, backLight);
				if (mLightData.z >= 4)
				{
					AddSkinPointLight(8, surface, input.worldPos, eyeDir, diffuse, specular, rim, scatter,
						backLight);
					if (mLightData.z >= 5)
						AddSkinPointLight(9, surface, input.worldPos, eyeDir, diffuse, specular, rim, scatter,
							backLight);
				}
			}
		}
	}

	diffuse = max(diffuse, 0);
	specular = max(specular, 0);
	subsurface = backLight * surface.subsurface.a + scatter;
}

// LitPixel for skin: the rim and subsurface light are added before the self-illumination.
half4 SkinPixel(PS_INPUT input, uniform bool bSunlight, uniform int numProjectors, uniform bool bLightmap)
{
	float3 toEye = mEyePos.xyz - input.worldPos;
	half3 eyeDir = toEye * rsqrt(dot(toEye, toEye));
	Surface surface = GetSurface(input);
	half3 diffuse;
	half3 specular;
	half occlusion;
	half3 rim;
	half3 subsurface;
	LightSkin(input, surface, eyeDir, bSunlight, numProjectors, bLightmap, diffuse, specular, occlusion, rim,
		subsurface);
	half4 diffuseMultiplier = DiffuseMultiplier(surface);
	half3 specularMultiplier = SpecularMultiplier(surface);
	half3 rimMultiplier = mRimLightingMultiplier.rgb;
	half3 subsurfaceMultiplier = mSubsurfaceLightingMultiplier.rgb;
	half3 light = diffuse * occlusion + input.colour.rgb;
	specular *= occlusion;
	rim *= occlusion;
	subsurface *= occlusion;
	half4 albedo = diffuseMultiplier * surface.albedo;
	half4 colour;
	half3 specularColour = surface.specular * specularMultiplier;
	colour.rgb = albedo.rgb * light + specular * specularColour;
	colour.rgb += surface.rim * rim * rimMultiplier + surface.subsurface.rgb * subsurface * subsurfaceMultiplier;
	colour.rgb = lerp(colour.rgb, albedo.rgb, surface.selfIllum);
	colour.a = albedo.a * input.colour.a;
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(input.binormal.w, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}
