#include "Slayer\standard\TXMLPropertyFormatter.h"
// include: c:\slayer\PC
#include "SHV_CamComUnroller.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "SHV_CharClassNames.h"

// Starts with a divisor of 1.01, which takes about 1% off the roll per frame.
TCamComUnroller::TCamComUnroller() : m_divisor(1.01f), m_curRoll(0.0f) // FUNCTION: SHH 0x10d32550
{
}
// Nothing to release beyond the members.
TCamComUnroller::~TCamComUnroller() // FUNCTION: SHH 0x10d32590
{
}
// Reads or writes the divisor, which says how fast the roll disappears.
void TCamComUnroller::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d325b0
{
	f.XML_Attr("Divisor", m_divisor);
	TCameraControlComponentBase::XML_Serialize(f);
}

// Brings a tilted camera back to level by dividing its roll in every frame. Below 0.01 the roll becomes 0.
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
