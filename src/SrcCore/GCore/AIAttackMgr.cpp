// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "XMLHeader.h"
#include "AIAttackMgr.h"
#include "AI.h"
#include "gobjects\ICharacter.h"
#include "StdDynArray.hpp"
#include "../GScriptCore/Scripting.h"
#include "StdAssert.h"
#include "GObjects/GameCharState.h"
#include "GObjects/GO.h"
#include "AIBrain.h"
#include "AIAttributes.h"
TArray<int> TAIAttackMgr::TDecisionGroup::s_dApproach;
TArray<int> TAIAttackMgr::TDecisionGroup::s_dRetreat;
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GObjects/CharacterInventory.h"
#include "GObjects/AttackTable.h"
#include "AITools.h"
#include "GObjects/CharScriptImplement.h"
#include "AITriggers.h"
#include "AIConditions.h"
#include "AIEvents.h"
#include "IAIHint.h"
#include "AIStateBase.h"
#include "StdMathPlane.h"
#include "AIMgr.h"
#include "GObjects/GCharGrappling.h"

#define LOG_TRANS_INFO(msg) if (IStandard->base.pIF->pDynamicParams->logTransInfo) Log(msg)





























// Starts without an AI, a planned attack or a block. Initialize() must be called before use.
TAIAttackMgr::TAIAttackMgr() // FUNCTION: SHH 0x105e6130
	: m_pAI(0),
	  m_pCharacter(0),
	  m_pPlannedAttack(0),
	  m_pBranchSequence(0),
	  m_pLastEnemySequence(0),
	  m_pCounterSequence(0),
	  m_pSelectedAttack(0),
	  m_pCurrentAttack(0),
	  m_bDoingHelplessAttack(false),
	  m_bFailBlock(false),
	  m_bAttackIsInRange(false),
	  m_lastEnemyAttackSpeed(0),
	  m_lastEnemyAttackFlags(0),
	  m_bPlanningCounter(false),
	  m_bCurrentlyCountering(false),
	  m_bSetBranchSequence(false),
	  m_hCounterCharacter(0),
	  m_fPendingAttackRangeMin(0.0f),
	  m_fPendingAttackRangeMax(0.0f),
	  m_fThrowWaitTime(0.0f),
	  m_fBlockChargeTime(0.0f),
	  m_fBlockChargedTime(0.0f),
	  m_bCanAttackHelpless(false),
	  m_bPlanningBlock(false),
	  m_bEnemyWasAttacking(false)
{

}

// Nothing to release beyond the members.
TAIAttackMgr::~TAIAttackMgr() // FUNCTION: SHH 0x105e6290
{
}







// Connects the manager to its AI and chooses the first random hit counts for blocking. Returns false and
// asserts if the AI or its character is missing.
bool TAIAttackMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x105e62f0 // Verify the two assert sites and the character setup call.
{
	if (!pAI)
	{
		ASSERTMSG(0, "TAIAttackMgr::Initialize(): Invalid AI ptr.");
		return false;
	}

	if (!pAI->m_pCharacter)
	{
		ASSERTMSG(0, "TAIAttackMgr::Initialize(): AI does not have a character.");
		return false;
	}



	m_pAI = pAI;
	m_pCharacter = pAI->m_pCharacter;
	ResetAutoBlockVars();

	return true;
}
bool TAIAttackMgr::IsEnemyInRange(float fRange) // FUNCTION: SHH 0x105e6430
{
	if (m_pAI->GetBrain()->Get_DistanceToEnemy() <= fRange)
	{
		return true;
	}

	return false;
}
// Returns the character that the AI has as its target, or null if the target is not a character.
ICharacter* TAIAttackMgr::GetCurrentEnemy() // FUNCTION: SHH 0x105e6470
{
	ICharacter* pEnemy = TAITools::GetCharacterObject(m_pAI->GetBrain()->Get_TargetObject());
	return pEnemy;
}
// Returns the character that was the AI's target before the current one, or null if there was none.
ICharacter* TAIAttackMgr::GetPreviousEnemy() // FUNCTION: SHH 0x105e64b0
{
	ICharacter* pEnemy = TAITools::GetCharacterObject(m_pAI->GetBrain()->Get_PreviousTargetObject());
	return pEnemy;
}

// Starts a planned block, and ends it when the enemy is too far. True while blocking, unless fully committed.
bool TAIAttackMgr::UpdateBlock(float fElapsed) // FUNCTION: SHH 0x105e64f0
{
	if (m_bPlanningBlock)
	{
		m_fBlockChargedTime += fElapsed;
		if (m_fBlockChargedTime < m_fBlockChargeTime)
		{

			AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWACTIONS, m_pAI, "Attack", TString("AI is charging up to do a block.  Skill level determined how long the block would take to charge.  Remaining: %.2f", m_fBlockChargeTime - m_fBlockChargedTime));
			return true;
		}
		else
		{
			m_pAI->GetBrain()->Set_IsBlocking(true);
		}
	}






	m_bPlanningBlock = false;
	m_fBlockChargedTime = 0.0f;
	if (m_pAI->GetBrain()->Get_DistanceToEnemy() > m_pAI->GetAttributes()->Get_BlockRange())
	{



		m_pAI->GetBrain()->Set_IsBlocking(false);
	}
	if (m_pAI->GetBrain()->Get_IsBlocking() && !IsFullyCommitted())
		return true;

	return false;
}
// Keeps the AI from blocking this enemy move and normally all later ones. Only ClearBlock() lifts this.
void TAIAttackMgr::FailBlock() // FUNCTION: SHH 0x105e66b0
{
	m_bFailBlock = true;
}

