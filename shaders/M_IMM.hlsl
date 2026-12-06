// M_IMM -- the immediate-mode material: vertex-coloured geometry drawn on the fly, textured (T) or untextured (U),
// tinted and fogged like the other materials.
float4x4 mWorldViewProj : register(c0);
float4x3 mWorld : register(c4);
float4x2 mUVBias[4] : register(c195);
float2 mFogCoeffs : register(c211);
float4 mFinalTint : register(c2);
float4 mFinalAdd : register(c3);
float2 mFogConstants : register(c93);
float4 mFogColour : register(c94);
float4 mDiffuseMultiplier : register(c104);
sampler2D texture0 : register(s0);

struct VS_OUTPUT_T
{
	float4 position : POSITION;
	float4 worldPosition : TEXCOORD4;
	float3 texCoordFog : TEXCOORD0;
	float4 colour : COLOR0;
};

struct VS_OUTPUT_U
{
	float4 position : POSITION;
	float4 worldPosition : TEXCOORD4;
	float4 colour : COLOR0;
};

VS_OUTPUT_T VS_T(float4 position : POSITION, float2 texCoord : TEXCOORD0, float4 colour : COLOR0) // SHADER: vs_3_0 VS_T
{
	VS_OUTPUT_T output;
	output.worldPosition = float4(mul(position, mWorld), 1);
	output.position = mul(position, mWorldViewProj);
	output.texCoordFog.xy = mul(float3(texCoord, 1), (float3x2)mUVBias[0]);
	output.texCoordFog.z = output.position.w * mFogCoeffs.x + mFogCoeffs.y;
	output.colour = colour;
	return output;
}

VS_OUTPUT_U VS_U(float4 position : POSITION, float4 colour : COLOR0) // SHADER: vs_3_0 VS_U
{
	VS_OUTPUT_U output;
	output.worldPosition = float4(mul(position, mWorld), 1);
	output.position = mul(position, mWorldViewProj);
	output.colour = colour;
	return output;
}

half4 ImmPS(half4 vertexColour, half3 texCoordFog, uniform bool bTextured)
{
	half4 diffuse = 1;
	float fog = 0;
	if (bTextured)
	{
		diffuse = tex2D(texture0, texCoordFog.xy);
		fog = texCoordFog.z;
	}
	half4 colour = vertexColour;
	colour.rgb *= diffuse.rgb * mDiffuseMultiplier.rgb;
	colour.a *= diffuse.a;
	colour = colour * mFinalTint + mFinalAdd;
	fog = clamp(fog, mFogConstants.x, mFogConstants.y);
	colour.rgb = lerp(colour.rgb, mFogColour.rgb, fog);
	return colour;
}

float4 PS_T(half4 colour : COLOR0, half3 texCoordFog : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_T
{
	return ImmPS(colour, texCoordFog, true);
}

float4 PS_U(half4 colour : COLOR0) : COLOR // SHADER: ps_3_0 PS_U
{
	return ImmPS(colour, 0, false);
}
