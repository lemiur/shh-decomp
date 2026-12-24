// include: c:\slayer\PC
#include "RenderAPI.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "Slayer\standard\TXMLPropertyFormatter.h"
#include "SHV_CamComInvestigation.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "GO.h"
#include <limits.h>
#include "ICharacter.h"
#include "../GScript_SilentHill/SHV_AlexCharacter.h"
#include "SHV_IInvestigation.h"
#include "SHV_IAlex.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "Geometry/rndModel.h"
#include "SceneBoneAnimAPI.h"
#include "../../Slayer/Standard/StdMathMatrix.h"
// GLOBAL: SHH 0x11de9110
bool TCamComInvestigation::m_bNoFade = false;
// GLOBAL: SHH 0x11de9111
bool TCamComInvestigation::m_bTransformDirection = false;
// GLOBAL: SHH 0x118f7e60
bool TCamComInvestigation::m_bHideHead = true;
// GLOBAL: SHH 0x11de9112
bool TCamComInvestigation::m_bDrawView = false;
// GLOBAL: SHH 0x11de9113
bool TCamComInvestigation::m_bDrawSpline = false;
// GLOBAL: SHH 0x11de9114
bool TCamComInvestigation::m_bDrawViewMap = false;
// GLOBAL: SHH 0x11de9115
bool TCamComInvestigation::m_bTestHair = false;
// GLOBAL: SHH 0x118f7e61
bool TCamComInvestigation::m_bKeepLowerBodyHidden = true;











// Starts switched off, with a field of view of 45. The player's bones are looked up at the first Trigger.
TCamComInvestigation::TCamComInvestigation() // FUNCTION: SHH 0x10d29500
	: bStateOn(false), m_fFOVTarget(45.0f), m_bBonesAcquired(false), m_sightbone(-1)
{
	m_eyes[0] = -1;
	m_eyes[1] = -1;
	m_bKeepLowerBodyHidden = true;
}
TCamComInvestigation::~TCamComInvestigation() // FUNCTION: SHH 0x10d29640
{
}

// Hides the player for the view through his eyes. The first time, it also looks up his bones and meshes.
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

// Shows the player again and gives him back control of the flashlight.
void TCamComInvestigation::UnTrigger() // FUNCTION: SHH 0x10d29790
{
	bStateOn = false;
	RestoreMeshes();
	RestoreFlashlight();
}


// Adds no settings of its own to the editor. The bone and mesh names come from XML.
void TCamComInvestigation::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d297c0
{
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}
// Reads or writes the names of the head meshes and of the eye, head and sight bones.
void TCamComInvestigation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d297e0
{
	f.XML_Attr("HeadMesh", m_HeadMeshName);
	f.XML_Attr("HairMesh", m_HairMeshName);
	f.XML_Attr("EyeMesh", m_EyesMeshName);
	f.XML_Attr("EyeDetailsMesh", m_EyesDMeshName);
	f.XML_Attr("MouthMesh", m_MouthMeshName);
	f.XML_Attr("LeftEyeBone", m_eyeLName);
	f.XML_Attr("RightEyeBone", m_eyeRName);
	f.XML_Attr("Headbone", m_headboneName);
	f.XML_Attr("Sightbone", m_sightboneName);
}

// During an investigation, puts the camera at the player's sight bone and points his flashlight along the view.
// At other times it only sets a field of view of 45.
void TCamComInvestigation::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d298c0
{
	if (bFirstTime)
		m_fSaveFOV = 45.0f;

	if (!IInvestigation::AnInvestigationIsActive())
	{
		modified.m_fov = m_fSaveFOV;
		return;
	}

	GetCharacterThirdEyeLoc();
	m_CameraTM = m_thirdEye;
	modified.m_pos = m_thirdEye.rl;
	modified.m_foc = modified.m_pos + m_thirdEye.rz * 50.0f;
	Matrix4LookAt(m_CameraTM, modified.m_pos, modified.m_foc, TVector(0.0f, 1.0f, 0.0f));
	modified.m_fov = m_fFOVTarget;

	if (bStateOn)
	{
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		IAlex* pAlex = static_cast<IAlex*>(pPlayer);
		TMatrix4 mSource = m_CameraTM;
		pAlex->m_LightFlashlight.m_SourceMtx.StoreAsWorldRelative(mSource);
		TMatrix4 mTarget(true);
		mTarget.rl.Set(modified.m_foc);
		pAlex->m_LightFlashlight.m_TargetMtx.StoreAsWorldRelative(mTarget);
	}
}









// Adds only a heading to the camera's debug text.
void TCamComInvestigation::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d29b40
{
	dStrings.Add(TColorString(g_colorCyan, "    << INVESTIGATION >>"));
}





