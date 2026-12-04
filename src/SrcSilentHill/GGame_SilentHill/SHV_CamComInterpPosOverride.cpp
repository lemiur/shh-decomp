#include "SHV_CamComInterpPosOverride.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"

#include <limits.h>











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







// STUB: SHH 0x10d28f10 ?ModifyCameraData@TCamComInterpPosOverride@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.












void TCamComInterpPosOverride::SetStartPosAndFoc(const TVector& startPos, const TVector& startFoc) // FUNCTION: SHH 0x10d28fd0
{
	m_startPos = startPos;
	m_startFoc = startFoc;
}



void TCamComInterpPosOverride::Trigger() // FUNCTION: SHH 0x10d29020
{
}

void TCamComInterpPosOverride::UnTrigger() // STUB: SHH 0x10d29030 // Awaiting the project relocation comparison.
{
	m_startPos.Set(0.0f, 0.0f, 0.0f);
	m_startFoc.Set(0.0f, 0.0f, 0.0f);
}





// STUB: SHH 0x10d290b0 ?GetDebugStrings@TCamComInterpPosOverride@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.









// FUNCTION: SHH 0x10d294c0 ??_ETCamComInterpPosOverride@@UAEPAXI@Z // Body requires reconstruction. 
