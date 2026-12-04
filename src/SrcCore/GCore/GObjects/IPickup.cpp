#include "IPickup.h"
#include "InstanceManager.h"
#include "TCapsuleDef.h"
#include "../GameInfoManager.h"
#include "../../GScriptCore/Scripting.h"
#include "StdTimer.h"
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GOTypes.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "CharacterInventory.h"
#include "TargetFinder.h"
#include "../../GMesh/GMMesh.h"
#include "IFXGroup.h"
#include "StdMathInclude.h"
#include "StdMemory.h"





























































































































































void AddTestMatrix(IPickup* pThis, const TMatrix4& target, float elapsedTime) // FUNCTION: SHH 0x1042c9a0
{
}
























































INSTANCE_IMPLEMENT(IPickup, IMesh) // FUNCTION: SHH 0x1042ca00 // FUNCTION: SHH 0x1042ca10 // FUNCTION: SHH 0x1042ca20 // FUNCTION: SHH 0x1042ca30 // FUNCTION: SHH 0x1042ca40









































IPickup::IPickup() // FUNCTION: SHH 0x1042ca80
	: m_pAttachment(0), m_pAttachment2(0), m_attachInv(true)
	, m_bHoldPosition(false), m_bFadingUp(true), m_fadeRate(1.0f), m_bLockPosition(false)
	, m_keyframedPhysics(false), m_pPickupAttackerSequence(0), m_pickupRule(0)
	, m_bCanEquip(true), m_bCanPack(true), m_bCanPickup(true), m_bCanNPCPickup(true)
	, m_bWearWhenPacked(false), m_pFXEvent(0), m_bUseWearAttachment(false), m_bIsUpgraded(false)
	, m_pUpgrade(0), m_pOldMesh(0), m_maxPack(0), m_bGhostedByInventory(false), m_handedness(0)
	, m_bDrop(true), m_bVisible(true), m_bWearAccessory(false), pReactionTable(0)
	, m_pTriggerWhenPickedUp(0), m_bTriggerWhenPickedUpOnlyOnce(true), m_bNoFadeUpUntilTweenComplete(false)
	, m_hSphereBound(-1), m_nSphereBoundIndex(-1), m_bPlayerCannotDrop(false)
	, m_bIgnoreCharacters(false), m_bSnapTween(false), m_bNoDamage(false), m_delayFadeTicks(0)
	, m_pInitToThisInventory(0), m_bSwitchHand(false), m_bInitIntoHand(false), m_bInitToPlayerInventory(false)
	, m_fTimeUntilPickupSoundTest(-1.0f), m_bWaitForTriggerToInitOwner(false), m_pickupID(-1)
	, m_bRootRelForced(false), m_pPickupRules(0), m_owner(0), m_bCharacterOwner(false)
{
	managerFlags |= MANAGERFLAG_UNK8;
	managerFlags |= MANAGERFLAG_UNK40;
	managerFlags |= 0x4000;
	m_timerGroup = TIMERCAT_SCRIPT;
	m_spinRotation.angle = 0.0f;
	m_fadePercent = 0.0f;
	m_alphaFadeWhenCharIsNear = false;
	m_AutoGenerateBounds = true;
	reactionTableName = "R_Weapon";
	m_moveMode = 1;
	m_nSetupMode = SETUPMODE_STOPONFIRSTBUMP;
	m_enableGravity = true;
	m_myClass = PHYSICS_CLASS_PICKUP;
	m_spinRotation.Set(TVector(0.0f, 1.0f, 0.0f), 0.0f);
}


















void IPickup::Object_Remove() // FUNCTION: SHH 0x1042d180
{
	if (m_pOldMesh)
	{
		m_pMesh = m_pOldMesh;
		m_pOldMesh = 0;
	}
	IMesh::Object_Remove();
}


void IPickup::Event_Grabbed(ICharacter* pOwner, bool bMessages) // FUNCTION: SHH 0x1042d1c0
{

}


bool IPickup::CountsForMaximum(IPickup* pPickup) // FUNCTION: SHH 0x1042d1d0 // Awaiting byte comparison for the virtual type query.
{
	return pPickup->IsTypeOf(GetTypeInfo());
}
































































bool IPickup::Condition(int type) // FUNCTION: SHH 0x1042d530
{
	ASSERTMSG(FALSE, "Condition is not understood.");
	return false;
}

bool IPickup::Sleep_AttemptToSleep() // FUNCTION: SHH 0x1042d5d0
{
	if (IsHeld())
		return false;

	if (!IObject::Sleep_AttemptToSleep())
		return false;

	if (mSoundCanPickup.IsPlaying())
		mSoundCanPickup.Stop();
	return true;
}





















































































































