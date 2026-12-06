#include "ScriptFunc_Mesh.h"
#include "StdDynArray.hpp"
#include "IInteractiveMesh.h"
#include "ICharacter.h"
#include "TMeshInfo.h"
struct IDynamicMesh;
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.h"
#include "GCharGrappling.h"
#include "CharScriptImplement.h"
#undef GetObject
#include "GO.h"
#include "../../GMesh/GMAttachment.h"
static const int SCRIPT_INTERP_ALPHA = 0;
static const int SCRIPT_INTERP_DIFFUSE = 1;
#include "IDynamicMesh.h"
















void scripting::TScriptCharacter::Mesh_Hide(const char* name) // FUNCTION: SHH 0x105c4d90
{










	if (ICharacterVariationManager* pCharVarMan = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton()))
		pCharVarMan->TurnPartOff(m_owner, TIDStringLiteral(name));
}


void scripting::TScriptCharacter::Mesh_Show(const char* name) // FUNCTION: SHH 0x105c4e30
{










	if (ICharacterVariationManager* pCharVarMan = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton()))
		pCharVarMan->TurnPartOn(m_owner, TIDStringLiteral(name));
}

void scripting::TScriptCharacter::Mesh_Scale(float scaleFactor, int ticksToInterp) // FUNCTION: SHH 0x105c4ed0
{
	if (ticksToInterp == 0)
		m_owner->Render_SetScale(scaleFactor);
	else
	{
		m_owner->m_targetScale = scaleFactor;
		m_owner->m_timeToTargetScale = TTickTime::m_tickTime * ticksToInterp;
	}
}

void scripting::TScriptCharacter::Mesh_HideMaterial(const char* name) // FUNCTION: SHH 0x105c4f40
{
	m_owner->m_pMesh->m_pModel->SetMaterialVisibility(TIDString(name), false);
}

void scripting::TScriptCharacter::Mesh_ShowMaterial(const char* name) // FUNCTION: SHH 0x105c4fc0
{
	m_owner->m_pMesh->m_pModel->SetMaterialVisibility(TIDString(name), true);
}

bool scripting::TScriptCharacter::Mesh_SetAlpha(float targetAlpha, int ticksToInterpolate) // FUNCTION: SHH 0x105c5040
{
	ICharacter* pChar = m_owner;

	pChar->m_scriptInterpTarget[SCRIPT_INTERP_ALPHA] = targetAlpha;
	if (ticksToInterpolate)
	{
		float delta = MAbs(pChar->m_scriptInterpTarget[SCRIPT_INTERP_ALPHA] - pChar->m_scriptInterpCurrent[SCRIPT_INTERP_ALPHA]);
		pChar->m_scriptInterpDelta[SCRIPT_INTERP_ALPHA] = delta * TTickTime::m_tps / ticksToInterpolate;
	}
	else
		pChar->m_scriptInterpCurrent[SCRIPT_INTERP_ALPHA] = pChar->m_scriptInterpTarget[SCRIPT_INTERP_ALPHA];




	return true;
}

bool scripting::TScriptCharacter::Mesh_SetDiffuse(float r, float g, float b, int ticksToInterpolate) // FUNCTION: SHH 0x105c5120
{
	ICharacter* pChar = m_owner;
	float rgb[3] = { r, g, b };

	for (int i = 0; i < 3; i++)
	{
		pChar->m_scriptInterpTarget[SCRIPT_INTERP_DIFFUSE + i] = rgb[i];
		if (ticksToInterpolate)
		{
			float delta = MAbs(pChar->m_scriptInterpTarget[SCRIPT_INTERP_DIFFUSE + i] - pChar->m_scriptInterpCurrent[SCRIPT_INTERP_DIFFUSE + i]);
			pChar->m_scriptInterpDelta[SCRIPT_INTERP_DIFFUSE + i] = delta * TTickTime::m_tps / ticksToInterpolate;
		}
		else
			pChar->m_scriptInterpCurrent[SCRIPT_INTERP_DIFFUSE + i] = pChar->m_scriptInterpTarget[SCRIPT_INTERP_DIFFUSE + i];
	}








	return true;
}

bool scripting::TScriptCharacter::Mesh_Named(const char* name) // FUNCTION: SHH 0x105c5250
{
	return m_owner->IsMeshNamed(name);
}

int scripting::TScriptCharacter::Mesh_Index() // FUNCTION: SHH 0x105c52b0
{
	return m_owner->m_MeshIdentifier;
}

