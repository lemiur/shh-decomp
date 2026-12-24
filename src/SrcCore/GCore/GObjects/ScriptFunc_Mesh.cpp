#include "RenderAPI.h"
#include "XMLHeader.h"
#include "ScriptFunc_Mesh.h"
#include "StdDynArray.hpp"
#include "IInteractiveMesh.h"
#include "ICharacter.h"
#include "TMeshInfo.h"
struct IDynamicMesh;
#include "../../GMesh/GMAnimMeshAHO.h"
#include "Geometry/rndModel.h"
#include "GCharGrappling.h"
#include "CharScriptImplement.h"
#undef GetObject
#include "GO.h"
#include "../../GMesh/GMAttachment.h"
static const int SCRIPT_INTERP_ALPHA = 0;
static const int SCRIPT_INTERP_DIFFUSE = 1;
#include "IDynamicMesh.h"













// Hides a named mesh part of the character's variation. Without a variation it does nothing.
void scripting::TScriptCharacter::Mesh_Hide(const char* name) // FUNCTION: SHH 0x105c4d90
{










	if (ICharacterVariationManager* pCharVarMan = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton()))
		pCharVarMan->TurnPartOff(m_owner, TIDStringLiteral(name));
}

// Shows a named part of the character's mesh that Mesh_Hide() has hidden.
void scripting::TScriptCharacter::Mesh_Show(const char* name) // FUNCTION: SHH 0x105c4e30
{










	if (ICharacterVariationManager* pCharVarMan = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton()))
		pCharVarMan->TurnPartOn(m_owner, TIDStringLiteral(name));
}
// Scales the character, at once or gradually over the given number of ticks.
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
// Has no effect: TRndModel::SetMaterialVisibility() is empty.
void scripting::TScriptCharacter::Mesh_HideMaterial(const char* name) // FUNCTION: SHH 0x105c4f40
{
	m_owner->m_pMesh->m_pModel->SetMaterialVisibility(TIDString(name), false);
}
// Has no effect, like Mesh_HideMaterial().
void scripting::TScriptCharacter::Mesh_ShowMaterial(const char* name) // FUNCTION: SHH 0x105c4fc0
{
	m_owner->m_pMesh->m_pModel->SetMaterialVisibility(TIDString(name), true);
}
// Fades the character to an opacity, at once or over the given number of ticks. Always returns true.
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
// Sets a target for the character's script diffuse colour, which nothing uses for drawing. Always returns true.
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
// Returns true if the character uses the mesh with this name.
bool scripting::TScriptCharacter::Mesh_Named(const char* name) // FUNCTION: SHH 0x105c5250
{
	return m_owner->IsMeshNamed(name);
}
// Returns the number of the mesh that was chosen for the character.
int scripting::TScriptCharacter::Mesh_Index() // FUNCTION: SHH 0x105c52b0
{
	return m_owner->m_MeshIdentifier;
}
// Makes a named part of the character's mesh be drawn. Returns false if there is no such part.
bool scripting::TScriptCharacter::Mesh_RenderLink(const TIDString& name) // FUNCTION: SHH 0x105c52d0
{
	TResource<TRndModel> pIF = m_owner->m_pMesh->m_pModel;
	unsigned short idx;

	if (!pIF->GetMesh(name, idx))
		return false;

	pIF->RenderMeshLink(m_owner->m_pMesh->m_baseMesh, idx);
	return true;
}
// Stops a named part of the character's mesh from being drawn. Returns false if there is no such part.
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



// Returns the name of the character variation used by this character, or by the target if its ID is above 0.
TIDString scripting::TScriptCharacter::GetCharacterVariationName(int targetID) // FUNCTION: SHH 0x105c5500
{
	ICharacter* pChar = m_owner;

	if (targetID > 0)
		pChar = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

	return pChar->m_idsVariationName;
}
// Applies a character variation by name to this character or the target. An empty name means "Default".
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



























// Finds the interactive mesh (IMS) that the character can use now. Of those it is touching, the one that needs
// the smallest turn wins, and the outputs describe how to reach it. If there is none, the player's prompt text
// is removed.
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

