// BFX_DepthOfField -- the depth-of-field post-effect: a pass that writes a softened frame with the blur amount in
// alpha, a downsample, a blur weighted by that amount, and the lerp from the sharp frame to the blurred one.
float4x4 mWorldViewProj : register(c0);
float4 mDepthCoefficients : register(c0);
float4 mInvWidthHeight : register(c1);
float4 mNearFocusFarRadius : register(c2);
sampler2D texture0 : register(s0);
sampler2D texture1 : register(s1);
sampler2D depthMap : register(s2);

struct VS_OUTPUT
{
	float4 position : POSITION;
	float2 texCoord : TEXCOORD0;
};

VS_OUTPUT VS_Program(float4 position : POSITION, float2 texCoord : TEXCOORD0) // SHADER: vs_3_0 VS_Program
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

float GetBlurAmount(float2 texCoord, out half nearBlur)
{
	float depth = GetLinearDepth(texCoord);
	half farBlur = step(mNearFocusFarRadius.y, depth) * (depth - mNearFocusFarRadius.y) * mNearFocusFarRadius.z;
	nearBlur = step(depth, mNearFocusFarRadius.y) * (mNearFocusFarRadius.y - depth) * mNearFocusFarRadius.x;
	return min(max(farBlur, nearBlur), 1.0f);
}

void AddTap(inout float3 color, float2 texCoord, float weight)
{
	color += tex2D(texture1, texCoord).rgb * weight;
}

float4 PS_DOF_WriteDepth(float2 texCoord : TEXCOORD0) : COLOR // SHADER-STUB: ps_3_0 PS_DOF_WriteDepth register allocation: same instructions, tap coordinates packed in r0/r1 differently
{
	half left = texCoord.x - mInvWidthHeight.x;
	half right = texCoord.x + mInvWidthHeight.x;
	half top = texCoord.y - mInvWidthHeight.y;
	half bottom = texCoord.y + mInvWidthHeight.y;
	float3 color = 0;
	AddTap(color, float2(left, top), 0.0625);
	AddTap(color, float2(left, texCoord.y), 0.125);
	AddTap(color, float2(left, bottom), 0.0625);
	AddTap(color, float2(texCoord.x, top), 0.125);
	AddTap(color, texCoord, 0.25);
	AddTap(color, float2(texCoord.x, bottom), 0.125);
	AddTap(color, float2(right, top), 0.0625);
	AddTap(color, float2(right, texCoord.y), 0.125);
	AddTap(color, float2(right, bottom), 0.0625);
	half nearBlur;
	return float4(color, GetBlurAmount(texCoord, nearBlur));
}

float4 PS_DOF_Downsample0(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_DOF_Downsample0
{
	return tex2D(texture0, texCoord);
}

void AddSample(inout half4 color, inout half weight, float2 texCoord, half scale)
{
	half4 sample = tex2D(texture1, texCoord);
	half sampleWeight = sample.a * scale;
	color += sample * sampleWeight;
	weight += sampleWeight;
}

float4 PS_DOF_Blur(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_DOF_Blur
{
	half left = texCoord.x - mInvWidthHeight.x;
	half right = texCoord.x + mInvWidthHeight.x;
	half top = texCoord.y - mInvWidthHeight.y;
	half bottom = texCoord.y + mInvWidthHeight.y;
	half4 color = 0;
	half weight = 0;
	AddSample(color, weight, float2(left, top), 1);
	AddSample(color, weight, float2(texCoord.x, top), 2);
	AddSample(color, weight, float2(right, top), 1);
	AddSample(color, weight, float2(left, texCoord.y), 2);
	half4 center = tex2D(texture1, texCoord);
	color += center * 4;
	weight += 4;
	AddSample(color, weight, float2(right, texCoord.y), 2);
	AddSample(color, weight, float2(left, bottom), 1);
	AddSample(color, weight, float2(texCoord.x, bottom), 2);
	AddSample(color, weight, float2(right, bottom), 1);
	return color / weight;
}

float4 PS_DOF_LerpFromDOF(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_DOF_LerpFromDOF
{
	half nearBlur;
	half blur = GetBlurAmount(texCoord, nearBlur);
	half4 blurred = tex2D(texture1, texCoord);
	float useDepth = step(0, nearBlur);
	half amount = useDepth * blur + (1 - useDepth) * blurred.a;
	half4 sharp = tex2D(texture0, texCoord);
	return float4(lerp(sharp.rgb, blurred.rgb, amount), 1);
}
