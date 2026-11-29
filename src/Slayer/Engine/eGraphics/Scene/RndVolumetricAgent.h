#ifndef RNDVOLUMETRICAGENT_H
#define RNDVOLUMETRICAGENT_H

#include "RndAgent.h"
#include "../../../Standard/StdMathVector.h"

struct TRndVolumetric;
struct TMatrix4;
struct TVolumetricRenderingPass;
struct TRndTexture;
struct TRndRenderable;
struct TVector;
struct TRndVolumetricAgent : public TRndAgent
{
	static void LoadShaders();
	static void UnloadShaders();
private:
	static void CalcFinalPixelValueRange(TRndVolumetric* pVol, const TMatrix4& viewMatrix, float& outMin, float& outMax);
	static void RenderVolumetricPassIntoPenetrationBuffer(const TVolumetricRenderingPass* pVolumetricPass);
	static void ApplyVolumetricPenetrationToBackBuffer(const TVolumetricRenderingPass* pVolumetricPass, unsigned int bufferHeight, unsigned int windowWidth, unsigned int windowHeight, float currentRangeScale);
public:
	TRndVolumetricAgent();
	virtual ~TRndVolumetricAgent();
	virtual void Execute();
	static void PreAllocateTextures();
	static void PrepareForVolumetricRendering(TRndTexture* pPenetrationBuffer, unsigned int windowWidth, unsigned int windowHeight, float defaultminz, float defaultmaxz, float densityScale, float densityPower, float densityClamp, float attenuationRange, float attenuationPower, float currentRangeScale, float currentRangeShift, unsigned int volumetricDensityAttenParamsReg, unsigned int volLightAttenReg, unsigned int rangeRescaleReg);
	static void SetupVolAttenParams(bool directionAttenEnabled, float globalAtten0to1);
	static void RenderIntoPenetrationBuffer(TRndRenderable* pRenderable, const TVector& origin, const TVector& shineDir, unsigned int volOriginReg, unsigned int writeoutMaskReg, unsigned int volumetricZReg);
	static void SetRangeRescaleConstant(float rangeScale, float rangeShift, unsigned int rangeRescaleReg);
	static void CalcRangeScaleAndShift(float attenuationRange, float attenuationPower, float currentRangeScale, float& outScale, float& outShift);
	static float SimulatePixelShaderCalcs(TRndVolumetric* pVol, const TVector& worldPos, const TVector& eyePos);
	static void FitRenderPassIntoPrecisionRange(const TVolumetricRenderingPass& thisPass, float& outScale, float& outShift);
};

struct TRndVolumetric;
struct TVolumetricRenderingPass
{
	TVolumetricRenderingPass();
	void AddInitial(TRndVolumetric* pVol, float depthBufMin, float depthBufMax);
	bool DoVolumetricParamsMatch(TRndVolumetric* pVol);
	void Add(TRndVolumetric* pVol, float depthBufMin, float depthBufMax);
	enum {
		MAX_RENDERABLES_PER_PASS = 128,
	};
	enum {
		MAX_RENDERING_PASSES = 16,
	};
	float m_depthBufMin;
	float m_depthBufMax;
	float m_densityScale;
	float m_densityPower;
	float m_densityClamp;
	float m_attenuationRange;
	float m_attenuationPower;
	TVector m_color; // check alignment
	unsigned int m_numRenderables;
	unsigned int m_totalComplexity;
	TRndVolumetric* m_pVols[128];
};

#endif
