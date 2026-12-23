#ifndef SHV_TLOOKATTARGETTRACKER_H
#define SHV_TLOOKATTARGETTRACKER_H

#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdMathVector.h"
#include "../../SrcCore/GCore/GObjects/TTargetConditionBase.h"
#include "SHV_TBlurJitter.h"
#include "StdDynArray.h"
struct IObject;
struct IMesh;
struct ICharacter;
// One object a character may look at: the limits for looking at it, and how it measured up last time.
struct TObjectTrackingInfo
{
	float m_fDelayBeforeLook;
	float m_fMinStareTime;
	float m_fLookDuration;
	bool m_bTrackGhosted;
	float m_fFOV;
	IInstancePtr<IObject> m_pTarget;
	IMesh* m_pBlurTarget;
	float m_fTrackingDistSq;
	bool m_bTestLineOfSight;
	TVector m_offset;
	// Defaults: 115 degrees to each side, any distance, line of sight needed, at least 3 seconds of staring.
	TObjectTrackingInfo() // FUNCTION: SHH 0x10df33d0
		: m_fDelayBeforeLook(0.0f), m_fMinStareTime(3.0f), m_fLookDuration(-1.0f),
		  m_bTrackGhosted(false), m_fFOV(115.0f), m_pTarget(0), m_pBlurTarget(0),
		  m_fTrackingDistSq(0.0f), m_bTestLineOfSight(true), m_offset(0.0f, 0.0f, 0.0f),
		  m_bActive(false), m_bTargetAdded(false), m_bInRange(false), m_bInFOV(false),
		  m_bHasLineOfSight(false), m_fTimeActive(0.0f), m_fTimeAsCurrent(0.0f),
		  m_fAngleToChar(0.0f)
	{
	}

	bool IsActive() const { return m_bActive; }
	void Activate() { m_bActive = true; m_fTimeActive = 0.0f; m_fTimeAsCurrent = 0.0f; }
	void Deactivate() { m_bActive = false; m_fTimeActive = 0.0f; m_fTimeAsCurrent = 0.0f; }
	void ResetTimeAsCurrent() { m_fTimeAsCurrent = 0.0f; }
	void ResetTimeAsActive() { m_fTimeActive = 0.0f; }
	void AgeActiveTimer(float val) { m_fTimeActive += val; }
	void AgeCurrentTimer(float val) { m_fTimeAsCurrent += val; }
	const TVector& Offset() const { return m_offset; }
	void Offset(const TVector& val) { m_offset = val; }
	bool NoLookDelay() { return m_fDelayBeforeLook == 0.0f; }
	bool HasLookDelay() { return m_fDelayBeforeLook != 0.0f; }
	bool TimeToLook() { return m_fTimeActive >= m_fDelayBeforeLook; }
	bool MinStareTime(float);
	bool TimeToLookAway() { return m_fTimeAsCurrent >= m_fMinStareTime; }
	bool InFOV() const { return m_bInFOV; }
	void InFOV(bool val) { m_bInFOV = val; }
	bool InRange() const { return m_bInRange; }
	void InRange(bool val) { m_bInRange = val; }
	bool HasLineOfSight() const { return m_bHasLineOfSight; }
	void HasLineOfSight(bool val) { m_bHasLineOfSight = val; }
	float AngleToChar() const { return m_fAngleToChar; }
	void AngleToChar(float val) { m_fAngleToChar = val; }
	float RangeToChar() const { return m_fRangeToChar; }
	void RangeToChar(float val) { m_fRangeToChar = val; }
	bool IsVisible();
	bool IsSelf(ICharacter* pSelf) { return m_pTarget.GetPtr() == reinterpret_cast<IObject*>(pSelf); }
	bool IsGoodTarget(ICharacter* pSelf) { return InFOV() && InRange() && HasLineOfSight() && IsVisible() && !IsSelf(pSelf); } // FUNCTION: SHH 0x10df36e0

private:
	bool m_bActive;
	bool m_bTargetAdded;
	bool m_bInRange;
	bool m_bInFOV;
	bool m_bHasLineOfSight;
	float m_fTimeActive;
	float m_fTimeAsCurrent;
	float m_fAngleToChar;
	float m_fRangeToChar;
};
// Head-tracking condition that turns a character's head toward the best nearby object of interest.
struct TLookAtTargetTracker : public TTargetConditionBase {
	RTTI_DECLARE_NO_ID(TLookAtTargetTracker, TTargetConditionBase) // FUNCTION: SHH 0x10df3530 // FUNCTION: SHH 0x10df3560 // FUNCTION: SHH 0x10df3600 // FUNCTION: SHH 0x10df3630
	TLookAtTargetTracker(); // shv_tlookattargettracker.cpp:36
	virtual void Reset(); // override, shv_tlookattargettracker.cpp:42
	virtual void UpdateCondition(ICharacter* pChar, float elapsed); // override, shv_tlookattargettracker.cpp:55
	virtual bool IsConditionGood(); // override, shv_tlookattargettracker.cpp:62
	virtual IObject* GetTarget(ICharacter* pChar); // override, shv_tlookattargettracker.cpp:71
	virtual void RenderDebug(); // vtbl slot 11, shv_tlookattargettracker.cpp:76
	void AddTrackable(TObjectTrackingInfo& NewTarget); // shv_tlookattargettracker.cpp:103
	void RemoveTrackable(TObjectTrackingInfo& NewTarget); // shv_tlookattargettracker.cpp:131
private:
	IObject* GetCurrentTarget(); // shv_tlookattargettracker.cpp:388
	void TickHeadTracker(float elapsed); // shv_tlookattargettracker.cpp:158
	bool TargetInFOV(ICharacter* pChar, TObjectTrackingInfo* target); // shv_tlookattargettracker.cpp:398
	bool TargetInTrackingRange(ICharacter* pChar, TObjectTrackingInfo* target); // shv_tlookattargettracker.cpp:424
	bool TargetInLineOfSight(ICharacter* pChar, TObjectTrackingInfo* target); // shv_tlookattargettracker.cpp:443
	bool IsBestTarget(TObjectTrackingInfo& NewTarget, TObjectTrackingInfo* CurrentBestTarget); // shv_tlookattargettracker.cpp:474
	void AddTargetToList(TObjectTrackingInfo& NewTarget); // shv_tlookattargettracker.cpp:549
	void RemoveAllMatchingTarget(TObjectTrackingInfo& TargetToRemove); // shv_tlookattargettracker.cpp:594
	TObjectTrackingInfo m_MasterTrackingInfo;
	TArray<TObjectTrackingInfo> m_dTargetList;
	TObjectTrackingInfo* m_currentTarget;
	float m_fTimer;
	TBlurJitter m_TargetBlurrer;
};

#endif
