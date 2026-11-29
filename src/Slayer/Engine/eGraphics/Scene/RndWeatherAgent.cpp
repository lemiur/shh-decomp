#include "RndWeatherAgent.h"
#include "../Components/rndWeatherMgr.h"
#include "../system/RndCameraState.hpp"





TRndWeatherAgent::TRndWeatherAgent() // FUNCTION: SHH 0x11142180
{
	InitLists(1, 0, 1);
}



TRndWeatherAgent::~TRndWeatherAgent() // FUNCTION: SHH 0x11142210
{
}





void TRndWeatherAgent::Execute() // STUB: SHH 0x11142290 // The fog render path uses an additional slot in the retail frame.
{
	if (g_pRndWeatherMgr && g_pRndWeatherMgr->GetFogManager().GetEnabled())
		g_pRndWeatherMgr->GetFogManager().Render(TRndCameraState::GetCurrent());
}















































// FUNCTION: SHH 0x11142340
