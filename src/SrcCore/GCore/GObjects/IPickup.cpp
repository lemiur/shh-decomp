#include "RenderAPI.h"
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
#include "StdMemory.h"
#include "../../GMesh/GMAttachment.h"
#include "ReactionSystem.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "GWatchState.h"
#include "StdMathQuat.h"
#include "CharScriptImplement.h"
#include "ICharacterCapsules.h"
#include "RndModel.hpp"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "AI.h"
#include "GameCharState.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "TInstRenderData.h"
#include "AIDebugStateNames.h"
// flags: /D RND_EXTERNAL
template<bool bEnabled> struct TCrashDataGuard {
	TCrashDataGuard(TCrashArea crashArea, int crashId, const char* crashData) : m_savedContext(crashArea, crashId, crashData) { m_savedContext = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(crashArea, crashId, crashData)); }
	~TCrashDataGuard() { IStandard->base.pIF->PopCrashDataContext(m_savedContext); } // FUNCTION: SHH 0x10437ca0
private:
	TCrashDataContext m_savedContext;
};
#include "GAttackCollision.h"
#include "SceneBoneAnimAPI.h"
#include "../../GMesh/GMAnimMeshAHO.h"








































// Logs a message about an item's physics, if that logging is switched on. nIndentDelta changes the indentation
// of this and all later messages.
void PhysicsLog(IPickup* pPickup, int nIndentDelta, const TString& string) // FUNCTION: SHH 0x1042c840
{
	if (IStandard->base.pIF->pDynamicParams->bLogPickupPhysics)
	{
		static int nIndent = 0;


		nIndent += nIndentDelta;
		TString strFull("");

		for (int i = 0; i < nIndent; i++)
			strFull.Append(TString("   "));

		strFull.Append(TString("IPickup('%s')%s", pPickup->m_instanceName.ToCharPtr(), *string));
		Log(strFull);
	}
}

const char* g_dPickUpRuleDesc[4] = // GLOBAL: SHH 0x118e44cc
{
	"Anyone Can Pick This Up",
	"Only Player Can Pick This Up",
	"AI Can Use After Player Has It",
	0
};

static const char* g_dSetupModeDesc[4] =
{
	"Normal Physics",
	"Stopped",
	"Stop On First Bump",
	0
};
static float s_rootRelFallbackLerpTime = 0.1f;





















































static TMatrix4 s_dTestMatrices[64];
static int s_nTestMatrixCount;
static IPickup* s_pHeldRenderer;
void AddTestMatrix(IPickup* pThis, const TMatrix4& target, float elapsedTime) // FUNCTION: SHH 0x1042c9a0
{
}





































// Returns a rough single radius for a capsule of the given length and radius, with one formula for short
// capsules and another for long ones.
float L_ApproxCapsuleRadius(float capsuleLength, float capsuleRadius) // FUNCTION: SHH 0x1042c9b0
{
	if (capsuleLength * 0.5 < capsuleRadius)


		return capsuleLength * 0.75 + capsuleRadius;



	return (capsuleLength * 0.5 + capsuleRadius) * 0.5;
}


bool IPickup::s_bInventoryGhosting = false;
bool IPickup::m_bCheckedPickupDefault = false;


INSTANCE_IMPLEMENT(IPickup, IMesh) // FUNCTION: SHH 0x1042ca00 // FUNCTION: SHH 0x1042ca10 // FUNCTION: SHH 0x1042ca20 // FUNCTION: SHH 0x1042ca30 // FUNCTION: SHH 0x1042ca40







































// Starts as a loose item that both the player and other characters can pick up, equip and pack. It has no
// owner, no carry limit and full visibility, and it uses the R_Weapon reactions unless told otherwise.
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











// Releases the item's reaction table.
IPickup::~IPickup() // FUNCTION: SHH 0x1042d060
{
	if (pReactionTable)
		TReactionTable::Uncache(pReactionTable, true);
}
// Puts the item's own mesh back if an upgrade had replaced it, then removes the item.
void IPickup::Object_Remove() // FUNCTION: SHH 0x1042d180
{
	if (m_pOldMesh)
	{
		m_pMesh = m_pOldMesh;
		m_pOldMesh = 0;
	}
	IMesh::Object_Remove();
}

// Does nothing; called when a character grabs the item.
void IPickup::Event_Grabbed(ICharacter* pOwner, bool bMessages) // FUNCTION: SHH 0x1042d1c0
{

}

// Returns whether the other item is of this item's class, and so uses up the same carry limit.
bool IPickup::CountsForMaximum(IPickup* pPickup) // FUNCTION: SHH 0x1042d1d0 // Awaiting byte comparison for the virtual type query.
{
	return pPickup->IsTypeOf(GetTypeInfo());
}
// Returns whether the carry limit keeps this item in the hand. Always false, as no code sets a limit.
bool IPickup::MustStayInHand(ICharacter* pOwner) // FUNCTION: SHH 0x1042d200
{
	if (m_maxPack == 0)
		return false;


	const TArray<IPickup*>& items = pOwner->Inventory()->Items();

	int nCount = 0;
	for (int i = 0; i < items.Length(); i++)
	{
		if (CountsForMaximum(items[i]) &&
			!items[i]->IsHeld() &&
			items[i] != this)
			nCount++;
	}

	if (nCount >= m_maxPack - 1)
		return true;

	return false;
}
// Returns whether the owner has the maximum of this item. Always false, as every item's limit stays at 0.
bool IPickup::ExceedsMaximum(ICharacter* pOwner) // FUNCTION: SHH 0x1042d310
{
	if (m_maxPack == 0)
		return false;

	const TArray<IPickup*>& items = pOwner->Inventory()->Items();

	int nCount = 0;
	for (int i = 0; i < items.Length(); i++)
	{
		if (CountsForMaximum(items[i]) && items[i]->m_pickupID == m_pickupID
			&& items[i] != this)
			nCount++;
	}


	if (nCount >= m_maxPack)
		return true;

	return false;
}
bool IPickup::MatchDialogCondition(const char* pName) // FUNCTION: SHH 0x1042d410
{
	if (StrICmp(mesh.m_file.GetFile(REMOVE_EXT), pName) == 0)
		return true;

	TString strClass("I%s", pName);
	TScriptDef* pDef = TInstanceManager::FindScriptDef(pName);
	if (!pDef)
		return false;

	TTypeInfoPrim typeInfo = pDef->GetTypeInfo();
	if (IsTypeOf(typeInfo))
		return true;
	else
		return false;
}


// Answers a script's question about the held item. The base item knows none: it asserts and returns false.
bool IPickup::Condition(int type) // FUNCTION: SHH 0x1042d530
{
	ASSERTMSG(FALSE, "Condition is not understood.");
	return false;
}
// Refuses to sleep while the item is held; otherwise stops its pickup sound and agrees.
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

// Loads the mesh, reactions, sound and effect, and decides if the item starts loose or stays put.
bool IPickup::Init() // FUNCTION: SHH 0x1042d630
{
	Mem_PushCategory("Pickup", MEMORYGROUP_PROGRAMMING);








	if (spawnCategory == 3 && IStandard->base.pIF->pStaticParams->dumpData)
		m_canDeleteIfStatic = true;


	if (mesh.m_file.GetFileLen() == 0)
	{



		m_pMesh = 0;

		bool ret = IMesh::Init();

		Mem_PopCategory("Pickup");
		return ret;
	}
	if (!IMesh::Init())
	{
		SetManagerFlags(managerFlags & ~0x40);

		Mem_PopCategory("Pickup");

		return false;
	}






	m_useTickVelocities = false;

	if (reactionTableName.Length())
	{
		pReactionTable = TReactionTable::Cache(reactionTableName.GetBufPtr(), 0);
		if (pReactionTable)
			pReactionTable->InitAfterLoad();
	}



	TResource<TRndModel> model;
	TFileName modelFilename;
	mesh.GetResourceLockName(modelFilename);

	IStandard->base.pIF->pRes->GetResource(model, modelFilename.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);

	if (!model.CanBeStreamed() && m_pMesh)
		m_pMesh->GetLocalBounds(0, m_bbLocal);





	if (spawnCategory == 3)
		m_nSetupMode = SETUPMODE_PHYSICS;

	if (m_bWaitForTriggerToInitOwner)
		m_nSetupMode = SETUPMODE_STOPPED;

	if (m_bHoldPosition)
		m_nSetupMode = SETUPMODE_STOPPED;


	switch (m_nSetupMode)
	{
	case SETUPMODE_PHYSICS:
	case SETUPMODE_STOPONFIRSTBUMP:
		PrepareCollisionForPhysicsMode();
		m_moveMode = 1;
		break;

	case SETUPMODE_STOPPED:
		PrepareCollisionForNonPhysicsMode();
		SetCollision(false, false, true, false);
		m_moveMode = 0;
		break;
	}

	SetDefaultPickupSound();
	mSoundCanPickup.Init();
	mSoundCanPickup.LinkToObject(GetID());


	if (!m_strFXEventKey.IsEmpty() && !m_pFXEvent)
	{
		m_pFXEvent = IFXHandleManager::SpawnHandle(m_strFXEventKey, this);

		if (!m_strFXAttachmentPoint.IsEmpty())
			SpawnParticleEventProcessor(m_strFXEventKey, m_strFXAttachmentPoint);
	}






	Mem_PopCategory("Pickup");

	return true;
}


