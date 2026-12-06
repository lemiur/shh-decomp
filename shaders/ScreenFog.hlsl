// ScreenFog -- the weather system's screen-space fog: each pixel's view ray, rebuilt from the depth buffer, is
// marched through a tiling volume of fog noise, and the density is shaped by height and by near and far depth
// ranges before it tints the blurred frame. The fog renders at full resolution (FullResFog) or into a smaller
// composite buffer that flags the pixels on depth edges (CompositeFog), which the full-resolution pass then
// recomputes while it applies the rest (ApplyCompositeFog).
float4 mEyePos : register(c0);
float4 mPersistence : register(c108);
float4 mDepthCoefficients : register(c109);
float4 mInvFrameBufferWidthHeight : register(c110);
float4 mFogColor : register(c111);
float3 mWorldToVolumetricScale : register(c112);
float3 mWorldToVolumetricOffset : register(c113);
float4 mViewport : register(c114);
float2 mInvProjectionScales : register(c115);
float4x4 mInvViewMatrix : register(c116);
float mBlurAmount : register(c120);
float mFade : register(c121);
float mPower : register(c122);
float4 mHeightParameters : register(c123);
float4 mNearDepthParameters : register(c124);
float4 mFarDepthParameters : register(c125);
float mEdgeDepthThreshold : register(c126);
float2 mCenterUVOffset : register(c128);
float4 mTexOffset0 : register(c129);
float4 mTexOffset1 : register(c130);
sampler2D texture0 : register(s0);
sampler2D blurredFrameBuffer : register(s1);
sampler2D frameBufferDepthMap : register(s2);
sampler3D volumeTextureMap : register(s3);

#define MAX_FOG_ALPHA 0.978
#define FOG_SAMPLES 10

float SceneDepth(float2 uv)
{
	float depth = tex2Dlod(frameBufferDepthMap, float4(uv, 0, 0)).x;
	return mDepthCoefficients.y / (clamp(depth, mDepthCoefficients.z, mDepthCoefficients.w) - mDepthCoefficients.x);
}

float3 ScreenToWorld(float2 screenPos, float depth)
{
	float4 viewPos = float4((screenPos + mViewport.zw) * depth * mViewport.xy * mInvProjectionScales, depth, 1);
	return mul(viewPos, mInvViewMatrix).xyz;
}

float4 ScreenFog(float2 screenPos)
{
	float2 uv = screenPos * mInvFrameBufferWidthHeight.xy;
	float depth = SceneDepth(uv);
	depth = min(mFarDepthParameters.x + mFarDepthParameters.y, depth);
	float3 worldPos = ScreenToWorld(screenPos, depth);
	float3 ray = worldPos - mEyePos.xyz;
	float dist = length(ray);
	float3 dir = normalize(ray);
	float3 step = dir * dist;
	float3 samplePos = mEyePos.xyz + step / FOG_SAMPLES;
	float4 noise = 0;
	for (int i = 0; i < FOG_SAMPLES; i++)
	{
		noise += tex3D(volumeTextureMap, (samplePos - mWorldToVolumetricOffset) * mWorldToVolumetricScale).wxyz;
		samplePos += step / FOG_SAMPLES;
	}
	noise /= FOG_SAMPLES;
	float density = pow(dot(noise, mPersistence), mPower);
	float height = saturate((worldPos.y - mHeightParameters.x) / mHeightParameters.y) * mHeightParameters.w + mHeightParameters.z;
	float fog = density * height;
	float nearFactor = 1 - saturate((depth - mNearDepthParameters.x) / mNearDepthParameters.y);
	float nearFog = max(fog - mNearDepthParameters.z, 0) * nearFactor;
	float farFactor = saturate((depth - mFarDepthParameters.x) / mFarDepthParameters.y);
	float farFog = max(mFarDepthParameters.z - fog, 0) * farFactor;
	fog = fog - nearFog + farFog;
	float4 result;
	result.a = clamp(fog * mFade, 0, MAX_FOG_ALPHA);
	float3 blurred = tex2D(blurredFrameBuffer, uv).rgb;
	result.rgb = lerp(mFogColor.rgb, blurred * mFogColor.rgb, mBlurAmount);
	return result;
}

float4 PS_FullResFog(float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_FullResFog
{
	return ScreenFog(screenPos);
}

float4 PS_CompositeFog(float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_CompositeFog
{
	float4 result = ScreenFog(screenPos);
	float2 uv = screenPos * mInvFrameBufferWidthHeight.xy + mCenterUVOffset;
	float depth0 = SceneDepth(uv + mTexOffset0.xy);
	float depth1 = SceneDepth(uv + mTexOffset0.zw);
	float depth2 = SceneDepth(uv + mTexOffset1.xy);
	float depth3 = SceneDepth(uv + mTexOffset1.zw);
	float minDepth = min(min(depth0, depth1), min(depth2, depth3));
	float maxDepth = max(max(depth0, depth1), max(depth2, depth3));
	if (abs(maxDepth - minDepth) > mEdgeDepthThreshold)
		result.a = 1;
	return result;
}

float4 PS_ApplyCompositeFog(float2 texCoord : TEXCOORD0, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_ApplyCompositeFog
{
	float4 composite = tex2D(texture0, texCoord);
	if (composite.a > MAX_FOG_ALPHA)
		return ScreenFog(screenPos);
	return composite;
}
