// BFX_Bloom -- the bloom post-effect: a fullscreen pass, a nine-tap blur with an optional luminance threshold, and
// the combine of the blurred image over the scene. Every constant has an explicit register (the constant tables'
// reserved fields record the binding), and mWorldViewProj (vertex) shares c0 with mOffset (pixel).
float4x4 mWorldViewProj : register(c0);
float4 mOffset : register(c0);
float4 mFactors0 : register(c1);
float4 mFactors1 : register(c2);
float4 mFactors2 : register(c3);
float mLuminanceThreshold : register(c4);
sampler2D baseTexture0 : register(s0);
sampler2D baseTexture1 : register(s1);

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

half4 Threshold(half4 color)
{
	color.rgb *= step(mLuminanceThreshold, dot(color.rgb, half3(0.299, 0.587, 0.114)));
	return color;
}

float4 PS_Program_Blur(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Program_Blur
{
	half2 uv = texCoord;
	half4 sample0 = tex2D(baseTexture0, uv + half2(-mOffset.x, mOffset.y));
	half4 sample1 = tex2D(baseTexture0, uv + half2(0, mOffset.y));
	half4 sample2 = tex2D(baseTexture0, uv + half2(mOffset.x, mOffset.y));
	half4 sample3 = tex2D(baseTexture0, uv + half2(-mOffset.x, 0));
	half4 sample4 = tex2D(baseTexture0, texCoord);
	half4 sample5 = tex2D(baseTexture0, uv + half2(mOffset.x, 0));
	half4 sample6 = tex2D(baseTexture0, uv + half2(-mOffset.x, -mOffset.y));
	half4 sample7 = tex2D(baseTexture0, uv + half2(0, -mOffset.y));
	half4 sample8 = tex2D(baseTexture0, uv + half2(mOffset.x, -mOffset.y));
	if (mLuminanceThreshold > 0)
	{
		sample0 = Threshold(sample0);
		sample1 = Threshold(sample1);
		sample2 = Threshold(sample2);
		sample3 = Threshold(sample3);
		sample4 = Threshold(sample4);
		sample5 = Threshold(sample5);
		sample6 = Threshold(sample6);
		sample7 = Threshold(sample7);
		sample8 = Threshold(sample8);
	}
	half3 color = sample0.rgb * mFactors0.x + sample1.rgb * mFactors0.y + sample2.rgb * mFactors0.z
		+ sample3.rgb * mFactors1.x + sample4.rgb * mFactors1.y + sample5.rgb * mFactors1.z
		+ sample6.rgb * mFactors2.x + sample7.rgb * mFactors2.y + sample8.rgb * mFactors2.z;
	return float4(color, 1);
}

float4 PS_Program_Combine(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Program_Combine
{
	half3 color = 0;
	if (mFactors1.x > 0)
		color = tex2D(baseTexture0, texCoord).rgb * mFactors1.x;
	color += tex2D(baseTexture1, texCoord).rgb * mFactors1.y;
	return float4(color * mFactors0.rgb, 1);
}
