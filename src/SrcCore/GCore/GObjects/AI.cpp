#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "GameCharState.h"
#include "AI.h"
#include "ICharacter.h"
#include "../../GScriptCore/Scripting.h"
#include "AITools.h"
#include "AIMgr.h"
// include: c:\slayer\PC\SrcCore\GCore

































































































































































































































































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







































































































void TAI::ClearCounterStatus() // FUNCTION: SHH 0x105d1b60
{
	m_counterCharacterID = 0;
	m_dCounterRuleIndex.Clear();
	m_bPlanningCounter = false;
}
















































































































































































































































































































































void TAI::PressMovementSecondary(const TVector& v, float speed) // FUNCTION: SHH 0x105d3450
{
	PressMovementSecondary(v.x, v.z, speed);
}
































void TAI::PressMovement(const TVector& v, float speed) // FUNCTION: SHH 0x105d36e0
{
	PressMovement(v.x, v.z, speed);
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