const GSound& IPickup::GetPickupSound() const // FUNCTION: SHH 0x1042db30
{
	return mSoundCanPickup;
}















bool IPickup::PlayPickupSound() // FUNCTION: SHH 0x1042dc90
{
	if (mSoundCanPickup.IsPlaying())
		mSoundCanPickup.Stop();
	return mSoundCanPickup.Play();
}

void IPickup::InitInLevel() // FUNCTION: SHH 0x1042dcd0
{
	IMesh::InitInLevel();
}


























void IPickup::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1042de50
{
	IMesh::StreamingCallbackLoad(pMasterResource, pThisInstance, pData);

	Mem_PushCategory("Stream_PickupLoad", MEMORYGROUP_PROGRAMMING);

	IPickup* pPickup = static_cast<IPickup*>(pThisInstance);
	if (pPickup && pPickup->m_pMesh)
		pPickup->m_pMesh->GetLocalBounds(0, pPickup->m_bbLocal);
	Mem_PopCategory("Stream_PickupLoad");
}

void IPickup::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1042ded0
{
	IMesh::Mtx_SetWorld(input, bUpdateRigidBodies);







}


int IPickup::Break() // FUNCTION: SHH 0x1042def0
{
	TGDamage damage;
	damage.damage = 100000.0f;
	TGO::Object_Damage(this, damage);
	return -1;
}

void IPickup::UpdateMeshFX(const TMatrix4& tmWorld) // FUNCTION: SHH 0x1042df30
{
	if (m_pFXEvent)
		m_pFXEvent->UpdatePosition(tmWorld.GetTranslation());
}



bool IPickup::SpawnParticleEventProcessor(const TIDString&, const TIDString& strAttachment) // FUNCTION: SHH 0x1042df60
{

	bool bSpawned = false;

	TFXHandle* pHandle = GetEventProcessor();
	if (pHandle)
	{
		IFXGroup* pGroup = pHandle->GetFXGroup();
		if (pGroup)
		{
			pGroup->Attach_Attachment(GetID(), strAttachment);
			bSpawned = true;
		}
	}
	return bSpawned;
}
bool IPickup::SetAnimation(TString, bool, float) // FUNCTION: SHH 0x1042dfc0
{





	return true;
}













































































































































































void IPickup::Trigger() // FUNCTION: SHH 0x1042eaf0
{
	if (Owner() && !m_cinematicAttachmentPoint.IsEmpty())
		BeDropped();
	else
	{
		m_bWaitForTriggerToInitOwner = false;
		IMesh::Trigger();
	}
}



bool IPickup::Faded() // FUNCTION: SHH 0x1042eb70 // Awaiting byte comparison for the fade-state branches.
{
	if (!m_bFadingUp)
		return true;
	else
		return false;
}

void IPickup::Event_Used() // FUNCTION: SHH 0x1042eba0
{

}

void IPickup::FadeUp(float rate, int delayTicks) // FUNCTION: SHH 0x1042ebb0
{
	m_delayFadeTicks = delayTicks;
	m_bFadingUp = true;
	if (rate <= 0.0f)
		SetFadePercent(0.0f);
	m_fadeRate = rate;
	ICharacter* pOwner = CharacterOwner();
	if (pOwner)
		pOwner->UpdateCarryRule(20, false);




}

void IPickup::FadeDown(float rate) // FUNCTION: SHH 0x1042ec40
{
	m_bFadingUp = false;
	if (rate <= 0.0f)
		SetFadePercent(1.0f);
	m_fadeRate = rate;
	ICharacter* pOwner = CharacterOwner();
	if (pOwner)
		pOwner->UpdateCarryRule(20, false);
}





void IPickup::SetFadePercent(float percent) // FUNCTION: SHH 0x1042ecc0
{
	float fPreviousPercent = m_fadePercent;
	m_fadePercent = percent;
	m_fadePercent = MathRange(m_fadePercent, 0.0f, 1.0f);
}




















































































































void IPickup::Event_NoRoomInInventory() // FUNCTION: SHH 0x1042f710
{
	Log("No room in inventory - add a UI message for your game or set m_maxPack to be 0 ( infinite pickups allowed ).");
}
































































































void IPickup::SetOwner(IObject* pObject) // FUNCTION: SHH 0x1042fb10
{
	if (!pObject)
	{
		m_owner = 0;
		m_bCharacterOwner = false;
	}
	else
	{
		m_owner = pObject->GetID();
		m_bCharacterOwner = rtti_cast<ICharacter>(pObject) != 0;
	}
}

