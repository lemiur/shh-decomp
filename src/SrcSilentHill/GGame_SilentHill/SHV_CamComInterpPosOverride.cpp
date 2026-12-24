#include "SHV_CamComInterpPosOverride.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"

#include <limits.h>
#include "GO.h"
#include "ICameraControl.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"




// Starts with zero vectors, which means that nothing is overridden.
TCamComInterpPosOverride::TCamComInterpPosOverride() // FUNCTION: SHH 0x10d28e20
{
	m_startPos = m_startFoc = TVector(0.0f, 0.0f, 0.0f);
}




// Nothing to release beyond the members.
TCamComInterpPosOverride::~TCamComInterpPosOverride() // FUNCTION: SHH 0x10d28ec0
{
}





// Adds no settings of its own to the editor.
void TCamComInterpPosOverride::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d28ee0
{
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}



// Stores nothing: the positions are set at run time.
void TCamComInterpPosOverride::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d28f00
{
}





// While the camera manager blends to this component's camera, puts position and focus at the given start
// values. A value of zero length is left out.
void TCamComInterpPosOverride::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d28f10
{
	if (TGO::GetCameraManager()->m_blender.IsActive() && m_pOwner == TGO::GetCameraManager()->m_blender.m_to)
	{
		if (m_startPos.Length() != 0.0)
			modified.m_pos = m_startPos;

		if (m_startFoc.Length() != 0.0)
			modified.m_foc = m_startFoc;
	}
}

// Sets the position and focus to use during the blend to this camera. A zero vector means no override.
void TCamComInterpPosOverride::SetStartPosAndFoc(const TVector& startPos, const TVector& startFoc) // FUNCTION: SHH 0x10d28fd0
{
	m_startPos = startPos;
	m_startFoc = startFoc;
}


// Does nothing. The start values must be set separately.
void TCamComInterpPosOverride::Trigger() // FUNCTION: SHH 0x10d29020
{
}
// Clears the start values, so that the next blend to this camera is not overridden.
void TCamComInterpPosOverride::UnTrigger() // FUNCTION: SHH 0x10d29030
{
	m_startPos.Set(0.0f, 0.0f, 0.0f);
	m_startFoc.Set(0.0f, 0.0f, 0.0f);
}




// Adds the start position and focus to the camera's debug text.
void TCamComInterpPosOverride::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d290b0
{
	dStrings.Add(TColorString(g_colorCyan, "    << INTERP POS OVERRIDE >>"));
	dStrings.Add(TColorString(g_colorWhite, TString("      pos: <%.3f %.3f %.3f> foc: <%.3f %.3f %.3f>",
		m_startPos.x, m_startPos.y, m_startPos.z, m_startFoc.x, m_startFoc.y, m_startFoc.z)));
}




// FUNCTION: SHH 0x10d294c0 ??_ETCamComInterpPosOverride@@UAEPAXI@Z // Body requires reconstruction. 
