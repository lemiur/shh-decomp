// BFX_CinemaFiltersMain -- the cinema post-effect: exposure, tint, brightness/contrast and film grain over the frame.
// The pak holds one pixel shader per combination of the four filters, named by four bits in that order
// (PS_Main1010: exposure and brightness/contrast).
sampler2D texture0 : register(s0);
sampler2D texture1 : register(s1);
sampler2D grainTexture : register(s2);
float3 mTintAmountBrightnessContrast : register(c0);
float4 mTintColor : register(c1);
float4 mNoiseDimensionIntensity : register(c14);
float4 mNoiseOffsetScale : register(c15);

float3 Overlay(float base, float3 blend)
{
	return base < 0.5 ? base * 2 * blend : lerp(blend, 1, base * 2 - 1);
}

float4 CinemaFilters(float2 texCoord, float2 screenPos, uniform bool bExposure, uniform bool bTint,
	uniform bool bBrightnessContrast, uniform bool bGrain)
{
	half4 color = tex2D(texture0, texCoord);
	float4 result = color;
	if (bExposure)
		result.rgb = saturate(result.rgb * tex2D(texture1, 0.5).x);
	if (bTint)
	{
		half luminance = dot(result.rgb, half3(0.299, 0.587, 0.114));
		half3 tinted = Overlay(luminance, mTintColor.rgb);
		result.rgb = lerp(result.rgb, tinted, mTintAmountBrightnessContrast.x);
	}
	if (bBrightnessContrast)
		result.rgb = (result.rgb - 0.5) * mTintAmountBrightnessContrast.z + mTintAmountBrightnessContrast.y + 0.5;
	if (bGrain)
	{
		float2 noiseCoord = screenPos * mNoiseDimensionIntensity.xy + mNoiseOffsetScale.xy;
		half3 grain = tex2D(grainTexture, noiseCoord).rgb * mNoiseDimensionIntensity.z;
		result.rgb += result.rgb * grain;
	}
	return result;
}

#define CINEMA_ENTRY(name, exposure, tint, brightnessContrast, grain) \
	float4 name(float2 texCoord : TEXCOORD0, float2 screenPos : VPOS) : COLOR \
	{ return CinemaFilters(texCoord, screenPos, exposure, tint, brightnessContrast, grain); }

CINEMA_ENTRY(PS_Main0000, false, false, false, false) // SHADER: ps_3_0 PS_Main0000
CINEMA_ENTRY(PS_Main0001, false, false, false, true) // SHADER: ps_3_0 PS_Main0001
CINEMA_ENTRY(PS_Main0010, false, false, true, false) // SHADER: ps_3_0 PS_Main0010
CINEMA_ENTRY(PS_Main0011, false, false, true, true) // SHADER: ps_3_0 PS_Main0011
CINEMA_ENTRY(PS_Main0100, false, true, false, false) // SHADER: ps_3_0 PS_Main0100
CINEMA_ENTRY(PS_Main0101, false, true, false, true) // SHADER: ps_3_0 PS_Main0101
CINEMA_ENTRY(PS_Main0110, false, true, true, false) // SHADER: ps_3_0 PS_Main0110
CINEMA_ENTRY(PS_Main0111, false, true, true, true) // SHADER: ps_3_0 PS_Main0111
CINEMA_ENTRY(PS_Main1000, true, false, false, false) // SHADER: ps_3_0 PS_Main1000
CINEMA_ENTRY(PS_Main1001, true, false, false, true) // SHADER: ps_3_0 PS_Main1001
CINEMA_ENTRY(PS_Main1010, true, false, true, false) // SHADER: ps_3_0 PS_Main1010
CINEMA_ENTRY(PS_Main1011, true, false, true, true) // SHADER: ps_3_0 PS_Main1011
CINEMA_ENTRY(PS_Main1100, true, true, false, false) // SHADER: ps_3_0 PS_Main1100
CINEMA_ENTRY(PS_Main1101, true, true, false, true) // SHADER: ps_3_0 PS_Main1101
CINEMA_ENTRY(PS_Main1110, true, true, true, false) // SHADER-STUB: ps_3_0 PS_Main1110 literal pool: def c2 and c3 swap
CINEMA_ENTRY(PS_Main1111, true, true, true, true) // SHADER-STUB: ps_3_0 PS_Main1111 literal pool: def c2 and c3 swap
