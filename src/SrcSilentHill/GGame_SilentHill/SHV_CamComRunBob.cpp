#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComRunBob.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>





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

void TCamComRunBob::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d31ab0 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Attr("Period", m_period);
	f.XML_Attr("Amplitude", m_amplitude);
}


// STUB: SHH 0x10d31af0 ?ModifyCameraData@TCamComRunBob@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.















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
