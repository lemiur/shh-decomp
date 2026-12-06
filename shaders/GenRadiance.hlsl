// GenRadiance -- renders a radiance cube map from six axis colours: each texel blends the colours of the axes its
// direction faces, weighted by the direction's component along each. The colour table runs +Y, -Y, -X, +X, +Z, -Z.
float4x4 mWorldViewProj : register(c0);
float4x3 mWorld : register(c4);
half3 mRadianceColors[6] : register(c104);

struct VS_OUTPUT
{
	float4 position : POSITION;
	float4 direction : TEXCOORD0;
};

VS_OUTPUT VS_Radiance(float4 position : POSITION) // SHADER: vs_3_0 VS_Radiance
{
	VS_OUTPUT output;
	output.direction = float4(mul(position, mWorld), 1);
	output.position = mul(position, mWorldViewProj);
	return output;
}

float4 PS_Radiance(float3 direction : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Radiance
{
	half3 normal = normalize(direction).yxz;
	half3 positive = max(normal, 0);
	half3 negative = normal < 0 ? -normal : 0;
	float3 color = 0;
	color += positive.x * mRadianceColors[0];
	color += negative.x * mRadianceColors[1];
	color += negative.y * mRadianceColors[2];
	color += positive.y * mRadianceColors[3];
	color += positive.z * mRadianceColors[4];
	color += negative.z * mRadianceColors[5];
	half weight = positive.x + negative.x + negative.y + positive.y + positive.z + negative.z;
	return float4(color, 1) / weight;
}
