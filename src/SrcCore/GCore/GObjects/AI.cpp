#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "GameCharState.h"
#include "AI.h"
#include "ICharacter.h"
#include "../../GScriptCore/Scripting.h"
#include "AITools.h"
#include "AIMgr.h"
// include: c:\slayer\PC\SrcCore\GCore
#include "GO.h"
#include "../AIAttributes.h"
#include "CommandManager.h"






























































































































































































































































void TAI::Enable(bool bEnabled) // FUNCTION: SHH 0x105d1310
{
	m_bDisabled = !bEnabled;
	ClearControls();
}













































bool TAI::GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info) // FUNCTION: SHH 0x105d16c0
{
	return m_pCharacter->GetInfo(pSequence, info);
}













bool TAI::Blocking() const // FUNCTION: SHH 0x105d16f0
{
	if (m_pCharacter->pState->IsCurCategory(_sqcat_block) && GetBrain()->Get_IsBlocking())
	{
		return true;
	}

	return false;
}


bool TAI::IsOverriddenSequence(const char* sequence, float* chance) // FUNCTION: SHH 0x105d1750
{
	for (int i = 0; i < overrideSequences.Length(); ++i)
	{
		if (!StrCmp(*overrideSequences[i].sequence, sequence))
		{
			if (chance)
				*chance = overrideSequences[i].chance;
			return true;
		}
	}

	return false;
}







bool TAI::Targets(const ICharacter* pTarget, bool bIgnoreState) const // FUNCTION: SHH 0x105d17e0
{
	if (!pTarget)
	{
		return false;
	}
	if (pTarget == m_pCharacter)
	{
		return false;
	}
	return TAITools::ShouldAttack(const_cast<TAI*>(this), pTarget->GetID(), true);
}






bool TAI::ExecutingGoto(IObject* pGotoPt) const // FUNCTION: SHH 0x105d1830
{
	return m_bExecutingGoto;
}









































































void TAI::UpdateCounterStatus(float deltaTime) // FUNCTION: SHH 0x105d1ad0
{
	if (m_counterCharacterID)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_counterCharacterID, false));
		if (pCharacter && (pCharacter->pState->GetCurrentSequence() == m_pCounterSequence || m_coolDownTicks > 0))
		{
			if (m_coolDownTicks > 0)
				m_coolDownTicks--;
		}
		else
		{
			ClearCounterStatus();
		}
	}
}














void TAI::ClearCounterStatus() // FUNCTION: SHH 0x105d1b60
{
	m_counterCharacterID = 0;
	m_dCounterRuleIndex.Clear();
	m_bPlanningCounter = false;
}























































































































































































































































































































bool TAI::IsButton(int button) const // FUNCTION: SHH 0x105d32a0
{
	ASSERTMSG(button >= 0 && button < COMMAND_COUNT, "Bad button");
	return m_buttonState[button];
}


void TAI::PressButton(int button) // FUNCTION: SHH 0x105d3350
{
	if (m_bDisabled || TGO::AIDisabled())
		return;

	GetBrain()->Set_LastStickPressTime(TAITools::GetElapsedTime());

	ASSERTMSG(button >= 0 && button < COMMAND_COUNT, "Bad button.");

	// A place for a breakpoint when the AI presses command 7 (COMMAND_STALK in the bind strings).
	if (button == 7)
	{
		int breakHere = 1;
	}

	m_buttonState[button] = true;
}

void TAI::PressMovementSecondary(const TVector& v, float speed) // FUNCTION: SHH 0x105d3450
{
	PressMovementSecondary(v.x, v.z, speed);
}




















void TAI::PressStickSecondary(float x, float z) // FUNCTION: SHH 0x105d35e0
{
	x = MClamp(x, -1.0f, 1.0f);
	z = MClamp(z, -1.0f, 1.0f);

	m_controlSecX = x;
	m_controlSecZ = z;
}




void TAI::PressMovement(const TVector& v, float speed) // FUNCTION: SHH 0x105d36e0
{
	PressMovement(v.x, v.z, speed);
}






















































































void TAI::ClearControls() // FUNCTION: SHH 0x105d3b60
{
	for (int i = 0; i < COMMAND_COUNT; ++i)
		m_buttonState[i] = false;

	m_controlX = 0.0f;
	m_controlZ = 0.0f;
	m_controlSecX = 0.0f;
	m_controlSecZ = 0.0f;

	if (m_pCharacter)
		m_pCharacter->m_intendedFacingDir = m_pCharacter->Mtx_GetWorld().rz;
}



