// Takes the chosen branch move once it is in range. True while there is one, which holds back other attacks.
bool TAIAttackMgr::UpdateBranch(float fElapsed) // FUNCTION: SHH 0x105e66d0
{

	if (!m_pBranchSequence)
	{
		AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWACTIONS, m_pAI, "Attack", TString("No branch is currently selected."));
		return false;
	}




	const TArray<TAITrans>& dTransList = GetTransList();



	for (int i = 0; i < dTransList.Length(); i++)
	{
		if (dTransList[i].pSequence == m_pBranchSequence)
		{
			if (dTransList[i].bValidRange)
			{

				m_pAI->GetEvents()->HandleEvent(AIEVENT_AttackedEnemyMelee, 0);

				AcceptTrans(i);
				InformTransAccepted(dTransList[i]);
				AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWACTIONS, m_pAI, "Attack", TString("AI is taking the branch \"%s\"", m_pBranchSequence->GetName()));
				return true;
			}
		}
	}

	AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWACTIONS, m_pAI, "Attack", TString("AI is waiting for branch \"%s\"", m_pBranchSequence->GetName()));
	return true;
}

// Records that an attack was started: its time, and whether the next one may be made on a helpless enemy.
void TAIAttackMgr::InformTransAccepted(const TAITrans& trans) // FUNCTION: SHH 0x105e6940
{

	TAITools::HandleAIInCombat(m_pAI);



	TAttackInfo attackInfo;
	if (!GetInfo(trans.pSequence, attackInfo))
		return;

	m_pSelectedAttack = trans.pSequence;




	CancelPlannedAttack();


	if (m_pAI->m_pCharacter->m_script->m_scriptData->pState->IsCategory(trans.pSequence, _sqcat_counter))
	{
		m_pAI->ClearCounterStatus();
	}

	m_pAI->GetBrain()->Set_LastAttackTimeMelee(TAITools::GetElapsedTime());




	if (attackInfo.flags & 0x800) // the attack table's "Helpless" flag
	{
		m_bCanAttackHelpless = false;
	}
	else if (!(attackInfo.flags & 0x4)) // the attack table's "Taunt" flag
	{
		m_bCanAttackHelpless = true;
	}

	m_bDoingHelplessAttack = (attackInfo.flags & 0x800) > 0;

}
void TAIAttackMgr::UpdateCurrentAttack(float fElapsed) // FUNCTION: SHH 0x105e6ab0
{
	if (!m_pSelectedAttack && !m_pCurrentAttack)
		return;

	if (m_pCurrentAttack && !m_pAI->m_pCharacter->m_script->IsCurSequence(m_pCurrentAttack->GetSeqIndex()))
	{
		TAttackInfo attackInfo;
		if (!GetInfo(m_pCurrentAttack, attackInfo))
			return;

		float fDelay = TGO::RandInRange(attackInfo.delaymin, attackInfo.delaymax);
		m_dMoveDelayMap.Set(m_pCurrentAttack->GetSeqIndex(), TAITools::GetElapsedTime() + fDelay);
		m_pCurrentAttack = 0;


	}




	if (m_pSelectedAttack && m_pAI->m_pCharacter->m_script->IsCurSequence(m_pSelectedAttack->GetSeqIndex()))
	{
		m_pCurrentAttack = m_pSelectedAttack;
	}

}

// Starts the planned attack if it is safe, on offer and in range, and equips its weapon; otherwise cancels it.
// Returns false if the target was not seen for 2 seconds, or the attack is out of range or not on offer.
bool TAIAttackMgr::UpdateAttack(float fElapsed) // FUNCTION: SHH 0x105e6c90
{
	if (TAITools::GetElapsedTime() - 2.0 > m_pAI->GetBrain()->Get_TargetLastVisibleTime())
	{
		return false;
	}

	const TArray<TAITrans>& dTransList = GetTransList();

	if (!m_pPlannedAttack && IsFullyCommitted())
		SelectAttack();

	bool bFound = false;

	if (m_pPlannedAttack)
	{
		for (int i = 0; i < dTransList.Length(); i++)
		{
			if (dTransList[i].pSequence == m_pPlannedAttack)
			{
				bFound = true;
				const TAITrans& trans = dTransList[i];
				TAttackInfo attackInfo;
				GetInfo(trans.pSequence, attackInfo);




















				if (attackInfo.aiTrans.safeCheckX || attackInfo.aiTrans.safeCheckZ)
				{
					TVector vOffset((float)attackInfo.aiTrans.safeCheckX, 0.0f, (float)attackInfo.aiTrans.safeCheckZ);
					TVector vWorld = m_pAI->m_pCharacter->Mtx_GetWorld() * vOffset;
					if (!m_pAI->IsMoveSafe(vWorld, true, 8.0f))
					{
						CancelPlannedAttack();
						AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWACTIONS, m_pAI, "Attack", TString("Attack failed because the SafeMove check failed based on attack table values."));
						break;
					}
				}

				TArray<TString> dWeaponList;
				attackInfo.weaponName.GetMultiDelimited(dWeaponList, 3, ", ", false);
				for (int j = 0; j < dWeaponList.Length(); j++)
				{
					if (PrepareWeapon(dWeaponList[j]))
						break;
				}

				if (trans.bValidRange)
				{
					m_pAI->GetEvents()->HandleEvent(AIEVENT_AttackedEnemyMelee, 0);
					AcceptTrans(i);
					InformTransAccepted(trans);
					break;
				}
				else
				{
					if (IStandard->base.pIF->pDynamicParams->logTransInfo)
						Log("Attack move cannot be taken yet because it is not in range.");
					CancelPlannedAttack();
					return false;
				}
				break;
			}
		}

		if (!bFound)
		{
			if (IStandard->base.pIF->pDynamicParams->logTransInfo)
				Log("Attack could not be executed because it's no longer in the trans list.");
			CancelPlannedAttack();
			return false;
		}
	}

	return true;
}













































































































