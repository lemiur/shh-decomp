// M_PART_RAIN -- the rain streaks: each drop is a quad stretched along its fall direction and turned to face the
// camera (mCameraRZ), hidden when the weather depth map says it is under cover. Rain has no lit or volumetric
// variants: those entry points return white, and only the ambient refraction one distorts the background.
#include "M_Particle.hlsli"
float3 mCameraRZ : register(c240);

VS_PARTICLE_OUTPUT RainVS(VS_PARTICLE_INPUT input)
{
	VS_PARTICLE_OUTPUT output;
	float3 direction = input.direction.xyz * 2 - 1;
	float3 side = cross(mCameraRZ, direction);
	float2 extent = input.particlePos.w * input.position.zw;
	float3 position = input.particlePos.xyz + direction * (extent.x * input.data.y * (1.0 / 64));
	position += side * extent.y;
	output.position = mul(float4(position, 1), mWorldViewProj);
	output.texCoord.xy = AnimFrameUV(input.texCoord, input.normal.w);
	output.color.rgb = mConsts.y * input.color.rgb;
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	float3 worldPos = mul(float4(input.particlePos.xyz, 1), mWorld);
	float4 projPos = mul(float4(worldPos, 1), mWeatherProjectorMtx);
	output.position.xyz *= tex2Dlod(weatherDepthTexture, float4(projPos.xy, 0, 0)).x >= projPos.z;
	output.texCoord.w = output.position.w;
	output.color.a = input.color.a;
	output.size = input.particlePos.w;
	return output;
}

VS_PARTICLE_OUTPUT VS_Particle(VS_PARTICLE_INPUT input) // SHADER: vs_3_0 VS_Particle
{
	return RainVS(input);
}

VS_PARTICLE_OUTPUT VS_ParticleLit(VS_PARTICLE_INPUT input) // SHADER: vs_3_0 VS_ParticleLit
{
	return RainVS(input);
}

float4 PS_Particle(PS_PARTICLE_INPUT input) : COLOR // SHADER: ps_3_0 PS_Particle
{
	return ParticlePS(input);
}

float4 PS_RefParticle(PS_PARTICLE_INPUT input, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_RefParticle
{
	float4 result;
	result.rgb = lerp(tex2D(refractionTexture, screenPos).rgb * input.color.rgb, mFogColour.rgb, ParticleFog(input.texCoord.z));
	result.a = tex2D(texture0, input.texCoord.xy).a * input.color.a;
	return result;
}

// The drop's normal map bends the background straight from texture space, with no tangent frame.
float4 PS_ARefParticle(PS_PARTICLE_INPUT input, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_ARefParticle
{
	float2 bump = tex2D(normalMap, input.texCoord.xy).yw * 2 - 1;
	float3 refraction = Refraction(bump.yx, screenPos * mScreenScale.xy, 1 / input.texCoord.w);
	float4 result;
	result.rgb = lerp(refraction * input.color.rgb, mFogColour.rgb, ParticleFog(input.texCoord.z));
	result.a = tex2D(texture0, input.texCoord.xy).a * input.color.a;
	return result;
}

#define UNUSED_PS(name) float4 name() : COLOR { return 1; }

UNUSED_PS(PS_VParticle) // SHADER: ps_3_0 PS_VParticle
UNUSED_PS(PS_VRefParticle) // SHADER: ps_3_0 PS_VRefParticle
UNUSED_PS(PS_AParticle) // SHADER: ps_3_0 PS_AParticle
UNUSED_PS(PS_AVParticle) // SHADER: ps_3_0 PS_AVParticle
UNUSED_PS(PS_AVRefParticle) // SHADER: ps_3_0 PS_AVRefParticle
UNUSED_PS(PS_LParticle) // SHADER: ps_3_0 PS_LParticle
UNUSED_PS(PS_LRefParticle) // SHADER: ps_3_0 PS_LRefParticle
UNUSED_PS(PS_LVParticle) // SHADER: ps_3_0 PS_LVParticle
UNUSED_PS(PS_LVRefParticle) // SHADER: ps_3_0 PS_LVRefParticle
