#include "TTargetSelector.h"
#include "TTargetConditionBase.h"
#include "GO.h"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "StdMem_Helper.h"
#include <exception>
TTargetSelector::TTargetSelector() : m_lastValidCondition(0), m_targetID(-1) // FUNCTION: SHH 0x106f20e0
{
	m_dConditions.Clear();
}


// Resets all conditions and forgets which one was in charge. The current target stays.
void TTargetSelector::Reset() // FUNCTION: SHH 0x106f2150
{
	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End())
	{
		(*Condition)->Reset();
		++Condition;
	}
	m_lastValidCondition = 0;
}

// Adds a condition with a lower priority than those already in the list. One that is already there isn't added
// again.
void TTargetSelector::AddCondition(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f21b0
{
	if (m_dConditions.Contains(pCondition))
		return;

	m_dConditions.Add(pCondition);
}

// Adds a condition just above the one with the lowest priority, which stays the last resort. One that is
// already there isn't added again.
void TTargetSelector::InsertBeforeLastCondition(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f21e0
{
	if (m_dConditions.Contains(pCondition))
		return;

	if (m_dConditions.Length() > 0)
	{
		TTargetConditionBase** locationToAddAt = m_dConditions.End();
		--locationToAddAt;
		m_dConditions.Insert(locationToAddAt, pCondition);
	}
	else
		m_dConditions.Add(pCondition);
}

// Updates the conditions in order of priority until one is true, and takes the target of that one, which can be
// none. The later conditions aren't updated. If none is true, the old target stays.
void TTargetSelector::RunConditions(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f2260
{
	bool bSuccess = false;

	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End() && !bSuccess)
	{
		(*Condition)->UpdateCondition(pChar, elapsed);
		if ((*Condition)->IsConditionGood())
		{
			if (m_lastValidCondition != *Condition)
			{
				InformAllConditionsOfChange(*Condition);
				m_lastValidCondition = *Condition;
			}

			IObject* pTarget = (*Condition)->GetTarget(pChar);
			if (pTarget)
				m_targetID = pTarget->GetID();
			else
				m_targetID = -1;

			bSuccess = true;
		}

		++Condition;
	}

}

// Returns the current target, or 0 if there is none or it no longer exists.
IObject* TTargetSelector::GetTarget() // FUNCTION: SHH 0x106f2360
{
	return TGO::GetObject(m_targetID, false);
}

// Lets the condition in charge draw its debug text.
void TTargetSelector::RenderDebug(int nDebugLine) // FUNCTION: SHH 0x106f2380
{
	if (m_lastValidCondition)
		m_lastValidCondition->RenderDebug(nDebugLine);








}

// Tells every condition which one is in charge now.
void TTargetSelector::InformAllConditionsOfChange(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f23b0
{
	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End())
	{
		(*Condition)->ActiveConditionChanged(pCondition);
		++Condition;
	}
}
// Returns the first condition of the given type or of a type derived from it, or 0.
TTargetConditionBase* TTargetSelector::GetConditionOfType(TTypeInfoPrim aTypeInfo) // FUNCTION: SHH 0x106f2410
{
	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End())
	{
		if ((*Condition)->IsTypeOf(aTypeInfo))
			return *Condition;

		++Condition;
	}

	return 0;
}
// Returns the first condition whose type has the given name (upper or lower case doesn't matter), or 0.
TTargetConditionBase* TTargetSelector::GetConditionWithName(const char* name) // FUNCTION: SHH 0x106f2480
{
	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End())
	{
		if (StrICmp((*Condition)->GetTypeName(), name) == 0)
			return *Condition;

		++Condition;
	}

	return 0;
}






// FUNCTION: SHH 0x106f25f0 ??0?$TArray@PAUTTargetConditionBase@@@@QAE@XZ
// FUNCTION: SHH 0x106f2670 ?Clear@?$TArray@PAUTTargetConditionBase@@@@QAEXXZ
// FUNCTION: SHH 0x106f26f0 ?Add@?$TArray@PAUTTargetConditionBase@@@@QAEHABQAUTTargetConditionBase@@@Z
// FUNCTION: SHH 0x106f2850 ?Insert@?$TArray@PAUTTargetConditionBase@@@@QAEPAPAUTTargetConditionBase@@PAPAU2@ABQAU2@@Z
// FUNCTION: SHH 0x106f2b10 ?Contains@?$TArray@PAUTTargetConditionBase@@@@QBE_NABQAUTTargetConditionBase@@@Z
// FUNCTION: SHH 0x106f2b70 ?Expand@?$TArray@PAUTTargetConditionBase@@@@AAEXH@Z
// FUNCTION: SHH 0x106f2c10 ?MoveToNewBuffer@?$TArray@PAUTTargetConditionBase@@@@AAEXXZ
// FUNCTION: SHH 0x106f2cc0 ?SetAllocLength@?$TArray@PAUTTargetConditionBase@@@@QAEXH@Z
// FUNCTION: SHH 0x106f2e70 ?Allocate@?$TArray@PAUTTargetConditionBase@@@@CAPAPAUTTargetConditionBase@@H@Z
// FUNCTION: SHH 0x106f2ec0 ?Erase@?$TArray@PAUTTargetConditionBase@@@@QAEXPAPAUTTargetConditionBase@@0@Z