bool scripting::TScriptCharacter::Mesh_RenderLink(const TIDString& name) // FUNCTION: SHH 0x105c52d0
{
	TResource<TRndModel> pIF = m_owner->m_pMesh->m_pModel;
	unsigned short idx;

	if (!pIF->GetMesh(name, idx))
		return false;

	pIF->RenderMeshLink(m_owner->m_pMesh->m_baseMesh, idx);
	return true;
}

bool scripting::TScriptCharacter::Mesh_RenderUnlink(const TIDString& name) // FUNCTION: SHH 0x105c5340
{
	static TIDString id_shadow = TIDStringLiteral("shadow");
	ASSERTMSG(name!=id_shadow, TErrorString("Should not 'renderlink' on the shadow mesh, as this is not conventionally renderable!"));
	TResource<TRndModel> pIF = m_owner->m_pMesh->m_pModel;
	unsigned short idx;

	if (!pIF->GetMesh(name, idx))
		return false;

	pIF->RenderMeshUnlink(m_owner->m_pMesh->m_baseMesh, idx);
	return true;
}




TIDString scripting::TScriptCharacter::GetCharacterVariationName(int targetID) // FUNCTION: SHH 0x105c5500
{
	ICharacter* pChar = m_owner;

	if (targetID > 0)
		pChar = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

	return pChar->m_idsVariationName;
}

bool scripting::TScriptCharacter::SetCharacterVariation(TIDString sCharacterVariationName, int targetID) // FUNCTION: SHH 0x105c5570
{
	ICharacter* pChar = m_owner;

	if (targetID > 0)
		pChar = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

	pChar->m_idsVariationName = sCharacterVariationName;
	if (pChar->m_idsVariationName.IsEmpty())
		pChar->m_idsVariationName = TIDStringLiteral("Default");

	return static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(pChar);
}






























bool scripting::TScriptCharacter::IMS_ReadyToUse(int& idIMS, bool& bAutoStarting, bool& bAlign, float& HorizontalDistToIMS, float& AngleToIMS, scripting::TScriptCharacter::ReplicatedControls& Controls, bool& bHasReq, bool& bHasFailedSeq, float FullSpeedDist, float FullSpeedAngle) // FUNCTION: SHH 0x105c5680
{
	idIMS = 0;
	bAutoStarting = false;
	bAlign = false;
	HorizontalDistToIMS = 0.0f;
	AngleToIMS = 0.0f;
	TArray<IMSChoice> dIMSChoice;
	for (unsigned int i = 0; i < (unsigned int)m_owner->m_dTouching.Length(); i++)
	{
		int id = m_owner->m_dTouching[i].objectId;
		IInteractiveMesh* pIMS = rtti_cast<IInteractiveMesh>(TGO::GetObject(id, false));
		if (pIMS)
		{
			IMSChoice choice;
			choice.pIMS = pIMS;
			choice.otherBoundIndex = m_owner->m_dTouching[i].otherBoundIndex;
			if (pIMS->ReadyToUse(m_owner, choice.bAutoStarting, choice.bAlign, choice.HorizontalDist, choice.Angle, choice.Controls, choice.bHasReq, choice.bHasFailSequence, FullSpeedDist, FullSpeedAngle))
			{
				dIMSChoice.Add(choice);
			}
		}
	}

	int BestChoice = -1;
	unsigned int ClosestInAngle = 9999;
	for (unsigned int i = 0; i < (unsigned int)dIMSChoice.Length(); i++)
	{
		if (dIMSChoice[i].Angle < ClosestInAngle)
		{
			BestChoice = i;
			ClosestInAngle = (unsigned int)dIMSChoice[i].Angle;
		}
	}

	if (BestChoice > -1)
	{
		idIMS = dIMSChoice[BestChoice].pIMS->GetID();
		bAutoStarting = dIMSChoice[BestChoice].bAutoStarting;
		bAlign = dIMSChoice[BestChoice].bAlign;
		HorizontalDistToIMS = dIMSChoice[BestChoice].HorizontalDist;
		AngleToIMS = dIMSChoice[BestChoice].Angle;
		Controls = dIMSChoice[BestChoice].Controls;
		bHasReq = dIMSChoice[BestChoice].bHasReq;
		bHasFailedSeq = dIMSChoice[BestChoice].bHasFailSequence;
		return true;
	}

	if (TGO::GetPlayer() == m_owner)
	{
		TInteractiveMeshManager* pMgr = TInteractiveMeshManager::GetSingleton();
		pMgr->UntriggerText(false);
	}
	return false;
}