// Returns the sound that plays for picking up the item.
const GSound& IPickup::GetPickupSound() const // FUNCTION: SHH 0x1042db30
{
	return mSoundCanPickup;
}
// Uses the global default pickup sound if the item has none of its own.
void IPickup::SetDefaultPickupSound() // FUNCTION: SHH 0x1042db50
{
	static TString PickupSound;
	if (!m_bCheckedPickupDefault)
	{
		TString pickupSound("PickupDefault");
		PickupSound = TGameInfoManager::GetSingleton()->GlobalAudioCues.GetCue(pickupSound);

		m_bCheckedPickupDefault = true;
	}
	if (!PickupSound.IsEmpty() && mSoundCanPickup.GetCueAndSoundBankName().Length() == 0)
		mSoundCanPickup.SetCueAndSoundBankName(*PickupSound);
}
// Plays the pickup sound from the start, cutting it off if it is still playing.
bool IPickup::PlayPickupSound() // FUNCTION: SHH 0x1042dc90
{
	if (mSoundCanPickup.IsPlaying())
		mSoundCanPickup.Stop();
	return mSoundCanPickup.Play();
}
// Adds nothing to the mesh's level setup.
void IPickup::InitInLevel() // FUNCTION: SHH 0x1042dcd0
{
	IMesh::InitInLevel();
}
void IPickup::RegisterStreamingMesh() // FUNCTION: SHH 0x1042dcf0
{
	TResource<TRndModel> pRes;
	TFileName fileName;
	mesh.GetResourceLockName(fileName);
	IStandard->base.pIF->pRes->GetResource(pRes, fileName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);


	if (pRes.CanBeStreamed())
		IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pRes.m_pResBase, this, 0, StreamingCallbackLoad, StreamingCallbackActivate, StreamingCallbackDeactivate, StreamingCallbackUnload);
}














// Completes the mesh when its model has streamed in, and reads the item's local bounds from it.
void IPickup::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1042de50
{
	IMesh::StreamingCallbackLoad(pMasterResource, pThisInstance, pData);

	Mem_PushCategory("Stream_PickupLoad", MEMORYGROUP_PROGRAMMING);

	IPickup* pPickup = static_cast<IPickup*>(pThisInstance);
	if (pPickup && pPickup->m_pMesh)
		pPickup->m_pMesh->GetLocalBounds(0, pPickup->m_bbLocal);
	Mem_PopCategory("Stream_PickupLoad");
}
// Adds nothing to the way a mesh is moved.
void IPickup::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1042ded0
{
	IMesh::Mtx_SetWorld(input, bUpdateRigidBodies);







}

// Deals the item enough damage to break it, if it is breakable. Always returns -1.
int IPickup::Break() // FUNCTION: SHH 0x1042def0
{
	TGDamage damage;
	damage.damage = 100000.0f;
	TGO::Object_Damage(this, damage);
	return -1;
}
// Moves the item's effect to the position of the given matrix.
void IPickup::UpdateMeshFX(const TMatrix4& tmWorld) // FUNCTION: SHH 0x1042df30
{
	if (m_pFXEvent)
		m_pFXEvent->UpdatePosition(tmWorld.GetTranslation());
}

// Attaches the effect that the item already has to one of its attachment points. The effect name is ignored.
// Returns false if there is no effect to attach.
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

// Works out where an owned item belongs, at the hand bone or the attachment it hangs from, and moves it there
// if asked. An item that has lost its owner is dropped.
TMatrix4 IPickup::UpdateHeldPosition(float elapsedTime, bool bApplyNewMatrix) // FUNCTION: SHH 0x1042dfe0
{
	TMatrix4 tmReturn(Mtx_GetWorld());

	IObject* pOwner = Owner();

	if (!pOwner)
	{
		BeDropped();
		return tmReturn;
	}

	if (m_moveMode != 2)
		return tmReturn;

	ICharacter* pCharOwner = CharacterOwner();

	if (m_bLockPosition)
	{
		TMatrix4 m(m_lockOffset * pCharOwner->Mtx_GetWorld());

		if (bApplyNewMatrix)
			Mtx_SetWorld(m, true);

		if (pCharOwner->pState->IsCurCategory(13))
			m_bNoFadeUpUntilTweenComplete = true;

		return m;
	}

	m_enableGravity = false;

	if ((IsHeld() || m_bRootRelForced) && pCharOwner)
	{
		int nBoneIndex = -1;
		const char* pszBoneName = 0;

		switch (GetHand())
		{
		case 1:
			pszBoneName = "Attachment_R";
			break;
		case 0:
			pszBoneName = "Attachment_L";
			break;
		default:
			Abort(TErrorString("???"));
			break;
		}

		TMatrix4 attachmentWorld;
		bool bValid = false;

		int boneIndex = TAnimationAPI::Skel_GetBoneIndex(pCharOwner->m_pMesh->GetSkelInst(), pszBoneName);
		if (boneIndex != -1)
		{
			attachmentWorld = TAnimationAPI::Skel_GetWorldMatrices(pCharOwner->m_pMesh->GetSkelInst())[boneIndex];
			bValid = true;

			if (m_rootRelFallback.m_attachment)
			{
				if (!m_rootRelFallback.m_active && m_rootRelFallback.m_lerpElapsed >= m_rootRelFallback.m_lerpTime)
				{
				}
				else if (!m_rootRelFallback.m_active && m_rootRelFallback.m_lerpTime > 0.0)
				{
					m_rootRelFallback.m_lerpElapsed += elapsedTime;
					float t = MClamp(m_rootRelFallback.m_lerpElapsed / m_rootRelFallback.m_lerpTime, 0.0f, 1.0f);
					Matrix4Interpolate(attachmentWorld, m_rootRelFallback.m_lerpFrom, attachmentWorld, t);
				}
				else
				{
					m_rootRelFallback.m_lerpElapsed = 0.0f;
					m_rootRelFallback.m_lerpTime = s_rootRelFallbackLerpTime;
					m_rootRelFallback.m_lerpFrom = Mtx_GetWorld();
				}
				m_rootRelFallback.m_active = false;
			}
		}
		else if (m_rootRelFallback.m_attachment)
		{
			bValid = true;

			if (m_rootRelFallback.m_active && m_rootRelFallback.m_lerpElapsed >= m_rootRelFallback.m_lerpTime)
			{
				attachmentWorld = m_rootRelFallback.m_attachment->GetWorld();
			}
			else if (m_rootRelFallback.m_active && m_rootRelFallback.m_lerpTime > 0.0)
			{
				TMatrix4 to = m_rootRelFallback.m_attachment->GetWorld();
				m_rootRelFallback.m_lerpElapsed += elapsedTime;
				float t = MClamp(m_rootRelFallback.m_lerpElapsed / m_rootRelFallback.m_lerpTime, 0.0f, 1.0f);
				Matrix4Interpolate(attachmentWorld, m_rootRelFallback.m_lerpFrom, to, t);
			}
			else
			{
				attachmentWorld = Mtx_GetWorld();
				m_rootRelFallback.m_lerpElapsed = 0.0f;
				m_rootRelFallback.m_lerpTime = s_rootRelFallbackLerpTime;
				m_rootRelFallback.m_lerpFrom = Mtx_GetWorld();
			}
			m_rootRelFallback.m_active = true;
		}

		if (bValid)
		{
			if (bApplyNewMatrix)
				Mtx_SetWorld(attachmentWorld, true);
			return attachmentWorld;
		}
	}

	if (!m_bUseWearAttachment && m_pAttachment && m_pAttachment2)
	{
		m_bSnapTween = false;
	}
	else if (m_pAttachment)
	{
		TMatrix4 tmAdjustedForAttachment(m_attachInv * m_pAttachment->GetWorld());
		if (bApplyNewMatrix)
			Mtx_SetWorld(tmAdjustedForAttachment, true);
		tmReturn = tmAdjustedForAttachment;
	}

	SpecialTickCases();

	return tmReturn;
}



















// Moves and turns the item part of the way to a target matrix; percent runs from 0 (stay) to 1 (arrive).
void IPickup::Tween(const TMatrix4& target, float percent) // FUNCTION: SHH 0x1042e950
{
	TMatrix4 tmTarget(target);
	TMatrix4 tmCurrent(Mtx_GetWorld());






	TVector vPosition = (tmTarget.rl - tmCurrent.rl) * percent + tmCurrent.rl;
	tmTarget.rl.Zero();
	tmCurrent.rl.Zero();
	TQuat qTarget = MQuatFromMatrix(tmTarget);
	TQuat qCurrent = MQuatFromMatrix(tmCurrent);
	TQuat qResult = MQuatSlerp(qCurrent, qTarget, percent, true);

	TMatrix4 tmResult = MMatrixFromQuat(qResult);
	tmResult.rl = vPosition;
	Mtx_SetWorld(tmResult, true);
}
// Drops an item held for a cinematic; otherwise lets it join its starting owner and triggers the mesh.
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


