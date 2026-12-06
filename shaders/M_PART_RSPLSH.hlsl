// M_PART_RSPLSH -- the rain-splash point sprites: each splash is dropped onto the ground the weather depth map
// records under it (mWeatherProjectorMtx looks down on the scene; mWeatherData.z is the height it starts from).
#include "M_Particle.hlsli"

VS_POINTSPRITE ParticleVS(VS_POINTSPRITE_INPUT input)
{
	float4 groundPos = float4(input.position.x, 0, input.position.z, 1);
	float4 projPos = mul(groundPos, mWeatherProjectorMtx);
	float depth = clamp(tex2Dlod(weatherDepthTexture, float4(projPos.xy, 0, 0)).x, mWeatherDepthCoeffs.z, mWeatherDepthCoeffs.w);
	groundPos.y = mWeatherData.z - (depth - mWeatherDepthCoeffs.y) / mWeatherDepthCoeffs.x + 1;
	return PointSpriteVS(groundPos, input.texCoord.x, input.color);
}

VS_POINTSPRITE VS_Particle(VS_POINTSPRITE_INPUT input) // SHADER: vs_3_0 VS_Particle
{
	return ParticleVS(input);
}

VS_POINTSPRITE VS_ParticleLit(VS_POINTSPRITE_INPUT input) // SHADER: vs_3_0 VS_ParticleLit
{
	return ParticleVS(input);
}

POINTSPRITE_PS(PS_Particle) // SHADER: ps_3_0 PS_Particle
POINTSPRITE_PS(PS_VParticle) // SHADER: ps_3_0 PS_VParticle
POINTSPRITE_PS(PS_AParticle) // SHADER: ps_3_0 PS_AParticle
POINTSPRITE_PS(PS_AVParticle) // SHADER: ps_3_0 PS_AVParticle
POINTSPRITE_PS(PS_LParticle) // SHADER: ps_3_0 PS_LParticle
POINTSPRITE_PS(PS_LVParticle) // SHADER: ps_3_0 PS_LVParticle
POINTSPRITE_REF_PS(PS_RefParticle) // SHADER: ps_3_0 PS_RefParticle
POINTSPRITE_REF_PS(PS_VRefParticle) // SHADER: ps_3_0 PS_VRefParticle
POINTSPRITE_REF_PS(PS_ARefParticle) // SHADER: ps_3_0 PS_ARefParticle
POINTSPRITE_REF_PS(PS_AVRefParticle) // SHADER: ps_3_0 PS_AVRefParticle
POINTSPRITE_REF_PS(PS_LRefParticle) // SHADER: ps_3_0 PS_LRefParticle
POINTSPRITE_REF_PS(PS_LVRefParticle) // SHADER: ps_3_0 PS_LVRefParticle
