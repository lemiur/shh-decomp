// M_CommonPasses -- the pixel side of the shadow-map and z-prepass passes, shared by M_Common and by the materials
// whose alpha-tested passes take their alpha from their own textures (M_<material>_S, M_<material>_ZPP).
float4 mDynShadowMapper : register(c91);
float2 mOneOverFar : register(c92);
float3 mPixTest : register(c95);
float4 mCommonDepthCoefficients : register(c98);
sampler2D staticShadowMap : register(s1);

// The z-prepass depth: the projected z over w, scaled and biased into the range the engine reads back.
float4 SceneDepth(float2 depth)
{
	return depth.x / depth.y * mCommonDepthCoefficients.x + mCommonDepthCoefficients.y;
}

// The shadow-map depth, with a slope-scaled bias.
float4 ShadowDepth(float2 depth)
{
	float z = depth.x / depth.y;
	float slope = max(abs(ddx(z)), abs(ddy(z)));
	return z + slope * mOneOverFar.x + mOneOverFar.y;
}

// The dynamic shadow map keeps only what lies in front of the static shadow map.
void StaticShadowTest(float4 depth, float2 screenPos)
{
	clip(tex2D(staticShadowMap, screenPos * mDynShadowMapper.xy + mDynShadowMapper.zw).x - depth);
}

void AlphaTest(float alpha)
{
	clip(alpha - mPixTest.x);
}
