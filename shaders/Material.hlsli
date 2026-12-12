// Material.hlsli -- the lit-material framework shared by the M_* material files: the six colour-pass vertex
// shaders (geometry DN/SK/ST times lightmap LM0/LM1) and the pixel lighting (vertex/ambient light, projectors,
// sunlight, per-pixel lights, fog). A material file describes its surface and expands the entry points.
float4x4 mWorldViewProj : register(c0);
float4x3 mWorld : register(c4);
float3 mVtxAmbColours[6] : register(c8);
float4 mSkinningMatrices[180] : register(c14);
float4x2 mUVBias[4] : register(c195);
float2 mFogCoeffs : register(c211);

struct VS_INPUT
{
	float4 position : POSITION;
	float4 normal : NORMAL;
	float4 lightDir : NORMAL1;
	float4 lightColour : COLOR1;
	float2 lightmapCoord : TEXCOORD1;
	float4 blendWeights : BLENDWEIGHT;
	float4 blendIndices : BLENDINDICES;
	float4 binormal : BINORMAL;
	float4 tangent : TANGENT;
	float2 texCoord : TEXCOORD0;
	float4 colour : COLOR0;
};

struct VS_OUTPUT
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD4;
	float4 colour : COLOR0;
	float4 lightDir : TEXCOORD5;
	float4 lightColour : COLOR1;
	float2 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
	float4 binormal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
};

struct VS_OUTPUT_LM
{
	float4 position : POSITION;
	float4 worldPos : TEXCOORD4;
	float4 colour : COLOR0;
	float4 texCoord : TEXCOORD0;
	float4 normal : TEXCOORD1;
	float4 binormal : TEXCOORD2;
	float3 tangent : TEXCOORD3;
};

float3 UnpackNormal(float4 packed)
{
	return (packed.xyz - 127) * (1.0 / 128);
}

// Convert the light term from [-1, 1] to the vertical coordinate of the BRDF lookup.
float BRDFLightCoord(float lightTerm)
{
	half2 scaleBias = half2(0.5, 0.5);
	return lightTerm * scaleBias.x + scaleBias.y;
}

float2 TransformUV(float2 texCoord, float4x2 uvBias)
{
	return mul(float3(texCoord, 1), (float3x2)uvBias);
}

float3 AmbientCube(float3 normal)
{
	float weights[6] = { max(normal.y, 0), max(-normal.y, 0), max(-normal.x, 0), max(normal.x, 0), max(normal.z, 0),
		max(-normal.z, 0) };
	float3 colour = 0;
	float totalWeight = 0;
	for (int i = 0; i < 6; i++)
	{
		colour += weights[i] * mVtxAmbColours[i];
		totalWeight += weights[i];
	}
	return min(colour / totalWeight, 1);
}

float3x4 SkinningMatrix(float4 blendWeights, float4 blendIndices)
{
	float4 indices = blendIndices * 3;
	float3x4 skinning;
	for (int row = 0; row < 3; row++)
	{
		skinning[row] = mSkinningMatrices[indices.x + row] * blendWeights.x
			+ mSkinningMatrices[indices.y + row] * blendWeights.y
			+ mSkinningMatrices[indices.z + row] * blendWeights.z
			+ mSkinningMatrices[indices.w + row] * blendWeights.w;
	}
	return skinning;
}

#define GEOMETRY_DYNAMIC 0
#define GEOMETRY_SKINNED 1
#define GEOMETRY_STATIC 2

void TransformVertex(VS_INPUT input, uniform int geometry, out float4 position, out float4 worldPos,
	out float3 normal, out float3 binormal, out float3 tangent)
{
	normal = UnpackNormal(input.normal);
	binormal = UnpackNormal(input.binormal);
	tangent = UnpackNormal(input.tangent);
	if (geometry == GEOMETRY_DYNAMIC)
	{
		worldPos = float4(mul(input.position, mWorld), 1);
		position = mul(input.position, mWorldViewProj);
		normal = mul(normal, (float3x3)mWorld);
		binormal = mul(binormal, (float3x3)mWorld);
		tangent = mul(tangent, (float3x3)mWorld);
	}
	else if (geometry == GEOMETRY_SKINNED)
	{
		float4x3 skinning = transpose(SkinningMatrix(input.blendWeights, input.blendIndices));
		normal = mul(normal, (float3x3)skinning);
		binormal = mul(binormal, (float3x3)skinning);
		tangent = mul(tangent, (float3x3)skinning);
		worldPos = float4(mul(input.position, skinning), 1);
		position = mul(worldPos, mWorldViewProj);
	}
	else
	{
		worldPos = input.position;
		position = mul(input.position, mWorldViewProj);
	}
}

VS_OUTPUT VertexLit(VS_INPUT input, uniform int geometry)
{
	VS_OUTPUT output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord = TransformUV(input.texCoord, mUVBias[0]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
	output.colour = input.colour;
	if (geometry == GEOMETRY_STATIC)
	{
		output.lightDir = float4(UnpackNormal(input.lightDir), input.lightDir.w / 255);
		output.lightColour = float4(input.lightColour.rgb * 2, input.lightColour.a);
	}
	else
	{
		output.lightDir = float4(normal, 1);
		output.lightColour = float4(AmbientCube(normal), 1);
	}
	return output;
}

VS_OUTPUT_LM VertexLightmapped(VS_INPUT input, uniform int geometry)
{
	VS_OUTPUT_LM output;
	float3 normal;
	float3 binormal;
	TransformVertex(input, geometry, output.position, output.worldPos, normal, binormal, output.tangent);
	output.normal = float4(normal, input.normal.w / 255);
	output.texCoord.xy = TransformUV(input.texCoord, mUVBias[0]);
	output.binormal = float4(binormal, output.position.w * mFogCoeffs.x + mFogCoeffs.y);
	output.colour = input.colour;
	output.texCoord.zw = input.lightmapCoord;
	return output;
}

#define VS_LIT(name, geometry) VS_OUTPUT name(VS_INPUT input) { return VertexLit(input, geometry); }
#define VS_LIGHTMAPPED(name, geometry) VS_OUTPUT_LM name(VS_INPUT input) { return VertexLightmapped(input, geometry); }
