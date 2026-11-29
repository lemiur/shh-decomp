#ifndef RNDRADIANCEAGENT_H
#define RNDRADIANCEAGENT_H

#include "RndAgent.h"

struct TRndTexture;
struct TRndColor;
struct TRndRenderable;
struct TRGB;
struct TRndRadianceAgent : public TRndAgent
{
	static void LoadShaders();
	static void UnloadShaders();
	TRndRadianceAgent();
	virtual ~TRndRadianceAgent();
	static void Init();
	void CreateCubeMap(TRndTexture* pRadianceTexture, TRndColor* pColors);
	void FactorInBeautyLightTint(TRndRenderable* pRenderable, TRGB& beautyLightCol);
	virtual void Execute();
};

#endif
