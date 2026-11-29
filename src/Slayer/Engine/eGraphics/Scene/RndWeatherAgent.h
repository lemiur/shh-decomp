#ifndef RNDWEATHERAGENT_H
#define RNDWEATHERAGENT_H

#include "RndAgent.h"
#include "RndSortingAgent.h"
#include "RndProcGeometryAgent.h"
#include "RndRenderAgent.h"

struct TRndWeatherAgent : public TRndAgent
{
private:
	TRndSortingAgent m_sortingAgent;
	TRndProcGeometryAgent m_procGeometryAgent;
	TRndRenderAgent m_renderAgent;
public:
	TRndWeatherAgent();
	virtual ~TRndWeatherAgent();
	virtual void Execute();
};

#endif
