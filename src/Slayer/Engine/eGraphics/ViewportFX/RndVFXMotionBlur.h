#ifndef RNDVFXMOTIONBLUR_H
#define RNDVFXMOTIONBLUR_H

#include "RndVFXManager.h"

struct TRndVFXMotionBlur : public TRndVFX
{
	TRndVFXMotionBlur();
	virtual ~TRndVFXMotionBlur() {}
	static void Init();
	virtual void Render() {} // FUNCTION: SHH 0x11160ad0
	virtual void Release() {} // FUNCTION: SHH 0x11160ae0
	static void SetEnabled(bool enabled);
	static void SetCameraBlurMultiplier(float multiplier);
};

#endif
