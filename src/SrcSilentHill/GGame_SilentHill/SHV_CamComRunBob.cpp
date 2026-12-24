#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "Slayer\standard\TXMLPropertyFormatter.h"
// include: c:\slayer\PC
#include "SHV_CamComRunBob.h"
#include "TXMLPropertyFormatter.hpp"
#include "GO.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "ScriptCharacter.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
TCamComRunBob::TCamComRunBob() : m_ctrlSpeed(0.0f), m_period(50.0f), m_amplitude(5.0f), m_cumulative(0.0f) // FUNCTION: SHH 0x10d31a10
{
}
// Nothing to release beyond the members.
TCamComRunBob::~TCamComRunBob() // FUNCTION: SHH 0x10d31a70
{
}
// Starts the bobbing from the top of its swing.
void TCamComRunBob::Trigger() // FUNCTION: SHH 0x10d31a90
{
	m_cumulative = 0.0f;
}
// Reads or writes how long one swing of the bobbing takes, in seconds, and how high it goes.
void TCamComRunBob::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d31ab0
{
	f.XML_Attr("Period", m_period);
	f.XML_Attr("Amplitude", m_amplitude);
	TCameraControlComponentBase::XML_Serialize(f);
}

// Bobs the camera up and down while the player walks or runs, in proportion to his control speed.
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
