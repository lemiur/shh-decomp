// Water -- the dynamic water simulation, run on render targets: a Verlet height-field step that also writes the
// surface normal (UpdateWaterSim), the reset of the simulation textures, and the passes that turn the height into a
// displacement (UpdateHeightMap) and stamp disturbances into it (PerturbWater).
float2 mInvRenderTargetWidthHeight : register(c104);
float2 mVerletFriction : register(c105);
float mGravityDampening : register(c106);
float mWaveSpeedSquared : register(c108);
float mWaveHeightMagnitude : register(c110);
float3 mNoiseClamping : register(c111);
float mNormalHeightClamp : register(c113);
float mSimulationBounds : register(c114);
float mNormalHeightScale : register(c115);
sampler2D textureSampler0 : register(s0);
sampler2D previousHeightTexture : register(s1);
sampler2D dampeningTexture : register(s2);

float4 PS_UpdateWaterSim(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_UpdateWaterSim
{
	float neighbours = tex2D(textureSampler0, texCoord - mInvRenderTargetWidthHeight.x * float2(1, 0)).w
		+ tex2D(textureSampler0, texCoord + mInvRenderTargetWidthHeight.x * float2(1, 0)).w
		+ tex2D(textureSampler0, texCoord - mInvRenderTargetWidthHeight * float2(0, 1)).w
		+ tex2D(textureSampler0, texCoord + mInvRenderTargetWidthHeight * float2(0, 1)).w;
	float height = clamp(tex2D(textureSampler0, texCoord).w, -mSimulationBounds, mSimulationBounds);
	float previousHeight = tex2D(previousHeightTexture, texCoord).w;
	float velocity = clamp(height - previousHeight, -mNoiseClamping.x, mNoiseClamping.x) * mVerletFriction.y;
	float current = previousHeight + velocity;
	float acceleration = clamp(neighbours * 0.25 - current, -mNoiseClamping.y, mNoiseClamping.y) * mWaveSpeedSquared;
	float newHeight = current + (acceleration + velocity);
	newHeight = newHeight * tex2D(dampeningTexture, texCoord).x * mGravityDampening;
	newHeight = clamp(newHeight, -mSimulationBounds, mSimulationBounds);
	float4 result;
	result.w = newHeight;
	float3 normal = float3(clamp(ddx(current), -mNormalHeightClamp, mNormalHeightClamp),
		clamp(ddy(current), -mNormalHeightClamp, mNormalHeightClamp), mNormalHeightScale);
	result.xyz = abs(newHeight) <= mNoiseClamping.z ? float3(0, 0, 1) : normalize(normal);
	return result;
}

float4 PS_InitializeTextures(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_InitializeTextures
{
	return tex2D(textureSampler0, texCoord);
}

float4 PS_UpdateHeightMap(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_UpdateHeightMap
{
	return tex2D(textureSampler0, texCoord).w * mWaveHeightMagnitude;
}

float4 PS_PerturbWater(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_PerturbWater
{
	return tex2D(textureSampler0, texCoord) * mWaveHeightMagnitude;
}