// Reads where the player's sight and head bones are in the world. The sight bone gives the camera its place and
// direction; without one, the camera is at the world's origin.
void TCamComInvestigation::GetCharacterThirdEyeLoc() // FUNCTION: SHH 0x10d29bf0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	TMatrix4 sightTM(true);
	if (m_sightbone != -1)
	{
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pPlayer->Mesh()->GetSkelInst(), m_sightbone, sightTM);
	}
	m_HeadTM.Identity();
	if (m_headbone != -1)
	{
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pPlayer->Mesh()->GetSkelInst(), m_headbone, m_HeadTM);
	}
	m_thirdEye = sightTM;
}
// Looks up the player's eye, sight and head bones by the names from the camera's settings.
void TCamComInvestigation::GetBoneIndices(IObject* pPlayer) // FUNCTION: SHH 0x10d29cf0
{
	m_eyes[0] = TAnimationAPI::Skel_GetBoneIndex(pPlayer->Mesh()->GetSkelInst(), m_eyeLName);
	m_eyes[1] = TAnimationAPI::Skel_GetBoneIndex(pPlayer->Mesh()->GetSkelInst(), m_eyeRName);
	m_sightbone = TAnimationAPI::Skel_GetBoneIndex(pPlayer->Mesh()->GetSkelInst(), m_sightboneName);
	m_headbone = TAnimationAPI::Skel_GetBoneIndex(pPlayer->Mesh()->GetSkelInst(), m_headboneName);
}





// Looks up the player's head, hair, eye and mouth meshes by name. A missing mesh gets the index 0xFFFF. Nothing
// uses the indices.
void TCamComInvestigation::GetMeshPointers(IObject* pPlayer) // FUNCTION: SHH 0x10d29df0
{
	m_HeadMeshIndex = 0xFFFF;
	pPlayer->Mesh()->m_pModel->GetMesh(m_HeadMeshName, m_HeadMeshIndex);
	m_HairMeshIndex = 0xFFFF;
	pPlayer->Mesh()->m_pModel->GetMesh(m_HairMeshName, m_HairMeshIndex);
	m_EyesMeshIndex = 0xFFFF;
	pPlayer->Mesh()->m_pModel->GetMesh(m_EyesMeshName, m_EyesMeshIndex);
	m_EyesDMeshIndex = 0xFFFF;
	pPlayer->Mesh()->m_pModel->GetMesh(m_EyesDMeshName, m_EyesDMeshIndex);
	m_MouthMeshIndex = 0xFFFF;
	pPlayer->Mesh()->m_pModel->GetMesh(m_MouthMeshName, m_MouthMeshIndex);
}



// Makes the player fully transparent and hides the item in his hand.
void TCamComInvestigation::HideMeshes() // FUNCTION: SHH 0x10d29f40
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	pPlayer->Set_FadeOpacity(0.0f, 0);
	if (pPlayer && pPlayer->Inventory() && pPlayer->Inventory()->HeldItem())
	{
		pPlayer->Inventory()->HeldItem()->SetVisible(false);
	}
}


// Makes the player opaque again and shows the item in his hand.
void TCamComInvestigation::RestoreMeshes() // FUNCTION: SHH 0x10d29fe0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	pPlayer->Set_FadeOpacity(1.0f, 0);
	if (pPlayer && pPlayer->Inventory() && pPlayer->Inventory()->HeldItem())
	{
		pPlayer->Inventory()->HeldItem()->SetVisible(true);
	}
}



// Makes the player and the item in his hand visible again, just as RestoreMeshes does.
void TCamComInvestigation::ForceCharacterToRestore() // FUNCTION: SHH 0x10d2a080
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	pPlayer->Set_FadeOpacity(1.0f, 0);
	RestoreMeshes();
}

// Returns the position of the player's sight bone, as of the last frame of the investigation.
const TVector TCamComInvestigation::GetAimSource() // FUNCTION: SHH 0x10d2a0c0
{
	return m_thirdEye.GetTranslation();
}

// Returns the point 50 units ahead of the player's sight bone.
const TVector TCamComInvestigation::GetAimFocus() // FUNCTION: SHH 0x10d2a100
{
	TVector vFocus;
	vFocus = m_thirdEye.GetTranslation() + m_thirdEye.rz * 50.0f;
	return vFocus;
}



// Sets the field of view for investigations. The filter ratio is ignored.
void TCamComInvestigation::SetFOV(float fov, float filterRatio) // FUNCTION: SHH 0x10d2a190
{
	m_fFOVTarget = fov;
}
// Ties the flashlight's source and target to the player again, as in normal play.
void TCamComInvestigation::RestoreFlashlight() // FUNCTION: SHH 0x10d2a1b0
{
	char_script_Alex* pAlexScript = static_cast<char_script_Alex*>(static_cast<ICharacter*>(TGO::GetPlayer())->m_script);


	pAlexScript->Flashlight_SetSourceAndTargetToDefault();
}



// FUNCTION: SHH 0x10d2a7d0 ??_GTCamComInvestigation@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d2a1e0 static ValidateName
