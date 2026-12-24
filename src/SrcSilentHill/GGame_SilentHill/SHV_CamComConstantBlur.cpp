#include "RenderAPI.h"
#include "Slayer\standard\TXMLPropertyFormatter.h"
// include: c:\slayer\PC
#include "SHV_CamComConstantBlur.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "GO.h"
#include <limits.h>
#include "../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "CameraPriorityNames.h"
TCamComConstantBlur::TCamComConstantBlur() // FUNCTION: SHH 0x10d220d0
{
	m_curBlur = 0.0f;
	m_maxBlur = 1.02f;
	m_blurFadeInTime = 1.0f;
}
#include "CameraDebugModes.h"
TCamComConstantBlur::~TCamComConstantBlur() // FUNCTION: SHH 0x10d22170
{
	TGO::RunningEditor(); // R36: retail queries editor state and discards the result.
}
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"

// Exposes the blur's strength, texture and fade-in time to the editor. No code draws the blur.
void TCamComConstantBlur::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d221d0
{
	pScriptDef->Prop_AddFlt("BlurAmount", m_maxBlur, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddStr("BlurTexture", m_textureName, 0);
	pScriptDef->Prop_AddFlt("BlurFadeInTime", m_blurFadeInTime, 0, -1.0e38f, 1.0e38f);
	Parent::Prop_Serialize(pScriptDef);
}
// Reads or writes the blur's strength, texture and fade-in time.
void TCamComConstantBlur::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10d22270 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	formatter.XML_Attr("BlurAmount", m_maxBlur);
	formatter.XML_Attr("BlurTexture", m_textureName);
	formatter.XML_Attr("BlurFadeInTime", m_blurFadeInTime);
}

// Loads the blur texture ahead of time, although nothing draws with it.
void TCamComConstantBlur::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d222c0
{
	TCameraControlComponentBase::Init(pOwner);
	m_hTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_textureName, false);
}








// Restarts the fade-in clock. Nothing reads it, because the blur is never drawn.
void TCamComConstantBlur::Trigger() // FUNCTION: SHH 0x10d22320
{
	m_elapsed = 0.0f;
}



// Does nothing: there is no blur to switch off.
void TCamComConstantBlur::UnTrigger() // FUNCTION: SHH 0x10d22340
{
}




// Leaves the camera as it is. The blur has no effect on the picture.
void TCamComConstantBlur::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d22350
{
}








// Adds the current blur amount to the camera's debug text. It is always 0.
void TCamComConstantBlur::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d22360
{
	dStrings.Add(TColorString(g_colorCyan, "    << BLUR >>"));
	TString tStr("      Blur Amount: %0.4f", m_curBlur);
	dStrings.Add(TColorString(g_colorCyan, tStr));
}






// FUNCTION: SHH 0x10d22880 ??_ETCamComConstantBlur@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d224d0 static ValidateName
