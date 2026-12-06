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
#include "../../GMesh/GMAttachment.h"
#include "ReactionSystem.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "GWatchState.h"
#include "StdMathQuat.h"
#include "CharScriptImplement.h"
#include "ICharacterCapsules.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "AI.h"
#include "GameCharState.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "TInstRenderData.h"
template<bool bEnabled> struct TCrashDataGuard {
	TCrashDataGuard(TCrashArea crashArea, int crashId, const char* crashData) : m_savedContext(crashArea, crashId, crashData) { m_savedContext = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(crashArea, crashId, crashData)); }
	~TCrashDataGuard() { IStandard->base.pIF->PopCrashDataContext(m_savedContext); } // FUNCTION: SHH 0x10437ca0
private:
	TCrashDataContext m_savedContext;
};
#include "GAttackCollision.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../GMesh/GMAnimMeshAHO.h"











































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






















































static int s_nTestMatrixCount;
static IPickup* s_pTestMatrixPickup;
void AddTestMatrix(IPickup* pThis, const TMatrix4& target, float elapsedTime) // FUNCTION: SHH 0x1042c9a0
{
}







































float L_ApproxCapsuleRadius(float capsuleLength, float capsuleRadius) // FUNCTION: SHH 0x1042c9b0
{
	if (capsuleLength * 0.5 < capsuleRadius)


		return capsuleLength * 0.75 + capsuleRadius;



	return (capsuleLength * 0.5 + capsuleRadius) * 0.5;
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












IPickup::~IPickup() // FUNCTION: SHH 0x1042d060
{
	if (pReactionTable)
		TReactionTable::Uncache(pReactionTable, true);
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



const GSound& IPickup::GetPickupSound() const // FUNCTION: SHH 0x1042db30
{
	return mSoundCanPickup;
}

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

bool IPickup::PlayPickupSound() // FUNCTION: SHH 0x1042dc90
{
	if (mSoundCanPickup.IsPlaying())
		mSoundCanPickup.Stop();
	return mSoundCanPickup.Play();
}

void IPickup::InitInLevel() // FUNCTION: SHH 0x1042dcd0
{
	IMesh::InitInLevel();
}void IPickup::RegisterStreamingMesh() // STUB: SHH 0x1042dcf0 // TFileName stack alignment [ebp-0x8e] vs [ebp-0x90] (StdFileName.h wall)
{
	TResource<TRndModel> pRes;
	TFileName fileName;
	mesh.GetResourceLockName(fileName);
	{
		TFileName lowerName(fileName.GetFile(REMOVE_EXT), LOWERCASE);
		IStandard->base.pIF->Res()->GetResource(pRes, lowerName, RESOURCETYPE_MODEL);
	}
	if (pRes.CanBeStreamed())
		IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pRes.m_pResBase, this, 0, StreamingCallbackLoad, StreamingCallbackActivate, StreamingCallbackDeactivate, StreamingCallbackUnload);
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


void IPickup::UpdatePhysicsAndCollisions(const TGTickParams& params) // FUNCTION: SHH 0x1042ed70
{
	TCrashDataGuard<true> guard(CRASH_USER, id, "IPickup::UpdatePhysicsAndCollisions 1");
	if (!m_bHoldPosition)
		UpdatePhysics(params.elapsed);
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "IPickup::UpdatePhysicsAndCollisions 2", id);
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "IPickup::UpdatePhysicsAndCollisions 3", id);
}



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


















void IPickup::Event_NoRoomInInventory() // FUNCTION: SHH 0x1042f710
{
	Log("No room in inventory - add a UI message for your game or set m_maxPack to be 0 ( infinite pickups allowed ).");
}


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

TMatrix4 IPickup::GetTwoHandedTransform() // FUNCTION: SHH 0x1042fed0
{
	ASSERTMSG(false, "You should handle this in the derived class - look at IShovel for an example.");
	return m_pAttachment->GetWorld();
}


TMatrix4 IPickup::GetAlignmentMatrix(const TVector& path) // STUB: SHH 0x1042ff80 // TVector::Normal expanded in retail (StdMathVector.h lever #25)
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























































void IPickup::Event_ChangeSector(const ISectorInfo* pNewSector, const ISectorInfo* pOldSector) // FUNCTION: SHH 0x10430520
{

}

void IPickup::Reset() // FUNCTION: SHH 0x10430530
{
	ASSERT(!Disabled());

	SetCollision(false, false, true, false);
}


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
		s_pTestMatrixPickup = this;
		s_nTestMatrixCount = 0;
		AddTestMatrix(this, Mtx_GetWorld(), 0.03f);
	}

	Mem_PopCategory("IPickup::SetCollision");
}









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

