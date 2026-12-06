// MPT_BlendBlit -- the blit shaders of the procedural texture operators: blending one texture into another
// (BlendBlit), copying one colour channel through a read mask, and rendering immediate geometry into a texture
// over its current contents (RendIMM2Tex), which the pixel shader reads back through VPOS.
float4x4 mWorldViewProj : register(c0);
float mBlendAmount : register(c104);
float4 mUVOffsets : register(c105);
float4 mUVScale : register(c106);
float4 mColorReadMask0 : register(c107);
float4 mColorReadMask1 : register(c108);
float4 mBlitColor : register(c109);
float4 mInvRenderTargetWidthHeight : register(c110);
sampler2D texture0 : register(s0);
sampler2D texture1 : register(s1);

struct VS_OUTPUT
{
	float4 position : POSITION;
	float2 texCoord : TEXCOORD0;
	float4 color : COLOR0;
};

VS_OUTPUT VS_PassThru(float4 position : POSITION, float4 texCoord : TEXCOORD0, float4 color : COLOR0) // SHADER: vs_3_0 VS_PassThru
{
	VS_OUTPUT output;
	output.position = mul(position, mWorldViewProj);
	output.texCoord = texCoord.xy;
	output.color = color;
	return output;
}

half2 BlendUV(float2 texCoord)
{
	half2 uv = texCoord - mUVOffsets.zw + mUVOffsets.xy;
	return uv * mUVScale.xy;
}

half4 PS_BlendBlitDiffuse(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_BlendBlitDiffuse
{
	half4 source = tex2D(texture0, BlendUV(texCoord));
	half4 dest = tex2D(texture1, texCoord);
	half alpha = source.a * mBlendAmount;
	return dest * (1 - alpha) + half4(source.rgb * alpha, 0);
}

half4 PS_BlendBlitAlphaMask(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_BlendBlitAlphaMask
{
	half source = dot(tex2D(texture0, BlendUV(texCoord)), mColorReadMask0);
	half dest = dot(tex2D(texture1, texCoord), mColorReadMask1);
	return source * mBlendAmount + dest;
}

half4 PS_CopyColorWithMask(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_CopyColorWithMask
{
	return dot(tex2D(texture0, texCoord), mColorReadMask0);
}

half4 PS_RendIMM2TexDiffuse(float2 texCoord : TEXCOORD0, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_RendIMM2TexDiffuse
{
	half4 diffuse = tex2D(texture1, texCoord);
	half4 target = tex2D(texture0, screenPos * mInvRenderTargetWidthHeight.xy);
	half alpha = target.a * mBlendAmount;
	return diffuse * alpha + half4(target.rgb, 1) * (1 - alpha);
}

half4 PS_RendIMM2TexAlphaMask(half4 color : COLOR0, float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_RendIMM2TexAlphaMask
{
	half target = dot(tex2D(texture0, screenPos * mInvRenderTargetWidthHeight.xy), mColorReadMask1);
	return lerp(target, color.a, mBlendAmount);
}

float4 PS_RendIMM2TexColor(float2 screenPos : VPOS) : COLOR // SHADER: ps_3_0 PS_RendIMM2TexColor
{
	half4 target = tex2D(texture0, screenPos * mInvRenderTargetWidthHeight.xy);
	half4 blitColor = mBlitColor;
	return lerp(blitColor, half4(target.rgb * target.a, 0), mBlendAmount);
}
