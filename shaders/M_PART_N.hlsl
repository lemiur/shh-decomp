// M_PART_N -- the oriented particle material: quads laid in the plane of the particle's own normal (a vertical
// normal takes z as its up axis and mirrors the quad), spun by the particle's angle.
#include "M_Particle.hlsli"
float3 mSpinOffset : register(c241);

VS_PARTICLE_OUTPUT VS_Particle(VS_PARTICLE_INPUT input) // SHADER: vs_3_0 VS_Particle
{
	VS_PARTICLE_OUTPUT output;
	float s, c;
	sincos(ParticleAngle(input.data), s, c);
	float2x2 rotation = float2x2(c, s, -s, c);
	float2 corner = input.particlePos.w * input.position.xy;
	corner.y *= input.data.y * (1.0 / 64);
	float3 normal = normalize(input.normal.xyz * 2 - 1);
	float3 up = abs(normal.y) >= 1 ? float3(0, 0, 1) : float3(0, 1, 0);
	float flip = abs(normal.y) >= 1 ? -1 : 1;
	float3 tangent = normalize(cross(up, normal));
	float3 binormal = cross(tangent, normal);
	output.texCoord.xy = AnimFrameUV(input.texCoord, input.normal.w);
	float2 offset = mul(corner, rotation);
	offset.x *= flip;
	float2 spin = mul(mSpinOffset.xy, rotation);
	spin.x *= flip;
	float2 local = offset + spin;
	float3 center = input.particlePos.xyz;
	center.xy -= mSpinOffset.xy;
	float3 position = mul(transpose(float3x3(tangent, binormal, center)), float3(local, 1));
	output.position = mul(float4(position, 1), mWorldViewProj);
	output.color.rgb = input.color.rgb * mConsts.y + mAmbientGlobal.rgb;
	output.color.a = mAmbientGlobal.a * input.color.a;
	output.texCoord.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.texCoord.w = output.position.w;
	output.size = input.particlePos.w;
	return output;
}

VS_PARTICLE_LIT_OUTPUT VS_ParticleLit(VS_PARTICLE_INPUT input) // SHADER-STUB: vs_3_0 VS_ParticleLit register packing: the tangent's normalize is nrm here, dp3/rsq/mul on a four-wide cross in the pak
{
	VS_PARTICLE_LIT_OUTPUT output;
	float s, c;
	sincos(ParticleAngle(input.data), s, c);
	float2x2 rotation = float2x2(c, s, -s, c);
	float2 corner = input.particlePos.w * input.position.xy;
	corner.y *= input.data.y * (1.0 / 64);
	float3 normal = normalize(input.normal.xyz * 2 - 1);
	float3 up = abs(normal.y) >= 1 ? float3(0, 0, 1) : float3(0, 1, 0);
	float flip = abs(normal.y) >= 1 ? -1 : 1;
	float3 tangent = normalize(cross(up, normal));
	float3 binormal = cross(tangent, normal);
	output.tangent = mul(float2(c, -s), float2x3(tangent, binormal));
	output.binormal = mul(float2(s, c), float2x3(tangent, binormal));
	output.normal = -normal;
	output.texCoord.xy = AnimFrameUV(input.texCoord, input.normal.w);
	float2 offset = mul(corner, rotation);
	offset.x *= flip;
	float2 spin = mul(mSpinOffset.xy, rotation);
	spin.x *= flip;
	float2 local = offset + spin;
	float3 center = input.particlePos.xyz;
	center.xy -= mSpinOffset.xy;
	float3 position = mul(transpose(float3x3(tangent, binormal, center)), float3(local, 1));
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
