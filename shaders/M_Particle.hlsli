// M_Particle -- the particle material framework shared by the M_PART_* files: the constants the engine sets for
// every particle material (TRndMaterial_Particle and its point-sprite, rain and snow subclasses), the fog clamp,
// and the pixel shaders of the point-sprite materials. The engine picks a pixel shader by shader case (plain,
// Ref: refraction, V: volumetric, VRef) and lighting (none, A: ambient, L: lit); point sprites ignore lighting
// and volume, so their twelve entry points come down to two bodies.

// Vertex shader constants.
float4x4 mWorldViewProj : register(c0);
float4x3 mWorld : register(c4);
float2 mFogCoeffs : register(c211);
float4x3 mWorldView : register(c218);
float4 mConsts : register(c238);
float4 mViewport : register(c239);
float4 mAmbientGlobal : register(c242);
float4 mWeatherData : register(c243);
float4x4 mWeatherProjectorMtx : register(c244);
float4 mWeatherDepthCoeffs : register(c248);
sampler2D weatherDepthTexture : register(s0);

// Pixel shader constants.
float4 mEyePos : register(c0);
float4 mFinalTint : register(c2);
float4 mFinalAdd : register(c3);
float4 mLightData : register(c4);
float4 mLightColor_BorderScale[10] : register(c5);
float4 mLightPos_DPMin[10] : register(c15);
float4 mLightDir_IsSunlight[10] : register(c25);
float4 mLightInfo[10] : register(c35);
float4 mLightInfo2PowFilterScale[10] : register(c45);
float2 mFogConstants : register(c93);
float4 mFogColour : register(c94);
float4 mDiffuseMultiplier : register(c104);
float4 mSpecularMultiplier : register(c105);
float2 mNormalAndParallaxScale : register(c106);
float mSpecularPower : register(c107);
float4 mScreenScale : register(c108);
float4 mDepthCoefficients : register(c109);
float3 mAmbientUp : register(c110);
float3 mAmbientDown : register(c111);
float3 mLocalDirection : register(c112);
float3 mLocalColor : register(c113);
sampler2D texture0 : register(s0);
sampler2D refractionTexture : register(s1);
sampler2D normalMap : register(s2);
sampler2D specularMap : register(s3);
sampler2D depthMap : register(s4);

float ParticleFog(float fog)
{
	return clamp(fog, mFogConstants.x, mFogConstants.y);
}

// Point sprites: the particle centre, its size in texCoord.x and its colour.
struct VS_POINTSPRITE_INPUT
{
	float4 position : POSITION;
	float2 texCoord : TEXCOORD0;
	float4 color : COLOR0;
};

struct VS_POINTSPRITE
{
	float4 position : POSITION;
	float4 color : COLOR0;
	float4 fog : COLOR1;
	float size : PSIZE;
};

// Sizes the sprite by its distance and hides it in front of the near fade plane (mConsts.w).
VS_POINTSPRITE PointSpriteVS(float4 position, float size, float4 color)
{
	VS_POINTSPRITE output;
	output.position = mul(position, mWorldViewProj);
	float3 viewPos = mul(position, mWorldView);
	output.size = mViewport.y * size / abs(viewPos.z);
	output.color = color;
	output.color.a *= viewPos.z >= mConsts.w;
	output.fog = viewPos.z * mFogCoeffs.x + mFogCoeffs.y;
	return output;
}

float4 PointSpritePS(float2 texCoord, float4 color, float fog)
{
	float4 texColor = tex2D(texture0, texCoord);
	float4 result;
	result.rgb = lerp(texColor.rgb * color.rgb, mFogColour.rgb, ParticleFog(fog));
	result.a = texColor.a * color.a;
	return result;
}

float4 PointSpriteRefPS(float4 color, float fog, float2 texCoord, float2 screenPos)
{
	float4 result;
	result.rgb = lerp(color.rgb, mFogColour.rgb, ParticleFog(fog)) * tex2D(refractionTexture, screenPos * mScreenScale.xy).rgb;
	result.a = tex2D(texture0, texCoord).a * color.a;
	return result;
}

