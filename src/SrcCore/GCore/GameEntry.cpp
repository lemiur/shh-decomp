#include "TGCoreInterface.h"
#include "gameexec.h"
#include "GameMapManager.h"





















bool TGCoreInterface::CoreInterfaceCreate(TIF_Standard* pIStandard) // FUNCTION: SHH 0x101bd790
{
	TIF_BaseGlobal setInterface = pIStandard->base;
	TGame::EngineWarning = setInterface.pWarning;
	TGame::EngineAbort = setInterface.pAbort;
	setInterface.pWarning = TGame::InterceptWarning;
	setInterface.pNetLog = TGame::InterceptNetLog;
	setInterface.pAbort = TGame::InterceptAbort;

	StdInterfaceAssign(setInterface);

	return true;
}

bool TGCoreInterface::CoreInterfaceDestroy() // FUNCTION: SHH 0x101bd810
{
	gGame->m_pManager_Map->m_performanceTracker.LogOutput();
	delete gGame;
	return true;
}
