#include "RndVFXMotionBlur.h"
#include "../Scene/RndWorldAgent.h"
TRndVFXMotionBlur::TRndVFXMotionBlur() // FUNCTION: SHH 0x111609a0
{
	m_type = RND_VFX_MOTIONBLUR;
}

void TRndVFXMotionBlur::SetEnabled(bool enabled) // FUNCTION: SHH 0x111609d0
{
	TRndWorldAgent* pWorldAgent = static_cast<TRndWorldAgent*>(TRndScene::GetAgent(0));
	if (pWorldAgent)
	{
	    pWorldAgent->GetMotionBlurAgent()->SetEnabled(enabled);
	}
}


void TRndVFXMotionBlur::SetCameraBlurMultiplier(float multiplier) // FUNCTION: SHH 0x11160a30
{
	TRndWorldAgent* pWorldAgent = static_cast<TRndWorldAgent*>(TRndScene::GetAgent(0));
	if (pWorldAgent)
	{
	    pWorldAgent->GetMotionBlurAgent()->SetCameraBlurMultiplier(multiplier);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11160af0 ??_ETRndVFXMotionBlur@@UAEPAXI@Z
