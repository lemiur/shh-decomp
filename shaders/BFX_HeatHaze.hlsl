// BFX_HeatHaze -- the heat-haze post-effect: four octaves of Perlin noise, faded in with scene depth, offset the
// lookup into the blurred back buffer.
float4x4 mWorldViewProj : register(c0);
float4 mDepthCoefficients : register(c104);
float4 mInvFrameBufferWidthHeight : register(c105);
float4 mOctaveOffsets0 : register(c106);
float4 mOctaveOffsets1 : register(c107);
float4 mPersistence : register(c108);
float4 mMiscParameters : register(c109);
sampler2D perlinTexture : register(s0);
sampler2D depthMap : register(s1);
sampler2D blurredBackBuffer : register(s2);

struct VS_OUTPUT
{
	float4 position : POSITION;
	float2 texCoord : TEXCOORD0;
};

VS_OUTPUT VS_Main(float4 position : POSITION, float2 texCoord : TEXCOORD0) // SHADER: vs_3_0 VS_Main
{
	VS_OUTPUT output;
	output.position = mul(position, mWorldViewProj);
	output.texCoord = texCoord;
	return output;
}

float GetLinearDepth(float2 texCoord)
{
	float depth = tex2Dlod(depthMap, float4(texCoord, 0, 0)).x;
	depth = clamp(depth, mDepthCoefficients.z, mDepthCoefficients.w);
	return mDepthCoefficients.y / (depth - mDepthCoefficients.x);
}

float4 PS_Main(float2 texCoord : TEXCOORD0, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_Main
{
	float4 octaves;
	octaves.x = tex2D(perlinTexture, texCoord + float2(mOctaveOffsets0.x, mOctaveOffsets1.x)).a;
	octaves.y = tex2D(perlinTexture, texCoord + float2(mOctaveOffsets0.y, mOctaveOffsets1.y)).r;
	octaves.z = tex2D(perlinTexture, texCoord + float2(mOctaveOffsets0.z, mOctaveOffsets1.z)).g;
	octaves.w = tex2D(perlinTexture, texCoord + float2(mOctaveOffsets0.w, mOctaveOffsets1.w)).b;
	float noise = saturate(dot(octaves, mPersistence));
	float2 screenCoord = mInvFrameBufferWidthHeight.xy * screenPos;
	float depth = GetLinearDepth(screenCoord);
	float fade = saturate(pow(depth, mMiscParameters.x) / mMiscParameters.w);
	float strength = noise * fade;
	float4 color;
	color.a = depth >= mMiscParameters.w ? strength * mMiscParameters.z : strength;
	float2 distortion = mMiscParameters.y * mInvFrameBufferWidthHeight.xy;
	color.rgb = tex2D(blurredBackBuffer, screenCoord + noise * distortion * fade).rgb;
	return color;
}