// Checks whether the character can use the given interactive mesh now and outputs how to reach it.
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
// Hides the dynamic meshes close around the character that are not allowed to break.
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
// Starts using an interactive mesh, at the named attachment or, without a name, where the character touches it.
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
// Changes the state, and optionally the type, of the interactive mesh in use and rebuilds it.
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
// Changes the state of the interactive mesh in use and starts using it again at the given attachment.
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
// Plays an animation on the interactive mesh that the character is using.
void scripting::TScriptCharacter::IMS_MeshAnimation(const char* MeshAnimationName, bool bPlayBackward, int skip, int lowFrame, int highFrame, float speed, float tween, bool bSyncToCharacter, bool bLoopingIfNotSynced) // FUNCTION: SHH 0x105c6040
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return;

	pIMS->SetAnimation(TIDStringLiteral(MeshAnimationName), bPlayBackward, skip, lowFrame, highFrame, speed, tween, bSyncToCharacter, bLoopingIfNotSynced);
}
// Sets whether a linked mesh of the interactive mesh in use plays its animation backwards.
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
// Ends the use of an interactive mesh, applies its item requirements and runs the "IMS_End" script.
void scripting::TScriptCharacter::IMS_ClearIMS() // FUNCTION: SHH 0x105c6250 ?IMS_ClearIMS@TScriptCharacter@scripting@@QAEXXZ
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (unk1)
	{
		unk1->HandleRequirements();
		m_owner->Event_IMSEnd();
	}
}
// Returns true if the grapple partner is using an interactive mesh, and outputs that mesh's type name.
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
// Returns true if a character is using an interactive mesh: this one (0), its target (-1) or another by ID.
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
// Selects how the mesh in use reacts to an interruption: 0 rewinds its animation, 1 finishes it, 2 stops it.
void scripting::TScriptCharacter::IMS_SetInterruptionMode(int mode) // FUNCTION: SHH 0x105c63a0
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->SetInterruptionMode(mode);

}

// Interrupts the character's use of an interactive mesh.
void scripting::TScriptCharacter::IMS_Interrupt() // FUNCTION: SHH 0x105c63e0
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->Interrupt();

}

// Interrupts the character's use of an interactive mesh, with the given interruption mode.
void scripting::TScriptCharacter::IMS_Interrupt(int mode) // FUNCTION: SHH 0x105c6410
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->Interrupt(mode);

}

// Tells an interactive mesh that has just run a check script whether its condition was met.
void scripting::TScriptCharacter::IMS_ScriptOverride(bool bEnable) // FUNCTION: SHH 0x105c6450
{
	m_owner->m_bScriptOverride = bEnable;
}
// Tells the interactive mesh in use that the character has changed to another sequence.
void scripting::TScriptCharacter::IMS_NotifyCharacterTrans(const char* SequenceName) // FUNCTION: SHH 0x105c6470
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->NotifyCharacterTrans(SequenceName);

}

// Makes the interactive mesh in use forget the character's sequence, so that it can finish.
void scripting::TScriptCharacter::IMS_FinishIMS() // FUNCTION: SHH 0x105c64b0
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->Finish();

}

// Sets how fast one texture channel of the interactive mesh in use scrolls.
void scripting::TScriptCharacter::IMS_SetScrollingUVRate(float xRate, float yRate, int channel) // FUNCTION: SHH 0x105c64e0
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->SetScrollingUVRate(xRate, yRate, channel);

}

// Sets the texture offset of one channel of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_SetScrollingUV(float x, float y, int channel) // FUNCTION: SHH 0x105c6520
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->SetScrollingUV(x, y, channel);

}

// Stops the scrolling on all texture channels of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopAllScrollingUVs() // FUNCTION: SHH 0x105c6560
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->StopAllScrollingUVs();

}

// Sets the texture offsets of the interactive mesh in use back to 0 on all channels.
void scripting::TScriptCharacter::IMS_ResetAllUVs() // FUNCTION: SHH 0x105c6590
{
	IInteractiveMesh* unk1 = m_owner->GetInteractiveMesh();
	if (!unk1) return;
	unk1->ResetAllUVs();

}

