#ifndef SHV_SILENTHILLCONSOLE_H
#define SHV_SILENTHILLCONSOLE_H

#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "SHV_CamComGrapple.h"

struct TConsoleDebugDisplayGrappleCam : public TConsoleDebugDisplay
{
	TConsoleDebugDisplayGrappleCam();
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent);
	static void Tick();

private:
	const char* GetBehaviorTypeString(const TCamComGrapple::TBehaviorData& behavior);
	const char* GetBehaviorInfoString(const TCamComGrapple::TBehavior& behavior);
	static int m_selectionIndex;
	static float m_prevElapsed;
};

#endif
