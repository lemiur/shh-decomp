#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComUnroller.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>



TCamComUnroller::TCamComUnroller() : m_divisor(1.01f), m_curRoll(0.0f) // FUNCTION: SHH 0x10d32550
{
}

TCamComUnroller::~TCamComUnroller() // FUNCTION: SHH 0x10d32590
{
}

void TCamComUnroller::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d325b0 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Attr("Divisor", m_divisor);
}


// STUB: SHH 0x10d325e0 ?ModifyCameraData@TCamComUnroller@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.









// STUB: SHH 0x10d326a0 ?GetDebugStrings@TCamComUnroller@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.

















// FUNCTION: SHH 0x10d32c50 ??_GTCamComUnroller@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d328c0 static ValidateName
