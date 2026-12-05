#include "WpnComEquip.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdAssert.h"
#include "ICharacter.h"
#include "../../GMesh/GMAttachment.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"






















TWeaponComponentEquip::TWeaponComponentEquip() : m_handedness(0), m_CharacterLocked(false), m_MainHandAttachment(0), m_UseSecondary(false), m_bHeldPositionUpdated(false) // FUNCTION: SHH 0x1045cb90
{
}

TWeaponComponentEquip::~TWeaponComponentEquip() // FUNCTION: SHH 0x1045cbe0
{
}




bool TWeaponComponentEquip::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045cc00
{
	if (actionToFulfill == WEAPON_ACTION_EQUIP)
	{
		if (GetOwner()->m_currentState != WEAPONSTATE_READY && GetOwner()->m_currentState != WEAPONSTATE_EXIST)
		{
			Log(TString("Weapon wasn't busy"));
			return false;
		}











		SetInUse(true);
		GetOwner()->ChangeState(WEAPONSTATE_READY);
		GetOwner()->SetHandedness(m_handedness);






		ASSERTMSG(GetOwner()->Owner(), "Can't detect owner.");

		if (!GetOwner()->m_cinematicAttachmentPoint.IsEmpty())
		{
			GetOwner()->Attach(GetOwner()->m_cinematicAttachmentPoint, TIDString());
		}
		else if (GetOwner()->m_bUseWearAttachment)
		{
			const TGMAttachment* objectAttachment = GetOwner()->Attachment_Get(GetOwner()->m_wearAttachmentPoint, true);

			ASSERTMSG(objectAttachment, "Could not find the attachment on this object.");


			const TGMAttachment* ownerAttachment = GetOwner()->Owner()->Attachment_Get(GetOwner()->m_wearAttachmentPoint, true);
			ASSERTMSG(ownerAttachment, "Could not find the attachment on this character.");


			GetOwner()->Attach(GetOwner()->m_wearAttachmentPoint, GetOwner()->m_wearAttachmentPoint);
		}
		else
		{
			static TIDString s_strRH = TIDStringLiteral("Att-RH");
			static TIDString s_strLH = TIDStringLiteral("Att-LH");
			switch (GetOwner()->GetHand())
			{
			case 2:
				{
					TIDString name1 = s_strRH;
					TIDString name2 = s_strLH;
					GetOwner()->SetAttachment(GetOwner()->Owner()->Attachment_Get(name1, true));
					GetOwner()->SetAttachment2(GetOwner()->Owner()->Attachment_Get(name2, true));





					TGMAttachment* grabAttachment = GetOwner()->Attachment_Get(name1, true);
					ASSERTMSG(grabAttachment, "Unable to find attachment point on pickup to hold this object.");


					TGMAttachment* grabAttachment2 = GetOwner()->Attachment_Get(name2, true);
					ASSERTMSG(grabAttachment2, "Unable to find attachment point on pickup to hold this object.");
				}
				break;
			case 1:
				{
					TIDString name = s_strRH;
					GetOwner()->Attach(name, name);
				}
				break;
			case 0:
				{
					TIDString name = s_strLH;
					GetOwner()->Attach(name, name);
				}
				break;
			case 3:
				{
					static TIDString s_strAux1 = TIDStringLiteral("Att-AUX1");
					GetOwner()->Attach(s_strAux1, s_strAux1);
				}
				break;
			case 4:
				{
					static TIDString s_strAux2 = TIDStringLiteral("Att-AUX2");
					GetOwner()->Attach(s_strAux2, s_strAux2);
				}
				break;
			}
		}





		UpdateHeldPosition();
		GetOwner()->BeginAction(WEAPON_ACTION_DEBUG_CLIP_INFO, 0);
		return true;
	}
	else if (actionToFulfill == WEAPON_ACTION_UPDATEHOLD)
	{
		if (actionData)
		{
			TMatrix4* pMtx = static_cast<TMatrix4*>(actionData);
			if (pMtx)
			{
				*pMtx = UpdateHeldPosition();
			}
		}
		return true;
	}





	return true;
}


bool TWeaponComponentEquip::EndAction(const int actionToFinish) // FUNCTION: SHH 0x1045d920
{
	if (actionToFinish == WEAPON_ACTION_EQUIP)
	{
		if (GetInUse())
		{
			SetInUse(false);
			GetOwner()->EndAction(WEAPON_ACTION_DEBUG_CLIP_INFO);
		}
		return true;
	}
	else if (actionToFinish == WEAPON_ACTION_PICKUP)
	{
		if (GetInUse())
		{
			SetInUse(false);
			GetOwner()->EndAction(WEAPON_ACTION_DEBUG_CLIP_INFO);
		}
	}
	return true;
}