#define POINTSPRITE_PS(name) \
	float4 name(float2 texCoord : TEXCOORD0, float4 color : COLOR0, float fog : COLOR1) : COLOR \
	{ return PointSpritePS(texCoord, color, fog); }

#define POINTSPRITE_REF_PS(name) \
	float4 name(float4 color : COLOR0, float fog : COLOR1, float2 texCoord : TEXCOORD0, float2 screenPos : VPOS) : COLOR \
	{ return PointSpriteRefPS(color, fog, texCoord, screenPos); }

// The billboard particles (M_PART_B, _N, _V and the rain) share one vertex stream: the quad corner and its UV in
// stream 0, the particle in stream 1 (centre and size, colour, the animation frame in normal.w, a direction, and the
// spin and stretch in data).
struct VS_PARTICLE_INPUT
{
	float4 position : POSITION;
	float2 texCoord : TEXCOORD0;
	float4 particlePos : TEXCOORD1;
	float4 color : COLOR0;
	float4 normal : NORMAL;
	float4 direction : TEXCOORD2;
	float4 data : TEXCOORD3;
};

// texCoord: UV, fog in z, clip-space w in w.
struct VS_PARTICLE_OUTPUT
{
	float4 position : POSITION;
	float4 color : COLOR0;
	float4 texCoord : TEXCOORD0;
	float size : TEXCOORD1;
};

// The lit (A and L) pixel shaders also get the world position (size in w) and a tangent frame.
struct VS_PARTICLE_LIT_OUTPUT
{
	float4 position : POSITION;
	float4 color : COLOR0;
	float4 texCoord : TEXCOORD0;
	float4 worldPos : TEXCOORD1;
	float3 normal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
	float3 binormal : TEXCOORD4;
};

// The UV of an animated particle's current frame in a sheet of mConsts.w columns (mConsts.x and .z: one cell's
// width and height in UV).
float2 AnimFrameUV(float2 texCoord, float frameData)
{
	float frame = floor(frameData * 255 + 0.5);
	float2 cell = float2(fmod(frame, mConsts.w), floor(frame * mConsts.x));
	return (cell + texCoord) * mConsts.xz;
}

// The spin angle is stored in 1/65536ths of a turn.
float ParticleAngle(float4 data)
{
	return data.x * (2 * 3.14159265 / 65536);
}

struct PS_PARTICLE_INPUT
{
	float4 color : COLOR0;
	float4 texCoord : TEXCOORD0;
	float size : TEXCOORD1;
};

struct PS_PARTICLE_LIT_INPUT
{
	float4 color : COLOR0;
	float4 texCoord : TEXCOORD0;
	float4 worldPos : TEXCOORD1;
	float3 normal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
	float3 binormal : TEXCOORD4;
};

float Luminance(float3 color)
{
	return dot(float3(0.299, 0.587, 0.114), color);
}

// Soft (volumetric) particles: specularMap.y holds the particle's thickness as a fraction of its size, and the
// particle fades out where the scene behind it (depthMap, linearised by mDepthCoefficients) is closer than its
// back face.
float SoftParticle(float2 screenCoord, float4 texCoord, float size)
{
	half thickness = tex2D(specularMap, texCoord.xy).y;
	float particleDepth = size - size * thickness + texCoord.w;
	float sceneDepth = tex2Dlod(depthMap, float4(screenCoord, 0, 0)).x;
	sceneDepth = mDepthCoefficients.y / (clamp(sceneDepth, mDepthCoefficients.z, mDepthCoefficients.w) - mDepthCoefficients.x);
	float range = max(thickness * size, 1);
	float fade = saturate((sceneDepth - particleDepth) / range);
	return fade * (1 - fade * thickness) + thickness * fade;
}

