#include "SHV_CamComInvestigation.h"
#include "StdDynArray.hpp"
#include "../../Slayer/standard/TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "GO.h"
#include <limits.h>
#include "ICharacter.h"
#include "../GScript_SilentHill/SHV_AlexCharacter.h"












































// STUB: SHH 0x10d29500 ??0TCamComInvestigation@@QAE@XZ // Not emitted by the reconstructed callers.







TCamComInvestigation::~TCamComInvestigation() // FUNCTION: SHH 0x10d29640
{
}


void TCamComInvestigation::Trigger() // FUNCTION: SHH 0x10d29730
{
	bStateOn = true;

	if (!m_bBonesAcquired)
	{
		IObject* pPlayer = TGO::GetPlayer();
		if (pPlayer)
		{
			GetBoneIndices(pPlayer);
			GetMeshPointers(pPlayer);
		}
		m_bBonesAcquired = true;
	}
	HideMeshes();
}


void TCamComInvestigation::UnTrigger() // FUNCTION: SHH 0x10d29790
{
	bStateOn = false;
	RestoreMeshes();
	RestoreFlashlight();
}



void TCamComInvestigation::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d297c0
{
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}

// STUB: SHH 0x10d297e0 ?XML_Serialize@TCamComInvestigation@@UAEXAAUTXMLPropertyFormatter@@@Z // Retail body needs reconstruction.















// STUB: SHH 0x10d298c0 ?ModifyCameraData@TCamComInvestigation@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.






































void TCamComInvestigation::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d29b40
{
	dStrings.Add(TColorString(g_colorCyan, "    << INVESTIGATION >>"));
}







// STUB: SHH 0x10d29bf0 ?GetCharacterThirdEyeLoc@TCamComInvestigation@@AAEXXZ // Retail body needs reconstruction.
















// STUB: SHH 0x10d29cf0 ?GetBoneIndices@TCamComInvestigation@@AAEXPAUIObject@@@Z // Retail body needs reconstruction.














// STUB: SHH 0x10d29df0 ?GetMeshPointers@TCamComInvestigation@@AAEXPAUIObject@@@Z // Retail body needs reconstruction.

















// STUB: SHH 0x10d29f40 ?HideMeshes@TCamComInvestigation@@AAEXXZ // Retail body needs reconstruction.












// STUB: SHH 0x10d29fe0 ?RestoreMeshes@TCamComInvestigation@@AAEXXZ // Retail body needs reconstruction.













void TCamComInvestigation::ForceCharacterToRestore() // FUNCTION: SHH 0x10d2a080
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	pPlayer->Set_FadeOpacity(1.0f, 0);
	RestoreMeshes();
}


const TVector TCamComInvestigation::GetAimSource() // FUNCTION: SHH 0x10d2a0c0
{
	return m_thirdEye.GetTranslation();
}


const TVector TCamComInvestigation::GetAimFocus() // STUB: SHH 0x10d2a100 // Retail calls the vector multiplication and addition out of line.
{
	return m_thirdEye.GetTranslation() + m_thirdEye.rz * 50.0f;
}




void TCamComInvestigation::SetFOV(float fov, float filterRatio) // FUNCTION: SHH 0x10d2a190
{
	m_fFOVTarget = fov;
}

void TCamComInvestigation::RestoreFlashlight() // FUNCTION: SHH 0x10d2a1b0
{
	char_script_Alex* pAlexScript = static_cast<char_script_Alex*>(static_cast<ICharacter*>(TGO::GetPlayer())->m_script);


	pAlexScript->Flashlight_SetSourceAndTargetToDefault();
}



// FUNCTION: SHH 0x10d2a7d0 ??_GTCamComInvestigation@@UAEPAXI@Z // Body requires reconstruction. 

// STUB: SHH 0x10d2a1e0 static ValidateName // Assertion file-path spelling differs from retail.
