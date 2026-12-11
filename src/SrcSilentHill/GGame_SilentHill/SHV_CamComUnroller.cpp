#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComUnroller.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>
#include "StdMathTrig.h"


TCamComUnroller::TCamComUnroller() : m_divisor(1.01f), m_curRoll(0.0f) // FUNCTION: SHH 0x10d32550
{
}

TCamComUnroller::~TCamComUnroller() // FUNCTION: SHH 0x10d32590
{
}

void TCamComUnroller::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d325b0 // The declined TXMLPropertyFormatter::XML_Element expansion leaves a dead store.
{
	f.XML_Attr("Divisor", m_divisor);
	TCameraControlComponentBase::XML_Serialize(f);
}


void TCamComUnroller::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10d325e0
{
	if (modified.m_roll != 0.0f)
	{
		modified.m_roll /= m_divisor;
		if (MAbs(modified.m_roll) < 0.01f)
			modified.m_roll = 0.0f;
	}
	m_curRoll = modified.m_roll;
}
void TCamComUnroller::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d326a0
{
	dStrings.Add(TColorString(g_colorCyan, "    << UNROLLER >>"));
	{
		TString tStr("      Divisor: %.3f", m_divisor);
		dStrings.Add(TColorString(g_colorWhite, tStr));
	}
	{
		TString tStr("      Current roll: %.3f", m_curRoll);
		dStrings.Add(TColorString(g_colorWhite, tStr));
	}
}












// FUNCTION: SHH 0x10d32c50 ??_GTCamComUnroller@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d328c0 static ValidateName
