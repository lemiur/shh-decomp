#include "RenderAPI.h"
#include "ILetterBox.h"
#include "InstanceManager.h"
#include "GOTypes.h"
#include "../TGCoreInterface.h"
#include "GO.h"
#include "StdTimer.h"
#define LETTERBOX_DEFAULT_SIZE 0.217f
INSTANCE_IMPLEMENT(ILetterBox, IEntity) // FUNCTION: SHH 0x104b00e0 // FUNCTION: SHH 0x104b00f0 // FUNCTION: SHH 0x104b0100 // FUNCTION: SHH 0x104b0110 // FUNCTION: SHH 0x104b0120
// Starts with the black bars fully off the screen, as a singleton.
ILetterBox::ILetterBox() // FUNCTION: SHH 0x104b0160
{


	managerFlags |= MANAGERFLAG_SINGLETON;
	m_fBoxSize = LETTERBOX_DEFAULT_SIZE;
	m_fPercentClosed = 0.0f;
	m_nState = LETTERBOX_OPEN;
	m_fTweenTimeLeft = 0.0f;
}
// Removes the bars: opens the letterbox with zero tween time, which completes at the next tick.
void ILetterBox::CleanupSingleton() // FUNCTION: SHH 0x104b01e0
{
	Activate(false, 0.0f, LETTERBOX_DEFAULT_SIZE);
}
// Slides the bars in or out over fTween seconds. fSize is one bar's share of the screen height, 0.5 at most.
void ILetterBox::Activate(bool bActivate, float fTween, float fSize) // FUNCTION: SHH 0x104b0210
{
	if (fSize > 0.5f)
	{
		Warning(WARNING_Programming, TString("ILetterBox::Activate : fSize = %.3f should be no larger than 0.5", fSize));
		fSize = 0.5f;
	}

	if (bActivate)
	{

		switch (m_nState)
		{

		case LETTERBOX_OPENING:
		{


			float fRate = fSize / fTween;
			float fCurrentSize = m_fPercentClosed * m_fBoxSize;

			m_nState = LETTERBOX_CLOSING;
			m_fTweenTimeLeft = (fSize - fCurrentSize) / fRate;
			m_fTotalTweenTime = fTween;
			m_fBoxSize = fSize;
			break;
		}



		case LETTERBOX_OPEN:

			m_nState = LETTERBOX_CLOSING;
			m_fTweenTimeLeft = fTween;
			m_fTotalTweenTime = fTween;
			m_fBoxSize = fSize;
			break;

		}
	}



	else
	{

		switch (m_nState)
		{
		case LETTERBOX_OPEN:
		case LETTERBOX_OPENING:
			break;






		case LETTERBOX_CLOSING:
			m_fTweenTimeLeft = fTween * (m_fTotalTweenTime - m_fTweenTimeLeft) / m_fTotalTweenTime;
			m_nState = LETTERBOX_OPENING;
			// The following store replaces the interpolated time when reversing a close.
			m_fTweenTimeLeft = fTween;
			m_fTotalTweenTime = fTween;
			break;

		case LETTERBOX_CLOSED:
			m_nState = LETTERBOX_OPENING;
			m_fTweenTimeLeft = fTween;
			m_fTotalTweenTime = fTween;
			break;
		}
	}

	if (m_nState == LETTERBOX_CLOSING || m_nState == LETTERBOX_OPENING)
		TGCoreInterface::GetGCoreInterface()->KillDialogText();

	if (m_fTotalTweenTime <= 0.0f && m_nState == LETTERBOX_CLOSING)
	{

		m_nState = LETTERBOX_CLOSED;
		m_fPercentClosed = 1.0f;
		m_fTweenTimeLeft = 0.0f;
	}
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

}
// Marks the bars as gone at once, without sliding them out, and stops ticking.
void ILetterBox::InstantOpen() // FUNCTION: SHH 0x104b0560
{
	m_nState = LETTERBOX_OPEN;
	m_fTweenTimeLeft = 0.0f;
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
void ILetterBox::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104b05a0
{ TScopeTimer st_ILetterBox(__FILE__, __LINE__, "ILetterBox");

















	switch (m_nState)
	{
	case LETTERBOX_CLOSING:
		m_fTweenTimeLeft -= params.elapsed;
		if (m_fTweenTimeLeft < 0.0f)
		{

			m_fTweenTimeLeft = 0.0f;
			m_nState = LETTERBOX_CLOSED;
		}
		m_fPercentClosed = (m_fTotalTweenTime - m_fTweenTimeLeft) / m_fTotalTweenTime;
		break;

	case LETTERBOX_OPENING:
		m_fTweenTimeLeft -= params.elapsed;
		if (m_fTweenTimeLeft < 0.0f)
		{

			m_fTweenTimeLeft = 0.0f;
			m_nState = LETTERBOX_OPEN;
			SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
		}
		m_fPercentClosed = 1.0f - (m_fTotalTweenTime - m_fTweenTimeLeft) / m_fTotalTweenTime;
		break;
	}


	if (TGO::IsGameFrozen())
		return;

	if (m_nState != LETTERBOX_OPEN)
	{
		float screenW, screenH;
		TRndDeviceManager::GetCanvasResolution(screenW, screenH, 0);
		float fUpperBar = screenH * m_fPercentClosed * m_fBoxSize;
		float fLowerBar = screenH - fUpperBar;

		TRnd2DPrim::Rectangle(TRectangle(0.0f, 0.0f, screenW, fUpperBar), true, TRGBA(1.0f, 0.0f, 0.0f, 0.0f), false, 0.0f, true, -1);
		TRnd2DPrim::Rectangle(TRectangle(0.0f, fLowerBar, screenW, screenH), true, TRGBA(1.0f, 0.0f, 0.0f, 0.0f), false, 0.0f, true, -1);
	}



}
// Returns true while the bars are sliding in or are fully in place.
bool ILetterBox::IsClosed() const // FUNCTION: SHH 0x104b09b0
{
	return m_nState == LETTERBOX_CLOSING || m_nState == LETTERBOX_CLOSED;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104b0d50 ??_EILetterBox@@UAEPAXI@Z
// FUNCTION: SHH 0x104b10e0 ??_E?$TScriptDefTemplate@UILetterBox@@@@UAEPAXI@Z
