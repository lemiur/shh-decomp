// M_PART_V -- the velocity particle material: quads stretched along the particle's direction of travel and turned
// about it to face the camera (mCameraRZ), in world space.
#include "M_Particle.hlsli"
float3 mCameraRZ : register(c240);

VS_PARTICLE_OUTPUT VS_Particle(VS_PARTICLE_INPUT input) // SHADER: vs_3_0 VS_Particle
{
	VS_PARTICLE_OUTPUT output;
	float3 direction = input.direction.xyz * 2 - 1;
	float3 side = cross(mCameraRZ, direction);
	float2 extent = input.particlePos.w * input.position.zw;
	float3 position = input.particlePos.xyz + direction * (extent.x * input.data.y * (1.0 / 64));
	position += side * extent.y;
	output.texCoord.xy = AnimFrameUV(input.texCoord, input.normal.w);
	output.position = mul(float4(position, 1), mWorldViewProj);
	output.color.rgb = input.color.rgb * mConsts.y + mAmbientGlobal.rgb;
	output.color.a = mAmbientGlobal.a * input.color.a;
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.texCoord.w = output.position.w;
	output.size = input.particlePos.w;
	return output;
}

VS_PARTICLE_LIT_OUTPUT VS_ParticleLit(VS_PARTICLE_INPUT input) // SHADER: vs_3_0 VS_ParticleLit
{
	VS_PARTICLE_LIT_OUTPUT output;
	float3 direction = input.direction.xyz * 2 - 1;
	float3 side = cross(mCameraRZ, direction);
	output.tangent = -side;
	output.normal = -mCameraRZ;
	output.binormal = direction;
	float2 extent = input.particlePos.w * input.position.zw;
	float3 position = input.particlePos.xyz + direction * (extent.x * input.data.y * (1.0 / 64));
	position += side * extent.y;
	output.texCoord.xy = AnimFrameUV(input.texCoord, input.normal.w);
	output.position = mul(float4(position, 1), mWorldViewProj);
	output.color.rgb = input.color.rgb * mConsts.y + mAmbientGlobal.rgb;
	output.color.a = mAmbientGlobal.a * input.color.a;
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.texCoord.w = output.position.w;
	output.worldPos.xyz = mul(float4(position, 1), mWorld);
	output.worldPos.w = input.particlePos.w;
	return output;
}

float4 PS_Particle(PS_PARTICLE_INPUT input) : COLOR // SHADER: ps_3_0 PS_Particle
{
	return ParticlePS(input);
}

PARTICLE_PS(PS_RefParticle, RefParticlePS) // SHADER: ps_3_0 PS_RefParticle
PARTICLE_PS(PS_VParticle, VParticlePS) // SHADER: ps_3_0 PS_VParticle
PARTICLE_PS(PS_VRefParticle, VRefParticlePS) // SHADER: ps_3_0 PS_VRefParticle
LIT_PARTICLE_PS(PS_AParticle, false, false, false) // SHADER: ps_3_0 PS_AParticle
LIT_PARTICLE_PS(PS_ARefParticle, true, false, false) // SHADER: ps_3_0 PS_ARefParticle
LIT_PARTICLE_PS(PS_AVParticle, false, true, false) // SHADER: ps_3_0 PS_AVParticle
LIT_PARTICLE_PS(PS_AVRefParticle, true, true, false) // SHADER: ps_3_0 PS_AVRefParticle
LIT_PARTICLE_PS(PS_LParticle, false, false, true) // SHADER: ps_3_0 PS_LParticle
LIT_PARTICLE_PS(PS_LRefParticle, true, false, true) // SHADER: ps_3_0 PS_LRefParticle
LIT_PARTICLE_PS(PS_LVParticle, false, true, true) // SHADER: ps_3_0 PS_LVParticle
LIT_PARTICLE_PS(PS_LVRefParticle, true, true, true) // SHADER: ps_3_0 PS_LVRefParticle
