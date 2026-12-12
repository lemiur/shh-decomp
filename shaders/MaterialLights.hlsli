// MaterialLights.hlsli -- the light constants and the light helpers that need no surface: the specular power
// curve, the half vector and the shadow-map filter. MaterialLighting.hlsli lights a material's Surface with them;
// a material without the framework's tangent frame can light itself on this header alone.
float4 mEyePos : register(c0);
float4 mFinalTint : register(c2);
float4 mFinalAdd : register(c3);
float4 mLightData : register(c4);
float4 mLightColor_BorderScale[10] : register(c5);
float4 mLightPos_DPMin[10] : register(c15);
float4 mLightDir_IsSunlight[10] : register(c25);
float4 mLightInfo[10] : register(c35);
float4 mLightInfo2PowFilterScale[10] : register(c45);
float4x4 mLightMtx[5] : register(c55);
float4 mLightColAtlasMap[5] : register(c75);
float4 mLightAttn[5] : register(c80);
float4 mLightSdwAtlasClamp[5] : register(c85);
float4 mLightAtlasScale : register(c90);
float2 mFogConstants : register(c93);
float4 mFogColour : register(c94);
float4 mAmbTintAndLerp : register(c96);
float3 mAmbAdd : register(c97);
sampler2D lightMap : register(s9);
sampler2D shadowMap : register(s12);
sampler2D projectorMap : register(s15);

#define BUMP_BASIS_0 half3(-0.40824829, -0.70710678, 0.57735027)
#define BUMP_BASIS_1 half3(-0.40824829, 0.70710678, 0.57735027)
#define BUMP_BASIS_2 half3(0.81649658, 0, 0.57735027)

half SpecularPower(float x, float power)
{
	half visible = step(0.0001, x);
	return visible * pow(max(x, 0.0001), power);
}

half3 HalfVector(float3 halfVector)
{
	return halfVector * rsqrt(dot(halfVector, halfVector) + 1e-10);
}

float ShadowDepth(float2 uv)
{
	return tex2Dlod(shadowMap, float4(uv, 0, 0)).x;
}

float Bilinear(float4 lit, float2 weight)
{
	return lerp(lerp(lit.x, lit.y, weight.x), lerp(lit.z, lit.w, weight.x), weight.y);
}

// Shadow-map percentage-closer filter over the 3x3 texel neighbourhood. Five taps (centre and corners) decide the
// common cases, fully lit or fully shadowed; a pixel on a shadow edge also takes the four edge taps and filters
// the neighbourhood as four bilinear 2x2 cells. The low-quality shader set (SHADERSL.PAK, LowQualityShaders) is
// built with LOW_QUALITY_SHADERS and keeps only the five taps; a material built with NO_SHADOW_RECEIVE takes no
// shadows. The projectors filter through FilteredShadow; the sunlight runs the two steps itself (ProjectedSunlight).

float FiveTapDepths(float2 uv, float2 texelSize, out float4 corners)
{
	float4 lowerCoords = uv.xyxy + texelSize.xyxy * float4(-1, -1, 1, -1);
	float4 upperCoords = uv.xyxy + texelSize.xyxy * float4(-1, 1, 1, 1);
	corners = float4(ShadowDepth(lowerCoords.xy), ShadowDepth(lowerCoords.zw), ShadowDepth(upperCoords.xy),
		ShadowDepth(upperCoords.zw));
	return ShadowDepth(uv);
}

// How many of the five taps are lit, and which of the four corners.
float FiveTapLit(float2 uv, float depth, float2 texelSize, out float4 cornerLit)
{
	float4 corners;
	float centre = FiveTapDepths(uv, texelSize, corners);
	float centreLit = step(depth, centre);
	cornerLit = step(depth, corners);
	return centreLit + dot(cornerLit, 1);
}

void TopDepths(float2 uv, float2 texelSize, out float top, out float left, out float centre0)
{
	// The middle row is fetched as two pairs, left and centre, centre and right.
	float2 topCoord = uv + texelSize * float2(0, -1);
	float4 middleLeft = uv.xyxy + texelSize.xyxy * float4(-1, 0, 0, 0);
	top = ShadowDepth(topCoord);
	left = ShadowDepth(middleLeft.xy);
	centre0 = ShadowDepth(middleLeft.zw);
}

void BottomDepths(float2 uv, float2 texelSize, out float centre1, out float right, out float bottom)
{
	float4 middleRight = uv.xyxy + texelSize.xyxy * float4(0, 0, 1, 0);
	float2 bottomCoord = uv + texelSize * float2(0, 1);
	centre1 = ShadowDepth(middleRight.xy);
	right = ShadowDepth(middleRight.zw);
	bottom = ShadowDepth(bottomCoord);
}

float FilterCells(float2 uv, float2 atlasScale, float4 cornerLit, float4 cell00, float4 middleLit, float4 cell11)
{
	float4 cell10 = float4(cell00.y, cornerLit.y, middleLit.xy);
	float4 cell01 = float4(middleLit.zw, cornerLit.z, cell11.z);
	float2 weight = frac(uv * atlasScale);
	float4 cells = float4(Bilinear(cell00, weight), Bilinear(cell10, weight), Bilinear(cell01, weight),
		Bilinear(cell11, weight));
	return dot(cells, 0.25);
}

// A pixel on a shadow edge: the four edge taps too, and the neighbourhood filtered as four bilinear 2x2 cells.
float EdgeShadow(float2 uv, float depth, float2 texelSize, float2 atlasScale, float4 cornerLit)
{
	float top, left, centre0;
	TopDepths(uv, texelSize, top, left, centre0);
	float4 cell00 = float4(cornerLit.x, step(depth, float3(top, left, centre0)));
	float centre1, right, bottom;
	BottomDepths(uv, texelSize, centre1, right, bottom);
	float4 middleLit = step(depth, float4(centre1, right, left, centre0));
	float4 cell11 = float4(step(depth, float3(centre1, right, bottom)), cornerLit.w);
	return FilterCells(uv, atlasScale, cornerLit, cell00, middleLit, cell11);
}

float FilteredShadow(float2 uv, float depth, float2 texelSize, float2 atlasScale, float inside, float shadowed)
{
#ifdef NO_SHADOW_RECEIVE
	return 1;
#else
	float4 cornerLit;
	float lit = inside * FiveTapLit(uv, depth, texelSize, cornerLit);
	// A light that casts no shadow counts all five taps as lit.
	lit = lit * shadowed - 5 * shadowed + 5;
#ifdef LOW_QUALITY_SHADERS
	return lit * 0.2;
#else
	float shadow;
	if (lit != 0 && lit != 5)
		shadow = EdgeShadow(uv, depth, texelSize, atlasScale, cornerLit);
	else
		shadow = lit * 0.2;
	return shadow;
#endif
#endif
}