// Forgets the planned attack, so that a new one can be chosen.
void TAIAttackMgr::CancelPlannedAttack() // FUNCTION: SHH 0x105e72a0
{
	m_bDoingHelplessAttack = false;
	m_pPlannedAttack = 0;
}
// Fetches the attack table entry for a sequence. Returns false if there is none.
bool TAIAttackMgr::GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info) // FUNCTION: SHH 0x105e72c0
{
	return m_pAI->GetInfo(pSequence, info);
}
// Returns the moves that the character's current sequence can lead to.
const TArray<TAITrans>& TAIAttackMgr::GetTransList() // FUNCTION: SHH 0x105e72e0 // Compare the inlined selection of the character transition list.
{
	return m_pAI->m_pCharacter->pState->GetTransList();
}
// Lets the character continue with this move of the list instead of any other.
void TAIAttackMgr::AcceptTrans(int iTrans) // FUNCTION: SHH 0x105e7340 // Verify the call to TCharState::AcceptTrans.
{
	m_pAI->m_pCharacter->pState->AcceptTrans(iTrans);
}
// Returns true while the character plays a sequence that is marked as fully committed.
bool TAIAttackMgr::IsFullyCommitted() // FUNCTION: SHH 0x105e7370 // Compare the inlined category test.
{
	return m_pAI->m_pCharacter->pState->IsCurCategory(_sqcat_fullycommitted);
}
// Returns whether the attack may be chosen now. A move that is not on offer at the moment counts as valid.
bool TAIAttackMgr::IsAttackValid(scripting::TSequence* pSequence) // FUNCTION: SHH 0x105e73b0
{
	const TArray<TAITrans>& dTransList = GetTransList();



	for (int i = 0; i < dTransList.Length(); i++)
	{
		const TAITrans& trans = dTransList.At(i);

		if (trans.pSequence == pSequence)
			return ValidateTrans(trans);
	}



	return true;
}

// Returns true if the move may be chosen now. Tests its delay, chance, range and flags, and the enemy's state.
bool TAIAttackMgr::ValidateTrans(const TAITrans& trans) // FUNCTION: SHH 0x105e7420
{
	const scripting::TSequence* pSequence = trans.pSequence;
	TAttackInfo attackInfo;
	GetInfo(pSequence, attackInfo);

	float fDelayUntil = 0.0f;
	if (pSequence && m_dMoveDelayMap.Get(pSequence->GetSeqIndex(), fDelayUntil) && fDelayUntil > TAITools::GetElapsedTime())
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejected \"%s\" because it is delayed until at least %.2f", pSequence->GetName(), fDelayUntil));
		return false;
	}

	if (TGO::Rand(1.0f) > attackInfo.probability)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejected \"%s\" because probability of %.2f failed", pSequence->GetName(), attackInfo.probability));
		return false;
	}

	if ((attackInfo.flags & 0x2000) && m_fThrowWaitTime > 0.0f && !attackInfo.weaponName.IsEmpty())
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because the AI threw an item and wants to delay doing ranged moves for a while.", pSequence->GetName()));
		return false;
	}

	if (!(attackInfo.flags & 0x3000) && m_pAI->GetAttributes()->Get_AttacksRequireWalkable() && !m_pAI->GetBrain()->Get_TargetIsWalkable() && !IsMySequence(_sqcat_suspended))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because the target cannot be walked to directly.", pSequence->GetName()));
		return false;
	}

	if (!m_pCharacter->m_script->m_scriptData->pState->IsCategory(pSequence, _sqcat_attack))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because it is not a _seq_attack.", pSequence->GetName()));
		return false;
	}

	if (!IsRangeOK(trans, attackInfo))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because it's not in an acceptable range.", pSequence->GetName()));
		return false;
	}

	if (attackInfo.flags & 0x2)
	{
		if (m_lastEnemyAttackFlags & 0x1004002)
		{
			if (IStandard->base.pIF->pDynamicParams->logTransInfo)
				LOG_TRANS_INFO(TString("AI rejects \"%s\" because the enemy is doing a NoDodge or Dodge flagged move.", pSequence->GetName()));
			return false;
		}
		if (!(attackInfo.flags & 0x100000) && !IsEnemySequence(_sqcat_attack))
		{
			if (IStandard->base.pIF->pDynamicParams->logTransInfo)
				LOG_TRANS_INFO(TString("AI rejects \"%s\" because the enemy is not attacking.", pSequence->GetName()));
			return false;
		}
	}

	if ((attackInfo.flags & 0x1) && !DoGrabs(true))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejected \"%s\" because grabs are not currently valid.", pSequence->GetName()));
		return false;
	}

	if (m_pCharacter->m_script->m_scriptData->pState->IsCategory(pSequence, _sqcat_counter) && m_bPlanningCounter && !m_bCurrentlyCountering)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because it is a counter move and the AI is not currently planning to counter.", pSequence->GetName()));
		return false;
	}

	if ((attackInfo.flags & 0x4000000) && !(attackInfo.flags & 0x100000))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because it's a dead taunt.", pSequence->GetName()));
		return false;
	}

	if (!(attackInfo.flags & 0x400) && (attackInfo.flags & 0x800) && !m_bCanAttackHelpless)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because it is a helpless move.", pSequence->GetName()));
		return false;
	}

	if (!(attackInfo.flags & 0xc04) && (IsEnemyDown() || m_pAI->GetBrain()->Get_EnemyRecoverTime() > TAITools::GetElapsedTime()))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because the enemy is temporarily disabled.", pSequence->GetName()));
		return false;
	}

	if ((attackInfo.flags & 0x20) && !(attackInfo.flags & 0x100000) && !GetCurrentEnemy()->Health_Critical())
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because it is a kill attack and the enemy is not low on health.", pSequence->GetName()));
		return false;
	}

	if (attackInfo.bias <= 0.0f)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because the bias is 0.f", pSequence->GetName()));
		return false;
	}

	if (!m_pAI->GetBrain()->Get_TargetVisibleFromEye() && !(attackInfo.flags & 0x1000))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI rejects \"%s\" because the target is not visible and this is teleport attack.", pSequence->GetName()));
		return false;
	}

	if (m_pAI->m_pCharacter->SpecialHandleTrans(trans))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			LOG_TRANS_INFO(TString("AI was requested not to handle Trans by project-specific override, but using SpecialHandleTrans."));
		return false;
	}

	return true;
}








































