// M_PART_B -- the billboard particle material: camera-facing quads in view space, spun by the particle's angle
// around its centre and around mSpinOffset, projected with mProj. The lit vertex shader builds the tangent frame
// from the camera rotation.
#include "M_Particle.hlsli"
float4x4 mProj : register(c222);
float4x3 mPWorld : register(c234);
float3 mSpinOffset : register(c241);
float3x3 mCameraRotation : register(c249);

VS_PARTICLE_OUTPUT VS_Particle(VS_PARTICLE_INPUT input) // SHADER: vs_3_0 VS_Particle
{
	VS_PARTICLE_OUTPUT output;
	float s, c;
	sincos(ParticleAngle(input.data), s, c);
	float2x2 rotation = float2x2(c, s, -s, c);
	float2 corner = input.particlePos.w * input.position.xy;
	corner.y *= input.data.y * (1.0 / 64);
	output.texCoord.xy = AnimFrameUV(input.texCoord, input.normal.w);
	float3 viewPos = mul(float4(input.particlePos.xyz, 1), mWorldView);
	viewPos.xy = viewPos.xy - mSpinOffset.xy + mul(mSpinOffset.xy, rotation);
	viewPos += float3(mul(corner, rotation), 0);
	output.position = mul(float4(viewPos, 1), mProj);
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
	float s, c;
	sincos(ParticleAngle(input.data), s, c);
	float2x2 rotation = float2x2(c, s, -s, c);
	output.tangent = mul(float2(c, -s), (float2x3)mCameraRotation);
	output.binormal = mul(float2(s, c), (float2x3)mCameraRotation);
	output.normal = -mCameraRotation[2];
	float2 corner = input.particlePos.w * input.position.xy;
	corner.y *= input.data.y * (1.0 / 64);
	output.texCoord.xy = AnimFrameUV(input.texCoord, input.normal.w);
	float3 viewPos = mul(float4(input.particlePos.xyz, 1), mWorldView);
	viewPos.xy = viewPos.xy - mSpinOffset.xy + mul(mSpinOffset.xy, rotation);
	viewPos += float3(mul(corner, rotation), 0);
	output.worldPos.xyz = mul(float4(viewPos, 1), mPWorld);
	output.position = mul(float4(viewPos, 1), mProj);
	output.color.rgb = input.color.rgb * mConsts.y + mAmbientGlobal.rgb;
	output.color.a = mAmbientGlobal.a * input.color.a;
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.texCoord.w = output.position.w;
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
