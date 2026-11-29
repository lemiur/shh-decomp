#ifndef RNDSIMPLEWORLDAGENT_H
#define RNDSIMPLEWORLDAGENT_H

#include "RndAgent.h"
#include "RndSortingAgent.h"
#include "RndProcGeometryAgent.h"
#include "RndRenderAgent.h"
#include "RndPortalAgent.h"

struct TRndSimpleWorldAgent : public TRndAgent
{
private:
	TRndSortingAgent m_sortingAgent;
	TRndProcGeometryAgent m_procGeometryAgent;
	TRndRenderAgent m_renderAgent;
	TRndPortalAgent m_portalAgent;
public:
	TRndSimpleWorldAgent();
	virtual ~TRndSimpleWorldAgent();
	virtual void Execute();
};

#endif