// Returns true if the enemy cannot defend itself because it is reacting to a hit or lies on the ground. Always
// false for an enemy who is targeting this AI, and for a planned attack with the "NoMercy" flag.
bool TAIAttackMgr::EnemyIsHelpless() // FUNCTION: SHH 0x105e8af0
{



	ICharacter* pEnemy = TAITools::GetCharacterObject(m_pAI->GetBrain()->Get_TargetObject());
	if (pEnemy)
	{


		if (pEnemy == TGO::GetPlayer())
		{
			if (pEnemy->m_script->stalkTarget == TAITools::GetAIObjectID(m_pAI))
			{
				return false;
			}
		}
		else
		{




			TAI* pEnemyAI = pEnemy->GetAI();
			if (pEnemyAI)
			{
				if (pEnemyAI->GetBrain()->Get_TargetObject() == TAITools::GetAIObjectID(m_pAI))
				{
					return false;
				}
			}
		}
	}



















	TAttackInfo info;





	GetInfo(m_pPlannedAttack, info);

	unsigned int statusFlags = m_pAI->GetBrain()->Get_MeleeTargetStatusFlags();

	if ((statusFlags & 0x800 || statusFlags & 0x10 || statusFlags & 0x8) && !(info.flags & 0x400)) // the attack table's "NoMercy" flag
	{
		return true;
	}

	return false;
}

// Returns false without melee permission, when busy or leaving, just after first sight, or on helpless enemies.
bool TAIAttackMgr::AttackAllowed() // FUNCTION: SHH 0x105e8cc0
{


	IAIHint* pHint = m_pAI->GetBrain()->Get_DestinationHint();
	if (pHint && !pHint->CanAttackDuringTask())
	{
		return false;
	}




	if (!m_pAI->GetBrain()->Get_CanAttackMelee())
	{
		return false;
	}




	if (m_pAI->m_pCharacter->m_script->IMS_IsUsingIMS(0))
	{
		return false;
	}




	float fTimeSinceFirstSeen = TAITools::GetElapsedTime() - m_pAI->GetBrain()->Get_TargetFirstThreatSeenTime();
	if (fTimeSinceFirstSeen < m_pAI->GetAttributes()->Get_InitialAttackDelay())
	{
		return false;
	}




	if (EnemyIsHelpless())
	{
		return false;
	}




	if (m_pAI->GetActiveState(STATE_Goto))
	{
		TAIStateBase* pState = m_pAI->GetActiveState(STATE_Goto);
		if (pState && pState->GetStatus() == STATESTATUS_Ready)
		{
			TVector vToTarget = m_pAI->GetBrain()->Get_TargetPosition() - m_pAI->GetPosition();
			vToTarget.Normalize();

			TVector vToDest = m_pAI->GetBrain()->Get_DestPos() - m_pAI->GetPosition();
			vToDest.Normalize();

			if ((vToTarget ^ vToDest) < 0.3f)
			{
				return false;
			}
		}
	}

	return true;
}
// Resets the guard counters; picks at random after how many hits the AI blocks or plays its blowback move.
void TAIAttackMgr::ResetAutoBlockVars() // FUNCTION: SHH 0x105e8ed0
{
	m_pAI->GetBrain()->Set_HitsBlocked(0);
	m_pAI->GetBrain()->Set_BlockCount(0);

	int blockMin = m_pAI->GetAttributes()->Get_BlockMinCount();


	int deltaBlocking = m_pAI->GetAttributes()->Get_BlockMaxCount() - blockMin + 1;


	m_pAI->GetBrain()->Set_HitCountBeforeBlocking(TGO::RandInt(deltaBlocking) + blockMin);
	int blowbackMin = (int)m_pAI->GetAttributes()->Get_HitCountBeforeBlowbackMin();
	int deltaBlowback = (int)(m_pAI->GetAttributes()->Get_HitCountBeforeBlowbackMax() - blowbackMin + 1);
	m_pAI->GetBrain()->Set_HitCountBeforeBlowback(TGO::RandInt(deltaBlowback) + blowbackMin);
	m_pAI->GetBrain()->Set_GuardErosionTimer(0.0f);
}
// Runs blocking, attacking and countering for this frame, and then plans the next block or attack.
void TAIAttackMgr::Update() // FUNCTION: SHH 0x105e9010
{
	if (!m_pAI->m_pCharacter)
		return;

	float fElapsed = TAIMgr::GetLastDelta();
	if (fElapsed == 0.0f)
		return;

	m_fThrowWaitTime += fElapsed;

	float fGuardErosion = m_pAI->GetBrain()->Get_GuardErosionTimer();
	if (fGuardErosion > 0.0f)
	{
		fGuardErosion -= fElapsed;
		if (fGuardErosion <= 0.0f)
			ResetAutoBlockVars();
		else
			m_pAI->GetBrain()->Set_GuardErosionTimer(fGuardErosion);
	}

	UpdateCurrentAttack(fElapsed);

	if (!UpdateBlock(fElapsed) && !UpdateBranch(fElapsed))
	{
		if (AttackAllowed())
			UpdateAttack(fElapsed);
	}

	UpdateBranchSequence(fElapsed);

	TAIAttributes* pAttributes = m_pAI->GetAttributes();
	TAIBrain* pBrain = m_pAI->GetBrain();
	ICharacter* pEnemy = GetCurrentEnemy();
	if (pEnemy)
	{
		if (!IsEnemyInRange(m_pAI->GetAttributes()->Get_OuterAttackZoneRadius()) && IsBlocking())
			ClearBlock();

		if (!(pAttributes->Get_OptimizeFlags() & 1))
		{
			if (m_pLastEnemySequence != pEnemy->pState->GetCurrentSequence())
			{
				if (pEnemy->pState->IsCurCategory(_sqcat_attack))
				{
					pBrain->Set_EnemyAttacksBlocked(0);
					pBrain->Set_EnemyRecoverTime(TAITools::GetElapsedTime());

					TAttackInfo enemyAttackInfo;
					if (pEnemy->GetAI())
					{
						pEnemy->GetAI()->GetInfo(pEnemy->pState->GetCurrentSequence(), enemyAttackInfo);
						m_lastEnemyAttackSpeed = enemyAttackInfo.aiTrans.speed;
						m_lastEnemyAttackFlags = enemyAttackInfo.flags;
					}
				}
				else
				{
					m_lastEnemyAttackSpeed = 0;
					m_lastEnemyAttackFlags = 0;
					if (IsBlocking())
						ClearBlock();
				}

				if (IsEnemyInRange(m_pAI->GetAttributes()->Get_OuterAttackZoneRadius()) &&
					IsEnemySequence(_sqcat_block) && IsEnemySequence(_sqcat_reaction))
				{
					pBrain->Inc_EnemyBlockedUs();
				}

				m_pLastEnemySequence = pEnemy->pState->GetCurrentSequence();
			}
		}
	}

	UpdateCounterStatus(fElapsed);

	if (AllowedToBlockOrAttack())
	{
		ChooseBlockOrAttack();
		SetStalkAndGetAttackRange();
	}
}



























































































































