// Returns whether the item has been told to fade out, even if it is still partly visible.
bool IPickup::Faded() // FUNCTION: SHH 0x1042eb70 // Awaiting byte comparison for the fade-state branches.
{
	if (!m_bFadingUp)
		return true;
	else
		return false;
}
// Does nothing in the base item.
void IPickup::Event_Used() // FUNCTION: SHH 0x1042eba0
{

}
// Fades the item in at a rate per second, after a delay in ticks. A rate of 0 or less shows it at once.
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
// Fades the item out at a rate per second. A rate of 0 or less hides it at once.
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




// Sets how far the item is faded out, from 0 (fully visible) to 1 (invisible).
void IPickup::SetFadePercent(float percent) // FUNCTION: SHH 0x1042ecc0
{
	float fPreviousPercent = m_fadePercent;
	m_fadePercent = percent;
	m_fadePercent = MathRange(m_fadePercent, 0.0f, 1.0f);
}

// Moves the item for this tick, unless it is set to stay exactly where it was placed.
void IPickup::UpdatePhysicsAndCollisions(const TGTickParams& params) // FUNCTION: SHH 0x1042ed70
{
	TCrashDataGuard<true> guard(CRASH_USER, id, "IPickup::UpdatePhysicsAndCollisions 1");
	if (!m_bHoldPosition)
		UpdatePhysics(params.elapsed);
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "IPickup::UpdatePhysicsAndCollisions 2", id);
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "IPickup::UpdatePhysicsAndCollisions 3", id);
}

// Gives the item to its starting owner when it is ready, then fades it and, while it is visible, moves it. If
// the starting owner is disabled, the item deletes itself.
void IPickup::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1042ef50
{
	TCrashDataGuard<true> scopedCrash(CRASH_USER, id, "IPickup::Tick 1");

	IObject* owner = Owner();
	if (owner)
		m_tieToSector = owner;
	else
		m_tieToSector = 0;


	if ((m_bInitToPlayerInventory || m_pInitToThisInventory.GetPtr()) && !m_bWaitForTriggerToInitOwner)
	{
		ICharacter* pChar = (ICharacter*)(m_bInitToPlayerInventory ? TGO::GetPlayer() : m_pInitToThisInventory.GetPtr());

		if (pChar->Disabled())
		{
			TGO::Object_Delete(this);
			return;
		}
		else
		{
			if (pChar->Inventory())
			{
				m_bCanPickup = true;
				if (m_bInitIntoHand)
					pChar->Inventory()->Equip(this, false, false);
				else if (!m_cinematicAttachmentPoint.IsEmpty())
					BeHeld(pChar, true);
				else
					pChar->Inventory()->Pack(this);
			}

			m_pInitToThisInventory = 0;
			m_bInitToPlayerInventory = false;
		}
	}


	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "IPickup::Tick 2", id);

	TickFade(params);

	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "IPickup::Tick 3", id);




	if (!m_bVisible)
		return;

	IMesh::Tick(params);

	bool tickLog = (m_moveMode == 1);
	if (tickLog)
		PhysicsLog(this, 1, "::Tick()");

	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "IPickup::Tick 4", id);

	UpdatePhysicsAndCollisions(params);
}

// Advances the fade. Fading in waits for the delay and, if requested, for the owner's tween to end. An item
// without an owner is deleted once it has faded out.
void IPickup::TickFade(const TGTickParams& params) // FUNCTION: SHH 0x1042f560
{
	if (m_bFadingUp && m_fadePercent > 0.0 && --m_delayFadeTicks < 0)
	{
		if (m_bNoFadeUpUntilTweenComplete)
		{
			ICharacter* pOwner = CharacterOwner();
			if (pOwner && !pOwner->m_script->IsTweening(0))
				m_bNoFadeUpUntilTweenComplete = false;
		}
		if (!m_bNoFadeUpUntilTweenComplete)
			SetFadePercent(m_fadePercent - m_fadeRate * params.elapsed);
	}
	else if (!m_bFadingUp)
	{
		if (m_fadePercent < 1.0)
			SetFadePercent(m_fadePercent + m_fadeRate * params.elapsed);
		else if (!HasOwner())
			TGO::Object_Delete(this);
	}
}

















// Only logs a hint that the inventory is full; meant to be replaced with a message for the player.
void IPickup::Event_NoRoomInInventory() // FUNCTION: SHH 0x1042f710
{
	Log("No room in inventory - add a UI message for your game or set m_maxPack to be 0 ( infinite pickups allowed ).");
}

// Moves the item by its mode: loose under physics, standing still, or following its owner.
void IPickup::UpdatePhysics(float fElapsed) // FUNCTION: SHH 0x1042f790
{
	bool bMoved = false;
	switch (m_moveMode)
	{
	case 1:
		bMoved = true;
		AlignToVelocity();
		if (m_spinRotation.angle > 0.0f)
		{
			m_spinRotation.axis = Mtx_GetWorld().rx * m_spinAxis.x + Mtx_GetWorld().ry * m_spinAxis.y + Mtx_GetWorld().rz * m_spinAxis.z;
			TGO::MoveRelative(this, fElapsed, TVector(0.0f, 0.0f, 0.0f), &m_spinRotation, true);
		}
		else
		{
			TGO::MoveRelative(this, fElapsed, TVector(0.0f, 0.0f, 0.0f), 0, true);
		}
		break;
	case 0:
		{
			bool bOldGravity = m_enableGravity;
			m_enableGravity = false;
			SetVelocity(TVector(0.0f, 0.0f, 0.0f));
			TGO::MoveRelative(this, fElapsed, TVector(0.0f, 0.0f, 0.0f), 0, true);
			m_enableGravity = bOldGravity;
		}
		break;
	case 2:
		bMoved = true;
		UpdateHeldPosition(fElapsed, true);
		{
			ICharacter* pOwner = CharacterOwner();
			if (m_bLockPosition && pOwner)
			{
				TCharState* pState = pOwner->m_script->m_scriptData->pState;
				if (!pState->CurCategoryWithOverrides().IsSet(1))
					m_bLockPosition = false;
			}
		}
		break;
	}
}



















































// Records the owner by ID and whether it is a character. Null leaves the item without an owner.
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
// Always returns 0; the base item has no power.
int IPickup::GetPower() const // FUNCTION: SHH 0x1042fb80
{
	return 0;
}
// Returns the hand that holds the item: 0 left, 1 right, 2 both. With Switch Hand set, 0 gives 1, others 0.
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
// Does nothing; called after an attached item has been positioned.
void IPickup::SpecialTickCases() // FUNCTION: SHH 0x1042fbd0
{

















}

// Takes the item from its owner and leaves it where it is, visible and without an attachment. An item that may
// not be dropped is deleted instead.
void IPickup::BeDropped() // FUNCTION: SHH 0x1042fbe0
{
	if (Disabled())
		return;

	if (IStandard->base.pIF->pStaticParams->dumpData)
	{
		SetAttachment(0);
		SetAttachment2(0);
	}

	m_tieToSector = 0;

	m_cinematicAttachmentPoint = TIDString();

	m_fadePercent = 0.0f;
	m_bNoDamage = true;

	SetAttachment(0);
	SetAttachment2(0);
	m_bUseWearAttachment = false;








	ASSERT(!Disabled());

	m_moveMode = 1;
	SetCollision(true, false, true, false);
	Sleep_Allow(true);

	if (!m_bDrop)
	{
		TGO::Object_Delete(this);
	}
	else
	{
		AddMotion(TVector(0.0f, 0.0f, 0.0f));
		m_moveMode = 0;
	}

	SetOwner(0);
}






// Returns whether this character may take the item. It must not be held or belong to someone else, and picking
// it up must be allowed for the player or for AI characters, whichever applies.
bool IPickup::CanPickup(ICharacter* pCharacter) const // FUNCTION: SHH 0x1042fe20
{
	IObject* pOwner = Owner();
	if (pOwner && pOwner != pCharacter)
		return false;

	if (IsHeld())
		return false;

	if (m_moveMode == 2)
		return false;

	bool bPlayer = !pCharacter->IsAIControlled();
	if (bPlayer && !m_bCanPickup)
		return false;
	else if (!bPlayer && !m_bCanNPCPickup)
		return false;



	return true;
}
// Asserts: an item held in both hands must supply its own version.
TMatrix4 IPickup::GetTwoHandedTransform() // FUNCTION: SHH 0x1042fed0
{
	ASSERTMSG(false, "You should handle this in the derived class - look at IShovel for an example.");
	return m_pAttachment->GetWorld();
}

// Builds a matrix at the item's position with its z axis along the given path.
TMatrix4 IPickup::GetAlignmentMatrix(const TVector& path) // FUNCTION: SHH 0x1042ff80
{
	TMatrix4 mat;
	mat.rl = Mtx_GetWorld().rl;
	mat.rz = path.Normal();
	if (MathAbs(mat.rz.y) < 0.5)
		mat.ry = TVector(0.0f, 1.0f, 0.0f);
	else
		mat.ry = TVector(0.0f, 0.0f, 1.0f);
	mat.rx = mat.ry % mat.rz;
	mat.rx.Normalize();
	mat.ry = mat.rz % mat.rx;
	mat.ry.Normalize();
	return mat;
}





// Has no effect: it computes the horizontal velocity but does nothing with it.
void IPickup::AlignToVelocity() // FUNCTION: SHH 0x104301c0
{
	TVector vVelocity = GetVelocity();
	vVelocity.y = 0.0f;
}

