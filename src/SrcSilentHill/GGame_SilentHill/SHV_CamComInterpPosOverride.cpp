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





TCamComInterpPosOverride::TCamComInterpPosOverride() // FUNCTION: SHH 0x10d28e20
{
	m_startPos = m_startFoc = TVector(0.0f, 0.0f, 0.0f);
}





TCamComInterpPosOverride::~TCamComInterpPosOverride() // FUNCTION: SHH 0x10d28ec0
{
}






void TCamComInterpPosOverride::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d28ee0
{
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}




void TCamComInterpPosOverride::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d28f00
{
}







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


void TCamComInterpPosOverride::SetStartPosAndFoc(const TVector& startPos, const TVector& startFoc) // FUNCTION: SHH 0x10d28fd0
{
	m_startPos = startPos;
	m_startFoc = startFoc;
}



void TCamComInterpPosOverride::Trigger() // FUNCTION: SHH 0x10d29020
{
}

void TCamComInterpPosOverride::UnTrigger() // FUNCTION: SHH 0x10d29030
{
	m_startPos.Set(0.0f, 0.0f, 0.0f);
	m_startFoc.Set(0.0f, 0.0f, 0.0f);
}





void TCamComInterpPosOverride::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d290b0
{
	dStrings.Add(TColorString(g_colorCyan, "    << INTERP POS OVERRIDE >>"));
	dStrings.Add(TColorString(g_colorWhite, TString("      pos: <%.3f %.3f %.3f> foc: <%.3f %.3f %.3f>",
		m_startPos.x, m_startPos.y, m_startPos.z, m_startFoc.x, m_startFoc.y, m_startFoc.z)));
}




// FUNCTION: SHH 0x10d294c0 ??_ETCamComInterpPosOverride@@UAEPAXI@Z // Body requires reconstruction. 