bool scripting::TScriptCharacter::IMS_AttemptNav(int idIMS, bool& bAutoStarting, bool& bAlign, float& HorizontalDistToIMS, float& AngleToIMS, scripting::TScriptCharacter::ReplicatedControls& Controls, bool& bHasReq, bool& bHasFailSequence, float FullSpeedDist, float FullSpeedAngle) // FUNCTION: SHH 0x105c5a90
{
	bAutoStarting = false;
	bAlign = false;
	HorizontalDistToIMS = 0.0f;
	AngleToIMS = 0.0f;

	IInteractiveMesh* pIMS = rtti_cast<IInteractiveMesh>(TGO::GetObject(idIMS, false));
	if (!pIMS)
		return false;

	return pIMS->ReadyToUse(m_owner, bAutoStarting, bAlign, HorizontalDistToIMS, AngleToIMS, Controls, bHasReq, bHasFailSequence, FullSpeedDist, FullSpeedAngle);
}

void scripting::TScriptCharacter::IMS_ClearPath() // FUNCTION: SHH 0x105c5b30
{
	TArray<IDynamicMesh*> dDynamicMesh;
	TProximity prox(m_owner->Mtx_GetPosition(), m_owner->GetPrimaryBoundRadius() + 10.0, m_owner->GetPrimaryBoundHeight());
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dDynamicMesh), prox, IDynamicMesh::GetClassScriptDef(), false, (unsigned int)-1, false);
	for (unsigned int i = 0; i < dDynamicMesh.Length(); i++)
	{
		if (!dDynamicMesh[i]->m_bAllowBreak)
			dDynamicMesh[i]->Ghost();
	}
}

bool scripting::TScriptCharacter::IMS_Use(int idIMS, const char* attachment) // FUNCTION: SHH 0x105c5cb0
{
	IInteractiveMesh* pIMS = rtti_cast<IInteractiveMesh>(TGO::GetObject(idIMS, false));
	if (!pIMS)
		return false;

	if (attachment)
	{
		pIMS->m_automaticStartAttachment = TIDStringLiteral(attachment);
		pIMS->m_characterID = m_owner->GetID();
		return pIMS->AutomaticStartInteraction(false, false);
	}
	else
	{
		for (unsigned int i = 0; i < m_owner->m_dTouching.Length(); i++)
		{
			if (m_owner->m_dTouching[i].objectId == idIMS)
				return pIMS->StartInteraction(m_owner->GetID(), m_owner->m_dTouching[i].otherBoundIndex, -1, -1, false, false);
		}
	}

	return false;
}

void scripting::TScriptCharacter::IMS_Change(const char* StateName, const char* TypeName, bool bSurpressTriggers) // FUNCTION: SHH 0x105c5e30
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return;

	if (TypeName)
		pIMS->m_idsType = TIDStringLiteral(TypeName);

	pIMS->StopAllSounds();
	pIMS->m_idsState = TIDStringLiteral(StateName);
	pIMS->ResetMesh();
	pIMS->CreateBounds();
	pIMS->SetState(TIDStringLiteral(StateName), !bSurpressTriggers, false);
	pIMS->ResetState();
}

void scripting::TScriptCharacter::IMS_SwitchState(const char* StateName, const char* AttachmentName, bool bSurpressTriggers) // FUNCTION: SHH 0x105c5f70
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return;

	IMS_Change(StateName, NULL, bSurpressTriggers);
	pIMS->m_characterID = m_owner->GetID();
	pIMS->m_automaticStartAttachment = TIDStringLiteral(AttachmentName);
	pIMS->AutomaticStartInteraction(bSurpressTriggers, false);
}

void scripting::TScriptCharacter::IMS_MeshAnimation(const char* MeshAnimationName, bool bPlayBackward, int skip, int lowFrame, int highFrame, float speed, float tween, bool bSyncToCharacter, bool bLoopingIfNotSynced) // FUNCTION: SHH 0x105c6040
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return;

	pIMS->SetAnimation(TIDStringLiteral(MeshAnimationName), bPlayBackward, skip, lowFrame, highFrame, speed, tween, bSyncToCharacter, bLoopingIfNotSynced);
}

