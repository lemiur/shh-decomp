#include "RenderAPI.h"
#include "RndSimpleWorldAgent.h"
#include "System/RndCameraState.hpp"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdTimer.h"
TRndSimpleWorldAgent::TRndSimpleWorldAgent() // FUNCTION: SHH 0x11138eb0
{
	InitLists(1, 0, 1);
}
// path: Slayer\Engine\eGraphics\scene\RndSimpleWorldAgent.cpp
// Nothing to release beyond the agents it contains.
TRndSimpleWorldAgent::~TRndSimpleWorldAgent() // FUNCTION: SHH 0x11138f50
{
}


// Draws the objects of the input list once for every camera in that list. Unlike the full world agent, it only
// considers the objects it was given, and sorts them into opaque, translucent and fading ones.
void TRndSimpleWorldAgent::Execute() // FUNCTION: SHH 0x11138fe0
{
	TRndSceneLink* camera = m_pInputLists[0]->m_cameraList.GetHead();

	if (m_pInputLists[0]->m_renderableList.GetHead())
	{

		ASSERTMSG(camera, "No camera is Set for the list!!!\n");
	}

	while (camera)
	{
		TRndCameraState::PushCurrent(static_cast<TRndCameraBase*>(camera->m_pData));

		m_portalAgent.SetExecutionHints(RND_EXEC_PORTAL_INPUT_ONLY);
		m_portalAgent.SetInputList(0, m_pInputLists[0]);
		m_portalAgent.Execute();

		m_sortingAgent.SetExecutionHints(RND_EXEC_SORT_DYNAMIC | RND_EXEC_FADING | RND_EXEC_ZPREPASS);
		m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0));
		m_sortingAgent.Execute();




		TTimerManager::PushTimer(__FILE__, __LINE__, "ProcGeometryAgent");
		m_procGeometryAgent.SetInputList(0, m_portalAgent.GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));
		m_procGeometryAgent.Execute();
		TTimerManager::PopTimer(__FILE__, __LINE__);

		m_renderAgent.SetClearHint(m_clearFlags);
		m_renderAgent.SetExecutionHints(RND_EXEC_ZPREPASS | RND_EXEC_COLOR);

		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_OPAQUES, m_sortingAgent.GetOutputList(RND_SORTLIST_OPAQUE, 0), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 0), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_OPAQUE_ZPREPASS, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_OPAQUE, 0), RND_MODE_ZPREPASS, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_OPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_OPAQUE, 0), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_TRANSPARENT_ZPREPASS, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_TRANSPARENT, 0), RND_MODE_ZPREPASS, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_TRANSPARENT, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_TRANSPARENT, 0), RND_MODE_NORMAL, false);
		m_renderAgent.Execute();
		TRndCameraState::PopCurrent();
		camera = camera->m_pNext;
	}
}













// FUNCTION: SHH 0x111393b0