// Makes the character equip the named weapon from its inventory. Returns false if the name is empty or the
// character does not carry the weapon.
bool TAIAttackMgr::PrepareWeapon(const TString& weaponName) // FUNCTION: SHH 0x105e9490
{


	if (weaponName == "")
		return false;


	TString scriptName("I%s", weaponName);

	IPickup* pWeapon = m_pAI->m_pCharacter->Inventory()->Find(scriptName, 0);

	if (!pWeapon)
		return false;






	m_pAI->m_pCharacter->Inventory()->Equip(pWeapon, false, false);

	return true;

}
bool TAIAttackMgr::IsMySequence(unsigned int seq) // FUNCTION: SHH 0x105e95a0 // Compare the inlined category test.
{
	return m_pAI->m_pCharacter->pState->IsCurCategory(seq);
}
bool TAIAttackMgr::IsMySequence(unsigned int seq, unsigned int seq2) // FUNCTION: SHH 0x105e95e0 // Compare the two-category inline accessor.
{
	return m_pAI->m_pCharacter->pState->IsCurCategory(seq, seq2);
}
// Returns true if the AI's current sequence belongs to at least one of the three categories.
bool TAIAttackMgr::IsMySequence(unsigned int seq, unsigned int seq2, unsigned int seq3) // FUNCTION: SHH 0x105e9650 // Verify the three-category call.
{
	return m_pAI->m_pCharacter->pState->IsCurCategory(seq, seq2, seq3);
}
// Returns true if the enemy's current sequence belongs to the category; false without an enemy.
bool TAIAttackMgr::IsEnemySequence(unsigned int seq) // FUNCTION: SHH 0x105e9680 // Compare the conditional category test.
{
	ICharacter* pEnemy = m_pAI->Enemy();

	return pEnemy ? pEnemy->pState->IsCurCategory(seq) : 0;
}
// Returns true if the enemy's current sequence belongs to one of the two categories; false without an enemy.
bool TAIAttackMgr::IsEnemySequence(unsigned int seq, unsigned int seq2) // FUNCTION: SHH 0x105e96e0 // Compare the two-category inline accessor.
{
	ICharacter* pEnemy = m_pAI->Enemy();

	return pEnemy ? pEnemy->pState->IsCurCategory(seq, seq2) : 0;
}
// Returns true if the enemy's current sequence belongs to one of the categories; false without an enemy.
bool TAIAttackMgr::IsEnemySequence(unsigned int seq, unsigned int seq2, unsigned int seq3) // FUNCTION: SHH 0x105e9770 // Compare the conditional three-category call.
{
	ICharacter* pEnemy = m_pAI->Enemy();

	return pEnemy ? pEnemy->pState->IsCurCategory(seq, seq2, seq3) : 0;
}
// Returns the attack with this index, or what the character overrides it with; null if that is not an attack.
scripting::TSequence* TAIAttackMgr::GetAttackSequence(short index, short& outIndex) // FUNCTION: SHH 0x105e97c0
{


	scripting::TSequence* pSequence = scripting::TSequenceTable::GetSequence(index);




	short overrideIndex = m_pAI->m_pCharacter->m_script->GetOverriddenSeqIndex(pSequence);
	outIndex = index;

	if (overrideIndex != -1)
	{

		outIndex = overrideIndex;
		pSequence = scripting::TSequenceTable::GetSequence(overrideIndex);
	}

	if (m_pAI->m_pCharacter->pState->IsCategory(pSequence, _sqcat_attack))
	{
		return pSequence;
	}
	return 0;
}
// Returns true if the AI's aggression level and confidence fit. An empty level always fits; -128 is no limit.
bool TAIAttackMgr::TestConfidence(TIDString confidence, short minLevel, short maxLevel) // FUNCTION: SHH 0x105e9860
{
	if (confidence != TIDStringLiteral("") && m_pAI->m_pCharacter->IsAIControlled())
	{
		float fMinConf = (float)minLevel + 100.0;
		float fMaxConf = (float)maxLevel + 100.0;
		if (confidence != m_pAI->GetBrain()->Get_AggressionLevelName() ||
			(minLevel != -128 && m_pAI->GetBrain()->Get_Confidence() < fMinConf) ||
			(maxLevel != -128 && m_pAI->GetBrain()->Get_Confidence() > fMaxConf))
		{
			return false;
		}
	}

	return true;
}














