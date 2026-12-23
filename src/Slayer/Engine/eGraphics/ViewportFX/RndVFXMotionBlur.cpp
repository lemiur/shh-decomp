#include "RndVFXMotionBlur.h"
#include "../Scene/RndWorldAgent.h"
TRndVFXMotionBlur::TRndVFXMotionBlur() // FUNCTION: SHH 0x111609a0
{
	m_type = RND_VFX_MOTIONBLUR;
}
// Stores the on/off switch in the world agent, if there is one; motion blur itself is never drawn.
void TRndVFXMotionBlur::SetEnabled(bool enabled) // FUNCTION: SHH 0x111609d0
{
	TRndWorldAgent* pWorldAgent = static_cast<TRndWorldAgent*>(TRndScene::GetAgent(0));
	if (pWorldAgent)
	{
	    pWorldAgent->GetMotionBlurAgent()->SetEnabled(enabled);
	}
}

// Stores the camera blur strength in the world agent, if there is one; nothing ever reads it.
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