void IPickup::ClearAttackData() // FUNCTION: SHH 0x10430940 // Awaiting byte comparison for the attack data reset.
{
	m_pPickupAttackerSequence = 0;
	m_pickupAttackerLabel = "";
}

void IPickup::SetAttackerSequence(ICharacter* pCharacter) // FUNCTION: SHH 0x10430970
{
	m_pPickupAttackerSequence = pCharacter ? pCharacter->pState->GetCurrentSequence() : 0;
	m_pickupAttackerLabel = pCharacter ? pCharacter->pState->m_label : "";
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
















TReactionTable* IPickup::UseReactionTable() // FUNCTION: SHH 0x10430e10
{
	return pReactionTable;
}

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

void IPickup::AdjustStickPoint(ICharacter* pCharacter, TMatrix4& stickPoint) // FUNCTION: SHH 0x10430fa0
{
	TMatrix4 tmStickPoint(stickPoint);
	tmStickPoint.rl.Zero();
}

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



void IPickup::Event_BumpEnv(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10431790
{
	if (m_moveMode == 2)
	{
		output.m_ignoreCollision = true;
	}
	else if (m_moveMode == 1)
	{
		PhysicsLog(this, 0, TString("::Event_BumpEnv : Hit %s", params.m_pTouched ? params.m_pTouched->GetScriptName() : "world"));






		if (!StickToWorld(params, output))




			IMesh::Event_Bump(params, output);











		SetOwner(0);
	}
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




	if (pRestUponObject && !Hier_IsChild(pRestUponObject))

		Hier_SetParent(pRestUponObject);



	if (m_pFXEvent)

		m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));

}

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


bool IPickup::Reaction_Handle(const TReactionExt& reaction, const TAttackCollision* pAttackCollision) // FUNCTION: SHH 0x104321d0
{
	ASSERTMSG(0, "No handler for item reacting to getting hit!");
	return false;
}


void IPickup::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10432270
{
	IMesh::SlayEd_QueryDrawInfo(dList);
	if (m_pTriggerWhenPickedUp)
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenPickedUp, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (m_pInitToThisInventory)
		dList.Add(new TInstRenderDataLink(this, m_pInitToThisInventory, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
}




const TMatrix4& IPickup::GetRenderPosition() const // FUNCTION: SHH 0x10432560
{

	if (!PlayingCinematic() && m_moveMode == 2)
	{
		const_cast<IPickup*>(this)->m_tempReturnRenderMatrix = const_cast<IPickup*>(this)->UpdateHeldPosition(TGO::GetElapsedTimeThisFrame(), true);

		return m_tempReturnRenderMatrix;
	}

	return Mtx_GetWorld();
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

















































































































































































bool IPickup::HandlePickup(IPickup* pickedUpItem) // FUNCTION: SHH 0x10432b70
{
	return false;
}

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

void IPickup::AttachToObject(IObject* pObject, const TMatrix4& attachLoc) // FUNCTION: SHH 0x10432e60
{
	static TIDString id = TIDStringLiteral("PickupAttachment");
	SetAttachment(pObject->Attachment_Add(id, attachLoc));

	SetOwner(pObject);
	SetVelocity(TVector(0.0f, 0.0f, 0.0f));
	m_moveMode = 2;
}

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

void IPickup::PlayAnimation(char* pszAnim, bool loop, float speed, short skipTicks, float fTweenTime) // FUNCTION: SHH 0x10433640
{
	if (!m_pMesh)

		TGO::UIMessage(TString("No mesh for currently held item %s.", GetScriptName()), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);








}


void IPickup::StopAnimation() // FUNCTION: SHH 0x10433710
{
	if (!m_pMesh)

		TGO::UIMessage(TString("No mesh for currently held item %s.", GetScriptName()), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);







}


void IPickup::LockPosition(bool bLock) // FUNCTION: SHH 0x104337e0
{
	m_bLockPosition = bLock;
	TMatrix4 mOwnerInverse;
	Matrix4Inverse(&mOwnerInverse, &CharacterOwner()->Mtx_GetWorld());
	m_lockOffset = Mtx_GetWorld() * mOwnerInverse;
}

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


void IPickup::AddSpin(float spin) // FUNCTION: SHH 0x10434050
{
	if (spin <= 0.0f)
		return;


	m_spinAxis = TVector(TGO::Rand(1.0f), TGO::Rand(1.0f), TGO::Rand(1.0f)).Normal();
	m_spinRotation.Set(m_spinAxis, spin / 60.0f);
}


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

void IPickup::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // FUNCTION: SHH 0x104341f0
{
	if (!IsHeld())
	{
		IMesh::GetAsTarget(aProspect, pTriggerer, aTransform);

		if (CanPickup(rtti_cast<ICharacter>(const_cast<IObject*>(pTriggerer))))

			aProspect.type |= GTARGETTYPE_PICKUP;
	}
}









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
