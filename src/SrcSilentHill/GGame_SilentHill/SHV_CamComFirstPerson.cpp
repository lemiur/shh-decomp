#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComFirstPerson.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>























// STUB: SHH 0x10edce60 ?ResetVariables@TSHVCamComFirstPerson@@IAEXXZ // Retail body needs reconstruction.


















































TSHVCamComFirstPerson::TSHVCamComFirstPerson() : unk8(0), m_localYaw(0.0f), m_localPitch(0.0f), m_fadeInDistanceSquared(0.0f), m_fadeOutDistanceSquared(0.0f), m_bFadingIn(false), m_bFadingOut(false), m_bFadedOut(false) // FUNCTION: SHH 0x10edd330
{
}


TSHVCamComFirstPerson::~TSHVCamComFirstPerson() // FUNCTION: SHH 0x10edd3b0
{
}


void TSHVCamComFirstPerson::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10edd3d0 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Attr("FadeInDistance", m_fadeInDistanceSquared);
	f.XML_Attr("FadeOutDistance", m_fadeOutDistanceSquared);
}


void TSHVCamComFirstPerson::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10edd410
{
	m_fadeInDistanceSquared *= m_fadeInDistanceSquared;
	m_fadeOutDistanceSquared *= m_fadeOutDistanceSquared;
	Parent::Init(pOwner);
}

// STUB: SHH 0x10edd470 ?ModifyCameraData@TSHVCamComFirstPerson@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.




















































































































void TSHVCamComFirstPerson::PreCache(ICameraControl* pOwner) // FUNCTION: SHH 0x10eddde0
{
}


void TSHVCamComFirstPerson::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10edddf0
{
	Parent::Prop_Serialize(pScriptDef);
}

// STUB: SHH 0x10edde10 ?GetDebugStrings@TSHVCamComFirstPerson@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.





void TSHVCamComFirstPerson::Trigger() // FUNCTION: SHH 0x10eddf20
{
	ResetVariables();
}


void TSHVCamComFirstPerson::UnTrigger() // FUNCTION: SHH 0x10eddf40
{
	m_bFadingIn = true;
}


void TSHVCamComFirstPerson::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10eddf60
{
}


void TSHVCamComFirstPerson::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10eddf70
{
	ResetVariables();
}



void TSHVCamComFirstPerson::BlendFinal(bool BlendingIn) // FUNCTION: SHH 0x10eddf90
{
	if (!BlendingIn)
	{
		FadePlayer(false);
	}
}

// STUB: SHH 0x10eddfb0 ?FadePlayer@TSHVCamComFirstPerson@@QAEX_N@Z // Retail body needs reconstruction.









































// FUNCTION: SHH 0x10ede870 ??_ETSHVCamComFirstPerson@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10ede110 static ValidateName