void scripting::TScriptCharacter::IMS_LinkedMeshAnimation(const char* MountName, bool bPlayBackward) // FUNCTION: SHH 0x105c6100
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (pIMS)
	{
		TIDString idsMountName(MountName);
		for (int i = 0; i < pIMS->m_dInternalLinkedMesh.Length(); i++)
		{
			if (pIMS->m_dInternalLinkedMesh[i].m_idsMountName == idsMountName)
			{
				pIMS->m_dInternalLinkedMesh[i].m_bPlayBackward = bPlayBackward;
				return;
			}
		}
	}
}

void scripting::TScriptCharacter::IMS_ClearIMS() // FUNCTION: SHH 0x105c6250 ?IMS_ClearIMS@TScriptCharacter@scripting@@QAEXXZ
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (unk1)
	{
		unk1->HandleRequirements();
		m_owner->Event_IMSEnd();
	}
}

bool scripting::TScriptCharacter::IMS_IsInGrappleOfCharacterInIMS(TIDString& idsIMSTypeName) // FUNCTION: SHH 0x105c62a0
{
	if (ICharacter* partner = m_scriptData->m_grappleManager->GetPartner(0))
	{
		if (partner->m_pInteractiveMesh)
		{
			idsIMSTypeName = partner->GetInteractiveMesh()->m_idsType;

			return true;
		}
	}

	return false;
}

bool scripting::TScriptCharacter::IMS_IsUsingIMS(int CharID) // FUNCTION: SHH 0x105c6300
{
	if (CharID == 0)
	{
		if (IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh())
			return true;
	}
	else if (CharID == -1)
	{

		ICharacter* pChar = L_Target();
		if (pChar)
		{
			if (IInteractiveMesh* pIMS = pChar->GetInteractiveMesh())
				return true;
		}
	}
	else
	{

		ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(CharID, false));
		if (pChar)
		{
			if (IInteractiveMesh* pIMS = pChar->GetInteractiveMesh())
				return true;
		}
	}


	return false;
}

void scripting::TScriptCharacter::IMS_SetInterruptionMode(int mode) // FUNCTION: SHH 0x105c63a0
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->SetInterruptionMode(mode);

}


void scripting::TScriptCharacter::IMS_Interrupt() // FUNCTION: SHH 0x105c63e0
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->Interrupt();

}


void scripting::TScriptCharacter::IMS_Interrupt(int mode) // FUNCTION: SHH 0x105c6410
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->Interrupt(mode);

}


void scripting::TScriptCharacter::IMS_ScriptOverride(bool bEnable) // FUNCTION: SHH 0x105c6450
{
	m_owner->m_bScriptOverride = bEnable;
}

void scripting::TScriptCharacter::IMS_NotifyCharacterTrans(const char* SequenceName) // FUNCTION: SHH 0x105c6470
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->NotifyCharacterTrans(SequenceName);

}


void scripting::TScriptCharacter::IMS_FinishIMS() // FUNCTION: SHH 0x105c64b0
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->Finish();

}


void scripting::TScriptCharacter::IMS_SetScrollingUVRate(float xRate, float yRate, int channel) // FUNCTION: SHH 0x105c64e0
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->SetScrollingUVRate(xRate, yRate, channel);

}


void scripting::TScriptCharacter::IMS_SetScrollingUV(float x, float y, int channel) // FUNCTION: SHH 0x105c6520
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->SetScrollingUV(x, y, channel);

}


void scripting::TScriptCharacter::IMS_StopAllScrollingUVs() // FUNCTION: SHH 0x105c6560
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->StopAllScrollingUVs();

}


void scripting::TScriptCharacter::IMS_ResetAllUVs() // FUNCTION: SHH 0x105c6590
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->ResetAllUVs();

}


TIDString scripting::TScriptCharacter::IMS_MeshName() // FUNCTION: SHH 0x105c65c0
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return TIDString();

	return TIDString(pIMS->mesh.m_file.GetFile(REMOVE_EXT));
}

TIDString scripting::TScriptCharacter::IMS_TypeName() // FUNCTION: SHH 0x105c6630
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return TIDString();

	return pIMS->m_pType->m_idsTypeName;
}

TIDString scripting::TScriptCharacter::IMS_StateName() // FUNCTION: SHH 0x105c66a0
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return TIDString();

	return pIMS->m_pState->m_idsStateName;
}

TIDString scripting::TScriptCharacter::IMS_AttachmentName() // FUNCTION: SHH 0x105c6710
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return TIDString();

	return pIMS->m_pMeshAttachment->GetName();
}