// Adds nothing to the mesh's collision setup.
void IPickup::InitBounds() // FUNCTION: SHH 0x10430220
{
	IMesh::InitBounds();
}










































































































// Does nothing in the base item. Attack events call it to scale the collision shape of the held item.
void IPickup::CapsuleScale(float scaleRadius, float scaleLength) // FUNCTION: SHH 0x10430240
{









}

































































































































































// Makes an impact noise for the AI at the position of the item, credited to the first object on the ignore
// list, which the code treats as the thrower. The noise carries only 1% of its usual distance. The list must
// not be empty.
void IPickup::Event_MakeNoise(const TEventParams_Bump* pBumpParams) // FUNCTION: SHH 0x10430250
{
	IObject* pThrower = TGO::GetObject(m_dIgnoreObjects[0], false);
	if (pThrower)
		TGO::MakeNoise(pThrower, Mtx_GetPosition(), 1.0f, STIMTYPE_ObjectImpactSound, 0);
}

// Reacts to a collision. An unowned item with an ignore list makes a noise; a loose one passes characters by.
void IPickup::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x104302b0
{
	const char* pName = "World";
	if (params.m_pTouched)
	{
		pName = params.m_pTouched->GetScriptName();
		ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(params.m_pTouched);
		if (pCapsules)
			pName = pCapsules->m_pOwner->GetScriptName();
	}
	PhysicsLog(this, 0, TString("::Event_Bump() : hit '%s'", pName, rand()));

	if (!Owner() && !IsHeld() && m_dIgnoreObjects.Length())
		Event_MakeNoise(&params);

	if (m_bHoldPosition)
		return;

	if (params.m_pTouched)
	{
		ICharacter* pChar = rtti_cast<ICharacter>(params.m_pTouched);
		if (pChar)
		{
			output.m_ignoreCollision = true;
		}
		else
		{
			ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(params.m_pTouched);
			if (pCapsules)
			{
				if (pCapsules->m_pOwner->GetID() == m_owner)
				{
					output.m_ignoreCollision = true;
				}
				else
				{
					bool bStopped = false;
					if (m_moveMode == 1)
						bStopped = true;
					if (m_bIgnoreCharacters || bStopped)
					{
						output.m_ignoreCollision = true;
					}
					else
					{
						Event_HitChar(pCapsules, pCapsules->GetCapsuleIndex(params.m_otherRep));
						if (m_moveMode == 1)
							IObject::Event_Bump(params, output);
					}
				}
			}
			else if (params.m_pTouched)
			{
				Event_BumpOther(params, output);
			}
		}
	}
	else
	{
		Event_BumpEnv(params, output);
	}
}






















































// Does nothing when the item moves to another sector.
void IPickup::Event_ChangeSector(const ISectorInfo* pNewSector, const ISectorInfo* pOldSector) // FUNCTION: SHH 0x10430520
{

}
// Turns off the item's collision.
void IPickup::Reset() // FUNCTION: SHH 0x10430530
{
	ASSERT(!Disabled());

	SetCollision(false, false, true, false);
}

// Turns collision on or off (never on for an item held in place), keyframed or not. Off also ends an attack.
void IPickup::SetCollision(bool bEnable, bool bIgnoreCharacters, bool bAllowSelfDamage, bool bKeyframe) // FUNCTION: SHH 0x104305a0
{
	ASSERT(!Disabled());
	Mem_PushCategory("IPickup::SetCollision", MEMORYGROUP_PROGRAMMING);

	if (m_bHoldPosition)
		bEnable = false;

	m_bIgnoreCharacters = bIgnoreCharacters;
	m_keyframedPhysics = bKeyframe;

	if (!bEnable)
		GetPhysics()->EnableAllCollision(bEnable);

	if (m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_physicsRep->GetRigidBodies();
		unsigned int numRigidBodies = rigidBodies.Length();
		for (unsigned int i = 0; i < numRigidBodies; ++i)
		{
			rigidBodies[i]->SetMotionType(bKeyframe ? physics::TRigidBodyProps::Keyframed : physics::TRigidBodyProps::Dynamic);
			if (rigidBodies[i]->GetMotionType() == physics::TRigidBodyProps::Dynamic)
			{
				if ((bEnable && bKeyframe) || !bEnable)
				{
					rigidBodies[i]->SetWorldTransform(Mtx_GetWorld());
					if (!bKeyframe)
					{
						rigidBodies[i]->SetLinearVelocity(TVector::ZERO);
						rigidBodies[i]->SetAngularVelocity(TVector::ZERO);
					}
				}
			}
		}
		if (bEnable)
			GetPhysics()->EnableAllCollision(bEnable);
	}

	if (!bEnable)
		ClearAttackData();

	if (bEnable && IsHeld() && m_hSphereBound >= 0)
	{







		ASSERT(!Disabled());
	}

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pDynamicParams->drawDebug.drawHeldPhysics && bEnable && IsHeld())
	{
		s_pHeldRenderer = this;
		s_nTestMatrixCount = 0;
		AddTestMatrix(this, Mtx_GetWorld(), 0.03f);
	}

	Mem_PopCategory("IPickup::SetCollision");
}







// Attaches the item to one of the character's bones at the given matrix and ends its attack. Returns false if
// there is no character.
bool IPickup::StickToCharacter(ICharacter* pCharacter, const TMatrix4& stickPoint, short boneIndex) // FUNCTION: SHH 0x10430870
{
	ClearAttackData();

	if (!pCharacter)
		return false;

	Mtx_SetWorld(stickPoint, true);
	AttachToCharacter(pCharacter, stickPoint, boneIndex);

	PhysicsLog(this, 0, TString("::StickToCharacter(%d)", pCharacter->GetID()));

	return true;
}
// Forgets the attack the item was used in, so that touching a character causes no reaction.
void IPickup::ClearAttackData() // FUNCTION: SHH 0x10430940 // Awaiting byte comparison for the attack data reset.
{
	m_pPickupAttackerSequence = 0;
	m_pickupAttackerLabel = "";
}
// Records the character's current sequence as the attack that the item belongs to; null clears it.
void IPickup::SetAttackerSequence(ICharacter* pCharacter) // FUNCTION: SHH 0x10430970
{
	m_pPickupAttackerSequence = pCharacter ? pCharacter->pState->GetCurrentSequence() : 0;
	m_pickupAttackerLabel = pCharacter ? pCharacter->pState->m_label : "";
}
// Returns the name of the current attack sequence. There must be one.
const char* IPickup::GetAttackSequenceName() // FUNCTION: SHH 0x10430a50
{
	return m_pPickupAttackerSequence->GetName();
}
// Returns the character behind the item's attacks: its owner, or null if that is no character.
ICharacter* IPickup::GetAttackOwningCharacter() const // FUNCTION: SHH 0x10430a70 // Awaiting byte comparison for the virtual owner lookup.
{
	ICharacter* pOwner = CharacterOwner();
	return pOwner;
}


// Makes a character that was hit react to the item's current attack, based on the item's velocity and reaction
// table. Does nothing if no attack is set.
void IPickup::CauseReaction(ICharacter* pCharacter, int capsuleIndex) // FUNCTION: SHH 0x10430aa0
{
	if (!m_pPickupAttackerSequence)
		return;

	TAttackCollision data;
	data.m_pAttacker = this;
	data.m_pAttackerCharacter = GetAttackOwningCharacter();
	data.m_pDefender = pCharacter;
	data.m_pAttackSequence = m_pPickupAttackerSequence;
	data.m_attackerLabel = m_pickupAttackerLabel;
	ICharacter* pCharOwner = CharacterOwner();
	data.m_pSpecialReactionTable = pReactionTable;
	data.m_pUseWeaponTable = 0;
	data.m_attackerWorldPoint = Mtx_GetWorld().rl;
	switch (m_moveMode)
	{
	case 1:
		data.m_attackerWorldVelocity = GetVelocity();
		break;
	case 2:
		data.m_attackerWorldVelocity = GetVelocity();
		break;
	}
	if (data.m_pAttackerCharacter && IsHeld())
	{
		TVector input = data.m_attackerWorldVelocity;
		TVector attackLineZ = pCharacter->Mtx_GetPosition() - data.m_pAttackerCharacter->Mtx_GetPosition();
		attackLineZ.y = 0.0f;
		attackLineZ.Normalize();
		data.m_pAttackerCharacter->pScriptData->pState->GetForcedVelocityDir(data.m_attackerWorldVelocity, attackLineZ, input);
	}
	TRegisterCapsule* pCapsule = pCharacter->QueryCapsule(capsuleIndex);
	data.m_boneData.Set(0, pCapsule);
	ModifyAttackData(data);
	pCharacter->Reaction_Call(0, data, 0);
	if (m_pPickupAttackerSequence && GetAttackOwningCharacter()->pScriptData->pState->IsCategory(m_pPickupAttackerSequence, 20))
		ClearAttackData();
}















