#include "RenderAPI.h"
#include "RndUIAgent.h"
#include "System/RndCameraState.hpp"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdTimer.h"
#include "System/RndDisplayManager.h"
TRndUIAgent::TRndUIAgent() // FUNCTION: SHH 0x1113f800
{
	InitLists(1, 0, 1);
}
// path: Slayer\Engine\eGraphics\scene\RndUIAgent.cpp
TRndUIAgent::~TRndUIAgent() // FUNCTION: SHH 0x1113f8a0
{
}

// Draws the interface objects once for every camera in the input list, all of them in the translucent pass. The
// debug modes that hide opaque or translucent objects are switched off meanwhile, so the interface stays
// visible.
void TRndUIAgent::Execute() // FUNCTION: SHH 0x1113f930
{
	TRndSceneLink* camera = m_pInputLists[0]->m_cameraList.GetHead();

	if (m_pInputLists[0]->m_renderableList.GetHead())
	{

		ASSERTMSG(camera, "No camera is Set for the list!!!\n");
	}

	enum { DEBUG_MODES = RND_DEBUGMODE_DISABLEOPAQUES | RND_DEBUGMODE_DISABLETRANSPARENCIES };
	unsigned int savedDebugModes = TRndDisplayManager::DebugRenderModeEnabled(static_cast<TRndDebugMode>(DEBUG_MODES));
	TRndDisplayManager::DisableDebugRenderMode(static_cast<TRndDebugMode>(DEBUG_MODES));
	while (camera)
	{
		TRndCameraState::PushCurrent(static_cast<TRndCameraBase*>(camera->m_pData));

		m_portalAgent.SetExecutionHints(RND_EXEC_PORTAL_INPUT_ONLY);
		m_portalAgent.SetInputList(0, m_pInputLists[0]);
		m_portalAgent.Execute();

		m_sortingAgent.SetExecutionHints(RND_EXEC_SORT_DYNAMIC);
		m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0));
		m_sortingAgent.Execute();








		TTimerManager::PushTimer(__FILE__, __LINE__, "ProcGeometryAgent");
		m_procGeometryAgent.SetInputList(0, m_portalAgent.GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));
		m_procGeometryAgent.Execute();
		TTimerManager::PopTimer(__FILE__, __LINE__);

		m_renderAgent.SetClearHint(m_clearFlags);
		m_renderAgent.SetExecutionHints(RND_EXEC_ZPREPASS | RND_EXEC_COLOR);

		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_OPAQUE, 0), RND_MODE_NORMAL, false);
		m_renderAgent.Execute();
		TRndCameraState::PopCurrent();
		camera = camera->m_pNext;
	}
	TRndDisplayManager::EnableDebugRenderMode(static_cast<TRndDebugMode>(savedDebugModes));
}
















// FUNCTION: SHH 0x1113fc50
