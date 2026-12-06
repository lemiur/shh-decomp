// BFX_CinemaFilters -- the cinema post-effect's helper passes: the bloom bright-pass, Poisson blurs and band
// combine, and the tonemap's luminance scale and temporal dampening. The registers continue those of
// BFX_CinemaFiltersMain (c0, c1, c14 and c15 there).
float4x4 mWorldViewProj : register(c0);
float mBloomLuminanceThreshold : register(c2);
float4 mBloomBandWeights : register(c3);
float4 mTonemapDarkBrightThresholds : register(c4);
float4 mTonemapDampeningFactor : register(c5);
float4 mPoissonTaps[8] : register(c6);
sampler2D texture0 : register(s0);
sampler2D texture1 : register(s1);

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

float4 PoissonBlur(float2 texCoord, uniform int numTaps)
{
	half3 color = 0;
	for (int i = 0; i < numTaps; i++)
	{
		half2 uv = texCoord + mPoissonTaps[i].xy;
		color += tex2D(texture0, uv).rgb;
	}
	return float4(color / numTaps, 1);
}

float4 PS_Blur4Tap(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Blur4Tap
{
	return PoissonBlur(texCoord, 4);
}

float4 PS_Blur8Tap(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Blur8Tap
{
	return PoissonBlur(texCoord, 8);
}

float4 PS_CalcLumFactors(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_CalcLumFactors
{
	float4 color = tex2D(texture0, texCoord);
	half luminance = dot(color.rgb, half3(0.299, 0.587, 0.114));
	color.rgb *= step(mBloomLuminanceThreshold, luminance);
	return color;
}

float4 PS_Tonemap_Dampen(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Tonemap_Dampen
{
	return float4(tex2D(texture0, texCoord).rgb, mTonemapDampeningFactor.x);
}

float4 PS_Combine(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Combine
{
	half3 color = tex2D(texture0, texCoord).rgb * mBloomBandWeights.x
		+ tex2D(texture1, texCoord).rgb * mBloomBandWeights.y;
	return float4(color, 1);
}

float4 PS_Tonemap_Scale(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Tonemap_Scale
{
	half luminance = dot(tex2D(texture0, 0.5).rgb, half3(0.299, 0.587, 0.114)) + 0.0001;
	half4 thresholds = mTonemapDarkBrightThresholds;
	half darkScale = luminance <= thresholds.x ? min(thresholds.x / luminance, thresholds.z) : 1;
	half brightScale = luminance >= thresholds.y ? max(thresholds.y / luminance, thresholds.w) : 1;
	return darkScale * brightScale;
}