bool scripting::TScriptCharacter::IMS_IsProfile(const char* profileName) // FUNCTION: SHH 0x105c6780
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return false;

	TIDString ProfileName = TIDStringLiteral(profileName);
	return pIMS->IsProfile(ProfileName);
}

void scripting::TScriptCharacter::IMS_EnableCharacter(bool bEnable) // FUNCTION: SHH 0x105c6820
{
	TInteractiveMeshManager::GetSingleton()->EnableCharacter(m_owner->GetID(), bEnable);
}

bool scripting::TScriptCharacter::IMS_IsCharacterDisabled() // FUNCTION: SHH 0x105c6860
{
	return TInteractiveMeshManager::GetSingleton()->IsCharacterDisabled(m_owner->GetID());
}

void scripting::TScriptCharacter::IMS_Activate() // FUNCTION: SHH 0x105c6890
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->Activate();
}


void scripting::TScriptCharacter::IMS_Deactivate() // FUNCTION: SHH 0x105c68d0
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->Deactivate();
}


void scripting::TScriptCharacter::IMS_StopStateSounds() // FUNCTION: SHH 0x105c6910
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopStateSounds();
}


void scripting::TScriptCharacter::IMS_StopAttachmentSounds() // FUNCTION: SHH 0x105c6950
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAttachmentSounds();
}


void scripting::TScriptCharacter::IMS_StopLinkedMeshSounds() // FUNCTION: SHH 0x105c6990
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopLinkedMeshSounds();
}


void scripting::TScriptCharacter::IMS_StopChangeStateSounds() // FUNCTION: SHH 0x105c69d0
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopChangeStateSounds();
}


void scripting::TScriptCharacter::IMS_StopAllSounds() // FUNCTION: SHH 0x105c6a10
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAllSounds();
}



void scripting::TScriptCharacter::IMS_StopStateFX() // FUNCTION: SHH 0x105c6a50
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopStateFX();
}


void scripting::TScriptCharacter::IMS_StopAttachmentFX() // FUNCTION: SHH 0x105c6a90
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAttachmentFX();
}


void scripting::TScriptCharacter::IMS_StopLinkedMeshFX() // FUNCTION: SHH 0x105c6ad0
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopLinkedMeshFX();
}


void scripting::TScriptCharacter::IMS_StopChangeStateFX() // FUNCTION: SHH 0x105c6b10
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopChangeStateFX();
}


void scripting::TScriptCharacter::IMS_StopAllFX() // FUNCTION: SHH 0x105c6b50
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAllFX();
}


void scripting::TScriptCharacter::IMS_StopStateChunks() // FUNCTION: SHH 0x105c6b90
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopStateChunks();
}


void scripting::TScriptCharacter::IMS_StopAttachmentChunks() // FUNCTION: SHH 0x105c6bd0
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAttachmentChunks();
}


void scripting::TScriptCharacter::IMS_StopLinkedMeshChunks() // FUNCTION: SHH 0x105c6c10
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopLinkedMeshChunks();
}


void scripting::TScriptCharacter::IMS_StopChangeStateChunks() // FUNCTION: SHH 0x105c6c50
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopChangeStateChunks();
}


void scripting::TScriptCharacter::IMS_StopAllChunks() // FUNCTION: SHH 0x105c6c90
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAllChunks();
}


int scripting::TScriptCharacter::IMS_GetEquipEventPickupID() // FUNCTION: SHH 0x105c6cd0
{
	if (m_owner->GetInteractiveMesh())
		return m_owner->GetInteractiveMesh()->m_heldItemID;
	else if (m_owner->GetLastInteractiveMesh())
		return m_owner->GetLastInteractiveMesh()->m_heldItemID;

	return -1;
}

void scripting::TScriptCharacter::IMS_EnablePhysics(bool bEnable) // FUNCTION: SHH 0x105c6d40
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->ActivatePhysics(bEnable);
}


void scripting::TScriptCharacter::IMS_Ghost(bool bEnable) // FUNCTION: SHH 0x105c6d80
{
	if (m_owner->GetInteractiveMesh())
	{
		if (bEnable)
			m_owner->GetInteractiveMesh()->Ghost();
		else
			m_owner->GetInteractiveMesh()->UnGhost();
	}
}