// Returns the factor for the chance that an attack is chosen. "Kill" attacks get a boost from the AI's
// attributes while the enemy is badly hurt; all others get 1.
float TAIAttackMgr::GetBiasAdjustments(scripting::TSequence* pAttack) // FUNCTION: SHH 0x105e9b50
{





	float fBiasAdjustment = 1.0f;
	TAttackInfo attackInfo;
	GetInfo(pAttack, attackInfo);







	if ((attackInfo.flags & 0x20) && GetCurrentEnemy() && GetCurrentEnemy()->Health_Critical()) // the attack table's "Kill" flag
	{

		fBiasAdjustment *= m_pAI->GetAttributes()->Get_BiasBoost_Kill();
	}














	return fBiasAdjustment;
}
bool TAIAttackMgr::IsEnemyDown() // FUNCTION: SHH 0x105e9ca0
{
	return m_pAI->IsEnemyDown();
}
// Plans a block if the enemy's attack calls for one, otherwise an attack if none is planned yet.
void TAIAttackMgr::ChooseBlockOrAttack() // FUNCTION: SHH 0x105e9cc0
{

	ICharacter* pEnemy = GetCurrentEnemy();
	if (!pEnemy)
	{
		ClearBlock();
		CancelPlannedAttack();
		return;
	}







	if (SelectBlock())
		CancelPlannedAttack();
	else if (!m_pPlannedAttack)
		SelectAttack();

}
// Stores the distance range of the planned attack, or else of the last one chosen; 0 if it is not on offer.
void TAIAttackMgr::SetStalkAndGetAttackRange() // FUNCTION: SHH 0x105e9d20
{


	scripting::TSequence* pSeq = m_pPlannedAttack ? m_pPlannedAttack : m_pSelectedAttack;
	if (pSeq)
	{
		const TArray<TAITrans>& dTransList = GetTransList();
		for (int i = 0; i < dTransList.Length(); i++)
		{
			if (dTransList[i].pSequence == pSeq)
			{


				ICharacter* pEnemy = rtti_cast<ICharacter>(TGO::GetObject(m_pAI->GetBrain()->Get_TargetObject(), false));
				float fMinDist;
				if (pEnemy)
				{
					fMinDist = m_pCharacter->GetPrimaryBoundRadius() + pEnemy->GetPrimaryBoundRadius() + 1.0;
				}
				else
				{
					fMinDist = m_pAI->GetAttributes()->Get_InnerAttackZoneRadius();
				}

				float fMinRange;






				if (dTransList[i].minRange == 0.0f && dTransList[i].maxRange > m_pAI->GetAttributes()->Get_InnerAttackZoneRadius())
				{



					fMinRange = m_pAI->GetAttributes()->Get_InnerAttackZoneRadius();
				}
				else
				{
					fMinRange = (dTransList[i].minRange > fMinDist) ? dTransList[i].minRange : fMinDist;
				}

				m_fPendingAttackRangeMin = fMinRange;
				m_fPendingAttackRangeMax = dTransList[i].maxRange;
				m_bAttackIsInRange = dTransList[i].bValidRange;
				return;
			}
		}
	}

	m_fPendingAttackRangeMin = 0.0f;
	m_fPendingAttackRangeMax = 0.0f;
	m_bAttackIsInRange = false;
}
// Stops blocking, and also forgets a planned block and the order to miss the next one.
void TAIAttackMgr::ClearBlock() // FUNCTION: SHH 0x105e9f70
{
	m_bPlanningBlock = false;
	m_bFailBlock = false;
	m_pAI->GetBrain()->Set_IsBlocking(false);
}
// Forgets the last attack that was started, unless another one is already planned.
void TAIAttackMgr::ClearAttack() // FUNCTION: SHH 0x105e9fa0
{


	if (!m_pPlannedAttack && m_pSelectedAttack)
	{
		m_pSelectedAttack = 0;
	}
}
// Always returns true: the AI is never kept from grabbing.
bool TAIAttackMgr::DoGrabs(bool bLog) // FUNCTION: SHH 0x105e9fd0
{


	if (IsFullyCommitted())
	{
		if (bLog && IStandard->base.pIF->pDynamicParams->logTransInfo)
		{
			Log("AI is allowed to grab because it is in a committed sequence and will never block branching grabs.");
		}
		return true;
	}





	ICharacter* pEnemy = GetCurrentEnemy(); // R36: The original keeps the enemy lookup even though the check below is disabled.
	if (false) // RULE-EXCEPTION: R17, retail tests a constant false condition here.
	{
		return false;
	}








	return true;

}
// Returns false if attacks are disabled, there is no enemy, the AI is not alert or another grapples the enemy.
bool TAIAttackMgr::AllowedToBlockOrAttack() // FUNCTION: SHH 0x105ea090
{
	ICharacter* pEnemy = GetCurrentEnemy();

	if (IStandard->base.pIF->pDynamicParams->aiAttackDisabled)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI can't attack because AI is disabled."));
		return false;
	}

	if (!pEnemy)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI can't attack because it doesn't have an enemy."));
		return false;
	}

	if (m_pAI->GetBrain()->Get_Awareness() < AWARE_Alert)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AIs awareness level isn't high enough to attack."));
		return false;
	}

	if (pEnemy->pScriptData && pEnemy->pScriptData->m_grappleManager->IsFollower() &&
		!pEnemy->pScriptData->m_grappleManager->IsPartner(TAITools::GetAIObjectID(m_pAI)))
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI can't attack because the enemy is being grappled."));
		return false;
	}

	if (m_pBranchSequence)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI will attack in order to execute branch attacks."));
		return true;
	}

	return true;
}

































































// Returns true if the enemy is at the right distance and height for the move and inside the outer attack zone.
// A move that is already marked as in range is always accepted.
bool TAIAttackMgr::IsRangeOK(const TAITrans& trans, const TAttackInfo& attackInfo) // FUNCTION: SHH 0x105ea520
{
	ICharacter* pEnemy = GetCurrentEnemy();



	if (trans.bValidRange)
		return true;



	if (pEnemy)
	{
		TVector vDiff = m_pAI->GetPosition() - pEnemy->Mtx_GetPosition();


		vDiff *= TVector(m_pAI->GetOrientationPlane().n);
		if (vDiff.Length() < trans.minVertRange || vDiff.Length() > trans.maxVertRange)
			return false;
	}



	if (m_pAI->GetBrain()->Get_DistanceToEnemy() > m_pAI->GetAttributes()->Get_OuterAttackZoneRadius())
	{
		return false;
	}





	if (true && m_pAI->GetBrain()->Get_DistanceToEnemy() > trans.maxRange)
	{
		return false;
	}





	if (true && m_pAI->GetBrain()->Get_DistanceToEnemy() < trans.minRange)
	{
		return false;
	}



	return true;

}
void TAIAttackMgr::ClearCounterStatus() // FUNCTION: SHH 0x105ea700
{
	m_pAI->m_dCounterRuleIndex.Clear();

	m_hCounterCharacter = 0;
	m_bPlanningCounter = false;
}