// Returns the item's own reaction table, or null if it has none.
TReactionTable* IPickup::UseReactionTable() // FUNCTION: SHH 0x10430e10
{
	return pReactionTable;
}
// Hits a character, unless it is the item's owner or on its ignore list.
void IPickup::Event_HitChar(ICharacterCapsules* pCapsules, int capsuleIndex) // FUNCTION: SHH 0x10430e30
{
	ICharacter* pCharacter = pCapsules->m_pOwner;

	ASSERTMSG(pCharacter, "IPickup internal error.");

	if (pCharacter->GetID() == m_owner)
		return;

	if (Ignores(pCharacter))
		return;

	PhysicsLog(this, 0, TString("::Event_HitChar : Hit %s.", pCharacter->GetScriptName()));

	Execute_HitChar(pCapsules, capsuleIndex);

	if (m_moveMode != 1)
		Event_Stopped();
}
// Has no effect: it only changes a local copy of the stick point.
void IPickup::AdjustStickPoint(ICharacter* pCharacter, TMatrix4& stickPoint) // FUNCTION: SHH 0x10430fa0
{
	TMatrix4 tmStickPoint(stickPoint);
	tmStickPoint.rl.Zero();
}
// Hits one capsule of a character: plays the hit line, causes the reaction and shows the impact effect.
void IPickup::Execute_HitChar(ICharacterCapsules* pCapsules, int capsuleIndex) // FUNCTION: SHH 0x10430ff0
{
	ICharacter* pCharacter = pCapsules->m_pOwner;
	ASSERTMSG(pCharacter, "Null character.");

	const TCapsuleDef& def = pCapsules->DefensiveCapsule(capsuleIndex);
	TRegisterCapsule& cap = pCapsules->m_dList.At(capsuleIndex);

	switch (m_moveMode)
	{
	case 1:
	case 2:
		{









			float speed = 0.0f; // original dead local kept by /Od




			if (cap.valid)
			{
				TVector p1 = def.m_p1;
				TVector p2 = def.m_p2;
				TMatrix4 stickPoint(Mtx_GetWorld());
				stickPoint.rl = (p1 + p2) * 0.5;

				PlayHitEnemyDialog(pCharacter);

				AdjustStickPoint(pCharacter, stickPoint);

				pCharacter->DLG.m_lastItemHitBy = GetID();

				CauseReaction(pCharacter, cap.index);

				if (m_pFXEvent && AllowFXImpact())
					m_pFXEvent->ProcEvent(TFXEvent(PEM_IMPACT, 2, stickPoint.rl, TVector(0.0f, 1.0f, 0.0f)));
			}
		}
		break;
	}
}
// Notes the hit for the dialogue system and queues the owner's HIT line, if it targets this enemy.
void IPickup::PlayHitEnemyDialog(ICharacter* pEnemy) // FUNCTION: SHH 0x104314d0
{
	if (!pEnemy)
		return;
	ICharacter* pOwner = CharacterOwner();
	if (pOwner && pOwner->GetAI()->Targets(pEnemy, false))
	{
		pEnemy->DLG.m_lastHitBy = pOwner->GetID();
		pOwner->DLG.m_lastHitTarget = pEnemy->GetID();
		pOwner->DLG.m_lastAttackItemHit = GetID();
		pOwner->DLG.m_lastHitClearTicks = 60;
		pOwner->BufferDialogLine("HIT", 3);
	}
}





// Records the owner's current sequence as the attack and plays the fire effect for this style. The target is
// not used here.
void IPickup::FireEvent(int style, const TVector& target) // FUNCTION: SHH 0x104315b0
{
	SetAttackerSequence(CharacterOwner());
	PlayFireFX(style);
}
// Does the same as the version without group and mode, which are ignored here like the target.
void IPickup::FireEvent(int group, int mode, int style, const TVector& target) // FUNCTION: SHH 0x10431600
{
	SetAttackerSequence(CharacterOwner());
	PlayFireFX(style);
}
// Sends the item's effect a throw event for style 2, or a trigger event for any other style.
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
// Sends the item's effect a throw event when a swing begins.
void IPickup::Event_Swing() // FUNCTION: SHH 0x104316c0
{
	if (m_pFXEvent)
	{
		m_pFXEvent->ProcEvent(TFXEvent(PEM_THROW));
	}
}
// Does nothing in the base item.
void IPickup::Event_Manipulate() // FUNCTION: SHH 0x10431700
{


}
// Does nothing; called when the item is taken out of the inventory.
void IPickup::Event_TakeOut() // FUNCTION: SHH 0x10431710
{


}
// Does nothing; called when the item is put away in the inventory.
void IPickup::Event_PutAway() // FUNCTION: SHH 0x10431720
{


}

// Sends the item's effect an untrigger event when an attack ends.
void IPickup::UnFire(const scripting::TSequence* pSequence, const TVector& target) // FUNCTION: SHH 0x10431730
{
	if (m_pFXEvent)
	{
		m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	}
}
// Always returns 0.
int IPickup::GetCollisionHandle() // FUNCTION: SHH 0x10431770
{
	// The PC routine leaves its collision handle at the default.
	int handle = 0;
	return handle;
}