// The background seen through the particle, its lookup bent by the normal; the brighter of the bent and the
// straight sample wins, so a refracting particle never darkens what is behind it.
float3 Refraction(float2 normal, float2 screenCoord, float invW)
{
	float2 offset = float2(-normal.x, normal.y) * mScreenScale.z;
	float3 refracted = tex2D(refractionTexture, screenCoord + offset * invW).rgb;
	float3 background = tex2D(refractionTexture, screenCoord).rgb;
	return Luminance(refracted) >= Luminance(background) ? refracted : background;
}

float4 ParticlePS(PS_PARTICLE_INPUT input)
{
	float4 texColor = tex2D(texture0, input.texCoord.xy);
	float4 result;
	result.rgb = lerp(texColor.rgb * input.color.rgb, mFogColour.rgb, ParticleFog(input.texCoord.z));
	result.a = texColor.a * input.color.a;
	return result;
}

float4 RefParticlePS(PS_PARTICLE_INPUT input, float2 screenPos)
{
	float4 result;
	result.rgb = lerp(tex2D(refractionTexture, screenPos * mScreenScale.xy).rgb * input.color.rgb, mFogColour.rgb, ParticleFog(input.texCoord.z));
	result.a = tex2D(texture0, input.texCoord.xy).a * input.color.a;
	return result;
}

half4 VParticlePS(PS_PARTICLE_INPUT input, float2 screenPos)
{
	half4 texColor = tex2D(texture0, input.texCoord.xy);
	float4 color = texColor * input.color;
	half4 result;
	result.rgb = lerp(color.rgb, mFogColour.rgb, ParticleFog(input.texCoord.z));
	result.a = color.a * SoftParticle(screenPos * mScreenScale.xy, input.texCoord, input.size);
	return result;
}

half4 VRefParticlePS(PS_PARTICLE_INPUT input, float2 screenPos)
{
	half3 refraction = tex2D(refractionTexture, screenPos * mScreenScale.xy).rgb;
	half4 result;
	result.rgb = lerp(refraction, mFogColour.rgb, ParticleFog(input.texCoord.z));
	half4 texColor = tex2D(texture0, input.texCoord.xy);
	result.a = SoftParticle(screenPos * mScreenScale.xy, input.texCoord, input.size) * (texColor.a * input.color.a);
	return result;
}

// The normal map perturbs the particle's tangent frame; mNormalAndParallaxScale.x scales the bump.
half3 BumpNormal(PS_PARTICLE_LIT_INPUT input)
{
	half4 normalSample = tex2D(normalMap, input.texCoord.xy);
	half2 bump = (normalSample.yw * 2 - 1) * mNormalAndParallaxScale.x;
	return normalize(bump.y * (half3)input.tangent + bump.x * (half3)input.binormal + (half3)input.normal);
}

// The ambient term: two hemisphere colours and one directional local light.
half3 AmbientLight(half3 normal)
{
	half up = max(-normal.y, 0);
	half down = max(normal.y, 0);
	half local = max(dot(normal, mLocalDirection), 0);
	return mAmbientUp * up + mAmbientDown * down + mLocalColor * local;
}

// pow() that gives 0 below a small threshold instead of the instruction's behaviour at 0.
half SafePow(float x, float y)
{
	half visible = step(0.0001, x);
	return visible * pow(max(x, 0.0001), y);
}

// One spot light from the per-pixel light arrays: cone (mLightInfo.xy), range (z) and distance falloff (w, raised
// to mLightInfo2PowFilterScale.y), Lambert diffuse and a Blinn specular.
void PointLight(int light, float3 worldPos, float3 eyeDir, half3 normal, inout half3 diffuse, inout half3 specular)
{
	float3 toLight = mLightPos_DPMin[light].xyz - worldPos;
	float distance = length(toLight);
	float3 lightDir = toLight / distance;
	half cosAngle = dot(lightDir, -mLightDir_IsSunlight[light].xyz);
	half spot = saturate(cosAngle * mLightInfo[light].x + mLightInfo[light].y);
	half inRange = distance < mLightInfo[light].z;
	half falloff = SafePow(inRange * saturate(distance * mLightInfo[light].w + 1), mLightInfo2PowFilterScale[light].y);
	half3 lightColor = spot * mLightColor_BorderScale[light].rgb;
	lightColor *= falloff;
	half3 halfVector = (eyeDir + lightDir) * rsqrt(dot(eyeDir + lightDir, eyeDir + lightDir) + 1e-10);
	half NdotL = max(dot(lightDir, normal), 0);
	diffuse += lightColor * NdotL;
	specular += lightColor * SafePow(dot(halfVector, normal), mSpecularPower);
}