// Cancels attacks while a counter is planned. Nothing here ever plans one, so this has no effect.
void TAIAttackMgr::UpdateCounterStatus(float fElapsed) // FUNCTION: SHH 0x105ea730
{

	if (m_hCounterCharacter)
	{
		if (m_bPlanningCounter)
		{
			ICharacter* pCounterCharacter = (ICharacter*)TGO::GetObject(m_hCounterCharacter, false);

			if (!pCounterCharacter || m_pCounterSequence != pCounterCharacter->pState->GetCurrentSequence())
			{

				ClearCounterStatus();
				m_bCurrentlyCountering = false;
			}
			else
			{

				CancelPlannedAttack();
			}
		}
	}
	else
	{
		m_bCurrentlyCountering = false;
	}
}

// Returns true if the AI is blocking or about to block.
bool TAIAttackMgr::IsBlocking() // FUNCTION: SHH 0x105ea7b0
{
	return m_bPlanningBlock || m_pAI->GetBrain()->Get_IsBlocking();
}
// Picks a random attack from the moves on offer, weighted by their bias. There may be none that is possible.
void TAIAttackMgr::SelectAttack() // FUNCTION: SHH 0x105ea800
{
	ICharacter* pEnemy = GetCurrentEnemy();
	float fMinRange = m_pAI->GetAttributes()->Get_InnerAttackZoneRadius();
	pEnemy && pEnemy->pState->CurCategoryWithOverrides().IsSet(_sqcat_knockdown, _sqcat_knockedfacedown);

	m_fPendingAttackRangeMin = 0.0f;
	m_fPendingAttackRangeMax = 0.0f;

	bool bHasCounterTransition = false;
	const TArray<TAITrans>& dTransList = GetTransList();
	TDecisionGroup dAttacks;

	if (IStandard->base.pIF->pDynamicParams->logTransInfo)
		Log(TString("AI is scanning the trans list with %d available transes.", dTransList.Length()));

	for (int i = 0; i < dTransList.Length(); i++)
	{
		const TAITrans& trans = dTransList[i];
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI is considering %s.", trans.pSequence->GetName()));

		if (!ValidateTrans(trans))
			continue;

		TAttackInfo attackInfo;
		GetInfo(trans.pSequence, attackInfo);

		if (m_pCharacter->m_script->m_scriptData->pState->IsCategory(trans.pSequence, _sqcat_counter))
			bHasCounterTransition = true;

		float fBias = attackInfo.bias;
		fBias *= GetBiasAdjustments(trans.pSequence);
		fBias *= trans.selectionBias;

		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI accepted \"%s\" with the final bias of %.2f", trans.pSequence->GetName(), fBias));

		dAttacks.AddGroupItem(&dTransList[i], fBias);
	}

	m_pPlannedAttack = dAttacks.Select(m_pAI->GetBrain()->Get_DistanceToEnemy(), m_pAI->GetAttributes()->Get_AllowRetreatRangeAttacks());
	m_bCurrentlyCountering = false;

	if (m_pPlannedAttack)
	{
		if (m_bPlanningCounter)
		{
			if (m_pCharacter->m_script->m_scriptData->pState->IsCategory(m_pPlannedAttack, _sqcat_counter))
			{
				if (IStandard->base.pIF->pDynamicParams->logTransInfo)
					Log(TString("AI selected the counter-attack \"%s.\"", m_pPlannedAttack->GetName()));
				m_bPlanningCounter = false;
				m_bCurrentlyCountering = true;
			}
			else
			{
				if (IStandard->base.pIF->pDynamicParams->logTransInfo)
					Log(TString("AI was offered a counter-attack but did not selected.  Attack is instead \"%s\"", m_pPlannedAttack->GetName()));
				m_pAI->ClearCounterStatus();
			}
		}
		else
		{
			if (IStandard->base.pIF->pDynamicParams->logTransInfo)
				Log(TString("AI selected the attack \"%s\".", m_pPlannedAttack->GetName()));
		}
	}
	else
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI did not select any attacks."));
	}

	if (m_bPlanningCounter && dAttacks.m_dpTrans.Length() > 0 && !bHasCounterTransition)
		m_pAI->ClearCounterStatus();
}














































































































// Returns true if the AI could start to block now: the enemy is making an attack that can be blocked, is within
// block range, and the AI is not already blocking or countering.
bool TAIAttackMgr::CanSelectBlock() // FUNCTION: SHH 0x105eb150
{


	if (m_bPlanningBlock)
		return false;

	if (m_pAI->GetBrain()->Get_IsBlocking())
		return false;

	if (m_bPlanningCounter || m_bCurrentlyCountering)
		return false;











	if (!IsEnemySequence(_sqcat_attack))
		return false;



	if (m_lastEnemyAttackFlags & 0x800000)
		return false;

	if (ShouldFailNextBlock())
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI won't block because we're set to fail next block."));
		return false;
	}




	if (m_pAI->GetBrain()->Get_DistanceToEnemy() > m_pAI->GetAttributes()->Get_BlockRange())
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("AI won't block because we're too far from the enemy, max is %.2f.", m_pAI->GetAttributes()->Get_BlockRange()));
		return false;
	}

	return true;
}
// Decides by chance, once per enemy attack, whether to block it. Returns true if a block is planned.
bool TAIAttackMgr::SelectBlock() // FUNCTION: SHH 0x105eb3c0
{
	ICharacter* pEnemy = GetCurrentEnemy();



	bool bEnemyAttacking = IsEnemySequence(_sqcat_attack) && !IsEnemySequence(_sqcat_dodge);
	if (!bEnemyAttacking)
		m_bEnemyWasAttacking = false;

	if (!CanSelectBlock())
		return false;


	if (!m_bEnemyWasAttacking && bEnemyAttacking)
	{
		m_bEnemyWasAttacking = true;


		if (m_pAI->IsOverriddenSequence(pEnemy->pState->GetCurrentSequence()->GetName(), 0))
		{
			FailBlock();
			return false;
		}

		if (m_pAI->GetAttributes()->Get_BlockProbability() > TGO::Rand(1.0f))
		{
		}
		else
		{
			return false;
		}
	}
	else
	{




		return false;
	}





	m_bPlanningBlock = true;
	m_pAI->GetBrain()->Set_IsBlocking(false);

	m_fBlockChargeTime = 0.0f;
	return true;
}
// Picks one of the character's branch moves at random, by weight. This is done only once.
void TAIAttackMgr::UpdateBranchSequence(float fElapsed) // FUNCTION: SHH 0x105eb500
{


	if (m_bSetBranchSequence)
		return;





	if (!m_pAI->m_pCharacter->pScriptData->m_dAIBranches.Length())
		return;


	m_pBranchSequence = 0;
	m_bSetBranchSequence = true;





	float fTotalWeight = 0.0f;
	TArray<TAIBranch*>& dBranches = m_pCharacter->pScriptData->m_dAIBranches;


	for (int i = 0; i < dBranches.Length(); i++)
		fTotalWeight += dBranches[i]->weight;

	for (int i = 0; i < dBranches.Length(); i++)
	{



		float fChance = dBranches[i]->weight / fTotalWeight;



		fTotalWeight -= dBranches[i]->weight;

		if (fChance > 0.0f && fChance >= TGO::Rand(1.0f))
		{
			m_pBranchSequence = dBranches[i]->pSequence;
			break;
		}
	}
}
// Returns true if FailBlock() forbids blocking the enemy's move, normally any move until ClearBlock().
bool TAIAttackMgr::ShouldFailNextBlock() // FUNCTION: SHH 0x105eb690
{
	ICharacter* pEnemy = GetCurrentEnemy();
	return pEnemy && m_bFailBlock &&
		m_pLastEnemySequence == pEnemy->pState->GetCurrentSequence();
}