// Returns the mesh file name, without extension, of the interactive mesh in use, or an empty name.
TIDString scripting::TScriptCharacter::IMS_MeshName() // FUNCTION: SHH 0x105c65c0
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return TIDString();

	return TIDString(pIMS->mesh.m_file.GetFile(REMOVE_EXT));
}
// Returns the type name of the interactive mesh in use, or an empty name.
TIDString scripting::TScriptCharacter::IMS_TypeName() // FUNCTION: SHH 0x105c6630
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return TIDString();

	return pIMS->m_pType->m_idsTypeName;
}
// Returns the state name of the interactive mesh in use, or an empty name.
TIDString scripting::TScriptCharacter::IMS_StateName() // FUNCTION: SHH 0x105c66a0
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return TIDString();

	return pIMS->m_pState->m_idsStateName;
}
// Returns the name of the attachment at which the mesh is being used, or an empty name.
TIDString scripting::TScriptCharacter::IMS_AttachmentName() // FUNCTION: SHH 0x105c6710
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return TIDString();

	return pIMS->m_pMeshAttachment->GetName();
}
// Returns true if the interactive mesh in use has the given profile.
bool scripting::TScriptCharacter::IMS_IsProfile(const char* profileName) // FUNCTION: SHH 0x105c6780
{
	IInteractiveMesh* pIMS = m_owner->GetInteractiveMesh();
	if (!pIMS)
		return false;

	TIDString ProfileName = TIDStringLiteral(profileName);
	return pIMS->IsProfile(ProfileName);
}
// Allows or forbids the character to use interactive meshes.
void scripting::TScriptCharacter::IMS_EnableCharacter(bool bEnable) // FUNCTION: SHH 0x105c6820
{
	TInteractiveMeshManager::GetSingleton()->EnableCharacter(m_owner->GetID(), bEnable);
}
// Returns true if the character is not allowed to use interactive meshes.
bool scripting::TScriptCharacter::IMS_IsCharacterDisabled() // FUNCTION: SHH 0x105c6860
{
	return TInteractiveMeshManager::GetSingleton()->IsCharacterDisabled(m_owner->GetID());
}
// Makes the interactive mesh in use active again after IMS_Deactivate().
void scripting::TScriptCharacter::IMS_Activate() // FUNCTION: SHH 0x105c6890
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->Activate();
}

// Makes the interactive mesh in use inactive, which also stops its sounds.
void scripting::TScriptCharacter::IMS_Deactivate() // FUNCTION: SHH 0x105c68d0
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->Deactivate();
}

// Stops the sounds that belong to the current state of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopStateSounds() // FUNCTION: SHH 0x105c6910
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopStateSounds();
}

// Stops the sounds that belong to the attachment of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopAttachmentSounds() // FUNCTION: SHH 0x105c6950
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAttachmentSounds();
}

// Stops the sounds that belong to the linked meshes of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopLinkedMeshSounds() // FUNCTION: SHH 0x105c6990
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopLinkedMeshSounds();
}

// Stops the sounds that the interactive mesh in use plays for a change of state.
void scripting::TScriptCharacter::IMS_StopChangeStateSounds() // FUNCTION: SHH 0x105c69d0
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopChangeStateSounds();
}

// Stops every sound of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopAllSounds() // FUNCTION: SHH 0x105c6a10
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAllSounds();
}


// Stops the effects that belong to the current state of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopStateFX() // FUNCTION: SHH 0x105c6a50
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopStateFX();
}

// Stops the effects that belong to the attachment of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopAttachmentFX() // FUNCTION: SHH 0x105c6a90
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAttachmentFX();
}

// Stops the effects that belong to the linked meshes of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopLinkedMeshFX() // FUNCTION: SHH 0x105c6ad0
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopLinkedMeshFX();
}

// Stops the effects that the interactive mesh in use plays for a change of state.
void scripting::TScriptCharacter::IMS_StopChangeStateFX() // FUNCTION: SHH 0x105c6b10
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopChangeStateFX();
}

// Stops every effect of the interactive mesh in use.
void scripting::TScriptCharacter::IMS_StopAllFX() // FUNCTION: SHH 0x105c6b50
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAllFX();
}

// Has no effect: it should remove the chunks of the current state, but the mesh never records its chunks.
void scripting::TScriptCharacter::IMS_StopStateChunks() // FUNCTION: SHH 0x105c6b90
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopStateChunks();
}

// Has no effect: it should remove the chunks of the attachment, but the mesh never records its chunks.
void scripting::TScriptCharacter::IMS_StopAttachmentChunks() // FUNCTION: SHH 0x105c6bd0
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAttachmentChunks();
}

