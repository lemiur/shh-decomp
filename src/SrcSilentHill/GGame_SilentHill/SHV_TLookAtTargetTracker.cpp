#include "SHV_TLookAtTargetTracker.h"
#include "ICharacter.h"
#include "StdDynArray.hpp"
#include "StdMathTrig.h"
namespace
{
	const double PREFERRED_ANGLE = 15.0;
	const double PREFERRED_RANGE_DELTA = 2.25;
}









bool TObjectTrackingInfo::IsVisible() // FUNCTION: SHH 0x10df16d0
{
	if (m_pTarget.GetPtr() && !m_bTrackGhosted)
		return !m_pTarget->Ghosted();
	else
		return true;
}









TLookAtTargetTracker::TLookAtTargetTracker() // FUNCTION: SHH 0x10df1730
	: TTargetConditionBase(UPDATE_WHEN_TESTED), m_currentTarget(0), m_fTimer(0.0f)
{
}


void TLookAtTargetTracker::Reset() // FUNCTION: SHH 0x10df17e0
{
	m_dTargetList.Clear();
	m_fTimer = 0.0f;

	if (m_currentTarget && m_currentTarget->m_pBlurTarget)
		m_TargetBlurrer.Stop();

	m_currentTarget = 0;

}


void TLookAtTargetTracker::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x10df1850
{
	m_MasterTrackingInfo.m_pTarget = rtti_cast<IObject>(pChar);
	TickHeadTracker(elapsed);
}


bool TLookAtTargetTracker::IsConditionGood() // FUNCTION: SHH 0x10df18c0
{
	if (GetCurrentTarget())
		return true;

	return false;
}


IObject* TLookAtTargetTracker::GetTarget(ICharacter* pChar) // FUNCTION: SHH 0x10df18e0
{
	return GetCurrentTarget();
}

void TLookAtTargetTracker::RenderDebug() // STUB: SHH 0x10df1900
{
	// Pending the debug text and tracking gizmos.


















}





void TLookAtTargetTracker::AddTrackable(TObjectTrackingInfo& NewTarget) // FUNCTION: SHH 0x10df1b10
{
	if (!NewTarget.m_pTarget.GetPtr())
		return;





	NewTarget.Deactivate();
	NewTarget.ResetTimeAsActive();
	NewTarget.ResetTimeAsCurrent();












	AddTargetToList(NewTarget);
	m_fTimer = 0.0f;
}

void TLookAtTargetTracker::RemoveTrackable(TObjectTrackingInfo& NewTarget) // FUNCTION: SHH 0x10df1b80
{
	if (!NewTarget.m_pTarget)
		return;
	RemoveAllMatchingTarget(NewTarget);
}





















void TLookAtTargetTracker::TickHeadTracker(float elapsed) // STUB: SHH 0x10df1bc0
{
	// Pending the target selection state machine and blur updates.































































































































































































































}



IObject* TLookAtTargetTracker::GetCurrentTarget() // FUNCTION: SHH 0x10df2440
{
	if (m_dTargetList.Length() == 0 || !m_currentTarget)
		return 0;
	return m_currentTarget->m_pTarget.GetPtr();
}




bool TLookAtTargetTracker::TargetInFOV(ICharacter* pChar, TObjectTrackingInfo* target) // STUB: SHH 0x10df2490
{
	// Pending the facing-angle calculation and field-of-view thresholds.
	return false;




















}

bool TLookAtTargetTracker::TargetInTrackingRange(ICharacter* pChar, TObjectTrackingInfo* target) // STUB: SHH 0x10df27c0
{
	// Pending the target distance and tracking range calculation.
	return false;













}

bool TLookAtTargetTracker::TargetInLineOfSight(ICharacter* pChar, TObjectTrackingInfo* target) // STUB: SHH 0x10df28d0
{
	// Pending the obstruction query and target offset transform.
	return false;













}













