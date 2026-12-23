#include "RenderAPI.h"
#include "RndWeatherAgent.h"
#include "../Components/rndWeatherMgr.h"
#include "System/RndCameraState.hpp"



// Creates one input list, although Execute() does not read it.
TRndWeatherAgent::TRndWeatherAgent() // FUNCTION: SHH 0x11142180
{
	InitLists(1, 0, 1);
}


// Nothing to release: the fog belongs to the weather manager.
TRndWeatherAgent::~TRndWeatherAgent() // FUNCTION: SHH 0x11142210
{
}




// Draws the weather fog for the current camera, if there is a weather manager and its fog is enabled.
void TRndWeatherAgent::Execute() // FUNCTION: SHH 0x11142290
{
	if (g_pRndWeatherMgr && g_pRndWeatherMgr->GetFogManager().GetEnabled())
		g_pRndWeatherMgr->GetFogManager().Render(TRndCameraState::GetCurrent());
}















































// FUNCTION: SHH 0x11142340
