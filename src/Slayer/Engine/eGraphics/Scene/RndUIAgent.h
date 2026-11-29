#ifndef RNDUIAGENT_H
#define RNDUIAGENT_H

#include "RndAgent.h"
#include "RndSortingAgent.h"
#include "RndProcGeometryAgent.h"
#include "RndRenderAgent.h"
#include "RndPortalAgent.h"

struct TRndUIAgent : public TRndAgent
{
private:
	TRndSortingAgent m_sortingAgent;
	TRndProcGeometryAgent m_procGeometryAgent;
	TRndRenderAgent m_renderAgent;
	TRndPortalAgent m_portalAgent;
public:
	TRndUIAgent();
	virtual ~TRndUIAgent();
	virtual void Execute();
};

#endif
