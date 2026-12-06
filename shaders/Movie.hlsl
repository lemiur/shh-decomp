// Movie -- draws a decoded Bink frame: the Y, Cr and Cb planes (yTexture, uTexture, vTexture) converted to RGB,
// then the cinema filters' tint and brightness/contrast, with the alpha plane (aTexture) for composited movies.
sampler2D yTexture : register(s0);
sampler2D uTexture : register(s1);
sampler2D vTexture : register(s2);
sampler2D aTexture : register(s3);
float4 mTintAmountBrightnessContrast : register(c104);
float4 mTintColor : register(c105);

float3 Overlay(float base, float3 blend)
{
	return base < 0.5 ? base * 2 * blend : lerp(blend, 1, base * 2 - 1);
}

float3 MovieFrameColor(float2 texCoord)
{
	float cr = tex2D(uTexture, texCoord).x;
	float cb = tex2D(vTexture, texCoord).x;
	float y = tex2D(yTexture, texCoord).x;
	float4 ycrcb = float4(y, cr, cb, 1);
	// The fourth weight folds in the planes' video-range bias (Y from 16, Cr and Cb from 128).
	float3 color;
	color.r = dot(float4(1.16412354, 1.59579468, 0, -0.87065506), ycrcb);
	color.g = dot(float4(1.16412354, -0.813476562, -0.391448975, 0.529705048), ycrcb);
	color.b = dot(float4(1.16412354, 0, 2.01782227, -1.08166885), ycrcb);
	half luminance = dot(color, half3(0.299, 0.587, 0.114));
	half3 tinted = Overlay(luminance, mTintColor.rgb);
	color = lerp(color, tinted, mTintAmountBrightnessContrast.x);
	return (color - 0.5) * mTintAmountBrightnessContrast.z + mTintAmountBrightnessContrast.y + 0.5;
}

float4 PS_RenderCompositeMovieFrame(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_RenderCompositeMovieFrame
{
	float alpha = tex2D(aTexture, texCoord).x * mTintAmountBrightnessContrast.w;
	return float4(MovieFrameColor(texCoord), alpha);
}

float4 PS_RenderMovieFrameNoAlpha(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_RenderMovieFrameNoAlpha
{
	return float4(MovieFrameColor(texCoord), mTintAmountBrightnessContrast.w);
}