void scripting::TScriptCharacter::IMS_GhostLinkedMesh(const char* MountName, bool bGhost) // FUNCTION: SHH 0x105c6e00
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (pIMS)
	{
		TIDString idsMountName(MountName);
		for (int i = 0; i < pIMS->m_dLinkedMeshMap.Length(); i++)
		{
			if (pIMS->m_dLinkedMeshMap[i].m_idsMountName == idsMountName)
			{
				if (pIMS->m_dLinkedMeshMap[i].m_pIMesh)
				{
					if (bGhost)
						pIMS->m_dLinkedMeshMap[i].m_pIMesh->Ghost();
					else
						pIMS->m_dLinkedMeshMap[i].m_pIMesh->UnGhost();
					return;
				}
			}
		}
	}
}

void scripting::TScriptCharacter::AHO_StopAlignment() // FUNCTION: SHH 0x105c6ff0 ?AHO_StopAlignment@TScriptCharacter@scripting@@QAEXXZ
{
	if (m_owner->m_pMesh->IsAHOActive())
		m_owner->m_pMesh->StopPositioningUsingAHO();
}

// FUNCTION: SHH 0x105c79f0 ??1?$TArray@UIMSChoice@scripting@@@@UAE@XZ
template TArray<scripting::IMSChoice>::~TArray();
// FUNCTION: SHH 0x105c7b00 ?OnHeapSwitch@?$TArray@UIMSChoice@scripting@@@@UAEXXZ
template void TArray<scripting::IMSChoice>::OnHeapSwitch();
// FUNCTION: SHH 0x105c7b40 ?OnHeapReset@?$TArray@UIMSChoice@scripting@@@@UAEXXZ
template void TArray<scripting::IMSChoice>::OnHeapReset();
// FUNCTION: SHH 0x105c7c20 ?Add@?$TArray@UIMSChoice@scripting@@@@QAEHABUIMSChoice@scripting@@@Z
template int TArray<scripting::IMSChoice>::Add(scripting::IMSChoice const&);
// FUNCTION: SHH 0x105c7d70 ??0?$TArray@PAUIDynamicMesh@@@@QAE@XZ
template TArray<IDynamicMesh*>::TArray();
// FUNCTION: SHH 0x105c7df0 ??1?$TArray@PAUIDynamicMesh@@@@UAE@XZ
template TArray<IDynamicMesh*>::~TArray();
// FUNCTION: SHH 0x105c7ee0 ?OnHeapSwitch@?$TArray@PAUIDynamicMesh@@@@UAEXXZ
template void TArray<IDynamicMesh*>::OnHeapSwitch();
// FUNCTION: SHH 0x105c7f20 ?OnHeapReset@?$TArray@PAUIDynamicMesh@@@@UAEXXZ
template void TArray<IDynamicMesh*>::OnHeapReset();
// FUNCTION: SHH 0x105c7fe0 ??_E?$TArray@UIMSChoice@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105c8020 ??_G?$TArray@PAUIDynamicMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105c8060 ?At@?$TArray@UIMSChoice@scripting@@@@QAEAAUIMSChoice@scripting@@H@Z
template scripting::IMSChoice& TArray<scripting::IMSChoice>::At(int);
// FUNCTION: SHH 0x105c8150 ?Expand@?$TArray@UIMSChoice@scripting@@@@AAEXH@Z
template void TArray<scripting::IMSChoice>::Expand(int);
// FUNCTION: SHH 0x105c81f0 ?MoveToNewBuffer@?$TArray@UIMSChoice@scripting@@@@AAEXXZ
template void TArray<scripting::IMSChoice>::MoveToNewBuffer();
// FUNCTION: SHH 0x105c82d0 ?At@?$TArray@PAUIDynamicMesh@@@@QAEAAPAUIDynamicMesh@@H@Z
template IDynamicMesh*& TArray<IDynamicMesh*>::At(int);
// FUNCTION: SHH 0x105c83c0 ?SetAllocLength@?$TArray@UIMSChoice@scripting@@@@QAEXH@Z
template void TArray<scripting::IMSChoice>::SetAllocLength(int);
// FUNCTION: SHH 0x105c85f0 ?Allocate@?$TArray@UIMSChoice@scripting@@@@CAPAUIMSChoice@scripting@@H@Z
template scripting::IMSChoice* TArray<scripting::IMSChoice>::Allocate(int);
// FUNCTION: SHH 0x105c8640 ?Erase@?$TArray@UIMSChoice@scripting@@@@QAEXPAUIMSChoice@scripting@@0@Z
template void TArray<scripting::IMSChoice>::Erase(scripting::IMSChoice*, scripting::IMSChoice*);
