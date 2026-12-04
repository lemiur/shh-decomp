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

// STUB: SHH 0x10d31a90 ?Trigger@TCamComRunBob@@UAEXXZ // Retail body needs reconstruction.




void TCamComRunBob::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d31ab0 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Attr("Period", m_period);
	f.XML_Attr("Amplitude", m_amplitude);
}


// STUB: SHH 0x10d31af0 ?ModifyCameraData@TCamComRunBob@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.















// STUB: SHH 0x10d31c80 ?GetDebugStrings@TCamComRunBob@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.




























// FUNCTION: SHH 0x10d32510 ??_GTCamComRunBob@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d320b0 static ValidateName
