#include "TGCoreInterface.h"
#include "gameexec.h"
#include "GameMapManager.h"



















// Makes engine warnings, network log lines and aborts go to TGame, which passes warnings and aborts on to the
// engine's own functions but drops the log lines. Always returns true.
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
// Writes the performance log, if there is one, and deletes the global game object. Always returns true.
bool TGCoreInterface::CoreInterfaceDestroy() // FUNCTION: SHH 0x101bd810
{
	gGame->m_pManager_Map->m_performanceTracker.LogOutput();
	delete gGame;
	return true;
}
