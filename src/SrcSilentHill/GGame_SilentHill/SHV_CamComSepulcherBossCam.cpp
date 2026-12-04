#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComSepulcherBossCam.h"
#include "StdDynArray.hpp"
#include <Slayer\standard\TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
// include: c:\slayer\PC
#include <limits.h>
void TSHVCamComSepulcherBossCam::ResetVariables() // FUNCTION: SHH 0x10ede8b0
{
}

// STUB: SHH 0x10ede8c0 ?ModifyCameraData@TSHVCamComSepulcherBossCam@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.






























void TSHVCamComSepulcherBossCam::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10edec50 // The XML formatter leaves eight more bytes of caller stack storage in retail.
{
	f.XML_Element("Center", m_center);
	f.XML_Element("NearOffset", m_nearOffset);
	f.XML_Attr("NearDistance", m_nearDistance);
	f.XML_Element("FarOffset", m_farOffset);
	f.XML_Attr("FarDistance", m_farDistance);
}

// STUB: SHH 0x10edece0 ?GetDebugStrings@TSHVCamComSepulcherBossCam@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.








TSHVCamComSepulcherBossCam::TSHVCamComSepulcherBossCam() : m_center(0.0f, 0.0f, 0.0f), m_nearOffset(0.0f, 0.0f, 0.0f), m_nearDistance(0.0f), m_farOffset(0.0f, 0.0f, 0.0f), m_farDistance(0.0f) // FUNCTION: SHH 0x10eded40
{
}


TSHVCamComSepulcherBossCam::~TSHVCamComSepulcherBossCam() // FUNCTION: SHH 0x10edee30
{
}


// STUB: SHH 0x10edee50 ?ReceiveMessage@TSHVCamComSepulcherBossCam@@UAEXHPAUTScriptMessage@@@Z // Retail body needs reconstruction.




































// FUNCTION: SHH 0x10edf3b0 ??_GTSHVCamComSepulcherBossCam@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10edef50 static ValidateName