void TAI::Event_Delete() // FUNCTION: SHH 0x105d3c80
{
	TAITools::HandleDeadAI(this, false);
	if (m_bRegistered)
	{
		TAIMgr::UnregisterAI(this);
		m_bRegistered = false;
	}
}

void TAI::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105d64d0
{
}
































































































bool TAI::IsEnemySequenceCat(const TBitField<96>& seq) const // STUB: SHH 0x105d5070 // Retail expands the three-word category test inline here, re-reading pEnemy->pState each pass; the inline route is unknown.
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq))
		return true;
	return false;
}

bool TAI::IsEnemySequenceCat(unsigned int seq) const // FUNCTION: SHH 0x105d50f0
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq))
		return true;
	return false;
}

bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2) const // FUNCTION: SHH 0x105d5140
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2))
		return true;
	return false;
}

bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2, unsigned int seq3) const // FUNCTION: SHH 0x105d51c0
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2, seq3))
		return true;
	return false;
}

bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2, unsigned int seq3, unsigned int seq4) const // FUNCTION: SHH 0x105d5210
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2, seq3, seq4))
		return true;
	return false;
}

unsigned int TAI::GetCollisionFlags(bool bIncludeObjects) const // FUNCTION: SHH 0x105d10c0
{
	unsigned int flags = 1 << PHYSICS_CLASS_SCENE;
	if (m_pCharacter == TGO::GetPlayer())
		flags |= 1 << PHYSICS_CLASS_PLAYER_ONLY;
	else
		flags |= 1 << PHYSICS_CLASS_AI_ONLY;

	if (bIncludeObjects)
		flags |= 1 << PHYSICS_CLASS_DYNAMIC;

	return flags;
}

void TAI::ClearDodgeStatus() // FUNCTION: SHH 0x105d1e60
{
	m_dodgeCharacterID = 0;
	m_dDefensePending = -1;
	m_pEnemySrcSequence = 0;
	m_pCurrentDodge = 0;
	m_dEntries.Clear();
}

void TAI::ModifyAccuracy(float& accuracy) // FUNCTION: SHH 0x105d3240
{
	accuracy *= m_pCharacter->GetAI()->GetAttributes()->Get_Accuracy();
}

void TAI::Event_UnGhost() // FUNCTION: SHH 0x105d3c30
{
	if (!m_bRegistered && !TAITools::CharacterIsDead(m_pCharacter))
	{
		TAIMgr::RegisterAI(this);
		m_bRegistered = true;
	}
}





ICharacter* TAI::Enemy() const // FUNCTION: SHH 0x105d49a0
{
	return TAITools::FastCharacterCast(GetBrain()->Get_TargetObject());
}

struct TAIStateBase;
struct TDodgeEntry;

// FUNCTION: SHH 0x105d6590 ??0?$TArray@PAUTAIStateBase@@@@QAE@XZ
ICharacter* TAI::LastEnemy() const // FUNCTION: SHH 0x105d49d0
{
	return TAITools::FastCharacterCast(GetBrain()->Get_PreviousTargetObject());
}
// FUNCTION: SHH 0x105d6610 ??1?$TArray@PAUTAIStateBase@@@@UAE@XZ
// FUNCTION: SHH 0x105d6700 ?OnHeapSwitch@?$TArray@PAUTAIStateBase@@@@UAEXXZ
// FUNCTION: SHH 0x105d6740 ?OnHeapReset@?$TArray@PAUTAIStateBase@@@@UAEXXZ
// FUNCTION: SHH 0x105d6d20 ??0?$TArray@PAUTDodgeEntry@@@@QAE@XZ
// FUNCTION: SHH 0x105d6da0 ??1?$TArray@PAUTDodgeEntry@@@@UAE@XZ
// FUNCTION: SHH 0x105d6e90 ?Clear@?$TArray@PAUTDodgeEntry@@@@QAEXXZ
// FUNCTION: SHH 0x105d6f10 ?OnHeapSwitch@?$TArray@PAUTDodgeEntry@@@@UAEXXZ
// FUNCTION: SHH 0x105d6f50 ?OnHeapReset@?$TArray@PAUTDodgeEntry@@@@UAEXXZ
// FUNCTION: SHH 0x105d7010 ?Add@?$TArray@PAUTDodgeEntry@@@@QAEHABQAUTDodgeEntry@@@Z
// FUNCTION: SHH 0x105d7170 ??_G?$TArray@PAUTAIStateBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105d7230 ??_E?$TArray@PAUTDodgeEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105d73c0 ?At@?$TArray@PAUTDodgeEntry@@@@QAEAAPAUTDodgeEntry@@H@Z
// FUNCTION: SHH 0x105d74b0 ?Expand@?$TArray@PAUTDodgeEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x105d7550 ?MoveToNewBuffer@?$TArray@PAUTDodgeEntry@@@@AAEXXZ
// FUNCTION: SHH 0x105d7600 ?SetAllocLength@?$TArray@PAUTDodgeEntry@@@@QAEXH@Z
// FUNCTION: SHH 0x105d77b0 ?Allocate@?$TArray@PAUTDodgeEntry@@@@CAPAPAUTDodgeEntry@@H@Z
// FUNCTION: SHH 0x105d7800 ?Erase@?$TArray@PAUTDodgeEntry@@@@QAEXPAPAUTDodgeEntry@@0@Z

