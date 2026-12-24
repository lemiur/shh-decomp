#include "XMLHeader.h"
#include "WpnComAttach.h"
#include "StdAssert.h"
#include "../../GMesh/GMAttachment.h"

























// Starts with no object to hang on; the attach action names it later.
TWeaponComponentAttach::TWeaponComponentAttach() : m_pAttachTo(0) // FUNCTION: SHH 0x1045ac80
{
	SetType(WEAPON_COMPONENT_ATTACH);
	m_idsAttachPntName = TIDStringLiteral("[not attached]");
}
// Nothing to release; the object that the weapon hangs on is not owned.
TWeaponComponentAttach::~TWeaponComponentAttach() // FUNCTION: SHH 0x1045ad30
{
}

// The attach action fixes the weapon to an attachment point of another object, stops it and turns its collision
// off. The update-hold action moves it back to that point and returns its world matrix in actionData. Always
// returns true.
bool TWeaponComponentAttach::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045ad90
{
	if (actionToFulfill == WEAPON_ACTION_ATTACH)
	{
		TWeaponAttachMsg* pMsg = static_cast<TWeaponAttachMsg*>(actionData);
		m_pAttachTo = pMsg->m_pAttachTo;
		m_idsAttachPntName = pMsg->m_idsAttachPntName;
		SetInUse(true);
		UpdateHeldPosition();
		GetOwner()->SetVelocity(TVector(0.0f, 0.0f, 0.0f));
		GetOwner()->SetCollision(false, false, true, false);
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


// Ending the attach action lets go of the object, but doesn't turn the weapon's collision on again. Always
// returns true.
bool TWeaponComponentAttach::EndAction(const int actionToFinish) // FUNCTION: SHH 0x1045aed0
{
	if (actionToFinish == WEAPON_ACTION_ATTACH)
	{
		if (GetInUse())
		{
			m_pAttachTo = 0;
			m_idsAttachPntName = TIDStringLiteral("[not attached]");
			SetInUse(false);
		}
		return true;
	}
	return true; // NOTE: The original reports success for other actions as well.

}

// Does nothing; an attached weapon ignores bumps.
void TWeaponComponentAttach::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1045af70
{
}

// Returns true for equipping and for updating the held position, but not for attaching.
bool TWeaponComponentAttach::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045af80 // Verify generated code against retail.
{
	if (actionToFulfill == WEAPON_ACTION_EQUIP)
		return true;
	if (actionToFulfill == WEAPON_ACTION_UPDATEHOLD)
		return true;
	return false;


}

// Remembers the weapon that it can attach. Always returns true.
bool TWeaponComponentAttach::Init(IWeapon* owner) // FUNCTION: SHH 0x1045afb0 // Verify generated code against retail.
{
	TWeaponComponentBase::Init(owner);
	return true;



}
// Does nothing; the weapon is attached later, by an action.
void TWeaponComponentAttach::InitInLevel() // FUNCTION: SHH 0x1045afd0
{
}
// Has no answer to any question and always returns false.
bool TWeaponComponentAttach::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x1045afe0
{
	return false;
}
// Always returns true and keeps an existing attachment.
bool TWeaponComponentAttach::ReInitialize() // FUNCTION: SHH 0x1045aff0
{
	return true;
}
// Always returns true, but doesn't save what the weapon is attached to.
bool TWeaponComponentAttach::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1045b000
{
	return true;

}
// Keeps the weapon on its attachment point while it is attached.
void TWeaponComponentAttach::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1045b010
{
	if (GetInUse())
		UpdateHeldPosition();



}
// Moves the weapon to its attachment point and returns its matrix. A weapon without an owner is dropped.
TMatrix4 TWeaponComponentAttach::UpdateHeldPosition() // FUNCTION: SHH 0x1045b050
{
	TMatrix4 tmAdjustedForAttachment(GetOwner()->Mtx_GetWorld());
	IObject* pOwner = GetOwner()->Owner();
	if (!pOwner)
	{
		GetOwner()->BeDropped();
	}
	if (m_pAttachTo)
	{
		TMatrix4 mtx(true);
		const TGMAttachment* pAtt = m_pAttachTo->Attachment_Get(m_idsAttachPntName, false);


		ASSERTMSG(pAtt, TErrorString("Unable to find attachment point %s on pickup to hold this object.", m_idsAttachPntName.ToCharPtr()));
		if (pAtt)
		{
			mtx = pAtt->GetWorld();
			GetOwner()->Mtx_SetWorld(mtx, true);
			GetOwner()->SetVelocity(TVector(0.0f, 0.0f, 0.0f));
			GetOwner()->SetCollision(false, false, true, false);
		}
		tmAdjustedForAttachment = mtx;
	}
	return tmAdjustedForAttachment;
}










// Does nothing; the attachment doesn't depend on the weapon's state.
void TWeaponComponentAttach::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1045b330
{
}

// Does nothing; the attachment outlasts a change of state.
void TWeaponComponentAttach::WeaponStateExiting() // FUNCTION: SHH 0x1045b340
{
}

// Does nothing; the component has no settings.
void TWeaponComponentAttach::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045b350
{
}
