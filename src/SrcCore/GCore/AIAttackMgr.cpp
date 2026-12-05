#include "AIAttackMgr.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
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


TAIAttackMgr::~TAIAttackMgr() // FUNCTION: SHH 0x105e6290
{
}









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

ICharacter* TAIAttackMgr::GetCurrentEnemy() // FUNCTION: SHH 0x105e6470
{
	ICharacter* pEnemy = TAITools::GetCharacterObject(m_pAI->GetBrain()->Get_TargetObject());
	return pEnemy;
}

ICharacter* TAIAttackMgr::GetPreviousEnemy() // FUNCTION: SHH 0x105e64b0
{
	ICharacter* pEnemy = TAITools::GetCharacterObject(m_pAI->GetBrain()->Get_PreviousTargetObject());
	return pEnemy;
}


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

void TAIAttackMgr::FailBlock() // FUNCTION: SHH 0x105e66b0
{
	m_bFailBlock = true;
}







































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
void TAIAttackMgr::UpdateCurrentAttack(float fElapsed) // STUB: SHH 0x105e6ab0
{
	if (!m_pSelectedAttack && !m_pCurrentAttack)
		return;

	if (m_pCurrentAttack && !m_pAI->m_pCharacter->m_script->IsCurSequence(m_pCurrentAttack->GetSeqIndex()))
	{
		TAttackInfo info;
		if (!GetInfo(m_pCurrentAttack, info))
			return;

		float fDelay = TGO::RandInRange(info.delaymin, info.delaymax);
		float fReadyTime = TAITools::GetElapsedTime() + fDelay;
		short nSeqIndex = m_pCurrentAttack->GetSeqIndex();
		m_dMoveDelayMap.Set(nSeqIndex, fReadyTime);
		m_pCurrentAttack = 0;
	}




	if (m_pSelectedAttack && m_pAI->m_pCharacter->m_script->IsCurSequence(m_pSelectedAttack->GetSeqIndex()))
	{
		m_pCurrentAttack = m_pSelectedAttack;
	}

}
















































































































void TAIAttackMgr::CancelPlannedAttack() // FUNCTION: SHH 0x105e72a0
{
	m_bDoingHelplessAttack = false;
	m_pPlannedAttack = 0;
}

bool TAIAttackMgr::GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info) // FUNCTION: SHH 0x105e72c0
{
	return m_pAI->GetInfo(pSequence, info);
}

const TArray<TAITrans>& TAIAttackMgr::GetTransList() // FUNCTION: SHH 0x105e72e0 // Compare the inlined selection of the character transition list.
{
	return m_pAI->m_pCharacter->pState->GetTransList();
}

void TAIAttackMgr::AcceptTrans(int iTrans) // FUNCTION: SHH 0x105e7340 // Verify the call to TCharState::AcceptTrans.
{
	m_pAI->m_pCharacter->pState->AcceptTrans(iTrans);
}

bool TAIAttackMgr::IsFullyCommitted() // FUNCTION: SHH 0x105e7370 // Compare the inlined category test.
{
	return m_pAI->m_pCharacter->pState->IsCurCategory(_sqcat_fullycommitted);
}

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

bool TAIAttackMgr::IsMySequence(unsigned int seq, unsigned int seq2, unsigned int seq3) // FUNCTION: SHH 0x105e9650 // Verify the three-category call.
{
	return m_pAI->m_pCharacter->pState->IsCurCategory(seq, seq2, seq3);
}

bool TAIAttackMgr::IsEnemySequence(unsigned int seq) // FUNCTION: SHH 0x105e9680 // Compare the conditional category test.
{
	ICharacter* pEnemy = m_pAI->Enemy();

	return pEnemy ? pEnemy->pState->IsCurCategory(seq) : 0;
}

bool TAIAttackMgr::IsEnemySequence(unsigned int seq, unsigned int seq2) // FUNCTION: SHH 0x105e96e0 // Compare the two-category inline accessor.
{
	ICharacter* pEnemy = m_pAI->Enemy();

	return pEnemy ? pEnemy->pState->IsCurCategory(seq, seq2) : 0;
}

bool TAIAttackMgr::IsEnemySequence(unsigned int seq, unsigned int seq2, unsigned int seq3) // FUNCTION: SHH 0x105e9770 // Compare the conditional three-category call.
{
	ICharacter* pEnemy = m_pAI->Enemy();

	return pEnemy ? pEnemy->pState->IsCurCategory(seq, seq2, seq3) : 0;
}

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






















































void TAIAttackMgr::ClearBlock() // FUNCTION: SHH 0x105e9f70
{
	m_bPlanningBlock = false;
	m_bFailBlock = false;
	m_pAI->GetBrain()->Set_IsBlocking(false);
}

void TAIAttackMgr::ClearAttack() // FUNCTION: SHH 0x105e9fa0
{


	if (!m_pPlannedAttack && m_pSelectedAttack)
	{
		m_pSelectedAttack = 0;
	}
}

bool TAIAttackMgr::DoGrabs(bool bLog) // FUNCTION: SHH 0x105e9fd0 // MATCH-PENDING: R17, retail tests a constant-false condition after GetCurrentEnemy and the original condition is not recoverable
{


	if (IsFullyCommitted())
	{
		if (bLog && IStandard->base.pIF->pDynamicParams->logTransInfo)
		{
			Log("AI is allowed to grab because it is in a committed sequence and will never block branching grabs.");
		}
		return true;
	}





	ICharacter* pEnemy = GetCurrentEnemy();
	if (false)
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


bool TAIAttackMgr::IsBlocking() // FUNCTION: SHH 0x105ea7b0
{
	return m_bPlanningBlock || m_pAI->GetBrain()->Get_IsBlocking();
}


































































































































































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















































bool TAIAttackMgr::ShouldFailNextBlock() // FUNCTION: SHH 0x105eb690
{
	ICharacter* pEnemy = GetCurrentEnemy();
	return pEnemy && m_bFailBlock &&
		m_pLastEnemySequence == pEnemy->pState->GetCurrentSequence();
}







TAIAttackMgr::TDecisionGroup::~TDecisionGroup() // FUNCTION: SHH 0x105eb6f0
{
	s_dApproach.Reset();
	s_dRetreat.Reset();
}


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

// FUNCTION: SHH 0x105ed4a0 ?Get@?$TMap@FM@@QBE_NABFAAM@Z
template bool TMap<short, float>::Get(short const&, float&) const;
// FUNCTION: SHH 0x105ed540 ?Set@?$TMap@FM@@QAEXABFABM@Z
template void TMap<short, float>::Set(short const&, float const&);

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

template TArray<TAITrans const*>::TArray();
template TArray<TAITrans const*>::~TArray();
template void TArray<TAITrans const*>::OnHeapSwitch();
template void TArray<TAITrans const*>::OnHeapReset();
template void TArray<TAITrans const*>::SetLength(int, TAITrans const* const&);
template TAITrans const*& TArray<TAITrans const*>::At(int);
template void TArray<TAITrans const*>::Erase(TAITrans const**, TAITrans const**);
template void TArray<TAITrans const*>::Expand(int);
template TAIBranch*& TArray<TAIBranch*>::At(int);
template float const& TArray<float>::At(int)const ;
template void TArray<TAITrans const*>::SetAllocLength(int);
template TAITrans const** TArray<TAITrans const*>::Allocate(int);