template TArray<TAIStateBase*>::TArray();
template TArray<TAIStateBase*>::~TArray();
template void TArray<TAIStateBase*>::OnHeapSwitch();
template void TArray<TAIStateBase*>::OnHeapReset();
template TArray<TDodgeEntry*>::TArray();
template TArray<TDodgeEntry*>::~TArray();
template void TArray<TDodgeEntry*>::Clear();
template void TArray<TDodgeEntry*>::OnHeapSwitch();
template void TArray<TDodgeEntry*>::OnHeapReset();
template int TArray<TDodgeEntry*>::Add(TDodgeEntry* const&);
template TDodgeEntry*& TArray<TDodgeEntry*>::At(int);
template void TArray<TDodgeEntry*>::Expand(int);
template void TArray<TDodgeEntry*>::MoveToNewBuffer();
template void TArray<TDodgeEntry*>::SetAllocLength(int);
template TDodgeEntry** TArray<TDodgeEntry*>::Allocate(int);
template void TArray<TDodgeEntry*>::Erase(TDodgeEntry**, TDodgeEntry**);

// FUNCTION: SHH 0x105d6a90 ??0?$TArray@UTAICounterRule@@@@QAE@XZ
template TArray<TAICounterRule>::TArray();
// FUNCTION: SHH 0x105d6b10 ??1?$TArray@UTAICounterRule@@@@UAE@XZ
template TArray<TAICounterRule>::~TArray();
// FUNCTION: SHH 0x105d6c10 ?OnHeapSwitch@?$TArray@UTAICounterRule@@@@UAEXXZ
template void TArray<TAICounterRule>::OnHeapSwitch();
// FUNCTION: SHH 0x105d6c50 ?OnHeapReset@?$TArray@UTAICounterRule@@@@UAEXXZ
template void TArray<TAICounterRule>::OnHeapReset();
// FUNCTION: SHH 0x105d71f0 ??_G?$TArray@UTAICounterRule@@@@UAEPAXI@Z

// FUNCTION: SHH 0x105d6800 ??0?$TArray@USequenceWithChance@TAI@@@@QAE@XZ
template TArray<TAI::SequenceWithChance>::TArray();
// FUNCTION: SHH 0x105d6880 ??1?$TArray@USequenceWithChance@TAI@@@@UAE@XZ
template TArray<TAI::SequenceWithChance>::~TArray();
// FUNCTION: SHH 0x105d6980 ?OnHeapSwitch@?$TArray@USequenceWithChance@TAI@@@@UAEXXZ
template void TArray<TAI::SequenceWithChance>::OnHeapSwitch();
// FUNCTION: SHH 0x105d69c0 ?OnHeapReset@?$TArray@USequenceWithChance@TAI@@@@UAEXXZ
template void TArray<TAI::SequenceWithChance>::OnHeapReset();
// FUNCTION: SHH 0x105d71b0 ??_G?$TArray@USequenceWithChance@TAI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105d7270 ?At@?$TArray@USequenceWithChance@TAI@@@@QAEAAUSequenceWithChance@TAI@@H@Z
template TAI::SequenceWithChance& TArray<TAI::SequenceWithChance>::At(int);
// FUNCTION: SHH 0x105d7360 ??$Destroy@PAUSequenceWithChance@TAI@@@opt@@YAXPAUSequenceWithChance@TAI@@0@Z
template void opt::Destroy<TAI::SequenceWithChance*>(TAI::SequenceWithChance*, TAI::SequenceWithChance*);
// FUNCTION: SHH 0x105d64e0 ?IsCurCategory@TCharState@@QBE_NIIII@Z