// Frees the two index lists that all decision groups share.
TAIAttackMgr::TDecisionGroup::~TDecisionGroup() // FUNCTION: SHH 0x105eb6f0
{
	s_dApproach.Reset();
	s_dRetreat.Reset();
}

// Adds a move with its weight to the choice. The lists grow by four entries at a time.
void TAIAttackMgr::TDecisionGroup::AddGroupItem(const TAITrans* pTrans, float bias) // FUNCTION: SHH 0x105eb760
{





	if (m_nItems >= m_dBias.Length())
	{
		m_dBias.SetLength(m_dBias.Length() + 4, 0.0f);
		m_dpTrans.SetLength(m_dpTrans.Length() + 4, 0);
	}


	m_dBias[m_nItems] = bias;
	m_dpTrans[m_nItems] = pTrans;

	++m_nItems;
}
// Picks a move at random by weight. Moves that need more distance come second, unless they rank equally.
scripting::TSequence* TAIAttackMgr::TDecisionGroup::Select(float enemyRange, bool bRetreatMovesEqualRank) // FUNCTION: SHH 0x105eb820
{
	s_dApproach.Clear();
	s_dRetreat.Clear();

	for (int i = 0; i < m_nItems; i++)
	{
		if (m_dpTrans[i]->minRange < enemyRange || bRetreatMovesEqualRank)
			s_dApproach.Add(i);
		else
			s_dRetreat.Add(i);
	}

	if (s_dApproach.Length())
	{
		float fTotalBias = 0.0f;
		for (int i = 0; i < s_dApproach.Length(); i++)
			fTotalBias += m_dBias[s_dApproach[i]];

		for (int i = 0; i < s_dApproach.Length(); i++)
		{
			float fChance = m_dBias[s_dApproach[i]] / fTotalBias;
			if (fChance > 0.0f && fChance >= TGO::Rand(1.0f))
				return m_dpTrans[s_dApproach[i]]->pSequence;
			fTotalBias -= m_dBias[s_dApproach[i]];
		}
	}

	if (s_dRetreat.Length())
	{
		float fTotalBias = 0.0f;
		for (int i = 0; i < s_dRetreat.Length(); i++)
			fTotalBias += m_dBias[s_dRetreat[i]];

		for (int i = 0; i < s_dRetreat.Length(); i++)
		{
			float fChance = m_dBias[s_dRetreat[i]] / fTotalBias;
			if (fChance > 0.0f && fChance >= TGO::Rand(1.0f))
				return m_dpTrans[s_dRetreat[i]]->pSequence;
			fTotalBias -= m_dBias[s_dRetreat[i]];
		}
	}

	return 0;
}

// FUNCTION: SHH 0x105ed4a0 ?Get@?$TMap@FM@@QBE_NABFAAM@Z

// FUNCTION: SHH 0x105ed540 ?Set@?$TMap@FM@@QAEXABFABM@Z


struct TAITrans;
struct TAIBranch;

// FUNCTION: SHH 0x105ed5f0 ??0?$TArray@PBUTAITrans@@@@QAE@XZ
// FUNCTION: SHH 0x105ed670 ??1?$TArray@PBUTAITrans@@@@UAE@XZ
// FUNCTION: SHH 0x105ed760 ?OnHeapSwitch@?$TArray@PBUTAITrans@@@@UAEXXZ
// FUNCTION: SHH 0x105ed7a0 ?OnHeapReset@?$TArray@PBUTAITrans@@@@UAEXXZ
// FUNCTION: SHH 0x105ed860 ?SetLength@?$TArray@PBUTAITrans@@@@QAEXHABQBUTAITrans@@@Z
// FUNCTION: SHH 0x105ed960 ??_G?$TArray@PBUTAITrans@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105ed9a0 ?At@?$TArray@PBUTAITrans@@@@QAEAAPBUTAITrans@@H@Z
// FUNCTION: SHH 0x105eda90 ?Erase@?$TArray@PBUTAITrans@@@@QAEXPAPBUTAITrans@@0@Z
// FUNCTION: SHH 0x105edb70 ?Expand@?$TArray@PBUTAITrans@@@@AAEXH@Z
// FUNCTION: SHH 0x105edc10 ?At@?$TArray@PAUTAIBranch@@@@QAEAAPAUTAIBranch@@H@Z
// FUNCTION: SHH 0x105edd00 ?At@?$TArray@M@@QBEABMH@Z
// FUNCTION: SHH 0x105eddf0 ?SetAllocLength@?$TArray@PBUTAITrans@@@@QAEXH@Z
// FUNCTION: SHH 0x105edfa0 ?Allocate@?$TArray@PBUTAITrans@@@@CAPAPBUTAITrans@@H@Z













