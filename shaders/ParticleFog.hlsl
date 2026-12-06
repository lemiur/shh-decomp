// ParticleFog -- the weather system's particle fog: the particles render their density and depth into an
// off-screen buffer (Part), and a fullscreen quad composites that buffer over the scene, tinted by the fog colour
// and brightened where the volumetric penetration buffer says the fog lies in front of a lit volume (Quad).
float4x4 mWorldViewProj : register(c0);
float4 mVolumetricDensityAttenuationParams : register(c108);
float4 mScreenScale : register(c111);
float2 mRangeRescalePS : register(c113);
float4 mDivisor : register(c131);
float3 mPartFogColor : register(c132);
sampler2D sc_texture0 : register(s0);
sampler2D sc_penetration : register(s2);

struct VS_PART_OUTPUT
{
	float4 position : POSITION;
	float4 color : COLOR0;
	float2 texCoord : TEXCOORD0;
	float2 depth : TEXCOORD1;
	float3 localPos : TEXCOORD2;
};

VS_PART_OUTPUT VS_Part(float4 position : POSITION, float4 texCoord : TEXCOORD0, float4 color : COLOR0) // SHADER: vs_3_0 VS_Part
{
	VS_PART_OUTPUT output;
	output.position = mul(position, mWorldViewProj);
	output.color = color;
	output.texCoord = texCoord.xy;
	output.depth = output.position.zw;
	output.localPos = position.xyz;
	return output;
}

float4 PS_Part(float4 color : COLOR0, float2 texCoord : TEXCOORD0, float2 depth : TEXCOORD1) : COLOR // SHADER: ps_3_0 PS_Part
{
	float alpha = tex2D(sc_texture0, texCoord).a * color.a;
	clip(alpha - 1.0 / 255);
	return float4(alpha, 0.1, alpha * (depth.x / depth.y), 0);
}

struct VS_QUAD_OUTPUT
{
	float4 position : POSITION;
	float2 texCoord : TEXCOORD0;
};

VS_QUAD_OUTPUT VS_Quad(float4 position : POSITION, float4 texCoord : TEXCOORD0) // SHADER: vs_3_0 VS_Quad
{
	VS_QUAD_OUTPUT output;
	output.position = mul(position, mWorldViewProj);
	output.texCoord = texCoord.xy;
	return output;
}

float4 PS_Quad(float2 texCoord : TEXCOORD0, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_Quad
{
	half divisor = mDivisor.z * mDivisor.x;
	half4 particles = tex2D(sc_texture0, texCoord);
	float density = particles.x;
	float4 result;
	result.a = clamp(density / divisor, 0, mDivisor.w);
	float4 penetration = tex2D(sc_penetration, screenPos * mScreenScale.xy);
	float range = (penetration.x - penetration.y - mRangeRescalePS.y) / mRangeRescalePS.x;
	result.rgb = mPartFogColor;
	if (range > 0)
	{
		float attenuation = clamp(range * mVolumetricDensityAttenuationParams.x, 0, mVolumetricDensityAttenuationParams.z);
		result.rgb += pow(attenuation, mVolumetricDensityAttenuationParams.y);
	}
	return result;
}
