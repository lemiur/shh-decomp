// RenderTools -- the debug-drawing shader pair: transformed vertices with a per-vertex colour, written as is.
float4x4 mWorldViewProj : register(c0);

struct VS_OUTPUT
{
	float4 position : POSITION;
	float4 color : COLOR0;
};

VS_OUTPUT VS_Main(float4 position : POSITION, float4 color : COLOR0) // SHADER: vs_3_0 VS_Main
{
	VS_OUTPUT output;
	output.position = mul(position, mWorldViewProj);
	output.color = color;
	return output;
}

float4 PS_Main(float4 color : COLOR0) : COLOR // SHADER: ps_3_0 PS_Main
{
	return color;
}