// Reacts to hitting the world or another mesh. An item under its owner's control passes through; a loose one
// may stick to it, and loses its owner.
void IPickup::Event_BumpEnv(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10431790
{
	if (m_moveMode == 2)
	{
		output.m_ignoreCollision = true;
	}
	else if (m_moveMode == 1)
	{
		PhysicsLog(this, 0, TString("::Event_BumpEnv : Hit %s.", params.m_pTouched ? params.m_pTouched->GetScriptName() : "world"));






		if (!StickToWorld(params, output))




			IMesh::Event_Bump(params, output);











		SetOwner(0);
	}
}
// Always returns false: the base item never sticks to what it hits.
bool IPickup::StickToWorld(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x104318a0
{
	return false;
}
// Returns whether the item can be held, which a debug option allows for every item.
bool IPickup::CanEquip() const // FUNCTION: SHH 0x104318b0
{
	return m_bCanEquip || IStandard->base.pIF->pDynamicParams->everythingEquipable;
}
// Always returns false, so an item that can be equipped goes to the hand first.
bool IPickup::StraightToInventory(IPickup* pCurrentHeldItem) const // FUNCTION: SHH 0x10431900
{
	// NOTE: Retail returns false even with the everything-equipable option enabled.
	if (IStandard->base.pIF->pDynamicParams->everythingEquipable) return false;
	return false;
}
// Returns whether the item is in its owner's hand, not just in the inventory.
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
// Attaches the item to the object it has come to rest on and untriggers its effect.
void IPickup::Event_ComeToRest(IObject* pRestUponObject) // FUNCTION: SHH 0x104319a0
{




	if (pRestUponObject && !Hier_IsChild(pRestUponObject))

		Hier_SetParent(pRestUponObject);



	if (m_pFXEvent)

		m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));

}
// Takes the dying item from its owner, with a rumble if it was held, and plays its detonate effect.
void IPickup::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x10431a10
{
	IMesh::Event_Die(params);

	ICharacter* pOwner = CharacterOwner();

	if (pOwner && pOwner->Inventory() && pOwner->Inventory()->HeldItem() == this)
		pOwner->Rumble("WeaponBreak", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);

	if (params.m_allowDeath)
	{
		if (pOwner)
			pOwner->Inventory()->PickupDeleted(this);
		ASSERT(!Disabled());
		SetCollision(false, false, true, false);
	}


	if (m_pFXEvent)
	{
		m_pFXEvent->UpdatePosition(Mtx_GetWorld().rl);
		m_pFXEvent->ProcEvent(TFXEvent(PEM_DETONATE));
	}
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








// Removes the item from its owner's inventory and releases its effect before it is deleted.
void IPickup::Event_Delete() // FUNCTION: SHH 0x10431c10
{

	m_bPlayerCannotDrop = false;

	SetDroppable(true);

	IMesh::Event_Delete();




	if (m_pFXEvent)
		IFXHandleManager::ReleaseHandle(m_pFXEvent, false);

	ICharacter* pOwner = CharacterOwner();
	if (pOwner)
		pOwner->Inventory()->PickupDeleted(this);

	if (IStandard->base.pIF->pStaticParams->dumpData)
	{
		SetAttachment(0);
		SetAttachment2(0);
	}
}
// Does nothing after the physics step.
void IPickup::Event_PostPhysics(TEventParams_PostPhysics& physics) // FUNCTION: SHH 0x10431cc0
{
}

// Treats hitting another mesh like hitting the world, unless that object is ignored.
void IPickup::Event_BumpOther(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10431cd0
{
	if (Ignores(params.m_pTouched))
		return;


	IMesh* pMesh = rtti_cast<IMesh>(params.m_pTouched);


	if (pMesh)
		Event_BumpEnv(params, output);
}



// Fills in how the item bounces: a quarter each of elasticity and randomness, with its own origin as both the
// centre of mass and the contact point.
void IPickup::GetCollisionResponseParams(const TEventParams_Bump& bumpParams, TCollisionResponseParams& aParams) // FUNCTION: SHH 0x10431d30
{
	aParams.vCenterOfMass = Mtx_GetWorld().rl;
	aParams.vCollisionPoint = Mtx_GetWorld().rl;
	aParams.fElasticity = 0.25f;
	aParams.fRandomness = 0.25f;
}
// Leaves the item at rest on an object at the given matrix. The plane and tween time are not used.
void IPickup::RestOnPlane(IObject* pRestUponObject, const TMatrix4& tmStartMatrix, const TPlane& aPlane, float fTween) // FUNCTION: SHH 0x10431db0
{
	Mtx_SetWorld(tmStartMatrix, true);
	SetVelocity(TVector(0.0f, 0.0f, 0.0f));

	m_moveMode = 1;

	PrepareCollisionForNonPhysicsMode();

	SetOwner(0);
	ClearAttackData();

	Event_ComeToRest(pRestUponObject);
}




















// Adds the item's name to the list from which a hit character chooses its reaction. Always returns false.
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
void IPickup::Prop_Serialize() // FUNCTION: SHH 0x10431f40
{
	IMesh::Prop_Serialize();
	TScriptDef* pScript = GetClassScriptDef();
	pScript->Prop_AddInstPtr("Trigger On Pickup", m_pTriggerWhenPickedUp, 0);
	pScript->Prop_AddInstPtr("Owned By", m_pInitToThisInventory, 0)->SetHelpText("The pickup will be created in this character's inventory.");
	pScript->Prop_AddBool("Owned By Player?", m_bInitToPlayerInventory, 0)->SetHelpText("The pickup will be created in the player's inventory.");
	pScript->Prop_AddBool("Place In Hand?", m_bInitIntoHand, 0)->SetHelpText("The pickup will be created in the character's hand.");
	pScript->Prop_AddBool("Switch Hand?", m_bSwitchHand, 0)->SetHelpText("Should the opposite hand be used from normal.");
	pScript->Prop_AddBool("Wait For Trigger To Init Owner?", m_bWaitForTriggerToInitOwner, 0)->SetHelpText("Set true and the item is placed in the character's inventory when you trigger it ( unghost it ) - usually you will have the item ghosted initially.");
	pScript->Prop_AddBool("Trigger only on first pickup?", m_bTriggerWhenPickedUpOnlyOnce, 0)->SetHelpText("If TRUE, then the 'Trigger On Pickup' item will only be triggered when this item is first picked up.");
	pScript->Prop_AddBool("Lock Position?", m_bHoldPosition, 0)->SetHelpText("Set True if you want the item to remain exactly as placed until picked up.");
	pScript->Prop_AddBool("Can Player Pickup?", m_bCanPickup, 0)->SetHelpText("Can player Pickup?");
	pScript->Prop_AddBool("Can NPCs Pickup?", m_bCanNPCPickup, 0)->SetHelpText("Can NPCs Pickup?");
	pScript->Prop_AddIDStr("Cinematic Attachment", m_cinematicAttachmentPoint, 0);
	pScript->Prop_AddDrp("Initial Physics Mode", (unsigned int&)m_nSetupMode, 0, g_dSetupModeDesc, 3);
	pScript->Prop_AddDrp("Pick Up Mode", (unsigned int&)m_pickupRule, 0, g_dPickUpRuleDesc, 3)->SetHelpText("Can AI pick this up? Or can AI pick this up after player picks it up.");
	pScript->Prop_AddGrp_("Pick up Sound", mSoundCanPickup, 0, __FILE__, __LINE__)->SetHelpText("");
}

// Not supported: asserts and returns false if an item is asked to react to a hit.
bool IPickup::Reaction_Handle(const TReactionExt& reaction, const TAttackCollision* pAttackCollision) // FUNCTION: SHH 0x104321d0
{
	ASSERTMSG(0, "No handler for item reacting to getting hit!");
	return false;
}

// Adds editor lines to the object triggered on pickup and to the starting owner.
void IPickup::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10432270
{
	IMesh::SlayEd_QueryDrawInfo(dList);
	if (m_pTriggerWhenPickedUp)
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenPickedUp, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (m_pInitToThisInventory)
		dList.Add(new TInstRenderDataLink(this, m_pInitToThisInventory, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
}


// Returns the matrix to draw the item with. Outside cinematics, an item that follows its owner is first moved
// to the owner's current pose.
const TMatrix4& IPickup::GetRenderPosition() const // FUNCTION: SHH 0x10432560
{

	if (!PlayingCinematic() && m_moveMode == 2)
	{
		const_cast<IPickup*>(this)->m_tempReturnRenderMatrix = const_cast<IPickup*>(this)->UpdateHeldPosition(TGO::GetElapsedTimeThisFrame(), true);

		return m_tempReturnRenderMatrix;
	}

	return Mtx_GetWorld();
}









// Outputs the item's mesh and its mesh settings. Always returns true.
bool IPickup::Inventory_MeshGet(TGMMeshSpec*& _spec, TGMMesh*& _mesh) // FUNCTION: SHH 0x104325f0 // Awaiting byte comparison for the mesh output assignments.
{
	_spec = &mesh;
	_mesh = m_pMesh;
	return true;
}
// Returns whether the item starts without an owner, or waits for a trigger before it joins one.
bool IPickup::AutoGhostForGiveController() // FUNCTION: SHH 0x10432620
{
	if (!((!m_bInitToPlayerInventory && !m_pInitToThisInventory.GetPtr()) || m_bWaitForTriggerToInitOwner))
		return false;
	return true;


}
// Hides the item on behalf of the inventory and remembers that the inventory did it.
void IPickup::Inventory_Ghost() // FUNCTION: SHH 0x10432670
{
	s_bInventoryGhosting = true;
	if (!Ghosted())
		m_bGhostedByInventory = true;
	Ghost();
	s_bInventoryGhosting = false;
}
// Shows the item again, but only if it was the inventory that hid it.
void IPickup::Inventory_UnGhost() // FUNCTION: SHH 0x104326c0
{
	s_bInventoryGhosting = true;
	if (m_bGhostedByInventory && Ghosted())
		UnGhost();
	s_bInventoryGhosting = false;
}
// Hides the item with its model and effect, and puts its own mesh back if it is not upgraded.
void IPickup::Ghost() // FUNCTION: SHH 0x10432710
{
	if (!s_bInventoryGhosting)
		m_bGhostedByInventory = false;

	IMesh::Ghost();

	if (m_pUpgrade && !m_bIsUpgraded)
	{
		if (m_pUpgrade->m_pFXEvent)
			m_pUpgrade->m_pFXEvent->SetGhosted(true);
	}
	else if (m_pFXEvent)

		m_pFXEvent->SetGhosted(true);

	m_bVisible = false;

	if (m_pOldMesh && !m_bIsUpgraded)
	{
		m_pMesh = m_pOldMesh;
		m_pOldMesh = 0;
	}






	if (m_pMesh)
		m_pMesh->m_pModel->SetVisible(false);




}
// Shows the item, with the mesh and effect of its upgrade if it has one, and resets its bodies.
void IPickup::UnGhost() // FUNCTION: SHH 0x10432840
{
	if (!s_bInventoryGhosting)
		m_bGhostedByInventory = false;







	if (m_pUpgrade && m_bIsUpgraded && m_pUpgrade->m_pMesh)
	{
		if (!m_pOldMesh)
			m_pOldMesh = m_pMesh;

		m_pMesh->m_pModel->SetVisible(false);
		m_pMesh = m_pUpgrade->m_pMesh;
	}



	IMesh::UnGhost();

	if (m_pUpgrade && m_bIsUpgraded)
	{
		if (m_pUpgrade->m_pFXEvent)
			m_pUpgrade->m_pFXEvent->SetGhosted(false);
	}


	else if (m_pFXEvent)

		m_pFXEvent->SetGhosted(false);

	m_bVisible = true;







	if (m_pMesh)
		m_pMesh->m_pModel->SetVisible(true);
	if (m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& dBodies = m_physicsRep->GetRigidBodies();
		unsigned int nBodies = dBodies.Length();
		for (unsigned int i = 0; i < nBodies; i++)
		{
			dBodies[i]->Disable();
			dBodies[i]->SetWorldTransform(Mtx_GetWorld());
			dBodies[i]->Enable();
		}
	}
}
// Adds a blue line for the velocity of a loose item to the mesh's debug drawing.
void IPickup::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x10432aa0
{

	IMesh::Render_Debug(options);

	if (options.drawVelocity && m_moveMode == 1)
	{
		TMatrix4 tmWorld(Mtx_GetWorld());

		TRGBA color(0.7f, 0.0f, 0.0f, 1.0f);


		TRnd3DPrim::Line(tmWorld, tmWorld.rl, tmWorld.rl + GetVelocity(), 1.0f, color, false, -1);
	}
}















































































































































































// Lets a carried item take over one that was just picked up; returning true makes the inventory delete the new
// item. The base item never does.
bool IPickup::HandlePickup(IPickup* pickedUpItem) // FUNCTION: SHH 0x10432b70
{
	return false;
}
// Makes the character the owner and fixes the item to one of its bones, with collision off.
void IPickup::AttachToCharacter(ICharacter* pCharacter, const TMatrix4& attachLoc, short boneIndex) // FUNCTION: SHH 0x10432b80
{

	TGMMeshSpec* pMeshSpec;
	TGMMesh* pMesh;
	m_attachInv.Identity();

	static TIDString id = TIDStringLiteral("PickupAttachment");
	if (pCharacter->Mesh_Get(pMeshSpec, pMesh))
		SetAttachment(pCharacter->Attachment_AddWorld(id, attachLoc, boneIndex));
	else
		SetAttachment(pCharacter->Attachment_Add(id, attachLoc));

	SetOwner(pCharacter);
	SetVelocity(TVector(0.0f, 0.0f, 0.0f));
	m_moveMode = 2;

	Hier_SetParent(pCharacter);

	ASSERT(!Disabled());

	SetCollision(false, false, true, false);
}
// Returns the owner if it is a character, or null.
ICharacter* IPickup::CharacterOwner() const // FUNCTION: SHH 0x10432d40
{
	if (!m_bCharacterOwner)
		return 0;
	return static_cast<ICharacter*>(TGO::GetObject(m_owner, false));
}
// Returns the object that owns the item, or null if there is none.
IObject* IPickup::Owner() const // FUNCTION: SHH 0x10432d80
{
	return TGO::GetObject(m_owner, false);
}
// Changes the attachment point that the item follows and releases the previous one.
void IPickup::SetAttachment(TGMAttachment* pAttach) // FUNCTION: SHH 0x10432da0
{
	if (m_pAttachment == pAttach)
		return;

	if (Owner())
		Owner()->Attachment_Release(m_pAttachment);
	m_pAttachment = pAttach;
}
// Changes the second attachment point, for items held in both hands, and releases the previous one.
void IPickup::SetAttachment2(TGMAttachment* pAttach) // FUNCTION: SHH 0x10432e00
{
	if (m_pAttachment2 == pAttach)
		return;

	if (Owner())
		Owner()->Attachment_Release(m_pAttachment2);
	m_pAttachment2 = pAttach;
}
// Makes any object the owner and fixes the item to it at the given matrix.
void IPickup::AttachToObject(IObject* pObject, const TMatrix4& attachLoc) // FUNCTION: SHH 0x10432e60
{
	static TIDString id = TIDStringLiteral("PickupAttachment");
	SetAttachment(pObject->Attachment_Add(id, attachLoc));

	SetOwner(pObject);
	SetVelocity(TVector(0.0f, 0.0f, 0.0f));
	m_moveMode = 2;
}
// Makes the object the owner if it has this attachment point, but Position() then chooses the point anew.
void IPickup::AttachToObjectAt(IObject* pAttachTo, const TIDString idsAttachPntName) // FUNCTION: SHH 0x10432f60
{
	TGMAttachment* pAttach = pAttachTo->Attachment_Get(idsAttachPntName, false);

	if (!pAttach)
		return;

	SetAttachment(pAttach);

	SetOwner(pAttachTo);
	SetVelocity(TVector(0.0f, 0.0f, 0.0f));

	m_moveMode = 2;
	Position();
}
// Ignores damage by other items (except in the game "Indy"), and all damage while the player cannot drop it.
void IPickup::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x10433060
{
	if (m_bPlayerCannotDrop)
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
		return;
	}


	static bool s_bGameIndy = StrICmp("Indy", TGO::Interface_GetGameName()) == 0;
	if (!s_bGameIndy && params.m_pDamage->pObjectAttacker != this && rtti_cast<IPickup>(params.m_pDamage->pObjectAttacker))
	{


		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;

		return;
	}




	IMesh::Event_TakeDamage(params);
}
// Gives the item to a new owner, frees it from parent and children, and fires its pickup trigger.
void IPickup::BePickedUp(ICharacter* pNewOwner) // FUNCTION: SHH 0x104331a0
{
	BeOwned(pNewOwner);










	m_spinRotation.angle = 0.0f;


	Hier_SetParent(0);
	TArray<IInstancePtr<IObject> > dChildren;
	Hier_GetChildren(dChildren);

	for (int i = 0; i < dChildren.Length(); i++)
		dChildren[i]->Hier_SetParent(0);


	if (m_pTriggerWhenPickedUp)
	{
		SendTrigger(m_pTriggerWhenPickedUp, false);


		if (m_bTriggerWhenPickedUpOnlyOnce)
			m_pTriggerWhenPickedUp = 0;
	}

	FadeUp(1.0f, 0);
}
// Makes the character the owner and forgets any attack in progress.
void IPickup::BeOwned(ICharacter* pCharacter) // FUNCTION: SHH 0x10433320 // Awaiting byte comparison for the virtual owner assignment.
{
	ClearAttackData();

	SetOwner(pCharacter);
}
// Hangs the item on its wear point on the owner, with collision off.
void IPickup::BeWorn() // FUNCTION: SHH 0x10433350
{
	Sleep_Allow(false);

	m_bUseWearAttachment = true;

	m_moveMode = 2;
	ASSERT(!Disabled());
	SetCollision(false, false, true, false);

	Position();
}
// Returns whether both items are worn at the same attachment point.
bool IPickup::UseSameWearAttachment(IPickup* pCompare) // FUNCTION: SHH 0x104333f0
{
	if (pCompare)
		if (!m_wearAttachmentPoint.IsEmpty())
			if (pCompare->m_wearAttachmentPoint == m_wearAttachmentPoint)
				return true;
	return false;
}
// Puts the item in the character's hand with collision off, either visible or hidden.
void IPickup::BeHeld(ICharacter* pCharacter, bool bShow) // FUNCTION: SHH 0x10433470
{
	Sleep_Allow(false);

	m_pPickupRules = pCharacter ? pCharacter->pScriptData->nav.GetPickupRule(this) : 0;

	if (m_pickupRule == 2 && pCharacter == TGO::GetPlayer())
		m_pickupRule = 0;










	m_fadePercent = 0.0f;
	m_bNoDamage = false;
	m_bUseWearAttachment = false;
	UnGhost();
	m_bHoldPosition = false;
	ASSERT(!Disabled());
	SetCollision(false, false, true, false);

	m_attachInv.Identity();

	SetVelocity(TVector(0.0f, 0.0f, 0.0f));

	if (bShow)
		m_moveMode = 2;

	SetVisible(bShow);

	if (Owner() != pCharacter)
		BeOwned(pCharacter);

	Position();
}
// Plays nothing; it only shows a message if the item has no mesh.
void IPickup::PlayAnimation(char* pszAnim, bool loop, float speed, short skipTicks, float fTweenTime) // FUNCTION: SHH 0x10433640
{
	if (!m_pMesh)

		TGO::UIMessage(TString("No mesh for currently held item %s.", GetScriptName()), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);








}

// Stops nothing; it only shows a message if the item has no mesh.
void IPickup::StopAnimation() // FUNCTION: SHH 0x10433710
{
	if (!m_pMesh)

		TGO::UIMessage(TString("No mesh for currently held item %s.", GetScriptName()), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);







}

// Fixes the item's current offset to its owner, or lets it follow the hand again.
void IPickup::LockPosition(bool bLock) // FUNCTION: SHH 0x104337e0
{
	m_bLockPosition = bLock;
	TMatrix4 mOwnerInverse;
	Matrix4Inverse(&mOwnerInverse, &CharacterOwner()->Mtx_GetWorld());
	m_lockOffset = Mtx_GetWorld() * mOwnerInverse;
}
// Attaches the item to a point on its owner, lined up by a point on the item if one is named.
void IPickup::Attach(const TIDString& objectAttachment, const TIDString& pickUpAttachment) // FUNCTION: SHH 0x104338a0
{
	ASSERTMSG(Owner(), "No owner.");

	IObject* pOwner = Owner();
	TGMAttachment* pAttachment = pOwner->Attachment_Get(objectAttachment, false);

	if (!pAttachment)
	{
		pAttachment = Owner()->Attachment_Add(objectAttachment, Owner()->Mtx_GetWorld());
		pAttachment->m_bDelete = false;
	}


	SetAttachment(pAttachment);

	ASSERTMSG(m_pAttachment, TErrorString("Could not find the attachment %s on this character.", objectAttachment.ToCharPtr()));
	if (!pickUpAttachment.IsEmpty() && Mesh())
	{
		TGMAttachment* grabAttachment = Attachment_Get(pickUpAttachment, false);
		if (!grabAttachment)
			grabAttachment = Attachment_Add(pickUpAttachment, Mtx_GetWorld());

		ASSERTMSG(grabAttachment, TErrorString("Unable to find attachment point %s on pickup to hold this object.", pickUpAttachment.ToCharPtr()));
		m_attachInv = grabAttachment->GetOffsetInverse();
		Attachment_Release(grabAttachment);
	}
	else
		m_attachInv.Identity();
}
// Attaches the item to a bone of the owning character, at the given offset.
void IPickup::Attach(const TIDString& boneName, const TMatrix4& offSet) // FUNCTION: SHH 0x10433bd0
{


	m_attachInv.Identity();
	if (ICharacter* pOwner = CharacterOwner())
	{
		static TIDString id = TIDStringLiteral("PickupAttachment");
		short boneIndex;
		if (pOwner->GetBoneIndex(boneName, boneIndex))
			SetAttachment(pOwner->Attachment_AddLocal(id, offSet, boneIndex));
		else
			ASSERTMSG(FALSE, TErrorString("Can't find bone %s on owner.", boneName.ToCharPtr()));
	}
	else
		ASSERTMSG(FALSE, "Pickup should have character owner.");
}
// Hides the item and turns off its collision while it is in the inventory.
void IPickup::Pack() // FUNCTION: SHH 0x10433d80
{
	Ghost();









	m_moveMode = 0;
	ASSERT(!Disabled());
	SetCollision(false, false, true, false);
}
// Shows or hides the item and updates the way its owner carries it.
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
// Lets the item loose from its parent and attachments to move under physics at this velocity.
void IPickup::AddMotion(const TVector& wsVel) // FUNCTION: SHH 0x10433eb0
{
	PhysicsLog(this, 0, TString("::AddMotion()"));

	SetAttachment(0);
	SetAttachment2(0);

	SetVelocity(wsVel);

	m_moveMode = 1;
	SetGravity();
	Hier_SetParent(0);
	PrepareCollisionForPhysicsMode();
}











// Does nothing in the base item; called when the item is about to move under physics.
void IPickup::PrepareCollisionForPhysicsMode() // FUNCTION: SHH 0x10433f70
{




























}
// Turns collision on for an item with a sphere bound, but no item ever gets one, so it has no effect.
void IPickup::PrepareCollisionForNonPhysicsMode() // FUNCTION: SHH 0x10433f80
{
	if (m_hSphereBound >= 0)
	{

		ASSERT(!Disabled());
		SetCollision(true, false, true, false);


		ASSERT(!Disabled());
	}
}



// Returns whether the item may be put away in the inventory; the base item treats all characters alike.
bool IPickup::CanPack(ICharacter* pCharacter) const // FUNCTION: SHH 0x10434030
{
	return m_bCanPack;
}

// Sets the item spinning around a random axis. A spin of 0 or less is ignored.
void IPickup::AddSpin(float spin) // FUNCTION: SHH 0x10434050
{
	if (spin <= 0.0f)
		return;


	m_spinAxis = TVector(TGO::Rand(1.0f), TGO::Rand(1.0f), TGO::Rand(1.0f)).Normal();
	m_spinRotation.Set(m_spinAxis, spin / 60.0f);
}

// Returns whether the item ignores this object, or the character whose capsules it is.
bool IPickup::Ignores(const IObject* pObject) const // FUNCTION: SHH 0x10434150
{
	for (int i = 0; i < m_dIgnoreObjects.Length(); i++)
	{
		IObject* pIgnoreObject = TGO::GetObject(m_dIgnoreObjects[i], false);
		if (!pIgnoreObject)
			continue;

		if (pObject == pIgnoreObject)
			return true;


		ICharacter* pCharacter = rtti_cast<ICharacter>(pIgnoreObject);

		if (pCharacter && pCharacter->pCapsules == pObject)
			return true;
	}

	return false;
}
// Offers the item as a target, marked for pickup if the character may take it, unless it is held.
void IPickup::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // FUNCTION: SHH 0x104341f0
{
	if (!IsHeld())
	{
		IMesh::GetAsTarget(aProspect, pTriggerer, aTransform);

		if (CanPickup(rtti_cast<ICharacter>(const_cast<IObject*>(pTriggerer))))

			aProspect.type |= GTARGETTYPE_PICKUP;
	}
}







// Attaches the item to its owner at the cinematic point, the wear point or the hand, and moves it there if it
// follows the owner. An item for both hands gets two points but isn't moved; if held, it causes a fatal error.
void IPickup::Position() // FUNCTION: SHH 0x10434260
{
	ASSERTMSG(Owner(), "Can't detect owner.");

	if (!m_cinematicAttachmentPoint.IsEmpty())
	{
		Attach(m_cinematicAttachmentPoint, TIDString());
	}
	else if (m_bUseWearAttachment)
	{

		TGMAttachment* objectAttachment = Attachment_Get(m_wearAttachmentPoint, true);
		ASSERTMSG(objectAttachment, "Could not find the attachment on this object.");


		TGMAttachment* ownerAttachment = Owner()->Attachment_Get(m_wearAttachmentPoint, true);
		ASSERTMSG(ownerAttachment, "Could not find the attachment on this character.");

		Attach(m_wearAttachmentPoint, m_wearAttachmentPoint);
	}
	else
	{
		static TIDString idAttRH = TIDStringLiteral("Att-RH");
		static TIDString idAttLH = TIDStringLiteral("Att-LH");

		switch (GetHand())
		{
		case 2:
			{
				TIDString* pAtt1 = &idAttRH;
				TIDString* pAtt2 = &idAttLH;

				SetAttachment(Owner()->Attachment_Get(*pAtt1, true));
				ASSERTMSG(m_pAttachment, "Could not find the attachment on this character.");

				SetAttachment2(Owner()->Attachment_Get(*pAtt2, true));
				ASSERTMSG(m_pAttachment2, "Could not find the attachment on this character.");

				TGMAttachment* grabAttachment = Attachment_Get(*pAtt1, true);
				ASSERTMSG(grabAttachment, "Unable to find attachment point on pickup to hold this object.");
				m_attachInv = grabAttachment->GetOffsetInverse();

				TGMAttachment* grabAttachment2 = Attachment_Get(*pAtt2, true);
				ASSERTMSG(grabAttachment2, "Unable to find attachment point on pickup to hold this object.");
			}
			break;







		case 1:
			Attach(idAttRH, idAttRH);
			break;
		case 0:
			Attach(idAttLH, idAttLH);
			break;
		case 3:
			{
				static TIDString idAttAux1 = TIDStringLiteral("Att-AUX1");
				Attach(idAttAux1, idAttAux1);
			}
			break;
		case 4:
			{
				static TIDString idAttAux2 = TIDStringLiteral("Att-AUX2");
				Attach(idAttAux2, idAttAux2);
			}
			break;
		}
	}

	UpdateHeldPosition(0.0f, true);
}
float IPickup::GetInitialHealth() // FUNCTION: SHH 0x10434b70
{
	return IMesh::GetInitialHealth();
}
// Adds to the pickup watch mode whether the item is held and, twice, how it moves.
bool IPickup::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10434b90
{
	bool bResult = IMesh::GetDebugWatchInfo(dList, mode, worldOrigin);

	if (mode == WATCHMODE_UNK12)
	{
		TWatchText text;


		text.color.Set(255, 255, 255, 255);
		text.string = IsHeld() ? "Held" : "Not-Held";

		dList.Add(text);

		switch (m_moveMode)
		{
		case 0:
			text.string = "None";
			break;
		case 1:
			text.string = "Physics";
			break;
		case 2:
			text.string = "Control";
			break;
		default:
			text.string = "[UNDEFINED]";
			break;
		}

		dList.Add(text);


		dList.Add(text);
















		bResult = true;
	}
	return bResult;
}


























// Adds random spread to a shot's direction: none at accuracy 1, the most at 0. Other characters spread their
// shots far more than the player. Does nothing if no character owns the item.
void IPickup::ApplyAccuracy(TVector& vDir, float fAccuracy) // FUNCTION: SHH 0x10434cd0
{
	float fSpread;
	float fInaccuracy;
	ICharacter* pCharacter = CharacterOwner();
	if (!pCharacter)
		return;
	else if (pCharacter == TGO::GetPlayer())
		fSpread = 0.05f;
	else
		fSpread = 0.55f;

	fAccuracy = MathRange(fAccuracy, 0.0f, 1.0f);
	if (fAccuracy == 1.0f)
		return;
	fInaccuracy = 1.0f - fAccuracy;
	vDir.x += fInaccuracy * fSpread * TGO::RandUnit();
	vDir.y += fInaccuracy * fSpread * TGO::RandUnit();
	vDir.z += fInaccuracy * fSpread * TGO::RandUnit();
	vDir.Normalize();
}
// Sets the model's opacity from the fade, or a yellow tint in wireframe mode.
void IPickup::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10434e20
{
	if (!m_pMesh || !m_pMesh->m_pModel.IsResourceValid())
		return;

	if (IStandard->base.pIF->pDynamicParams->conRenderOptions.wire)
	{
		m_pMesh->m_pModel->VisualHint_Tint(1.0f, TRGB(0.0f, 0.0f, 0.0f), TRGB(1.0f, 1.0f, 0.5f), false);
	}
	else if (!MathIsEqual(m_fadePercent, 0.0f, 0.01f))
	{
		m_pMesh->m_pModel->VisualHint_Tint(1.0 - m_fadePercent, TRGB(1.0f, 1.0f, 1.0f), TRGB(m_ambient), false);
	}
	else if (IsHeld())
	{
		m_pMesh->m_pModel->VisualHint_Tint(1.0f, TRGB(1.0f, 1.0f, 1.0f), TRGB(m_ambient), false);
	}
}

// FUNCTION: SHH 0x10438050 ?GetTypeInfo@?$TScriptDefTemplate@UIPickup@@@@UAE?AUTTypeInfoPrim@@XZ



// FUNCTION: SHH 0x10437ed0 ?CreateInstance@?$TScriptDefTemplate@UIPickup@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10438080 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPickup@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x10437ce0 ?At@?$TArray@UTCapsuleDef@@@@QBEABUTCapsuleDef@@H@Z


// FUNCTION: SHH 0x10437de0 ?At@?$TArray@UTGlobalCue@@@@QAEAAUTGlobalCue@@H@Z

// FUNCTION: SHH 0x10437b40 ??_GIPickup@@UAEPAXI@Z
// FUNCTION: SHH 0x10438220 ??_G?$TScriptDefTemplate@UIPickup@@@@UAEPAXI@Z
