#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComRunBob.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>
#include "GO.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include <math.h>
TCamComRunBob::TCamComRunBob() : m_ctrlSpeed(0.0f), m_period(50.0f), m_amplitude(5.0f), m_cumulative(0.0f) // FUNCTION: SHH 0x10d31a10
{
}

TCamComRunBob::~TCamComRunBob() // FUNCTION: SHH 0x10d31a70
{
}

void TCamComRunBob::Trigger() // FUNCTION: SHH 0x10d31a90
{
	m_cumulative = 0.0f;
}

void TCamComRunBob::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d31ab0 // The declined TXMLPropertyFormatter::XML_Element expansion leaves a dead store.
{
	f.XML_Attr("Period", m_period);
	f.XML_Attr("Amplitude", m_amplitude);
	TCameraControlComponentBase::XML_Serialize(f);
}


void TCamComRunBob::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d31af0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	TMatrix4 playerTM(pPlayer->Mtx_GetWorld());
	m_ctrlSpeed = pPlayer->pState->pLocals->replicatedControls.ctrlSpeed;
	m_curHeight = cosf((m_cumulative / m_period) * (2.0f * 3.14159265f)) * m_amplitude * m_ctrlSpeed;
	if (pPlayer->pState->IsCurCategory(0x1c) || pPlayer->pState->IsCurCategory(0x1d))
	{
		m_cumulative += modified.m_elapsed;
		if (m_cumulative > m_period)
			m_cumulative -= m_period;
		modified.m_pos.y += m_curHeight;
	}
}
void TCamComRunBob::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d31c80
{
	dStrings.Add(TColorString(g_colorCyan, "    << RUNBOB >>"));
	{
		TString TempString("      Period: %.3f  Amplitude: %.3f", m_period, m_amplitude);
		dStrings.Add(TColorString(g_colorWhite, TempString));
	}
	{
		TString TempString("      Cumulative: %.3f", m_cumulative);
		dStrings.Add(TColorString(g_colorWhite, TempString));
	}
	{
		TString TempString("      Height Adj: %.3f", m_curHeight);
		dStrings.Add(TColorString(g_colorWhite, TempString));
	}
	{
		TString TempString("      CtrlSpeed: %.3f", m_ctrlSpeed);
		dStrings.Add(TColorString(g_colorWhite, TempString));
	}
}









// FUNCTION: SHH 0x10d32510 ??_GTCamComRunBob@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d320b0 static ValidateName
