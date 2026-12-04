#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComPlayerOpacity.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>










TCamComPlayerOpacity::TCamComPlayerOpacity() : m_opacity(1.0f) // FUNCTION: SHH 0x10d31510
{
}





TCamComPlayerOpacity::~TCamComPlayerOpacity() // FUNCTION: SHH 0x10d31540
{
}





// STUB: SHH 0x10d31560 ?Prop_Serialize@TCamComPlayerOpacity@@UAEXPAUTScriptDef@@@Z // Property or editor behavior needs reconstruction.








void TCamComPlayerOpacity::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10d31580 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	formatter.XML_Attr("Opacity", m_opacity);
}








// STUB: SHH 0x10d315b0 ?ModifyCameraData@TCamComPlayerOpacity@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.









void TCamComPlayerOpacity::Trigger() // FUNCTION: SHH 0x10d315e0
{
}

void TCamComPlayerOpacity::UnTrigger() // FUNCTION: SHH 0x10d315f0
{
}





// STUB: SHH 0x10d31600 ?GetDebugStrings@TCamComPlayerOpacity@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.








// FUNCTION: SHH 0x10d319d0 ??_GTCamComPlayerOpacity@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d316b0 static ValidateName