void TWeaponComponentEquip::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1045d9c0
{
	bool inUse = GetInUse();
	if (!inUse)
		IWeapon* pOwner = GetOwner(); // NOTE: The PC bump handler reads the owner without using the result.

}


bool TWeaponComponentEquip::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045d9f0
{
	if (actionToFulfill == WEAPON_ACTION_EQUIP)
		return true;
	return false;

}


bool TWeaponComponentEquip::Init(IWeapon* owner) // FUNCTION: SHH 0x1045da10
{
	TWeaponComponentBase::Init(owner);
	owner->SetHandedness(m_handedness);
	if (GetOwner()->Attachment_GetIndex(TIDString("ATT_PrimaryHand")) == -1)
	{
		m_MainHandAttachment = GetOwner()->Attachment_Add(TIDString("ATT_PrimaryHand"), GetOwner()->Mtx_GetWorld());
	}
	else
	{
		m_MainHandAttachment = GetOwner()->Attachment_Get(TIDString("ATT_PrimaryHand"), true);
	}
	return true;









}

void TWeaponComponentEquip::InitInLevel() // FUNCTION: SHH 0x1045db70
{
}

bool TWeaponComponentEquip::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x1045db80
{
	return false;
}

bool TWeaponComponentEquip::ReInitialize() // FUNCTION: SHH 0x1045db90
{
	return true;
}

bool TWeaponComponentEquip::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1045dba0
{
	return true;

}

void TWeaponComponentEquip::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1045dbb0
{
	if (GetInUse() && !m_bHeldPositionUpdated)
		UpdateHeldPosition();

	m_bHeldPositionUpdated = false;


}

TMatrix4 TWeaponComponentEquip::UpdateHeldPosition() // FUNCTION: SHH 0x1045dc00
{
	m_bHeldPositionUpdated = true;
	TMatrix4 tmReturn(GetOwner()->Mtx_GetWorld());
	IObject* pOwner = GetOwner()->Owner();
	if (!pOwner)
	{
		GetOwner()->BeDropped();
	}
	ICharacter* pChar = GetOwner()->CharacterOwner();
	if (GetOwner()->IsHeld() && pChar)
	{
		int boneIndex = -1; // NOTE: The original initializes boneIndex before the switch and uses a separate local for Skel_GetBoneIndex.
		TIDString boneName;
		switch (GetOwner()->GetHand())
		{
		case 1:
			boneName = pChar->GetRightWeaponAttachment().IsEmpty() ? TIDStringLiteral("Attachment_R") : pChar->GetRightWeaponAttachment();
			break;
		case 0:
			boneName = pChar->GetLeftWeaponAttachment().IsEmpty() ? TIDStringLiteral("Attachment_L") : pChar->GetLeftWeaponAttachment();
			break;
		default:
			Abort(TErrorString("???"));
			break;
		}
		bool found = false;
		TMatrix4 attachmentWorld;
		int idx = TAnimationAPI::Skel_GetBoneIndex(pChar->m_pMesh->GetSkelInst(), boneName);
		if (idx != -1)
		{
			attachmentWorld = TAnimationAPI::Skel_GetWorldMatrices(pChar->m_pMesh->GetSkelInst())[idx];
			found = true;
		}
		if (found && !m_MainHandAttachment)
		{
			attachmentWorld.Normalize();
			GetOwner()->Mtx_SetWorld(attachmentWorld, true);
			return attachmentWorld;
		}
		else
		{
			tmReturn = attachmentWorld;
		}
	}
	if (m_MainHandAttachment)
	{
		TMatrix4 attachmentMat = m_MainHandAttachment->GetOffsetInverse();
		tmReturn = attachmentMat * tmReturn;
		tmReturn.Normalize();
		GetOwner()->Mtx_SetWorld(tmReturn, true);
	}
	return tmReturn;











}





void TWeaponComponentEquip::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1045e3f0
{
}


void TWeaponComponentEquip::WeaponStateExiting() // FUNCTION: SHH 0x1045e400
{
	bool inUse = GetInUse();
	if (inUse == true)
		IWeapon* pOwner = GetOwner(); // NOTE: The PC state-exit handler reads the owner without using the result.


}


void TWeaponComponentEquip::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045e430
{
	f.XML_Attr("Handedness", m_handedness);
	f.XML_Attr("LockCharacter", m_CharacterLocked);
}
// FUNCTION: SHH 0x1045ec20 ?GetRightWeaponAttachment@ICharacter@@QAE?AUTIDString@@XZ
// FUNCTION: SHH 0x1045ecc0 ?GetLeftWeaponAttachment@ICharacter@@QAE?AUTIDString@@XZ