int IPickup::GetPower() const // FUNCTION: SHH 0x1042fb80
{
	return 0;
}

int IPickup::GetHand() const // FUNCTION: SHH 0x1042fb90
{
	int hand = m_handedness;

	if (m_bSwitchHand)
	{
		if (hand == 0)
			hand = 1;
		else
			hand = 0;
	}

	return hand;
}

void IPickup::SpecialTickCases() // FUNCTION: SHH 0x1042fbd0
{

















}













































































































void IPickup::AlignToVelocity() // FUNCTION: SHH 0x104301c0
{
	TVector vVelocity = GetVelocity();
	vVelocity.y = 0.0f;
}


void IPickup::InitBounds() // FUNCTION: SHH 0x10430220
{
	IMesh::InitBounds();
}











































































































void IPickup::CapsuleScale(float scaleRadius, float scaleLength) // FUNCTION: SHH 0x10430240
{









}




































































































































































void IPickup::Event_MakeNoise(const TEventParams_Bump* pBumpParams) // FUNCTION: SHH 0x10430250
{
	IObject* pThrower = TGO::GetObject(m_dIgnoreObjects[0], false);
	if (pThrower)
		TGO::MakeNoise(pThrower, Mtx_GetPosition(), 1.0f, STIMTYPE_ObjectImpactSound, 0);
}























































































































void IPickup::Event_ChangeSector(const ISectorInfo* pNewSector, const ISectorInfo* pOldSector) // FUNCTION: SHH 0x10430520
{

}

void IPickup::Reset() // FUNCTION: SHH 0x10430530
{
	ASSERT(!Disabled());

	SetCollision(false, false, true, false);
}
























































































void IPickup::ClearAttackData() // FUNCTION: SHH 0x10430940 // Awaiting byte comparison for the attack data reset.
{
	m_pPickupAttackerSequence = 0;
	m_pickupAttackerLabel = "";
}







const char* IPickup::GetAttackSequenceName() // FUNCTION: SHH 0x10430a50
{
	return m_pPickupAttackerSequence->GetName();
}

ICharacter* IPickup::GetAttackOwningCharacter() const // FUNCTION: SHH 0x10430a70 // Awaiting byte comparison for the virtual owner lookup.
{
	ICharacter* pOwner = CharacterOwner();
	return pOwner;
}



























































TReactionTable* IPickup::UseReactionTable() // FUNCTION: SHH 0x10430e10
{
	return pReactionTable;
}





















void IPickup::AdjustStickPoint(ICharacter* pCharacter, TMatrix4& stickPoint) // FUNCTION: SHH 0x10430fa0
{
	TMatrix4 tmStickPoint(stickPoint);
	tmStickPoint.rl.Zero();
}








































































void IPickup::FireEvent(int style, const TVector& target) // FUNCTION: SHH 0x104315b0
{
	SetAttackerSequence(CharacterOwner());
	PlayFireFX(style);
}

void IPickup::FireEvent(int group, int mode, int style, const TVector& target) // FUNCTION: SHH 0x10431600
{
	SetAttackerSequence(CharacterOwner());
	PlayFireFX(style);
}

void IPickup::PlayFireFX(int style) // FUNCTION: SHH 0x10431650
{
	if (m_pFXEvent)
	{
		switch (style)
		{


		default:
			m_pFXEvent->ProcEvent(TFXEvent(PEM_TRIGGER));
			break;
		case 2:
			m_pFXEvent->ProcEvent(TFXEvent(PEM_THROW));
			break;
		}
	}
}

void IPickup::Event_Swing() // FUNCTION: SHH 0x104316c0
{
	if (m_pFXEvent)
	{
		m_pFXEvent->ProcEvent(TFXEvent(PEM_THROW));
	}
}

void IPickup::Event_Manipulate() // FUNCTION: SHH 0x10431700
{


}

void IPickup::Event_TakeOut() // FUNCTION: SHH 0x10431710
{


}

void IPickup::Event_PutAway() // FUNCTION: SHH 0x10431720
{


}


void IPickup::UnFire(const scripting::TSequence* pSequence, const TVector& target) // FUNCTION: SHH 0x10431730
{
	if (m_pFXEvent)
	{
		m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	}
}

int IPickup::GetCollisionHandle() // FUNCTION: SHH 0x10431770
{
	// The PC routine leaves its collision handle at the default.
	int handle = 0;
	return handle;
}







































