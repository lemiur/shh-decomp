#include "RenderAPI.h"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComSepulcherBossCam.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
// include: c:\slayer\PC
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#include "GO.h"
#include "ICharacter.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
void TSHVCamComSepulcherBossCam::ResetVariables() // FUNCTION: SHH 0x10ede8b0
{
}
#include "CameraPriorityNames.h"
void TSHVCamComSepulcherBossCam::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10ede8c0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	TMatrix4 playerTM(pPlayer->Mtx_GetWorld());
	TVector vToCenter = m_center - playerTM.rl;
	float fDist = vToCenter.Normalize();
	playerTM.rz = vToCenter;
	playerTM.ry = TVector::UNITY;
	playerTM.rx = playerTM.rz % playerTM.ry;
	playerTM.rx.Normalize();

	float fLerp = MClamp((fDist - m_nearDistance) / (m_farDistance - m_nearDistance), 0.0f, 1.0f);

	TVector vOffset = m_nearOffset * (1.0f - fLerp) + m_farOffset * fLerp;
	float fOffsetY = vOffset.y;

	modified.m_foc = m_center;
	modified.m_pos = playerTM.rl;
	playerTM.rl = TVector::ZERO;
	vOffset = playerTM * vOffset;
	vOffset.y = fOffsetY;
	modified.m_pos += vOffset;
	modified.m_roll *= 0.5f;
	m_position = modified.m_pos;
}
void TSHVCamComSepulcherBossCam::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10edec50
{
	f.XML_Element("Center", m_center);
	f.XML_Element("NearOffset", m_nearOffset);
	f.XML_Attr("NearDistance", m_nearDistance);
	f.XML_Element("FarOffset", m_farOffset);
	f.XML_Attr("FarDistance", m_farDistance);
}
#include "SHV_CharClassNames.h"
void TSHVCamComSepulcherBossCam::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10edece0
{
	TRnd3DPrim::Sphere(m_position, 2.5f, g_colorWhite, 6, 6, false, false, -1);
	TRnd3DPrim::Sphere(m_center, 2.5f, g_colorRed, 6, 6, false, false, -1);
}
TSHVCamComSepulcherBossCam::TSHVCamComSepulcherBossCam() : m_center(0.0f, 0.0f, 0.0f), m_nearOffset(0.0f, 0.0f, 0.0f), m_nearDistance(0.0f), m_farOffset(0.0f, 0.0f, 0.0f), m_farDistance(0.0f) // FUNCTION: SHH 0x10eded40
{
}
#include "CameraDebugModes.h"
#include "XMLHeader.h"
TSHVCamComSepulcherBossCam::~TSHVCamComSepulcherBossCam() // FUNCTION: SHH 0x10edee30
{
}
#include "VariableOperationNames.h"
void TSHVCamComSepulcherBossCam::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10edee50
{
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;
	switch (MessageId)
	{
	case SCRIPT_MESSAGE_SEPULCHER_CAM_SET_CENTER: {
		TVectorMessage* pMessage = static_cast<TVectorMessage*>(pScriptMessage);
		m_center = pMessage->m_value;
		break;
	}
	case SCRIPT_MESSAGE_SEPULCHER_CAM_SET_NEAR_OFFSET: {
		TVectorMessage* pMessage = static_cast<TVectorMessage*>(pScriptMessage);
		m_nearOffset = pMessage->m_value;
		break;
	}
	case SCRIPT_MESSAGE_SEPULCHER_CAM_SET_NEAR_DISTANCE: {
		TFloatMessage* pMessage = static_cast<TFloatMessage*>(pScriptMessage);
		m_nearDistance = pMessage->m_Value;
		break;
	}
	case SCRIPT_MESSAGE_SEPULCHER_CAM_SET_FAR_DISTANCE: {
		TFloatMessage* pMessage = static_cast<TFloatMessage*>(pScriptMessage);
		m_nearDistance = pMessage->m_Value; // Original quirk (R36): the far-distance message changes the near distance.
		break;
	}
	case SCRIPT_MESSAGE_SEPULCHER_CAM_SET_FAR_OFFSET: {
		TVectorMessage* pMessage = static_cast<TVectorMessage*>(pScriptMessage);
		m_farOffset = pMessage->m_value;
		break;
	}
	}
}



// FUNCTION: SHH 0x10edf3b0 ??_GTSHVCamComSepulcherBossCam@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10edef50 static ValidateName
