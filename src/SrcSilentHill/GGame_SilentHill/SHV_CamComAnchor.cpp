#include <TXMLPropertyFormatter.h>
#include "SHV_CamComAnchor.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"
// include: c:\slayer\PC\Slayer\standard
#include <limits.h>
#include <TXMLPropertyFormatter.hpp>



TCamComAnchor::TCamComAnchor() : m_Offset(0.0f, 0.0f, 0.0f), m_bRotateWithCharacter(true) // FUNCTION: SHH 0x10cfb180
{
}

TCamComAnchor::~TCamComAnchor() // FUNCTION: SHH 0x10cfb1e0
{
}

void TCamComAnchor::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10cfb200 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Element("Offset", m_Offset, 0, "id");
	f.XML_Attr("RotateWithCharacter", m_bRotateWithCharacter);
}


// STUB: SHH 0x10cfb240 ?ModifyCameraData@TCamComAnchor@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.

















// STUB: SHH 0x10cfb2f0 ?GetDebugStrings@TCamComAnchor@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.
































// FUNCTION: SHH 0x10cfbaf0 ??_ETCamComAnchor@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10cfb6e0 static ValidateName