bool IPickup::StickToWorld(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x104318a0
{
	return false;
}

bool IPickup::CanEquip() const // FUNCTION: SHH 0x104318b0
{
	return m_bCanEquip || IStandard->base.pIF->pDynamicParams->everythingEquipable;
}

bool IPickup::StraightToInventory(IPickup* pCurrentHeldItem) const // FUNCTION: SHH 0x10431900
{
	// NOTE: Retail returns false even with the everything-equipable option enabled.
	if (IStandard->base.pIF->pDynamicParams->everythingEquipable) return false;
	return false;
}

bool IPickup::IsHeld() const // FUNCTION: SHH 0x10431930
{
	bool bHeld = false;

	ICharacter* pOwner = CharacterOwner();
	if (pOwner && pOwner->Inventory())
	{
		TCharacterInventory* pInventory = pOwner->Inventory();
		IPickup* pHeldItem = pInventory->HeldItem();
		bHeld = (this == pHeldItem);
	}
	return bHeld;
}

void IPickup::Event_ComeToRest(IObject* pRestUponObject) // FUNCTION: SHH 0x104319a0
{

	IObject* pParent = 0;


	if (pRestUponObject && !Hier_IsChild(pRestUponObject))

		Hier_SetParent(pRestUponObject);



	if (m_pFXEvent)

		m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));

}

























void IPickup::Event_LoseParent(const TEventParams_LoseParent& params) // FUNCTION: SHH 0x10431b90
{
	if (params.m_pObject && params.m_pObject->GetID() == m_owner)
	{
		m_owner = 0;
		m_pAttachment = 0;
		m_pAttachment2 = 0;
	}
	if (m_moveMode != 1)
		IObject::Event_LoseParent(params);
}



































void IPickup::Event_PostPhysics(TEventParams_PostPhysics& physics) // FUNCTION: SHH 0x10431cc0
{
}


