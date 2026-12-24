#include "Slayer\standard\TXMLPropertyFormatter.h"
// include: c:\slayer\PC
#include "SHV_CamComPlayerOpacity.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include <limits.h>
#include "GO.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"




// Starts with a fully opaque player.
TCamComPlayerOpacity::TCamComPlayerOpacity() : m_opacity(1.0f) // FUNCTION: SHH 0x10d31510
{
}




// Nothing to release beyond the members.
TCamComPlayerOpacity::~TCamComPlayerOpacity() // FUNCTION: SHH 0x10d31540
{
}




// Adds no settings of its own to the editor. The opacity comes from XML.
void TCamComPlayerOpacity::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d31560
{
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}




// Reads or writes the player's opacity.
void TCamComPlayerOpacity::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10d31580 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	formatter.XML_Attr("Opacity", m_opacity);
}






// Gives the player and his linked objects the set opacity in every frame. During cutscenes they are fully
// opaque.
void TCamComPlayerOpacity::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d315b0
{

	TCameraUtility::Set_FadeOpacity(TGO::GetPlayer(), m_opacity, modified.m_elapsed);
}




// Does nothing: ModifyCameraData sets the opacity.
void TCamComPlayerOpacity::Trigger() // FUNCTION: SHH 0x10d315e0
{
}
// Does nothing. In particular, it does not make the player opaque again.
void TCamComPlayerOpacity::UnTrigger() // FUNCTION: SHH 0x10d315f0
{
}




// Adds only a heading to the camera's debug text.
void TCamComPlayerOpacity::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d31600
{

	dStrings.Add(TColorString(g_colorCyan, "    << PLAYER OPACITY >>"));

}



// FUNCTION: SHH 0x10d319d0 ??_GTCamComPlayerOpacity@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d316b0 static ValidateName
