// Volumetric -- volumetric light shafts. Each light volume renders its front faces (additive) and back faces
// (subtractive) into a penetration buffer, writing the lit fog depth it covers, reconstructed from the depth buffer
// and attenuated by distance from the light and the angle to its direction (FogBuffer); a fullscreen pass then
// turns the buffer's difference into the light's colour (FullScreen).
float4x4 mWorldViewProj : register(c0);
float4x3 mWorld : register(c4);
float2 mFogCoeffs : register(c211);
float4 mEyePos : register(c0);
float3 mVolumetricOrigin : register(c104);
float3 mVolumetricZ : register(c105);
float4 mVolumetricLightAttenuationParams : register(c107);
float4 mVolumetricDensityAttenuationParams : register(c108);
float4 mVolumetricDepthCoefficients : register(c109);
float2 mWriteoutMask : register(c110);
float4 mScreenScale : register(c111);
float4 mVolumetricRenderingColor : register(c112);
float2 mRangeRescalePS : register(c113);
float3 mDirBasedAttenParams : register(c114);
float4 mFogVolConstants : register(c115);
float4 mViewport : register(c116);
float2 mInvProjectionScales : register(c117);
float4x4 mInvViewMatrix : register(c118);
sampler2D depthTexture : register(s0);
sampler2D penetrationBuffer : register(s1);

struct VS_FOGBUFFER_OUTPUT
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD0;
	float2 fog : TEXCOORD1;
};

VS_FOGBUFFER_OUTPUT VS_VolumetricFogBuffer(float4 position : POSITION) // SHADER: vs_3_0 VS_VolumetricFogBuffer
{
	VS_FOGBUFFER_OUTPUT output;
	output.position = mul(position, mWorldViewProj);
	output.worldPos = float4(mul(position, mWorld), output.position.w);
	output.fog = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	return output;
}

float SceneDepth(float2 screenPos)
{
	float depth = tex2Dlod(depthTexture, float4(screenPos * mScreenScale.xy, 0, 0)).x;
	return mVolumetricDepthCoefficients.y / (clamp(depth, mVolumetricDepthCoefficients.z, mVolumetricDepthCoefficients.w) - mVolumetricDepthCoefficients.x);
}

float3 ScreenToWorld(float2 screenPos, float depth)
{
	float4 viewPos = float4((screenPos + mViewport.zw) * depth * mViewport.xy * mInvProjectionScales, depth, 1);
	return mul(viewPos, mInvViewMatrix).xyz;
}

float4 PS_VolumetricFogBuffer(float4 worldPos : TEXCOORD0, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_VolumetricFogBuffer
{
	float depth = min(SceneDepth(screenPos), min(mFogVolConstants.x, worldPos.w));
	float3 pixelPos = ScreenToWorld(screenPos, depth);
	float3 ray = pixelPos - mEyePos.xyz;
	float t = dot(ray, mVolumetricOrigin - mEyePos.xyz) / dot(ray, ray);
	float dirAtten = saturate((1 - saturate(dot(normalize(ray), mVolumetricZ))) * mDirBasedAttenParams.x + mDirBasedAttenParams.y);
	float3 closest = lerp(mEyePos.xyz, pixelPos, t);
	float lightAtten = 1 - pow(length(mVolumetricOrigin - closest) * mVolumetricLightAttenuationParams.x, mVolumetricLightAttenuationParams.y);
	float density = saturate(dirAtten * lightAtten * mDirBasedAttenParams.z) * depth;
	density = density * mRangeRescalePS.x + mRangeRescalePS.y;
	return float4(density * mWriteoutMask, 0, 0);
}

float4 VS_VolumetricFullScreen(float4 position : POSITION) : POSITION // SHADER: vs_3_0 VS_VolumetricFullScreen
{
	return position;
}

float4 PS_VolumetricFullScreen(float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_VolumetricFullScreen
{
	float4 penetration = tex2D(penetrationBuffer, screenPos * mScreenScale.xy);
	half density = max(penetration.x - penetration.y, 0);
	half attenuation = clamp(density * mVolumetricDensityAttenuationParams.x, 0, mVolumetricDensityAttenuationParams.z);
	half intensity = pow(attenuation, mVolumetricDensityAttenuationParams.y);
	return float4(intensity * mVolumetricRenderingColor.rgb, 1);
}
