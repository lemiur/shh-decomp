#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_CamComFlashlight.h"
#include "StdDynArray.hpp"
#include "GO.h"

#include "../GScript_SilentHill/SHV_AlexCharacter.h"
#include "SHV_IAlex.h"
#include "IPoint.h"
#include "TInstRenderData.h"
#include "ICameraControl.h"

TSHVCamComFlashlight::TSHVCamComFlashlight() : m_pointSource(0), m_pointTarget(0) // FUNCTION: SHH 0x10d233e0
{
}

TSHVCamComFlashlight::~TSHVCamComFlashlight() // FUNCTION: SHH 0x10d23430
{
}

void TSHVCamComFlashlight::Trigger() // FUNCTION: SHH 0x10d23450
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	if (!pAlex)
		return;

	TFlashlight* pFlashlight = &pAlex->m_LightFlashlight;
	if (m_pointSource)
		pFlashlight->SetSourceTrackObject(m_pointSource, TVector::ZERO);

	if (m_pointTarget)
	{
		pFlashlight->SetInterpTargetMode(false);
		// The original checks the target point and then passes the source point.
		pFlashlight->SetTargetTrackObject(m_pointSource, TVector::ZERO);
	}
}

void TSHVCamComFlashlight::UnTrigger() // FUNCTION: SHH 0x10d234f0
{
	char_script_Alex* pAlexScript = static_cast<char_script_Alex*>(static_cast<ICharacter*>(TGO::GetPlayer())->m_script);
	pAlexScript->Flashlight_SetSourceAndTargetToDefault();
}

void TSHVCamComFlashlight::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d23520
{
	Parent::Prop_Serialize(pScriptDef);
}

void TSHVCamComFlashlight::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10d23540
{
	if (m_pointSource && pOwner)
	{
		dList.Add(new TInstRenderDataLink(pOwner, m_pointSource, g_colorMagenta, true, 1.0f, false));
	}
	if (m_pointTarget && pOwner)
	{
		dList.Add(new TInstRenderDataLink(pOwner, m_pointTarget, g_colorMagenta, true, 1.0f, false));
	}
	Parent::SlayEd_QueryDrawInfo(dList, pOwner);
}

void TSHVCamComFlashlight::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d23830
{
}

void TSHVCamComFlashlight::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d23840
{
	dStrings.Add(TColorString(g_colorCyan, "    << Flashlight >>"));
}





















// FUNCTION: SHH 0x10d23b90 ??_GTSHVCamComFlashlight@@UAEPAXI@Z // Body requires reconstruction. 