// The per-pixel point lights: slots 5 to 9 of the light arrays (0 to 4 are projectors), mLightData.z of them.
void PointLights(float3 worldPos, half3 normal, inout half3 diffuse, inout half3 specular)
{
	float3 eyeDir = normalize(mEyePos.xyz - worldPos);
	if (mLightData.z >= 1)
	{
		PointLight(5, worldPos, eyeDir, normal, diffuse, specular);
		if (mLightData.z >= 2)
		{
			PointLight(6, worldPos, eyeDir, normal, diffuse, specular);
			if (mLightData.z >= 3)
			{
				PointLight(7, worldPos, eyeDir, normal, diffuse, specular);
				if (mLightData.z >= 4)
				{
					PointLight(8, worldPos, eyeDir, normal, diffuse, specular);
					if (mLightData.z >= 5)
						PointLight(9, worldPos, eyeDir, normal, diffuse, specular);
				}
			}
		}
	}
}

// The ambient (A) and lit (L) pixel shaders. A refracting particle shows the bent background instead of its
// texture and takes only the lights' specular; a volumetric one fades against the scene, and when lit is lit at
// its centre rather than its face.
half4 LitParticlePS(PS_PARTICLE_LIT_INPUT input, float2 screenPos, uniform bool bRefraction, uniform bool bVolumetric,
	uniform bool bLights)
{
	float2 screenCoord = screenPos * mScreenScale.xy;
	float3 worldPos = input.worldPos.xyz;
	half fade = 1;
	if (bVolumetric)
	{
		if (!bRefraction)
		{
			half thickness = tex2D(specularMap, input.texCoord.xy).y;
			half depth = input.worldPos.w * thickness;
			worldPos += input.normal * depth;
		}
		fade = SoftParticle(screenCoord, input.texCoord, input.worldPos.w);
	}
	half3 normal = BumpNormal(input);
	half3 refraction;
	if (bRefraction)
		refraction = Refraction(normal.xy, screenCoord, 1 / input.texCoord.w);
	half4 texColor = tex2D(texture0, input.texCoord.xy);
	half3 light = 0;
	if (!bRefraction)
		light = AmbientLight(normal);
	half3 specular = 0;
	if (bLights)
		PointLights(worldPos, normal, light, specular);
	half4 result;
	if (bRefraction)
		result.rgb = mDiffuseMultiplier.rgb * refraction + specular * mSpecularMultiplier.rgb;
	else
	{
		light += input.color.rgb;
		result.rgb = texColor.rgb * mDiffuseMultiplier.rgb * light + specular * mSpecularMultiplier.rgb;
	}
	result.a = fade * (texColor.a * mDiffuseMultiplier.a * input.color.a);
	result = result * mFinalTint + mFinalAdd;
	result.rgb = lerp(result.rgb, mFogColour.rgb, ParticleFog(input.texCoord.z));
	return result;
}

// The twelve pixel shader entry points of a billboard particle file.
#define PARTICLE_PS(name, function) \
	float4 name(PS_PARTICLE_INPUT input, float2 screenPos : VPOS) : COLOR { return function(input, screenPos); }

#define LIT_PARTICLE_PS(name, refraction, volumetric, lights) \
	float4 name(PS_PARTICLE_LIT_INPUT input, float2 screenPos : VPOS) : COLOR \
	{ return LitParticlePS(input, screenPos, refraction, volumetric, lights); }
