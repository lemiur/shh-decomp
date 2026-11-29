#ifndef RNDRAINSPLASHAGENT_H
#define RNDRAINSPLASHAGENT_H

#include "RndAgent.h"
#include "RndSortingAgent.h"
#include "RndProcGeometryAgent.h"
#include "RndRenderAgent.h"
#include "RndPortalAgent.h"

struct TRndSceneList;
struct TRndRainSplashAgent : public TRndAgent
{
private:
	TRndPortalAgent m_portalAgent;
	TRndSortingAgent m_sortingAgent;
	TRndProcGeometryAgent m_procGeometryAgent;
	TRndRenderAgent m_renderAgent;
	bool SetupRainSplashDepthTexture(TRndSceneList* pSceneList);
public:
	TRndRainSplashAgent();
	virtual ~TRndRainSplashAgent();
	static void PreAllocateTextures();
	virtual void Execute();
};

#endif
