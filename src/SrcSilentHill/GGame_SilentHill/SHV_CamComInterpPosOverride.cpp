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





// STUB: SHH 0x10d28ee0 ?Prop_Serialize@TCamComInterpPosOverride@@UAEXPAUTScriptDef@@@Z // Property or editor behavior needs reconstruction.








void TCamComInterpPosOverride::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d28f00
{
}







// STUB: SHH 0x10d28f10 ?ModifyCameraData@TCamComInterpPosOverride@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.











// STUB: SHH 0x10d28fd0 ?SetStartPosAndFoc@TCamComInterpPosOverride@@UAEXABUTVector@@0@Z // Retail body needs reconstruction.








void TCamComInterpPosOverride::Trigger() // FUNCTION: SHH 0x10d29020
{
}

// STUB: SHH 0x10d29030 ?UnTrigger@TCamComInterpPosOverride@@UAEXXZ // Retail body needs reconstruction.









// STUB: SHH 0x10d290b0 ?GetDebugStrings@TCamComInterpPosOverride@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.









// FUNCTION: SHH 0x10d294c0 ??_ETCamComInterpPosOverride@@UAEPAXI@Z // Body requires reconstruction. 