void IPickup::Event_BumpOther(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10431cd0
{
	if (Ignores(params.m_pTouched))
		return;


	IMesh* pMesh = rtti_cast<IMesh>(params.m_pTouched);


	if (pMesh)
		Event_BumpEnv(params, output);
}





void IPickup::GetCollisionResponseParams(const TEventParams_Bump& bumpParams, TCollisionResponseParams& aParams) // FUNCTION: SHH 0x10431d30
{
	aParams.vCenterOfMass = Mtx_GetWorld().rl;
	aParams.vCollisionPoint = Mtx_GetWorld().rl;
	aParams.fElasticity = 0.25f;
	aParams.fRandomness = 0.25f;
}




































bool IPickup::QueryReactionClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x10431e60
{
	{
		TString unk1(GetName());
		dList.Add(unk1);
	}
	return false;
}
bool IPickup::QueryAttackerClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x10431ed0
{
	{
		TString unk1(GetName());
		dList.Add(unk1);
	}
	return false;
}





















bool IPickup::Reaction_Handle(const TReactionExt& reaction, const TAttackCollision* pAttackCollision) // FUNCTION: SHH 0x104321d0
{
	ASSERTMSG(0, "No handler for item reacting to getting hit!");
	return false;
}




































bool IPickup::Inventory_MeshGet(TGMMeshSpec*& _spec, TGMMesh*& _mesh) // FUNCTION: SHH 0x104325f0 // Awaiting byte comparison for the mesh output assignments.
{
	_spec = &mesh;
	_mesh = m_pMesh;
	return true;
}

bool IPickup::AutoGhostForGiveController() // FUNCTION: SHH 0x10432620
{
	if (!((!m_bInitToPlayerInventory && !m_pInitToThisInventory.GetPtr()) || m_bWaitForTriggerToInitOwner))
		return false;
	return true;


}

void IPickup::Inventory_Ghost() // FUNCTION: SHH 0x10432670
{
	s_bInventoryGhosting = true;
	if (!Ghosted())
		m_bGhostedByInventory = true;
	Ghost();
	s_bInventoryGhosting = false;
}

void IPickup::Inventory_UnGhost() // FUNCTION: SHH 0x104326c0
{
	s_bInventoryGhosting = true;
	if (m_bGhostedByInventory && Ghosted())
		UnGhost();
	s_bInventoryGhosting = false;
}
































































































































































































































































































bool IPickup::HandlePickup(IPickup* pickedUpItem) // FUNCTION: SHH 0x10432b70
{
	return false;
}

























ICharacter* IPickup::CharacterOwner() const // FUNCTION: SHH 0x10432d40
{
	if (!m_bCharacterOwner)
		return 0;
	return static_cast<ICharacter*>(TGO::GetObject(m_owner, false));
}

IObject* IPickup::Owner() const // FUNCTION: SHH 0x10432d80
{
	return TGO::GetObject(m_owner, false);
}

void IPickup::SetAttachment(TGMAttachment* pAttach) // FUNCTION: SHH 0x10432da0
{
	if (m_pAttachment == pAttach)
		return;

	if (Owner())
		Owner()->Attachment_Release(m_pAttachment);
	m_pAttachment = pAttach;
}

void IPickup::SetAttachment2(TGMAttachment* pAttach) // FUNCTION: SHH 0x10432e00
{
	if (m_pAttachment2 == pAttach)
		return;

	if (Owner())
		Owner()->Attachment_Release(m_pAttachment2);
	m_pAttachment2 = pAttach;
}


























































































void IPickup::BeOwned(ICharacter* pCharacter) // FUNCTION: SHH 0x10433320 // Awaiting byte comparison for the virtual owner assignment.
{
	ClearAttackData();

	SetOwner(pCharacter);
}

void IPickup::BeWorn() // FUNCTION: SHH 0x10433350
{
	Sleep_Allow(false);

	m_bUseWearAttachment = true;

	m_moveMode = 2;
	ASSERT(!Disabled());
	SetCollision(false, false, true, false);

	Position();
}

bool IPickup::UseSameWearAttachment(IPickup* pCompare) // FUNCTION: SHH 0x104333f0
{
	if (pCompare)
		if (!m_wearAttachmentPoint.IsEmpty())
			if (pCompare->m_wearAttachmentPoint == m_wearAttachmentPoint)
				return true;
	return false;
}


































































































































void IPickup::Pack() // FUNCTION: SHH 0x10433d80
{
	Ghost();









	m_moveMode = 0;
	ASSERT(!Disabled());
	SetCollision(false, false, true, false);
}

void IPickup::SetVisible(bool bState) // FUNCTION: SHH 0x10433e00
{


	m_bVisible = bState;

	if (bState)

		UnGhost();
	else
	{
		Ghost();
		m_ambient.a = 0.0f;
	}

	ICharacter* pOwner = CharacterOwner();
	if (pOwner)
		pOwner->UpdateCarryRule(5, false);
}
void IPickup::SetGravity() // FUNCTION: SHH 0x10433e90
{
	m_enableGravity = true;
}



























void IPickup::PrepareCollisionForPhysicsMode() // FUNCTION: SHH 0x10433f70
{




























}

void IPickup::PrepareCollisionForNonPhysicsMode() // FUNCTION: SHH 0x10433f80
{
	if (m_hSphereBound >= 0)
	{

		ASSERT(!Disabled());
		SetCollision(true, false, true, false);


		ASSERT(!Disabled());
	}
}




bool IPickup::CanPack(ICharacter* pCharacter) const // FUNCTION: SHH 0x10434030
{
	return m_bCanPack;
}


































void IPickup::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // FUNCTION: SHH 0x104341f0
{
	if (!IsHeld())
	{
		IMesh::GetAsTarget(aProspect, pTriggerer, aTransform);

		if (CanPickup(rtti_cast<ICharacter>(const_cast<IObject*>(pTriggerer))))

			aProspect.type |= GTARGETTYPE_PICKUP;
	}
}





















































































float IPickup::GetInitialHealth() // FUNCTION: SHH 0x10434b70
{
	return IMesh::GetInitialHealth();
}

// FUNCTION: SHH 0x10438050 ?GetTypeInfo@?$TScriptDefTemplate@UIPickup@@@@UAE?AUTTypeInfoPrim@@XZ

template TTypeInfoPrim TScriptDefTemplate<IPickup>::GetTypeInfo();

// FUNCTION: SHH 0x10437ed0 ?CreateInstance@?$TScriptDefTemplate@UIPickup@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IPickup>::CreateInstance();
// FUNCTION: SHH 0x10438080 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPickup@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IPickup>::CreateDefaultInstance();

// FUNCTION: SHH 0x10437ce0 ?At@?$TArray@UTCapsuleDef@@@@QBEABUTCapsuleDef@@H@Z
template const TCapsuleDef& TArray<TCapsuleDef>::At(int) const ;

// FUNCTION: SHH 0x10437de0 ?At@?$TArray@UTGlobalCue@@@@QAEAAUTGlobalCue@@H@Z
template TGlobalCue& TArray<TGlobalCue>::At(int);
// FUNCTION: SHH 0x10437b40 ??_GIPickup@@UAEPAXI@Z
// FUNCTION: SHH 0x10438220 ??_G?$TScriptDefTemplate@UIPickup@@@@UAEPAXI@Z