bool TLookAtTargetTracker::IsBestTarget(TObjectTrackingInfo& NewTarget, TObjectTrackingInfo* CurrentBestTarget) // STUB: SHH 0x10df2a90 // The range and angle checks still differ in temporary layout or constant referents.
{
	if (!CurrentBestTarget)
		return true;
	bool bBestTarget;
	bool bBetterRange = false;
	float rangeDelta = 1.0e38f;
	if (m_dTargetList.Length())
	{
		float newRange = NewTarget.RangeToChar();
		float currentRange = CurrentBestTarget->RangeToChar();
		rangeDelta = currentRange - newRange;
		if (newRange <= currentRange)
			bBetterRange = true;
	}
	else
	{
		bBetterRange = true;
	}

	bBestTarget = false;
	if (MAbs(NewTarget.AngleToChar()) < MAbs(CurrentBestTarget->AngleToChar()))


























	{
		if (bBetterRange)
		{


			if (NewTarget.AngleToChar() < PREFERRED_ANGLE && rangeDelta > PREFERRED_RANGE_DELTA)
				bBestTarget = true;
		}
		else
		{
			bBestTarget = true;
		}
	}

	if (bBestTarget)
		return true;
	return false;






}



void TLookAtTargetTracker::AddTargetToList(TObjectTrackingInfo& NewTarget) // STUB: SHH 0x10df2c00
{
	// Pending placement of a trackable in priority order.






































}



void TLookAtTargetTracker::RemoveAllMatchingTarget(TObjectTrackingInfo& TargetToRemove) // STUB: SHH 0x10df2d10
{
	// Pending the target identity comparisons and list erasure.






















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10df3650 ??_ETLookAtTargetTracker@@UAEPAXI@Z
// FUNCTION: SHH 0x10df3c70 ??0TObjectTrackingInfo@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10df40f0 ??4TObjectTrackingInfo@@QAEAAU0@ABU0@@Z
// STUB: SHH 0x10df36e0 // Pending the inline self-target and visibility helpers.
// STUB: SHH 0x10df38d0 // Pending the TArray::Insert element overload.
// STUB: SHH 0x10df4020 // Shared opt::MoveBackwardsOpt decrements last before where; retail decrements where first.
template void opt::MoveBackwards(TObjectTrackingInfo*, TObjectTrackingInfo*, TObjectTrackingInfo*);
// FUNCTION: SHH 0x10df4400 // Pending the nontrivial record copy instantiation.
// FUNCTION: SHH 0x10df44c0 // Pending the nontrivial record move instantiation.

// FUNCTION: SHH 0x10df3790 ??0?$TArray@UTObjectTrackingInfo@@@@QAE@XZ
template TArray<TObjectTrackingInfo>::TArray();
// FUNCTION: SHH 0x10df3810 ?Clear@?$TArray@UTObjectTrackingInfo@@@@QAEXXZ
template void TArray<TObjectTrackingInfo>::Clear();
// FUNCTION: SHH 0x10df3de0 ?Erase@?$TArray@UTObjectTrackingInfo@@@@QAEXPAUTObjectTrackingInfo@@0@Z
template void TArray<TObjectTrackingInfo>::Erase(TObjectTrackingInfo*, TObjectTrackingInfo*);
// FUNCTION: SHH 0x10df3f00 ?Expand@?$TArray@UTObjectTrackingInfo@@@@AAEXH@Z
template void TArray<TObjectTrackingInfo>::Expand(int);
// FUNCTION: SHH 0x10df3fa0 ?MoveToNewBuffer@?$TArray@UTObjectTrackingInfo@@@@AAEXXZ
template void TArray<TObjectTrackingInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10df4250 ?SetAllocLength@?$TArray@UTObjectTrackingInfo@@@@QAEXH@Z
template void TArray<TObjectTrackingInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10df43b0 ?Allocate@?$TArray@UTObjectTrackingInfo@@@@CAPAUTObjectTrackingInfo@@H@Z
template TObjectTrackingInfo* TArray<TObjectTrackingInfo>::Allocate(int);