// Has no effect: it should remove the chunks of the linked meshes, but the mesh never records its chunks.
void scripting::TScriptCharacter::IMS_StopLinkedMeshChunks() // FUNCTION: SHH 0x105c6c10
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopLinkedMeshChunks();
}

// Has no effect: it should remove the chunks of a change of state, but the mesh never records its chunks.
void scripting::TScriptCharacter::IMS_StopChangeStateChunks() // FUNCTION: SHH 0x105c6c50
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopChangeStateChunks();
}

// Has no effect: it should remove all chunks of the mesh in use, but the mesh never records its chunks.
void scripting::TScriptCharacter::IMS_StopAllChunks() // FUNCTION: SHH 0x105c6c90
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->StopAllChunks();
}

// Returns the type ID of the item held for the interactive mesh in use, or the last one used, or -1.
int scripting::TScriptCharacter::IMS_GetEquipEventPickupID() // FUNCTION: SHH 0x105c6cd0
{
	if (m_owner->GetInteractiveMesh())
		return m_owner->GetInteractiveMesh()->m_heldItemID;
	else if (m_owner->GetLastInteractiveMesh())
		return m_owner->GetLastInteractiveMesh()->m_heldItemID;

	return -1;
}
// Lets physics move the interactive mesh in use, or returns it to its animation.
void scripting::TScriptCharacter::IMS_EnablePhysics(bool bEnable) // FUNCTION: SHH 0x105c6d40
{
	if (m_owner->GetInteractiveMesh()) m_owner->GetInteractiveMesh()->ActivatePhysics(bEnable);
}

// Hides or shows the interactive mesh in use.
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
// Hides or shows the mesh linked to the interactive mesh in use at the given mount.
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
// Stops moving the character into place with an animation helper object (AHO).
void scripting::TScriptCharacter::AHO_StopAlignment() // FUNCTION: SHH 0x105c6ff0 ?AHO_StopAlignment@TScriptCharacter@scripting@@QAEXXZ
{
	if (m_owner->m_pMesh->IsAHOActive())
		m_owner->m_pMesh->StopPositioningUsingAHO();
}

// FUNCTION: SHH 0x105c79f0 ??1?$TArray@UIMSChoice@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x105c7b00 ?OnHeapSwitch@?$TArray@UIMSChoice@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x105c7b40 ?OnHeapReset@?$TArray@UIMSChoice@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x105c7c20 ?Add@?$TArray@UIMSChoice@scripting@@@@QAEHABUIMSChoice@scripting@@@Z

// FUNCTION: SHH 0x105c7d70 ??0?$TArray@PAUIDynamicMesh@@@@QAE@XZ

// FUNCTION: SHH 0x105c7df0 ??1?$TArray@PAUIDynamicMesh@@@@UAE@XZ

// FUNCTION: SHH 0x105c7ee0 ?OnHeapSwitch@?$TArray@PAUIDynamicMesh@@@@UAEXXZ

// FUNCTION: SHH 0x105c7f20 ?OnHeapReset@?$TArray@PAUIDynamicMesh@@@@UAEXXZ

// FUNCTION: SHH 0x105c7fe0 ??_E?$TArray@UIMSChoice@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105c8020 ??_G?$TArray@PAUIDynamicMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105c8060 ?At@?$TArray@UIMSChoice@scripting@@@@QAEAAUIMSChoice@scripting@@H@Z

// FUNCTION: SHH 0x105c8150 ?Expand@?$TArray@UIMSChoice@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x105c81f0 ?MoveToNewBuffer@?$TArray@UIMSChoice@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x105c82d0 ?At@?$TArray@PAUIDynamicMesh@@@@QAEAAPAUIDynamicMesh@@H@Z

// FUNCTION: SHH 0x105c83c0 ?SetAllocLength@?$TArray@UIMSChoice@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x105c85f0 ?Allocate@?$TArray@UIMSChoice@scripting@@@@CAPAUIMSChoice@scripting@@H@Z

// FUNCTION: SHH 0x105c8640 ?Erase@?$TArray@UIMSChoice@scripting@@@@QAEXPAUIMSChoice@scripting@@0@Z

