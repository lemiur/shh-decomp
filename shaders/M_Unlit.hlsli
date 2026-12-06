// M_Unlit.hlsli -- the pixel side shared by the materials that take no dynamic lights (M_ST, M_MIRROR): the
// diffuse texture and multiplier, and the final tint and fog every material pixel shader ends with. Their vertex
// shaders come from the lit-material framework (Material.hlsli).
float4 mFinalTint : register(c2);
float4 mFinalAdd : register(c3);
float2 mFogConstants : register(c93);
float4 mFogColour : register(c94);
float4 mDiffuseMultiplier : register(c104);
sampler2D texture0 : register(s0);

half4 FinalColour(half4 colour, float fogDepth)
{
	colour = colour * mFinalTint + mFinalAdd;
	float fog = clamp(fogDepth, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}
