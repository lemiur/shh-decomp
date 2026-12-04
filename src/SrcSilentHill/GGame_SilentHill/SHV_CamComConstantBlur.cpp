#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComConstantBlur.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include "GO.h"
#include <limits.h>



TCamComConstantBlur::TCamComConstantBlur() // FUNCTION: SHH 0x10d220d0
{
	m_curBlur = 0.0f;
	m_maxBlur = 1.02f;
	m_blurFadeInTime = 1.0f;
}

TCamComConstantBlur::~TCamComConstantBlur() // FUNCTION: SHH 0x10d22170
{
	TGO::RunningEditor(); // R36: retail queries editor state and discards the result.
}




// STUB: SHH 0x10d221d0 ?Prop_Serialize@TCamComConstantBlur@@UAEXPAUTScriptDef@@@Z // Property or editor behavior needs reconstruction.







void TCamComConstantBlur::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10d22270 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	formatter.XML_Attr("BlurAmount", m_maxBlur);
	formatter.XML_Attr("BlurTexture", m_textureName);
	formatter.XML_Attr("BlurFadeInTime", m_blurFadeInTime);
}


// STUB: SHH 0x10d222c0 ?Init@TCamComConstantBlur@@UAEXPAUICameraControl@@@Z // Retail body needs reconstruction.













void TCamComConstantBlur::Trigger() // FUNCTION: SHH 0x10d22320
{
	m_elapsed = 0.0f;
}




void TCamComConstantBlur::UnTrigger() // FUNCTION: SHH 0x10d22340
{
}





void TCamComConstantBlur::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d22350
{
}









// STUB: SHH 0x10d22360 ?GetDebugStrings@TCamComConstantBlur@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.










// FUNCTION: SHH 0x10d22880 ??_ETCamComConstantBlur@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d224d0 static ValidateName
